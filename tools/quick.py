#!/usr/bin/env python3
"""The first look at a landing: only the source files that it changes, in some seconds (tools/land.sh; the full check comes after it).

    python3 tools/quick.py FILE...            the files that the landing changes, paths from the root of the repo

Of each changed file of src/, in each program that it is built for: does it compile, does it fit into its place in the game
(tools/deadstrip.py), is every function that is C equal and compared (tools/progress.py), and does the link find its names (tools/link.py).
With a changed header also the sources that include it, as many as SECONDS allow. With a changed table of names: do they contradict each other
or the game (tools/given.py).

Nothing is written but caches. The last line is "QUICK OK - ..." or "QUICK FAIL - <the files>"; the lines above it name the file each.
"""
import concurrent.futures as cf
import importlib
import json
import os
import re
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path[:0] = [os.path.join(ROOT, "tools"), ROOT]
import cc  # noqa: E402
import deadstrip  # noqa: E402
import given  # noqa: E402
import image  # noqa: E402
import late_loads  # noqa: E402
import modbuild  # noqa: E402
import modsplit  # noqa: E402
import progress  # noqa: E402
import ps2as  # noqa: E402
import split  # noqa: E402

SECONDS = 15                # for the sources that only include a changed header
WORKERS = 8
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)


def built():
    """{source: the images it is built for}, as configure.py has them"""
    out = {}
    for u, _ in split.units():
        for ext in (".cpp", ".c"):
            if os.path.exists(os.path.join(ROOT, "src", u + ext)):
                out["src/" + u + ext] = ["main"]
                break
    for m in modbuild.tables():
        for u, _ in modbuild.units(m):
            src = modbuild.source(u) if u not in ("runtime", "linker") else None
            if src:
                out.setdefault(src, []).append(m)
    return out


def users(headers, sources):
    """The sources that include one of these headers, also through others."""
    def names(path):
        try:
            with open(os.path.join(ROOT, path), encoding="utf-8") as f:
                return {os.path.basename(n) for n in INCLUDE.findall(f.read())}
        except (OSError, UnicodeDecodeError):
            return set()
    of = {os.path.basename(p): names(os.path.relpath(p, ROOT)) for d, _, fs in os.walk(os.path.join(ROOT, "include")) for p in (os.path.join(d, f) for f in fs)}
    hit, new = set(), {os.path.basename(h) for h in headers}
    while new:
        hit |= new
        new = {h for h, inc in of.items() if inc & hit} - hit
    return [s for s in sources if names(s) & hit]


def place(job):
    """One source for one image -> what tools/deadstrip.py and tools/link.py have against it"""
    src, name, links = job
    unit, part = os.path.splitext(os.path.basename(src))[0], deadstrip.partial(src)
    try:
        c = cc.compile(os.path.join(ROOT, src), image=name)
    except cc.CompileError as e:
        return ["%s: does not compile: %s" % (src, str(e)[:1500])]
    u = modsplit.Unit(name, unit) if name != "main" else split.Unit(os.path.splitext(src)[0].split("/", 1)[-1])
    try:
        with open(c.obj, "rb") as f:
            deadstrip.fit(f.read(), u.info, lambda at, n: u.m.data[at - u.m.bias:at - u.m.bias + n], part, u if name != "main" else None)
    except deadstrip.Error as e:
        return ["%s%s: %s" % (src, " in " + name if name != "main" else "", e)]
    lost = []
    if links and name == "main":
        T = importlib.import_module("try")
        T.evaluate(os.path.join(ROOT, src), [], name, every=True, links=lost, ready=(c, T.Object(c.obj)))
    return ["%s: %s" % (src, t) for t in lost]


def look(ex, sources, images, links=False):
    """-> [what is wrong with these sources]"""
    jobs = [(s, i, links) for s in sources for i in images[s]]
    fit = [ex.submit(place, j) for j in jobs]
    bad = [t for f in fit for t in f.result()]
    if not any("does not compile" in t for t in bad):
        _, wrong, lost = progress.collect({"units": [{"src": s, "images": images[s]} for s in sources]}, memo_path=os.path.join(ROOT, "build", "quick.json"))
        bad += ["not matching: " + t for t in wrong] + ["not compared: " + t for t in lost]
    return bad


def main(args):
    if not args or args[0] in ("-h", "--help"):
        print(__doc__)
        return 0 if args else 2
    begin, images = time.time(), built()
    image.save(os.path.join(ROOT, "build", "units", "spaces"), json.dumps(sorted(ps2as.spaces().items())) + "\n")
    late_loads.make(ROOT)
    changed = [a for a in args if a in images]
    headers = [a for a in args if a.startswith("include/")]
    rest = [s for s in users(headers, images) if s not in changed] if headers else []
    if any(a.startswith("config/symbols") for a in args):
        try:
            given.check(image.load, image.names())
        except SystemExit as e:
            print(e)
            print("QUICK FAIL - the given names (above)")
            return 1
    done = 0
    with cf.ProcessPoolExecutor(WORKERS) as ex:
        bad = look(ex, changed, images, True) if changed else []
        while not bad and done < len(rest) and time.time() - begin < SECONDS:
            bad = look(ex, rest[done:done + 3 * WORKERS], images)
            done = min(len(rest), done + 3 * WORKERS)
    for t in bad[:40]:
        print(t)
    if bad:
        files = sorted({w for t in bad for w in re.findall(r"src/[\w/]+\.c(?:pp)?", t)})
        print("QUICK FAIL - %s (above)" % (" ".join(files[:8]) or "%d functions" % len(bad)))
        return 1
    print("QUICK OK - %d changed sources, %d of %d that include a changed header, %.0f s" % (len(changed), done, len(rest), time.time() - begin))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
