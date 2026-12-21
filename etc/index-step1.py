#!/usr/bin/env python3
# Step 1 of the index migration (lang .claude/plans/261221-index.md, #3, #10):
# rewrites every call with a table literal and no parentheses, `f [..]`, to
# `f <- [..]`, on the current compiler.
#
#   python3 etc/index-step1.py /path/to/lang/atmos FILE.atm ...
#
# What it rewrites: each name followed by `[` on the same line, as the lexer
# of the compiler sees it (`atmos --emit=lex`, run in the directory of the
# file): `f [..]`, `a.b.f [..]`, `await f [..]`, `spawn T [..]`, `spawn @p T
# [..]`, `do f [..]`, also inside the arguments of another call.
#
# What it leaves: `f &[..]` (an `&` comes between), `f([..])`, `f <- [..]`,
# `in [..]` and other keywords (`monitor []`), tags (`emit :X [..]`), strings,
# comments, native code, and a `[` on the next line. Examples in `;;`
# comments and in documents are not touched: rewrite them by hand.
#
# Each line the lexer marks is rewritten only when the text finds the same
# number of sites outside strings and comments; otherwise the line is left
# as it is and printed as MISMATCH, to be done by hand. The script prints the
# total and exits 1 if there was a mismatch.
#
# Check: the generated C (`atmos --emit=c:DIR ...`) of every program is the
# same before and after, with the same compiler.

import collections, os, re, subprocess, sys

def sites (atmos, path):
    """Lines (1-based) with an id followed by `[`, and how many on each."""
    d = os.path.dirname(path) or "."
    out = subprocess.run([atmos, "--emit=lex", os.path.basename(path)],
                         cwd=d, capture_output=True, text=True).stdout
    toks = [l.split(" ", 3) for l in out.split("\n") if l.count(" ") >= 3]
    hits = collections.Counter()
    for a, b in zip(toks, toks[1:]):
        if a[2] == "id" and b[2] == "sym" and b[3] == "[" and a[0] == b[0]:
            hits[int(a[0])] += 1
    return hits

def split_comment (line):
    """The code and the `;;` comment of a line, outside strings."""
    i, q = 0, None
    while i < len(line):
        c = line[i]
        if q:
            if c == "\\":
                i += 2
                continue
            if c == q:
                q = None
        elif c in "\"'":
            q = c
        elif line.startswith(";;", i):
            break
        i += 1
    return line[:i], line[i:]

STR  = re.compile(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'')
CALL = re.compile(r'(?<![\w.:@&])([A-Za-z_][\w.]*)( +)\[')
KEYS = re.compile(r'in|monitor|return|else')

def main ():
    if len(sys.argv) < 3:
        print(__doc__ or "usage: index-step1.py ATMOS FILE.atm ...")
        sys.exit(2)
    atmos, files = sys.argv[1], sys.argv[2:]
    total, bad = 0, []
    for f in files:
        hits = sites(atmos, f)
        if not hits:
            continue
        lines = open(f).read().split("\n")
        for ln, n in hits.items():
            code, rest = split_comment(lines[ln-1])
            masked = STR.sub(lambda m: "\0" * len(m.group()), code)
            found = [m for m in CALL.finditer(masked)
                     if not KEYS.fullmatch(m.group(1))]
            if len(found) != n:
                bad.append((f, ln, n, len(found), lines[ln-1]))
                continue
            for m in reversed(found):
                code = code[:m.end(1)] + " <- [" + code[m.end():]
            lines[ln-1] = code + rest
            total += n
        open(f, "w").write("\n".join(lines))
    print("total", total)
    for f, ln, n, k, line in bad:
        print("MISMATCH %s:%d: lexer %d, text %d: %s" % (f, ln, n, k, line.strip()))
    sys.exit(1 if bad else 0)

main()
