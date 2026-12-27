#!/usr/bin/env python3
"""tools/retry_parked.py: a static function that has only an address in the game takes the place of that address, and matches in a finished room.

    tools/dk.sh python3 tools/test_retry_parked.py
"""
import os
import shutil
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import retry_parked as R  # noqa: E402

BAD = []


def check(what, ok, got=""):
    print("%s %s%s" % ("ok  " if ok else "FAIL", what, "" if ok else ": %s" % (got,)))
    BAD.extend([what] * (not ok))


def put(root, name, text):
    p = os.path.join(root, name)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        f.write(text)


def main():
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    root = tempfile.mkdtemp(prefix="test_retry_parked.", dir=os.path.join(ROOT, "build"))
    try:
        put(root, "process/parked/u/taskFire.cpp", "/* u 0x1A0 taskFire, 90% */\nstatic void taskFire(int no) {\n    use(no);\n}\n")
        put(root, "src/u.cpp", 'extern "C" void func_000001A0(void);\nvoid kept() { exec(func_000001A0); }\nINCLUDE_ASM(func_000001A0);\n')
        seen = []

        def compared(path, home, image, static=None):
            seen.append((R.read(path), static))
            return {"taskFire__Fi": 90.0, "kept__Fv": 100.0}
        row, = R.retry(root, compared, lambda src: [], lambda t: [])
        check("only this function is told", row.scores == {"taskFire__Fi": 90.0}, row)
        check("its declaration, its uses and its place get the name of the text", "func_" not in seen[0][0] and "exec(taskFire)" in seen[0][0]
              and seen[0][0].startswith("static void taskFire(int no);\n") and seen[0][1][:2] == ("taskFire", "func_000001A0"), seen)
        shutil.rmtree(os.path.join(root, "process"))

        text = R.read(os.path.join(ROOT, "src/modules/r703.cpp"))       # one function of a finished room as if it were still open
        text = text.replace("static void taskClear();", 'extern "C" void func_00000300(void);').replace("(taskClear,", "(func_00000300,")
        (a, b), = R.T.spans(text, "taskClear__Fv")
        put(root, "src/modules/r703.cpp", text[:a] + "INCLUDE_ASM(func_00000300);\n" + text[b:])
        put(root, "process/parked/r703/taskClear.cpp", "/* r703 0x300 taskClear */\n" + text[a:b])
        row, = R.retry(root)
        check("a function of a finished room matches", row.scores == {"taskClear__Fv": 100.0}, row)
    finally:
        shutil.rmtree(root, ignore_errors=True)
    print("test_retry_parked: %s" % ("OK" if not BAD else "%d wrong" % len(BAD)))
    return 1 if BAD else 0


if __name__ == "__main__":
    sys.exit(main())
