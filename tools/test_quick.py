#!/usr/bin/env python3
"""tools/quick.py: a finished source is right, the same one with a variable too many or with an error is not; who includes a header.

    tools/dk.sh python3 tools/test_quick.py
"""
import os
import re
import shutil
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import deadstrip  # noqa: E402
import quick as Q  # noqa: E402

BAD = []


def check(what, ok, got=""):
    print("%s %s%s" % ("ok  " if ok else "FAIL", what, "" if ok else ": %s" % (got,)))
    BAD.extend([what] * (not ok))


def main():
    built = Q.built()
    text = lambda s: open(os.path.join(ROOT, s), encoding="utf-8").read()  # noqa: E731
    whole = sorted((s for s, i in built.items() if i == ["main"] and "/" not in s[4:] and s.endswith(".cpp") and not deadstrip.partial(s)), key=lambda s: len(text(s)))
    src = next((s for s in whole if len(text(s)) > 1500), None)
    if not src:
        check("a finished source of main to try with", not whole, whole)
        return
    check("a finished source fits", Q.place((src, "main", True)) == [], Q.place((src, "main", True)))
    tmp = tempfile.mkdtemp(dir=os.path.join(ROOT, "build"))
    try:
        os.makedirs(os.path.join(tmp, "src"))
        for what, more, want in (("one with a table too many", "\nint testTable[64] = {1};\n", r"has 0x\w+ bytes, 0x\w+ in the game|the source has"),
                                 ("one that does not compile", "\nint testTable = ;\n", "does not compile")):
            with open(os.path.join(tmp, src), "w", encoding="utf-8") as f:
                f.write(text(src) + more)
            Q.ROOT = tmp
            got = Q.place((src, "main", False))
            Q.ROOT = ROOT
            check(what + " does not", len(got) == 1 and got[0].startswith(src + ": ") and re.search(want, got[0]), got)
    finally:
        shutil.rmtree(tmp)
    names = Q.INCLUDE.findall(text(src))
    if names:
        got = Q.users(["include/" + names[0]], built)
        check("who includes %s" % names[0], src in got, got)
    check("who includes a header that nobody has", Q.users(["include/none/none.h"], built) == [])


main()
print("test_quick: %s" % ("%d wrong" % len(BAD) if BAD else "OK"))
sys.exit(1 if BAD else 0)
