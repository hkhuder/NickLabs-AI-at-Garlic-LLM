#!/usr/bin/env python3
"""run.py [Name ...]: compiles Dory's unedited answers in cards/ and runs their tests, then compares with attempts.csv.

run.py --code FILE Name    judges your own answer (a header, or a model's reply with a ```cpp block) for one card
run.py --prompt Name       prints the prompt of a card, to try it on another model

Needs Python 3.9 and g++ 13 or newer (CXX=clang++ also works in principle). Standard library only.
The answers are code written by a language model: read them before you run them, or use a container."""
import csv, os, re, subprocess, sys, tempfile
from pathlib import Path
H = Path(__file__).resolve().parent; CXX = os.environ.get('CXX', 'g++')
FLAGS = '-std=c++20 -O1 -g -Wall -Wextra -Werror -Wno-misleading-indentation -fsanitize=address,undefined -fno-sanitize-recover=all -fmax-errors=6'.split()
SYSTEM = """You write one C++20 header for a game simulation library. Pure standard C++, no Unreal, no other project headers unless the card shows them, no global mutable state, no exceptions. Start with #pragma once, include everything you use, put all code in namespace evg, mark free functions inline. SI units. Implement every formula exactly as written: do not add clamps, limits, early returns or special cases that the card does not ask for. If a test fails, first compare your code with the card line by line. It must compile with -Wall -Wextra -Werror. Return ONLY the complete header in one ```cpp block."""


def code(answer):
    # the same rules as the worker used
    blocks = re.findall(r'```(?:cpp|c\+\+|h)?\s*\n(.*?)```', answer, re.S)
    c = max(blocks, key=len) if blocks else answer.replace('```cpp', '').replace('```', '') if 'namespace evg' in answer else ''
    return c if not c or '#pragma once' in c else '#pragma once\n' + c


def judge(card, answer):
    name = card.name.split('-', 1)[1]; c = code(answer)
    if not c: return 'no code in the answer'
    with tempfile.TemporaryDirectory() as t:
        t = Path(t); (t/f'{name}.h').write_text(c)
        r = subprocess.run([CXX, *FLAGS, '-I', str(t), '-I', str(H), str(card/f'test_{name}.cpp'), '-o', str(t/'t')], capture_output=True, text=True, env={**os.environ, 'LC_ALL': 'C.UTF-8'})
        if r.returncode: return next((l.replace(str(t)+'/', '') for l in r.stderr.split('\n') if 'error:' in l), 'compiler error')
        try: r = subprocess.run([str(t/'t')], capture_output=True, text=True, timeout=60)
        except subprocess.TimeoutExpired: return 'not finished in 60 s'
        return '' if r.returncode == 0 else (r.stdout+r.stderr).strip().split('\n')[0]


def main(a):
    cards = {d.name.split('-', 1)[1]: d for d in sorted((H/'cards').iterdir())}
    if a[:1] == ['--prompt']:
        d = cards[a[1]]; print(SYSTEM, f'Write {a[1]}.h.\n\n{(d/"card.md").read_text()}\n\nThis test must pass:\n```cpp\n{(d/f"test_{a[1]}.cpp").read_text()}\n```', sep='\n\n---\n\n'); return 0
    if a[:1] == ['--code']:
        e = judge(cards[a[2]], Path(a[1]).read_text()); print(a[2], 'fail: '+e if e else 'PASS'); return bool(e)
    log = {(r['name'], r['machine'], r['run'], r['attempt']): r for r in csv.DictReader(open(H/'attempts.csv', encoding='utf-8'))}
    n = differ = 0
    for name in a or cards:
        for f in sorted(cards[name].glob('*-run*-try*.md')):
            m = re.match(r'(\w+)-run(\d)-try(\d)', f.name); r = log[(name, *m.groups())]; e = judge(cards[name], f.read_text())
            now = 'fail' if e else 'pass'; same = now == r['result']; harness = r['fault'] == 'harness'; n += 1; differ += not same and not harness
            print(f"{name:12} {m[1]:6} try {m[3]}  {now}  {'as logged' if same else 'log: '+r['result']+(' ('+r['category']+')' if harness else '  <-- DIFFERENT')}{'  '+e[:110] if e else ''}", flush=True)
    print(f'{n} answers judged, {differ} different from the log'); return bool(differ)


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
