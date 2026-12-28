#!/usr/bin/env python3
"""Bottom line of the dory screen: a thinking phrase while she works, speed, context and the console's temperature. It asks the console or the hub, never the model."""
import json, os, random, ssl, sys, urllib.error, urllib.request
sys.stdin.read(); U = os.environ.get('ANTHROPIC_BASE_URL', '')
def get(path):
    c = ssl.create_default_context(cafile=os.environ.get('NODE_EXTRA_CA_CERTS')) if U.startswith('https') else None
    return json.load(urllib.request.urlopen(urllib.request.Request(U+path, headers={'Authorization': 'Bearer '+os.environ.get('ANTHROPIC_AUTH_TOKEN', '')}), timeout=2, context=c))
def line():
    try: d = get('/native/status'); b = d['backend']; busy, wait, heat = d.get('active_requests'), d.get('queued_requests') or 0, d.get('temperature') or {}; speed, used, ctx = b.get('tokens_per_second'), b.get('last_prompt_tokens'), d.get('ctx_limit')
    except urllib.error.HTTPError as e:
        if e.code != 404: raise
        model = os.environ.get('ANTHROPIC_MODEL'); d = next(c for c in get('/hub/v1/state')['consoles'] if c['online'] and c['loaded'] == model)
        busy, wait, heat, speed, used, ctx = d['busy'], sum((d['agents'].get('queued') or {}).values()), d.get('temperature') or {}, d.get('tokens_per_second'), None, d.get('ctx_limit')
    t = [os.environ.get('DORY_NODE_NAME', 'ps4').upper()]
    if speed: t.append(f'{speed:.0f} tokens/s')
    if ctx: t.append(f'{used:,} of {ctx:,} tokens' if used else f'{ctx:,} tokens')
    if heat.get('cpu_c') or heat.get('soc_c'): t.append(f"CPU {heat.get('cpu_c') or '-'} °C, GPU {heat.get('soc_c') or '-'} °C")
    if wait: t.append(f'{wait} waiting')
    if busy: t.insert(0, random.choice([l.strip() for l in open(os.path.join(os.environ['DORY_CONFIG'], 'thinking.txt'), encoding='utf-8') if l.strip()]))
    return ' · '.join(t)
try: t = line()
except Exception: t = 'no answer from the console'
print('🐟 Dory 2.0 · '+t)
