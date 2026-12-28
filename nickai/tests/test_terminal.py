"""The Dory terminal client against a pretend console: setup, start of Claude Code, status line, cards, tmux windows, the on-demand node. No console, no model."""
import http.server, json, os, pathlib, shutil, socket, stat, subprocess, sys, tempfile, threading, time, unittest, urllib.error, urllib.request
T = pathlib.Path(__file__).resolve().parents[1]/'terminal'
class Fake(http.server.BaseHTTPRequestHandler):
    def log_message(s, *a): pass
    def do_GET(s):
        hub = s.server.hub; m = [{'name': 'qwen3.5-9b-garlic', 'context_length': 16384}, {'name': 'dory2-4b-garlic', 'context_length': 122368}]
        r = {'/api/ps': {'models': m}, '/native/free': {'free': True}}
        if hub: r['/hub/v1/state'] = {'consoles': [{'online': True, 'loaded': 'dory2-4b-garlic', 'busy': False, 'agents': {'queued': {}}, 'tokens_per_second': 32.4, 'ctx_limit': 122368, 'temperature': {'cpu_c': 71, 'soc_c': 70}}]}
        else: r['/native/status'] = {'active_requests': 1, 'queued_requests': 2, 'ctx_limit': 122368, 'temperature': {'cpu_c': 75, 'soc_c': 74}, 'backend': {'tokens_per_second': 31.6, 'last_prompt_tokens': 7384}}
        b = json.dumps(r.get(s.path, {'error': 'no'})).encode(); s.send_response(200 if s.path in r else 404); s.send_header('Content-Length', str(len(b))); s.end_headers(); s.wfile.write(b)
def fake(hub=False):
    v = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Fake); v.hub = hub; threading.Thread(target=v.serve_forever, daemon=True).start(); return v, f'http://127.0.0.1:{v.server_port}'
def port():
    with socket.socket() as s: s.bind(('127.0.0.1', 0)); return s.getsockname()[1]
class Terminal(unittest.TestCase):
    def setUp(self):
        self.d = pathlib.Path(tempfile.mkdtemp()); self.addCleanup(shutil.rmtree, self.d, True); self.home = self.d/'home'; self.bin = self.d/'bin'; self.work = self.home/'project'
        for p in (self.bin, self.work): p.mkdir(parents=True)
        self.env = {'HOME': str(self.home), 'PATH': f'{self.bin}:{os.environ["PATH"]}', 'LANG': 'C.UTF-8', 'CLAUDECODE': '1', 'ANTHROPIC_API_KEY': 'must-not-be-used'}
        self.v, self.url = fake(); self.addCleanup(self.v.server_close); self.addCleanup(self.v.shutdown)
        self.program('claude', 'import json, os, sys\nprint(json.dumps({"argv": sys.argv[1:], "env": dict(os.environ), "cwd": os.getcwd()}))')
    def program(self, name, code): p = self.bin/name; p.write_text(f'#!{sys.executable}\n{code}\n'); p.chmod(0o755)
    def run_(self, name, *a, cwd=None, ok=True, **env):
        r = subprocess.run([sys.executable, str(T/name), *a], env={**self.env, **env}, cwd=cwd or self.work, capture_output=True, text=True, timeout=90, stdin=subprocess.DEVNULL)
        if ok: self.assertEqual(r.returncode, 0, r.stdout+r.stderr)
        return r
    def test_setup_and_start(self):
        r = self.run_('dory', 'hello', ok=False); self.assertNotEqual(r.returncode, 0); self.assertIn('dory setup', r.stderr)
        self.assertIn('dory2-4b-garlic is ready (122,368 tokens)', self.run_('dory', 'setup', self.url, '--key', 'k1').stdout)
        c = self.home/'.config/dory'; self.assertEqual(stat.S_IMODE((c/'nodes.json').stat().st_mode), 0o600)
        s = json.loads((c/'settings.json').read_text()); self.assertTrue(s['sandbox']['enabled']); self.assertIn(str(c/'nodes.json'), s['sandbox']['filesystem']['denyRead']); self.assertIn(f'Read(/{c}/nodes.json)', s['permissions']['deny']); self.assertGreater(len(s['spinnerVerbs']['verbs']), 100)
        self.assertNotIn('{CONFIG}', (c/'skills/make-skill/SKILL.md').read_text())
        o = json.loads(self.run_('dory', '-p', 'hello').stdout); e = o['env']
        self.assertEqual((e['ANTHROPIC_BASE_URL'], e['ANTHROPIC_AUTH_TOKEN'], e['ANTHROPIC_MODEL'], e['CLAUDE_CODE_MAX_CONTEXT_TOKENS'], e['CLAUDE_CONFIG_DIR']), (self.url, 'k1', 'dory2-4b-garlic', '122368', str(c)))
        self.assertNotIn('ANTHROPIC_API_KEY', e); self.assertNotIn('CLAUDECODE', e); self.assertEqual(o['argv'][-2:], ['-p', 'hello']); self.assertTrue(any(a.startswith('--mcp-config=') for a in o['argv']))
        self.assertFalse(any(a.startswith('--mcp-config=') for a in json.loads(self.run_('dory', '-p', 'x', DORY_CARD='1').stdout)['argv']))
        self.assertEqual(json.loads(self.run_('dory', cwd=self.home).stdout)['cwd'], str((self.home/'Dory').resolve()))
        (c/'system.md').write_text('mine'); self.run_('dory', 'x'); self.assertEqual((c/'system.md').read_text(), 'mine')
        self.assertIn('is not loaded', self.run_('dory', 'setup', self.url, '--model', 'other').stdout + self.run_('dory', 'x', ok=False).stderr)
    def test_dead_console(self):
        r = self.run_('dory', 'setup', f'http://127.0.0.1:{port()}', ok=False); self.assertNotEqual(r.returncode, 0); self.assertFalse((self.home/'.config/dory/nodes.json').exists())
    def status(self, url):
        c = self.d/'cfg'; c.mkdir(exist_ok=True); (c/'thinking.txt').write_text('Pondering...\n')
        return subprocess.run([sys.executable, str(T/'statusline.py')], input='{}', env={**self.env, 'ANTHROPIC_BASE_URL': url, 'ANTHROPIC_MODEL': 'dory2-4b-garlic', 'DORY_CONFIG': str(c)}, capture_output=True, text=True).stdout
    def test_status_line(self):
        self.assertEqual(self.status(self.url).strip(), '🐟 Dory 2.0 · Pondering... · PS4 · 32 tokens/s · 7,384 of 122,368 tokens · CPU 75 °C, GPU 74 °C · 2 waiting')
        v, url = fake(hub=True); self.addCleanup(v.server_close); self.addCleanup(v.shutdown); self.assertIn('32 tokens/s · 122,368 tokens · CPU 71 °C, GPU 70 °C', self.status(url)); self.assertIn('no answer', self.status(f'http://127.0.0.1:{port()}'))
    @unittest.skipUnless(shutil.which('bwrap') and subprocess.run(['bwrap', '--ro-bind', '/', '/', '--unshare-net', '--unshare-pid', 'true'], capture_output=True).returncode == 0, 'bubblewrap cannot run here')
    def test_cards(self):
        self.run_('dory', 'setup', self.url)
        self.program('claude', 'import os, sys\nn = int(open("n").read()) if os.path.exists("n") else 0\nopen("n", "w").write(str(n+1))\nif n: open("out.txt", "w").write("right")\nprint("done, says the agent")')
        self.run_('dory-card', 'add', 'one', 'write out.txt', '--check', 'grep -q right out.txt'); r = self.run_('dory-card', 'run'); self.assertIn('try 1', r.stdout); self.assertIn('not right yet', r.stdout); self.assertIn('try 2', r.stdout); self.assertIn('one: DONE', r.stdout)
        secret = self.home/'.ssh'; secret.mkdir(); (secret/'key').write_text('secret'); outside = self.home/'outside'
        for name, check in (('peek', f'cat {secret}/key {self.home}/.config/dory/nodes.json | grep -q .'), ('leave', f'touch {outside}')):
            self.run_('dory-card', 'add', name, 'x', '--check', check); rc = self.run_('dory-card', 'run', name, ok=False).returncode
            if name == 'peek': self.assertNotEqual(rc, 0)   # writing outside may seem to work: the sandbox has a throwaway /tmp
        self.assertFalse(outside.exists()); self.assertIn('failed  peek', self.run_('dory-card', 'list').stdout)
        self.assertNotEqual(self.run_('dory-card', 'list', ok=False, DORY_CARD='1').returncode, 0); self.assertNotEqual(self.run_('dory-card', 'list', cwd=self.home, ok=False).returncode, 0)
        v, url = fake(); self.addCleanup(v.server_close); self.addCleanup(v.shutdown); self.run_('dory', 'setup', url, '--helper'); self.run_('dory-card', 'add', 'two', 'x'); self.assertIn('two: started on helper', self.run_('dory-card', 'run', 'two').stdout)
    @unittest.skipUnless(shutil.which('tmux'), 'tmux is not installed')
    def test_team_window(self):
        self.program('claude', 'import sys, time\nprint("I heard:", sys.argv[-1], flush=True)\nfor l in sys.stdin: print("again:", l.strip(), flush=True)')
        env = {'TMUX_TMPDIR': str(self.d)}; self.addCleanup(subprocess.run, ['tmux', 'kill-server'], env={**self.env, **env}, capture_output=True)
        p = subprocess.Popen([sys.executable, '-I', str(T/'dory-team-mcp.py')], env={**self.env, **env}, cwd=self.work, stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True); self.addCleanup(p.stdout.close); self.addCleanup(p.wait); self.addCleanup(p.stdin.close); n = 0
        def ask(method, **params): p.stdin.write(json.dumps({'jsonrpc': '2.0', 'id': 1, 'method': method, 'params': params})+'\n'); p.stdin.flush(); return json.loads(p.stdout.readline())['result']
        self.assertEqual(ask('initialize')['serverInfo']['name'], 'team'); self.assertEqual(len(ask('tools/list')['tools']), 6)
        r = ask('tools/call', name='ask_claude', arguments={'message': 'one plus one'}); self.assertFalse(r['isError'], r); self.assertIn('I heard: one plus one', r['content'][0]['text'])
        r = ask('tools/call', name='ask_claude', arguments={'message': 'and two'}); self.assertIn('again: and two', r['content'][0]['text']); self.assertIn('Closed', ask('tools/call', name='close_windows', arguments={})['content'][0]['text'])
    def test_node(self):
        self.program('llama', 'import http.server, sys\nclass H(http.server.BaseHTTPRequestHandler):\n    def log_message(s, *a): pass\n    def r(s, b): s.send_response(200); s.send_header("Content-Length", str(len(b))); s.end_headers(); s.wfile.write(b)\n    def do_GET(s): s.r(b"{}")\n    def do_POST(s): s.r(b"echo "+s.rfile.read(int(s.headers["Content-Length"])))\nhttp.server.HTTPServer(("127.0.0.1", int(sys.argv[sys.argv.index("--port")+1])), H).serve_forever()')
        g = self.d/'dory2.gguf'; g.write_text('x'); self.assertNotEqual(self.run_('dory-node', 'init', '--server', 'llama', '--model', str(g), '--listen', '0.0.0.0', ok=False).returncode, 0)
        self.run_('dory-node', 'init', '--server', 'llama', '--model', str(g)); f = self.home/'.config/dory/node.json'; c = json.loads(f.read_text()); lock = self.d/'gpu.lock'; c.update(port=port(), inner_port=port(), idle_s=1, wait_s=1, locks=[str(lock)]); f.write_text(json.dumps(c)); url = f'http://127.0.0.1:{c["port"]}'
        p = subprocess.Popen([sys.executable, str(T/'dory-node')], env=self.env, stderr=subprocess.PIPE, text=True); self.addCleanup(p.stderr.close); self.addCleanup(p.wait); self.addCleanup(p.terminate); self.assertIn('listening', p.stderr.readline())
        get = lambda path: json.load(urllib.request.urlopen(url+path, timeout=20)); post = lambda: urllib.request.urlopen(urllib.request.Request(url+'/v1/messages', b'{"model": "dory2-4b-local"}'), timeout=30).read()
        self.assertEqual(get('/native/free'), {'free': True}); self.assertFalse(get('/native/status')['on_gpu'])
        import fcntl
        with open(lock, 'a') as l:
            fcntl.flock(l, fcntl.LOCK_EX); self.assertEqual(get('/native/free'), {'free': False})
            with self.assertRaises(urllib.error.HTTPError) as e: post()
            self.assertEqual(e.exception.code, 503); e.exception.close()
        self.assertEqual(post(), b'echo {"model": "dory2-4b-local"}'); self.assertTrue(get('/native/status')['on_gpu']); time.sleep(4); self.assertFalse(get('/native/status')['on_gpu']); self.assertEqual(get('/native/free'), {'free': True})
if __name__ == '__main__': unittest.main()
