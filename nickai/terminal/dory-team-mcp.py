#!/usr/bin/env python3
"""Dory's helpers as real tools (MCP over stdio): Claude and Codex in tmux windows (dory-tmux), job cards for other Dory agents (dory-card)."""
import json, os, subprocess, sys
B = os.path.dirname(os.path.abspath(__file__))
def run(cmd, *a):
    r = subprocess.run([os.path.join(B, cmd), *a], capture_output=True, text=True, stdin=subprocess.DEVNULL); return (r.stdout+r.stderr).strip()[-7000:] or 'done', r.returncode
def windows(who): return [w for w in run('dory-tmux', 'list')[0].split() if w.startswith(who+'-')]
def ask(who, message):
    w = windows(who)
    if w: name = w[-1]; out, rc = run('dory-tmux', 'send', name, message)
    else: out, rc = run('dory-tmux', 'open', who, message); name = out.split('.')[0].replace('Opened ', '') if not rc else ''
    if rc: return out, rc
    out, rc = run('dory-tmux', 'wait', name); return f'[Screen of the tmux window {name}]\n{out}', rc
def close(): return '\n'.join(f"{w}: {run('dory-tmux', 'close', w)[0]}" for who in ('claude', 'codex') for w in windows(who)) or 'no window was open', 0
S = lambda **p: {'type': 'object', 'properties': {k: {'type': 'string', 'description': v} for k, v in p.items()}, 'required': list(p)}
T = {
 'ask_claude': ('Ask Claude, a bigger model, in a tmux window. Waits and returns the screen with the answer. Ask again to continue the same talk. It uses the plan of the user.', S(message='one clear question with all facts: files, error text'), lambda a: ask('claude', a['message'])),
 'ask_codex': ('Ask Codex, a bigger model for code, in a tmux window. Works like mcp__team__ask_claude.', S(message='one clear question with all facts'), lambda a: ask('codex', a['message'])),
 'close_windows': ('Close the Claude and Codex windows when you are done with them.', S(), lambda a: close()),
 'add_card': ('Write a job card for another Dory agent that works in this folder. It knows only what the card says. Start them with mcp__team__run_cards.', S(name='short name with dashes', task='the full job: file names, what to write, what must be true at the end', check='shell command that succeeds only when the job is right, for example: python3 test_x.py'), lambda a: run('dory-card', 'add', a['name'].strip().replace(' ', '-'), a['task'], '--check', a.get('check', ''))),
 'run_cards': ('Let the other agents do all open cards, wait, and return the results.', S(), lambda a: run('dory-card', 'run')),
 'list_cards': ('Show all cards and their state.', S(), lambda a: run('dory-card', 'list')),
}
def send(i, **k): print(json.dumps({'jsonrpc': '2.0', 'id': i, **k}), flush=True)
for line in sys.stdin:
    try: m = json.loads(line)
    except ValueError: continue
    i, k, p = m.get('id'), m.get('method'), m.get('params') or {}
    if i is None: continue
    if k == 'initialize': send(i, result={'protocolVersion': p.get('protocolVersion', '2025-06-18'), 'capabilities': {'tools': {}}, 'serverInfo': {'name': 'team', 'version': '1'}})
    elif k == 'tools/list': send(i, result={'tools': [{'name': n, 'description': d, 'inputSchema': s} for n, (d, s, _) in T.items()]})
    elif k == 'tools/call':
        try: out, rc = T[p['name']][2](p.get('arguments') or {})
        except KeyError as e: out, rc = f'missing: {e}', 1
        except Exception as e: out, rc = f'{type(e).__name__}: {e}', 1
        send(i, result={'content': [{'type': 'text', 'text': out}], 'isError': bool(rc)})
    elif k == 'ping': send(i, result={})
    else: send(i, error={'code': -32601, 'message': 'unknown method'})
