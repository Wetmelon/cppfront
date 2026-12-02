#!/usr/bin/env python3
"""Rewrite parenthesized lists as bracket lists, driven by cppfront's own errors.

    python3 tools/migrate-lists.py <cppfront.exe> <file.cpp2 | file.h2 | file.md>...

The fork writes a list in brackets, [a, b], [a] or [] (docs/cpp2/common.md, "Lists and commas"),
and reports each parenthesized list, (a, b) or (), at its open paren. This script replaces that
paren and its match with brackets and runs cppfront again until it reports none. A .md file has
each ``` cpp block lowered on its own, at its own line numbers. Every rewrite keeps the line and
column of everything else, so a lowering that is byte-identical afterward shows it changed
nothing but the spelling. cppfront reports a list inside a string interpolation, "(f((a, b)))$",
at the wrong column: those are printed as skipped, for a hand edit.
"""
import os
import re
import subprocess
import sys
import tempfile

ERR = re.compile(rb'\((\d+),(\d+)\): error: (a list is written in brackets|an empty list is written \[\])')


def skip_literal(b, i):
    """If a comment or a string or character literal starts at i, the index just past it."""
    if b.startswith(b'//', i):
        j = b.find(b'\n', i)
        return len(b) if j < 0 else j
    if b.startswith(b'/*', i):
        j = b.find(b'*/', i + 2)
        return len(b) if j < 0 else j + 2
    m = re.match(rb'\$?(?:u8|u|U|L)?R"([^(\s]*)\(', b[i:i + 40])
    if m and (i == 0 or not re.match(rb'[A-Za-z0-9_]', b[i - 1:i])):
        end = b')' + m.group(1) + b'"'
        j = b.find(end, i + m.end())
        return len(b) if j < 0 else j + len(end)
    c = b[i:i + 1]
    if c in (b'"', b"'"):
        if c == b"'" and re.match(rb'[0-9A-Fa-f]', b[i - 1:i]) and re.match(rb'[0-9A-Fa-f]', b[i + 1:i + 2]):
            return None  # a digit separator
        j = i + 1
        while j < len(b) and b[j:j + 1] not in (c, b'\n'):
            j += 2 if b[j:j + 1] == b'\\' else 1
        return j + 1
    return None


def matching_paren(b, i):
    depth = 0
    j = i
    while j < len(b):
        k = skip_literal(b, j)
        if k is not None:
            j = k
            continue
        if b[j:j + 1] == b'(':
            depth += 1
        elif b[j:j + 1] == b')':
            depth -= 1
            if depth == 0:
                return j
        j += 1
    return None


def line_starts(b):
    return [0] + [m.end() for m in re.finditer(rb'\n', b)]


def lists_reported(cppfront, path):
    """(line, column) of each list cppfront reports in path."""
    with tempfile.TemporaryDirectory() as d:
        r = subprocess.run([cppfront, path, '-o', os.path.join(d, 'out.cpp')], capture_output=True)
    return [(int(m.group(1)), int(m.group(2))) for m in ERR.finditer(r.stdout + r.stderr)]


def bracket(b, starts, positions, where, skipped):
    """The (open, close) offsets of the reported lists, skipping any not at a paren."""
    edits = set()
    for line, col in positions:
        i = starts[line - 1] + col - 1 if line <= len(starts) else -1
        j = matching_paren(b, i) if b[i:i + 1] == b'(' else None
        if j is None:
            if (line, col) not in skipped:
                skipped.add((line, col))
                print(f'  skipped {where}({line},{col}): edit by hand')
            continue
        edits.add((i, j))
    return edits


def rewrite(path, b, edits):
    a = bytearray(b)
    for i, j in edits:
        a[i:i + 1] = b'['
        a[j:j + 1] = b']'
    open(path, 'wb').write(bytes(a))


def migrate_source(cppfront, path):
    total = 0
    skipped = set()
    for _ in range(20):
        b = open(path, 'rb').read()
        edits = bracket(b, line_starts(b), lists_reported(cppfront, path), path, skipped)
        if not edits:
            return total
        rewrite(path, b, edits)
        total += len(edits)
    print(f'  {path}: still reporting lists after 20 passes')
    return total


def migrate_markdown(cppfront, path):
    b = open(path, 'rb').read()
    lines = b.split(b'\n')
    edits = set()
    with tempfile.TemporaryDirectory() as d:
        start = None
        for n, line in enumerate(lines):
            s = line.strip()
            if start is None and re.match(rb'^```\s*cpp', s):
                start = n + 1
            elif start is not None and s.startswith(b'```'):
                block = [b''] * len(lines)
                block[start:n] = [l.rstrip(b'\r') for l in lines[start:n]]
                tmp = os.path.join(d, 'block.cpp2')
                open(tmp, 'wb').write(b'\n'.join(block))
                inside = [(l, c) for l, c in lists_reported(cppfront, tmp) if start < l <= n]
                edits |= bracket(b, line_starts(b), inside, path, set())
                start = None
    if edits:
        rewrite(path, b, edits)
    return len(edits)


if __name__ == '__main__':
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    exe = os.path.abspath(sys.argv[1])
    total = 0
    for f in sys.argv[2:]:
        n = migrate_markdown(exe, f) if f.endswith('.md') else migrate_source(exe, f)
        if n:
            print(f'{f}: {n}')
        total += n
    print(f'total: {total} lists')
