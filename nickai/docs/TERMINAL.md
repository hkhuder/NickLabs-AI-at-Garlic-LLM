# Dory in your terminal

`dory` starts NVIDIA's Dory 2.0, running on your PlayStation 4, as an agent in the current folder. She reads and changes files, runs commands and tests, learns skills, and can call for help: Claude or Codex in a tmux window, or more Dory agents that work on job cards.

The screen is [Claude Code](https://code.claude.com), Anthropic's terminal program, with its own profile and your console as the model. Your ordinary `claude` is not touched. Install Claude Code yourself; it is not part of this repository.

## Start

You need Linux with `python3`, `tmux`, `claude`, and `bwrap` and `socat` for the sandbox (Fedora: `sudo dnf install tmux bubblewrap socat`, Ubuntu: `sudo apt install tmux bubblewrap socat`). Load Dory on a console first: dashboard, or `./nlag load dory2-4b-garlic ps4-1`.

```
cd nickai/terminal
./install.sh                              # links dory, dory-card, dory-tmux and dory-node into ~/.local/bin
dory setup http://localhost:8080          # the hub; or a console itself: dory setup http://CONSOLE:11434
cd ~/my-project
dory tmux                                 # or just: dory "python3 test.py fails. Find the mistake and fix it."
```

The very first start shows Claude Code's own welcome screens (colours, security notes, whether you trust the folder).

The first question takes about two minutes: she has to read some 8,000 tokens of instructions and tool descriptions, at about 60 tokens/s. After that the console remembers the conversation and answers follow within seconds, as long as nobody else uses the same console in between.

| Command | What it does |
|---|---|
| `dory [message]` | start in this folder; Claude Code's options work too: `-c` continue, `-r` pick an old conversation, `-p "..."` answer once and exit |
| `dory tmux` | the same inside a tmux session named `dory`; run it again to come back to it |
| `dory setup URL` | where she runs. `--key KEY` if the hub wants one, `--ca FILE` for an https address with your own certificate, `--model NAME` for another model |
| `dory nodes` | what answers where |
| `DORY_THINK=1 dory` | she thinks before she answers: slower, better on hard questions |

The bottom line shows speed, context and the console's temperatures. In your home folder she works in `~/Dory`, because the whole home folder would be writable otherwise.

## Her helpers

* **Claude and Codex** (`mcp__team__ask_claude`, `mcp__team__ask_codex`): she opens a tmux window with the bigger model and reads its answer from the screen. They use your own plan. When such a window asks for a permission, only you can answer it: she is told to stop, and her tools refuse to type into it. Close the windows with her tool or `dory-tmux close NAME`.
* **Job cards** (`mcp__team__add_card`, `mcp__team__run_cards`, or by hand with `dory-card`): a small job for a fresh Dory agent, with a command that succeeds only when the job is right. An agent gets three tries and sees the error each time.

One console remembers one conversation. While you and a card share it, each of you reads everything again at every turn, about two minutes each time: a tiny card then takes a quarter of an hour. With a second console, or Dory on your computer as a helper, the cards run beside you instead.

```
dory-card add parser "Write parse.py with parse(line) ... " --check "python3 test_parse.py"
dory-card run
dory-card list
```

* **Skills**: ask her to learn something and she writes a `SKILL.md`, for this project or for all.

## Dory on your own computer (optional)

A second Dory can run on a computer with a graphics card and take job cards when it is free; or she can live only there. You need a `llama-server` of [llama.cpp](https://github.com/ggml-org/llama.cpp) that knows Dory (pull request 32766 or later) and a GGUF file of the model.

```
dory-node init --server /path/to/llama-server --model /path/to/dory2-q4km.gguf
dory-node                                          # leave it running, or start it from a systemd user service
dory setup http://localhost:11435 --helper         # without --helper when it is the only one
```

It uses no graphics memory while idle: the first question loads the model, and 45 seconds after the last one the memory is free again. Settings are in `~/.config/dory/node.json`. `locks` names files that must be locked first, so that games, renders and Dory take turns; `max_used_mib` waits until other programs use less than that (NVIDIA). It listens on this computer only, unless you give `--listen` and name every computer that may connect with `--allow`.

## What she may do

* Her commands run in Claude Code's sandbox: she can write only in the current folder, and network access asks you first. If the sandbox cannot start, no command runs.
* She cannot read `~/.ssh`, `~/.gnupg`, the logins of Claude and Codex, or `nodes.json` with your key.
* The check of a card runs in its own sandbox without network. Without `bwrap` it does not run at all.
* She is a small model. She makes mistakes, and may claim things she did not do: look at the result. Use a folder under version control.

Everything is in `~/.config/dory`: `system.md` (who she is), `settings.json`, `skills/`, `nodes.json`. The files are yours after the first start; delete one to get the original back. To remove the client, delete the four links in `~/.local/bin` and that folder.

Tested on Linux with Claude Code 2.1.358, on one PlayStation 4 directly. Through the hub, the start and the status line were tested with a simulated hub only. macOS and Windows are not tested; the checks of job cards need Linux.
