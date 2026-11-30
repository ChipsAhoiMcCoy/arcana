"""Batch accessibility audit of a running dev game (docs/debug-http.md).

Opens each screen through the dev server's /open, walks its menu (/walk: what the mod says for every item, with flags
for empty, duplicate, placeholder and cut-short text), reads /widgets (what is shown but in no spoken line), closes it
again and writes one Markdown report.

    python tools/a11y_audit.py                      # every default target, report in build/a11y-audit/
    python tools/a11y_audit.py --live               # also press through each menu and record the real speech
    python tools/a11y_audit.py camp_item config:Sound   # only these (screen[:tab])
    python tools/a11y_audit.py --list               # the targets the dev server knows

Needs a dev game in a settled field (python tools/p3.py up --slot 9) built with P3A_DEV_TOOLS (any dev build). The
port is P3A_PORT (8793 by default). It only opens, moves and closes: it never confirms an item, saves or changes a
setting.
"""
import argparse
import datetime
import os
import sys
import urllib.error
import urllib.parse
import urllib.request

PORT = int(os.environ.get("P3A_PORT", "8793"))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# The menus a player opens most, then the rest. Targets that start a scene, a battle, a notice or the name entry are
# left out: they need more than Escape to leave (ask for them by name).
DEFAULT = [
    "camp", "camp_item", "camp_skill", "camp_equip", "camp_persona", "camp_stats", "camp_social", "camp_quest",
    "camp_calendar", "camp_system",
    "config", "config:Game System", "config:Sound", "config:Graphics", "config:Display", "config:Key Configuration",
    "tutorial_list", "dictionary", "load_list", "save_list",
    "mail", "calendar", "town_map", "velvet", "weapon_shop", "item_shop", "antique_shop",
    "velvet_requests", "missing_persons",
]


def http(path, timeout=60):
    url = f"http://127.0.0.1:{PORT}/{path.lstrip('/')}"
    try:
        with urllib.request.urlopen(url, timeout=timeout) as r:
            return r.status, r.read().decode("utf-8", "replace")
    except urllib.error.HTTPError as e:
        return e.code, e.read().decode("utf-8", "replace")
    except (urllib.error.URLError, OSError) as e:
        return 0, f"no answer: {e}\n"


def unspoken_lines(widgets_text):
    return [l for l in widgets_text.splitlines() if l.startswith("  ! ")]


def audit(target, live, baseline):
    name, _, tab = target.partition(":")
    q = "open?screen=" + urllib.parse.quote(name) + ("&tab=" + urllib.parse.quote(tab) if tab else "")
    out = {"target": target}
    out["close_before"] = http("close")[1]
    st, out["open"] = http(q)
    out["opened"] = st == 200
    if st == 200:
        out["walk"] = http("walk")[1]
        if live:
            out["live"] = http("walk?live=1", timeout=180)[1]
        # What the field shows under every menu (its check hint) is not this screen's: left out.
        w = http("widgets")[1]
        out["widgets"] = "\n".join(l for l in w.splitlines() if l not in baseline) + "\n"
    out["close_after"] = http("close")[1]
    return out


def flagged(text):
    return [l for l in text.splitlines() if "FLAGS:" in l or l.startswith("  ! ") or l.lstrip().startswith("! ")]


def summary_line(r):
    if not r["opened"]:
        return f"| {r['target']} | not opened | | |"
    walk = r.get("walk", "")
    items = next((l for l in walk.splitlines() if l.startswith("== ")), "== no menu")
    flags = len([l for l in walk.splitlines() if "FLAGS:" in l])
    unspoken = unspoken_lines(r.get("widgets", ""))
    return f"| {r['target']} | {items[3:]} | {flags} | {len(unspoken)} |"


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("targets", nargs="*", help="screen[:tab] names (default: the common menus)")
    ap.add_argument("--live", action="store_true", help="also press through each menu (slower; ~0.1 s a key)")
    ap.add_argument("--list", action="store_true", help="print the dev server's /open targets and exit")
    ap.add_argument("--out", help="report path (default build/a11y-audit/audit-<time>.md)")
    a = ap.parse_args()
    st, text = http("open/list")
    if st != 200:
        sys.exit(f"dev server on port {PORT} has no /open ({st}): launch a dev build with tools/p3.py up\n{text}")
    if a.list:
        print(text)
        return
    targets = a.targets or DEFAULT
    http("close")
    baseline = set(unspoken_lines(http("widgets")[1]))   # the field's own drawn text, before any menu opens
    if baseline:
        print("field text left out of every screen:", ", ".join(l[4:] for l in baseline))
    results = []
    for t in targets:
        r = audit(t, a.live, baseline)
        results.append(r)
        print(summary_line(r), flush=True)
    stamp = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    path = a.out or os.path.join(ROOT, "build", "a11y-audit", f"audit-{stamp}.md")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(f"# Accessibility audit {stamp}\n\nPort {PORT}. {'Live walks on.' if a.live else 'Dry walks.'}\n\n")
        f.write("| Target | Items | Flagged items | Shown, not spoken |\n|---|---|---|---|\n")
        for r in results:
            f.write(summary_line(r) + "\n")
        f.write("\n## Problems\n\n")
        for r in results:
            probs = flagged(r.get("walk", "")) + flagged(r.get("widgets", "")) + flagged(r.get("live", ""))
            if not r["opened"]:
                probs = ["not opened:"] + r["open"].strip().splitlines()
            if probs:
                f.write(f"### {r['target']}\n\n```\n" + "\n".join(probs) + "\n```\n\n")
        f.write("## Everything\n\n")
        for r in results:
            f.write(f"### {r['target']}\n\n")
            for k in ("open", "walk", "live", "widgets"):
                if k in r:
                    f.write(f"{k}:\n```\n{r[k].rstrip()}\n```\n\n")
    print("report:", path)


if __name__ == "__main__":
    main()
