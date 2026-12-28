#!/usr/bin/env bash
# Puts dory, dory-card, dory-tmux and dory-node into ~/.local/bin as links to this folder. To uninstall, delete these four links.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; bin="${DORY_BIN:-$HOME/.local/bin}"; mkdir -p "$bin"
for f in dory dory-card dory-tmux dory-node; do
  if { [ -e "$bin/$f" ] || [ -L "$bin/$f" ]; } && [ "$(readlink "$bin/$f" 2>/dev/null)" != "$here/$f" ]; then echo "$bin/$f exists already and is not from here: left alone" >&2; continue; fi
  ln -sfn "$here/$f" "$bin/$f"; echo "$bin/$f"
done
for p in python3 tmux claude; do command -v $p >/dev/null || echo "missing: $p"; done
[ "$(uname)" != Linux ] || for p in bwrap socat; do command -v $p >/dev/null || echo "missing: $p (the sandbox for her commands needs it)"; done
case ":$PATH:" in *":$bin:"*) ;; *) echo "Add $bin to your PATH.";; esac
echo "Next: dory setup http://localhost:8080   (the hub), or: dory setup http://CONSOLE:11434"
