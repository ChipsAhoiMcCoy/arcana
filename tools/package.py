"""Build the player zip from this checkout, reproducibly: a Release build, then a zip with sorted names and fixed dates.

    python tools/package.py [--version 0.10.1] [--nobuild] [--allow-no-license]

Output: dist/arcana-<version>.zip and a .sha256 file beside it. The script never touches a game folder.
The version is built into the mod for its updater (src/updater.cpp), which offers a GitHub release only when its zip
asset is named arcana-<version>.zip and its tag is v<version>. --nobuild refuses a build/release made for another
version.

The same commit built in the same folder gives the same zip, byte for byte. Another folder changes arcana.dll
slightly: MSVC derives the names of anonymous namespaces from each source file's path.

Zip layout (the player copies dsound.dll and Arcana into P3R\\Binaries\\Win64):

    dsound.dll                       the proxy the game loads at startup (src/proxy)
    README.txt, INSTALL.txt          for reading before installing
    Arcana/
      arcana.dll, prism.dll, phonon.dll
      version.txt                    the version installed (the updater's proxy step reads it)
      assets/ad/                     audio description cue lists and clips (src/ad.cpp)
      assets/lang/<code>/            the mod's own lines in the game's other languages (src/core/lang.cpp)
      assets/audio/walltones/2/      the wall tones (src/walltones.cpp)
      assets/audio/sonar/, signals/  the sonar's and the Shadow's sound files (src/sonar.cpp, src/audio.cpp)
      assets/audio/sight/            Grim Dark's harmful-ground sounds, for the Shadows' sight (src/sight.cpp)
      assets/audio/review_*.wav      Grim Dark's route pings, played when something is focused (src/sonar.cpp)
      docs/                          the same readme and install steps, known issues, changelog, credits
      licenses/                      every license and notice

Needs Visual Studio 2022's C++ x64 tools, CMake and Ninja (see CONTRIBUTING.md). Python standard library only.
"""
import argparse
import hashlib
import os
import re
import shutil
import subprocess
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILD = os.path.join(ROOT, "build", "release")
DIST = os.path.join(ROOT, "dist")
PRISM = "third_party/prism-bin/prism-sdk-v0.18.1"
STEAMAUDIO = "third_party/steamaudio/steamaudio-4.8.1"
STAMP = (2026, 1, 1, 0, 0, 0)   # every entry's date, so two builds of one tree give one zip
TONES = ("north.wav", "east.wav", "south.wav", "west.wav")
# Grim Dark's sonar sounds (src/sonar.cpp, src/audio.cpp: a missing one falls back to a made sound, so check() insists)
# and its route pings (src/sonar.cpp: a missing one is silent).
CUE_FILES = ("sonar/exit.wav", "sonar/object.wav", "sonar/event.wav", "sonar/fragment.wav", "sonar/stairs.wav", "signals/shadow.wav",
             "review_straight.wav", "review_path.wav", "review_unreachable.wav",
             "sight/zone.wav", "sight/hidden_left.wav", "sight/hidden_right.wav")
FORBIDDEN = re.compile(r"\.(map|pdb|lib|exp|ilk|log|ini|obj|sav|pak|uasset|usm)$|live\d+\.dll$", re.I)


def build(version):
    vsdev = os.path.join(ROOT, "tools", "vsdev.cmd")
    # the version goes into the mod (P3A_VERSION): its updater compares it with GitHub's releases
    subprocess.check_call([vsdev, "cmake", "-S", ROOT, "-B", BUILD, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
                           "-DP3A_REPRODUCIBLE=ON", "-DP3A_DEV_TOOLS=OFF", f"-DP3A_VERSION={version}"])
    subprocess.check_call([vsdev, "cmake", "--build", BUILD, "--target", "arcana", "dsound_proxy", "p3core_tests"])
    subprocess.check_call([os.path.join(BUILD, "p3core_tests.exe")])


def as_text(path):
    """A Markdown file as plain text for readers without a Markdown view: no markers, CRLF line ends."""
    s = open(path, encoding="utf-8", newline="").read().replace("\r\n", "\n")
    s = re.sub(r"^#+ +", "", s, flags=re.M)
    s = re.sub(r"\[([^\]]+)\]\(([^)]+)\)", r"\1 (\2)", s)
    s = s.replace("`", "").replace("**", "")
    return s.replace("\n", "\r\n").encode("utf-8")


def repo(path):
    with open(os.path.join(ROOT, *path.split("/")), "rb") as f:
        return f.read()


def collect(allow_no_license, version):
    """Published path -> bytes."""
    out = {"dsound.dll": open(os.path.join(BUILD, "dsound.dll"), "rb").read()}
    # what is installed: the dsound proxy never installs a downloaded update over a newer one (src/proxy/apply_update.h)
    out["Arcana/version.txt"] = (version + "\n").encode("ascii")
    for name in ("arcana.dll", "prism.dll", "phonon.dll"):
        out["Arcana/" + name] = open(os.path.join(BUILD, name), "rb").read()

    for d, _, files in [w for sub in ("ad", "lang") for w in os.walk(os.path.join(ROOT, "assets", sub))]:
        for f in files:
            full = os.path.join(d, f)
            rel = os.path.relpath(full, ROOT).replace(os.sep, "/")
            out["Arcana/" + rel] = open(full, "rb").read()
    for t in TONES:
        out[f"Arcana/assets/audio/walltones/2/{t}"] = repo(f"assets/audio/walltones/2/{t}")
    for f in CUE_FILES:
        out[f"Arcana/assets/audio/{f}"] = repo(f"assets/audio/{f}")

    readme, install = as_text(os.path.join(ROOT, "README.md")), as_text(os.path.join(ROOT, "INSTALL.md"))
    out["README.txt"], out["INSTALL.txt"] = readme, install
    out["Arcana/docs/README.txt"], out["Arcana/docs/INSTALL.txt"] = readme, install
    for name in ("KNOWN_ISSUES", "CHANGELOG", "CREDITS"):
        out[f"Arcana/docs/{name}.txt"] = as_text(os.path.join(ROOT, name + ".md"))

    out["Arcana/licenses/THIRD_PARTY_NOTICES.txt"] = as_text(os.path.join(ROOT, "THIRD_PARTY_NOTICES.md"))
    if os.path.exists(os.path.join(ROOT, "LICENSE")):
        out["Arcana/licenses/LICENSE.txt"] = repo("LICENSE")
    elif not allow_no_license:
        sys.exit("no LICENSE in the repository root (--allow-no-license for a trial zip)")
    for f in sorted(os.listdir(os.path.join(ROOT, "LICENSES"))):
        out[f"Arcana/licenses/{f}"] = repo(f"LICENSES/{f}")
    out["Arcana/licenses/prism/NOTICE.txt"] = repo(f"{PRISM}/NOTICE")
    lic = os.path.join(ROOT, *PRISM.split("/"), "LICENSES")
    for d, _, files in os.walk(lic):
        for f in files:
            full = os.path.join(d, f)
            rel = os.path.relpath(full, lic).replace(os.sep, "/")
            out[f"Arcana/licenses/prism/{rel}"] = open(full, "rb").read()
    out["Arcana/licenses/steamaudio/LICENSE.md"] = repo(f"{STEAMAUDIO}/LICENSE.md")
    out["Arcana/licenses/steamaudio/THIRDPARTY.md"] = repo(f"{STEAMAUDIO}/THIRDPARTY.md")
    out["Arcana/licenses/detours/LICENSE.txt"] = repo("third_party/Detours/LICENSE")
    return out


def check(files):
    """What the code loads must be there (src/proxy, src/speech.cpp, src/hrtf.cpp, src/walltones.cpp, src/ad.cpp)."""
    problems = [n for n in files if FORBIDDEN.search(n)]
    for need in ["dsound.dll", "Arcana/arcana.dll", "Arcana/version.txt", "Arcana/prism.dll", "Arcana/phonon.dll"] + \
            [f"Arcana/assets/audio/walltones/2/{t}" for t in TONES] + [f"Arcana/assets/audio/{f}" for f in CUE_FILES]:
        if need not in files:
            problems.append("missing " + need)
    movies = clips = 0
    for name, data in files.items():
        m = re.fullmatch(r"Arcana/assets/ad/([^/]+)\.txt", name)
        if not m:
            continue
        movies += 1
        for line in data.decode("utf-8").splitlines():
            if not line or line.startswith("#"):
                continue
            clip = line.split("\t")[2]
            if clip == "-":  # a 3D scene's line, read by the screen reader (no clip)
                continue
            clips += 1
            if f"Arcana/assets/ad/{m.group(1)}/{clip}" not in files:
                problems.append(f"missing clip {m.group(1)}/{clip}")
    if problems:
        sys.exit("package check failed:\n  " + "\n  ".join(problems))
    print(f"check passed: {len(files)} files, {movies} described movies, {clips} clips")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", default="0.10.1")
    ap.add_argument("--nobuild", action="store_true", help="use the existing build/release")
    ap.add_argument("--allow-no-license", action="store_true")
    a = ap.parse_args()
    if not re.fullmatch(r"\d+\.\d+\.\d+", a.version):
        sys.exit("--version must be three numbers, as the updater reads them (0.10.1)")
    if not a.nobuild:
        build(a.version)
    else:
        cache = open(os.path.join(BUILD, "CMakeCache.txt"), encoding="utf-8").read()
        if f"P3A_VERSION:STRING={a.version}\n" not in cache:
            sys.exit(f"build/release was not built for {a.version}: run without --nobuild")
    files = collect(a.allow_no_license, a.version)
    check(files)
    os.makedirs(DIST, exist_ok=True)
    zpath = os.path.join(DIST, f"arcana-{a.version}.zip")
    with zipfile.ZipFile(zpath, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for name in sorted(files):
            info = zipfile.ZipInfo(name, STAMP)
            info.compress_type = zipfile.ZIP_DEFLATED
            info.create_system = 0
            z.writestr(info, files[name])
    digest = hashlib.sha256(open(zpath, "rb").read()).hexdigest()
    with open(zpath + ".sha256", "w", newline="\n") as f:
        f.write(f"{digest}  {os.path.basename(zpath)}\n")
    print(zpath)
    print("sha256", digest)


if __name__ == "__main__":
    main()
