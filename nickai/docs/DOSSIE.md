# Dossiê: a 4B model on a PS4 in a real coding team

*Dossiê* is Portuguese for a file in which everything about one subject is collected. This one is about **Dory 2.0 4B** writing C++ next to frontier models, in an open-world game project in Unreal Engine 5. It covers December 25 to 28, 2026. The cards were not written as a benchmark: each one was a part the game needed.

**The short version**

* Dory got **85 cards**, each asking for one small C++ header. In the end she had written a correct version of all 85: 74 on the PS4 and 11 on a laptop.
* On the PS4, 32 of 74 cards passed on the first try and 31 on the second. A finished card took about 3 minutes (median).
* **78 of her 84 current headers were in use in the game** at the last commit. 97% of her lines are still there as she wrote them. That is about 10% of the game's C++ text.
* She did not work alone. Claude wrote every card and nearly all tests, repaired 3 cards and 3 faults in the test setup, and did all the integration.
* **We found no sign that this saved frontier tokens.** Cards and tests together are longer than the code she wrote.

Every number is marked **M** (measured: counted from logs or files) or **E** (estimate, with the method).

## 1. Who did how much

| Agent | Work | Requests | New input | Written to cache | Read from cache | Output | |
|---|---|---:|---:|---:|---:|---:|---|
| Claude `claude-opus-5-6`, main session | design, game code, cards, tests, integration, debugging | 1,295 | 2,968 | 7,558,610 | 287,575,733 | 1,683,485 | M |
| Claude `claude-opus-5-6`, sub-agents | separate areas: animation, doors, signs, shops | 962 | 2,074 | 20,474,725 | 192,328,023 | 1,622,043 | M |
| Claude `claude-haiku-5-5`, sub-agent | one small job | 2 | 4 | 7,082 | 4,316 | 1,249 | M |
| Codex `gpt-6.3-astra`, 9 sessions | vehicle, crashes, weapons, wiring in some of Dory's parts | not counted | 1,386,617 | 0 | 120,287,467 | 238,599 | M |
| **Dory, PS4** | 74 cards, 156 tries | 156 | about 251,000 (E) | not logged | not logged | **345,399** (M) | |
| **Dory, laptop** | 14 cards, 25 tries | 25 | about 24,000 (E) | not logged | not logged | **189,322** (M) | |

How these were counted:

* **Claude:** the usage fields of the session records, each message once, up to the last commit counted here. About 61,000 of the main session's output tokens were for this repository, not for the game (E: messages in that period that do not touch the game's folder).
* **Codex:** the final totals of each session. Its output includes 39,896 reasoning tokens. Three of the nine sessions were only tests of the connection.
* **Dory:** her worker logs the output tokens and seconds of every try. It did not log input. We rebuilt the prompts from the cards, tests, earlier answers and error messages, and counted them with her own tokenizer. Some cards and answers were changed or overwritten later, so this is an estimate.
* Each vendor counts tokens with its own tokenizer. Compare the columns by order of magnitude only.

**Gaps:** requests that the Claude tool makes in the background may be missing from its records. Dory's other work in those days (chat, use as a terminal agent) is not counted. Two tasks in which she operated the Unreal editor through tools were logged separately: 16 requests, 38,261 tokens in, 1,772 out (M).

## 2. How good Dory's code was

One card is one header, 18 to 136 lines long, median 44 (M): traffic lights, car following, a siren, how a crowd ducks at a shot, a pigeon. The compiler runs with all warnings as errors and with memory and undefined-behaviour checks. A card passes when its test passes.

### PS4 (74 cards)

| Passed on | Cards | |
|---|---:|---|
| try 1 | 32 | M |
| try 2 | 31 | M |
| try 3 | 9 | M |
| try 6 | 1 | M |
| never according to the log | 1 | M: her answer was right from try 2 on, and the *test setup* was wrong (see below) |

Five of these cards needed a second run: for three the card was rewritten, and for two only the worker's settings changed. The table counts the tries of the run that passed.

### Laptop (14 cards)

| Passed on | Cards | |
|---|---:|---|
| try 1 | 6 | M |
| try 2 | 3 | M |
| try 3 | 1 | M |
| try 6 | 1 | M |
| not passed, handed to the PS4 | 3 | M: the PS4 solved all three, on tries 1, 1 and 3 |

### Speed

| | Tries | Passed | Output tokens | Seconds | Tokens/s | Median time of a try |
|---|---:|---:|---:|---:|---:|---:|
| PS4, answering at once | 95 | 34 | 60,398 | 3,476 | 17.4 | 32 s |
| PS4, thinking first | 61 | 39 | 285,001 | 10,745 | 26.5 | 173 s |
| Laptop, answering at once | 8 | 5 | 2,778 | 79 | 35.2 | 8.5 s |
| Laptop, thinking first | 17 | 6 | 186,544 | 5,011 | 37.2 | 322 s |

All measured. Seconds include reading the prompt, compiling and testing, so these are not pure writing speeds. The PS4 writes at about 32.7 tokens/s ([benchmarks](BENCHMARKS.md)).

### Can the two be compared?

Hardly. They got **different cards**, and the laptop got few. Their settings differed too:

| | PS4 | Laptop |
|---|---|---|
| Program | Garlic LLM with our app | llama.cpp on a 4 GB graphics card |
| Weights | our 4-bit version | another 4-bit version (Q4_K_M) |
| Passes through the model | 2 | 2 |
| First try | without thinking | with thinking at first, later without |
| Limit | the app ends the thinking after 4,096 tokens | 12,000 tokens for everything |

The main difference came from that last line, not from the hardware. **Ten of the laptop's 14 failed tries were 12,000 tokens of thinking and no code at all** (M). On one card, a warning tone of 29 lines, this happened five times in a row. On the PS4 the limit forced her to stop thinking and answer. For a small model, a limit on thinking is worth more than a large allowance. After the laptop's first try was switched to no thinking, 5 of 8 cards passed at once, in 7 to 18 seconds.

### What went wrong

All failed tries in the log, by cause (M; sorted by the first error message):

| Cause | PS4 | Laptop |
|---|---:|---:|
| Compiles, but behaves wrongly | 29 | 2 |
| Left out a `struct` or `enum` the card had given | 21 | 0 |
| Other compiler errors | 7 | 1 |
| Compiler errors whose detail was not logged | 7 | 0 |
| Missing `#include`, or a name that `std` does not have | 5 | 1 |
| Unused variable | 3 | 0 |
| No code in the answer | 2 | 10 |
| **Not her fault:** missing library, error or warning in our test | 9 | 0 |

Real examples (the first five are in [`dossie/cards/`](dossie/cards)):

* **Left out the type.** `PairWalk.h:7:8: error: 'PairSpot' does not name a type`. The card showed the struct, and she wrote only the function. This was the most frequent error of first tries, and she nearly always repaired it on the next one.
* **A random function that was always 0.** In `Gaze` it returned `unsigned` instead of `float`, so every value between 0 and 1 was cut to 0. She found it from the message `CHECK(window > 700 && ...) is false`.
* **Up but never down.** In `Cower` people ducked and never stood up again: the branch for moving down was missing. She repeated the error once and fixed it on try 3.
* **Six tries for a cloud gap.** `SunBreak` failed on a typing error (`0.05ff`), then on several mistakes in how brightness moves towards its goal. Try 6 passed.
* **Stuck.** In the first run of `Pigeon` she converted radians to degrees with the wrong factor and wrote `else if` where the card meant a separate `if`. Tries 2 to 6 all failed with the same message.
* **Repeats herself.** In the first run of `Following` tries 2 to 6 all had 756 tokens and the same error: she kept adding a limit the card did not ask for.

### When a frontier model had to step in

| What | How often | |
|---|---:|---|
| Card rewritten or made clearer after she got stuck | 3 cards: `Signals`, `Following`, `Pigeon` | M |
| Fault in our own test setup repaired | 3: a missing library, a wrong macro in the test of `Siren`, a warning in the test of `Governor` | M |
| Worker changed | thinking switched on for later tries, after `PedMind` and `Fear` got stuck | M |
| Her header edited after it passed | 17 of 84 | M |

What happened in those 17 headers:

* **8** only got a missing `#include`. They compiled in the test because g++ pulled the missing part in through another header.
* **7** were changed because names clashed with other headers, or `inline` was missing. The cards should have asked for unique names.
* **2** (`CarDamage`, `Melee`) were extended by frontier models with new functions of the game.

The other 67 are hers, apart from the position of a few lines. We found no edit that corrected a formula. In our count, a header with a constant or an `#include` moved to another line still counts as unchanged.

**The frontier models made mistakes too.** `Siren` was correct on the first try, but our test did not compile. `Governor` was correct from try 2 on, but a warning in our test rejected it five times. Together with three tries lost to the missing library, our faults cost her 9 tries, 26,132 tokens and 17 minutes (M).

### Is her code really used?

* **78 of 84** headers were included by the game's own code at the last commit (M). Three more were wired in but not yet committed. Three were used nowhere: `RiderLook`, `StandShift`, `WindNoise`.
* 85 cards gave 84 headers, because one card (`Wanted`) was given out again with new rules.
* Her passing answers have 4,015 non-empty lines. 3,912 of them (97%) are in today's headers (M).
* These headers are 10% of the game's C++ text by characters, and 19% of the lines if only her own lines are counted (M). Her lines are short, so 10% is the fairer number.
* All 84 passing answers were run again for this dossier, unedited. 81 pass today's tests. The other 3 (`Melee`, `BusSway`, `Knock`) fail only because names or fields were changed later, together with the tests.

"Included" means that the game compiles and calls it. It does not say how good it looks or feels in play.

## 3. How the cooperation works

```
frontier model: card (exact interface, numbered steps) + test, often tried on its own reference first
      |
Dory: writes the header          <------------------+
      |                                             |
compiler + test --- fails: her code and the exact message go back
      |
      passes: the header goes into the game's source
      |
frontier model: connects it to the game, looks at the picture, corrects the card style
```

A small Python program runs the loop, so no frontier model waits for it. The PS4 is the standard worker. The laptop helps when its graphics card is free.

**What made it work**

* Pure functions and small structs, without Unreal types and without other files.
* Every formula with its numbers, in order. "Do not add limits the card does not ask for" is part of the instructions, because she likes to add them.
* The exact error message instead of advice.
* No thinking on the first try, thinking on the later ones. 30 of 41 second tries that followed this rule on the PS4 passed (M).
* Learning from her errors. After `PairWalk`, the cards got the sentence "Write the struct exactly as above into the header first". The next two passed at once. Two cards prove nothing, but it costs one line.

**What she did not do**

* She designed nothing: what to build, which formulas and which numbers came from the frontier models.
* She did not integrate, look for errors in the game, or judge pictures and sound.
* A test only checks what its author thought of. Tests written by the model that also wrote the card can share its mistakes.
* A frontier model could have written any of these headers directly.

### Did it save frontier tokens?

Probably not. It cannot be settled from the logs, because nobody did the same work without Dory. What we can count:

| | Tokens | |
|---|---:|---|
| Dory's 84 passing headers | 43,314 | M, her tokenizer |
| The cards | 30,449 | M, her tokenizer |
| The tests | 44,336 | M, her tokenizer |
| Output of the 62 Claude messages that wrote or repaired cards and tests | 209,669 | M; an **upper limit**, because many of them did other work too |

Cards and tests are 1.7 times as long as the code. The cards alone are 70% of it, and the reference versions, the reading of results and the integration are not in the table. If the project wants such tests anyway, the cost of the cards roughly eats up what her code saves. If not, delegating cost more than writing the headers directly.

What it did bring:

* 84 small parts that are specified and tested on their own.
* Work that went on in parallel on a console, while the frontier models did something else.
* A clear rule for what a small model can do. The largest saving would be in cards a small model can write itself, which was not tested here.

## 4. Try it yourself

Everything is in [`dossie/`](dossie):

| | |
|---|---|
| [`attempts.csv`](dossie/attempts.csv) | all 181 tries: card, machine, run, try, thinking, seconds, tokens, result, cause, first error |
| [`cards.csv`](dossie/cards.csv) | all 85 cards: tries, lines, lines kept, changes, use in the game, tokens of card, test and code |
| [`cards/`](dossie/cards) | 19 cards with tests and 42 **unedited** answers, including the failed ones |
| [`run.py`](dossie/run.py) | compiles and tests the answers and compares them with the log |

```
cd nickai/docs/dossie
./run.py                          # all 42 answers, about 10 seconds
./run.py Gaze Cower               # only these cards
./run.py --prompt Exhaust         # the prompt, for any other model
./run.py --code answer.md Exhaust # judge another model's answer
```

It needs Python and g++ on Linux. The answers are programs written by a language model, so read them first or use a container.

Result on our side: 40 answers behave as logged. The other two (`Siren` try 1, `Governor` try 2) failed at the time and pass now, because the faults were in our tests, which have been corrected since.

The 19 cards were **chosen by hand** to show every kind of result, so their pass rate says nothing. Use the CSV files for that. Answers the laptop gave to cards that later went to the PS4 were overwritten and are missing, as are answers of first runs that were repeated. Five empty laptop answers (`DoorTone` tries 1 to 5) are only in the CSV.

In `attempts.csv`, `thinking` follows from the worker's settings at that time and `input_tokens_est` is the estimate from section 1. In `cards.csv`, `passed_on` for `Governor` is our own later check.

## Limits of this dossier

* One project, one kind of task, one try order. The cards were made to suit her, and later cards were better written than earlier ones.
* The frontier model that wrote the cards also wrote this dossier. The CSV files are there so that you can check it.
* Passing a test is not the same as good code. Nobody reviewed all 84 headers line by line for this dossier.

See also: [how Dory runs on the PS4](DORY.md), [62 tasks compared with a 9B model](BENCHMARKS.md), [the panels she wrote for the TV picture](DASHBOARD.md).
