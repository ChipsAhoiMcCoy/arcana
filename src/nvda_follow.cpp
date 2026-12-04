#include "nvda_follow.h"
#include "log.h"
#include <windows.h>
#include <rpc.h>
#include <nvda_controller.h>
#include <condition_variable>
#include <cstdlib>
#include <deque>
#include <format>
#include <mutex>
#include <thread>

// The stub's memory and the one callback NvdaController2 declares (marks: the mod's SSML has none).
extern "C" {
void* __RPC_USER MIDL_user_allocate(size_t size) { return std::malloc(size); }
void __RPC_USER MIDL_user_free(void* p) { std::free(p); }
error_status_t __stdcall nvdaCtl_onSsmlMarkReached(const wchar_t*) { return ERROR_SUCCESS; }
}

namespace p3a::nvda_follow {
namespace {
handle_t g_handle = nullptr;
std::mutex g_mu;
std::condition_variable g_cv;
std::deque<std::wstring> g_queue;
uint64_t g_queued = 0;   // lines handed to speak()
uint64_t g_done = 0;     // lines ended, cut or dropped
bool g_quit = false;
bool g_in_call = false;  // the worker is inside speakSsml
std::thread g_worker;

bool supports(handle_t h, RPC_IF_HANDLE spec) {
  RPC_IF_ID_VECTOR* vec = nullptr;
  if (RpcMgmtInqIfIds(h, &vec) != RPC_S_OK) return false;
  const auto* iface = static_cast<const RPC_CLIENT_INTERFACE*>(spec);
  bool found = false;
  for (unsigned i = 0; i < vec->Count && !found; ++i)
    found = vec->IfId[i] && vec->IfId[i]->Uuid == iface->InterfaceId.SyntaxGUID &&
            vec->IfId[i]->VersMajor == iface->InterfaceId.SyntaxVersion.MajorVersion;
  RpcIfIdVectorFree(&vec);
  return found;
}

std::wstring ssml(const std::wstring& text) {
  std::wstring out = L"<speak>";
  for (wchar_t c : text) {
    switch (c) {
      case L'&': out += L"&amp;"; break;
      case L'<': out += L"&lt;"; break;
      case L'>': out += L"&gt;"; break;
      case L'"': out += L"&quot;"; break;
      case L'\'': out += L"&apos;"; break;
      default: out += c;
    }
  }
  return out + L"</speak>";
}

void worker() {
  std::unique_lock lk(g_mu);
  for (;;) {
    g_cv.wait(lk, [] { return g_quit || !g_queue.empty(); });
    if (g_quit) return;
    std::wstring line = ssml(g_queue.front());
    g_queue.pop_front();
    g_in_call = true;
    lk.unlock();
    // Returns once NVDA has said the line, or once it was cut (a key, another line that interrupts).
    error_status_t e = nvdaCtl_speakSsml(g_handle, line.c_str(), SYMBOL_LEVEL_UNCHANGED, SPEECH_PRIORITY_NORMAL, FALSE);
    if (e != ERROR_SUCCESS) log::writef("nvda: speakSsml failed: {}", (unsigned)e);
    lk.lock();
    g_in_call = false;
    ++g_done;
    g_cv.notify_all();
  }
}
}  // namespace

bool start() {
  if (g_handle) return true;
  DWORD sid = 0;
  if (!ProcessIdToSessionId(GetCurrentProcessId(), &sid)) return false;
  wchar_t desk[64] = {};
  if (!GetUserObjectInformationW(GetThreadDesktop(GetCurrentThreadId()), UOI_NAME, desk, sizeof desk, nullptr)) return false;
  std::wstring endpoint = std::format(L"NvdaCtlr.{}.{}", sid, desk);
  RPC_WSTR binding = nullptr;
  if (RpcStringBindingComposeW(nullptr, (RPC_WSTR)L"ncalrpc", nullptr, (RPC_WSTR)endpoint.c_str(), nullptr, &binding) != RPC_S_OK)
    return false;
  handle_t h = nullptr;
  RPC_STATUS st = RpcBindingFromStringBindingW(binding, &h);
  RpcStringFreeW(&binding);
  if (st != RPC_S_OK) return false;
  if (nvdaCtl_testIfRunning(h) != ERROR_SUCCESS || !supports(h, nvdaCtl_NvdaController2_v1_0_c_ifspec)) {
    RpcBindingFree(&h);
    log::write("nvda: no speakSsml (NVDA not running, or older than 2024.1): descriptions are not followed to their end");
    return false;
  }
  g_handle = h;
  g_quit = false;
  g_worker = std::thread(worker);
  log::write("nvda: following descriptions to their end (speakSsml)");
  return true;
}

bool active() { return g_handle != nullptr; }

void speak(const std::wstring& text, bool interrupt) {
  if (!g_handle) return;
  std::lock_guard lk(g_mu);
  if (interrupt) {
    g_done += g_queue.size();
    g_queue.clear();
    nvdaCtl_cancelSpeech(g_handle);   // the line under way returns
  }
  g_queue.push_back(text);
  ++g_queued;
  g_cv.notify_all();
}

int state() {
  std::lock_guard lk(g_mu);
  return g_done < g_queued ? 1 : 0;
}

void stop() {
  if (!g_handle) return;
  {
    std::unique_lock lk(g_mu);
    g_quit = true;
    g_queue.clear();
    if (g_in_call) nvdaCtl_cancelSpeech(g_handle);
    g_cv.notify_all();
    // NVDA returns the call as its speech is cut; one that does not answer is cancelled on the RPC side.
    if (!g_cv.wait_for(lk, std::chrono::seconds(2), [] { return !g_in_call; }) && g_worker.joinable())
      RpcCancelThreadEx(g_worker.native_handle(), 0);
  }
  if (g_worker.joinable()) g_worker.join();
  RpcBindingFree(&g_handle);
  g_handle = nullptr;
}
}  // namespace p3a::nvda_follow
