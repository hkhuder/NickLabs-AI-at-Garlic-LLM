# Agents: several characters on one model

A campaign, a team of tools, a group of characters: each speaker is an **agent**. The hub makes sure that

* **consoles speak in parallel** (two consoles, two voices at the same moment),
* **one console speaks for one agent at a time**, and waiting agents are served **round-robin** (no agent can starve another),
* an agent that talks again keeps its console when that console is available and still serves its model (**sticky**: the conversation stays warm in that console's cache).

## Naming an agent

Any of these (first one found wins):

| Client | How |
|---|---|
| any HTTP client | header `X-Agent-Id: narrator` |
| OpenAI SDK/CLI | the `user` field of the request |
| Anthropic / Claude CLI | `metadata.user_id` |
| Ollama clients | `options.agent` |
| a key bound to an agent | create it in Settings → *Only for this agent*; it overrides everything the client sends |

Names are 1-64 characters: letters, digits, `. _ : @ -`.

## Example: three characters on each of two consoles

```
Console 1 holds qwen3.5-4b-garlic        Console 2 holds qwen3.5-4b-garlic
  agents: narrator, innkeeper, thief       agents: wizard, dragon, bard
```
Send every request to the one hub address with the model name and the agent. The hub spreads agents over the consoles that serve the model (least busy first) and keeps each agent on its console.
While *narrator* is speaking on console 1, *innkeeper* and *thief* wait their turn there, and *wizard* may already be speaking on console 2.

```python
from openai import OpenAI
c = OpenAI(base_url="http://localhost:8080/v1", api_key="local")
for who in ("narrator", "innkeeper", "thief"):
    r = c.chat.completions.create(model="qwen3.5-4b-garlic", user=who,
                                  messages=[{"role": "user", "content": f"You are {who}. Say one line."}])
    print(who, "->", r.choices[0].message.content)
```
Pin an agent to a console with `qwen3.5-4b-garlic@ps4-1`. Watch it live on the **Agents** page or with `nlag agents`.

## What is (and is not) per agent

* The hub gives each agent its own turns and its own console affinity. Conversation **history** is whatever the client sends with each request (the usual stateless chat APIs).
* A console's prompt cache holds the **last** conversation only. When two agents alternate on one console, each turn re-reads what differs. With Dory the app also keeps its state at the end of the **system** turn, so agents with the same system turn share that part: see [Several agents, one project](#several-agents-one-project-on-one-console). Otherwise keep prompts short or give heavy agents their own console.
* Settings → *Agent routing*: `sticky` (default) or `spread` (always the least busy console).

## Several agents, one project, on one console

Measured with Dory 2.0 4B on one base PS4 on 2026-12-29: four roles each write one small C++ header for the same project, and a test program decides whether it is right. Each number is **one run** with four tasks, so only large differences mean something.

| Way of working | Solved | Solved per minute |
|---|---:|---:|
| one agent, one long conversation | 3 of 4 | 0.95 |
| a session for each agent, each with its own copy of the project text | 4 of 4 | 0.68 |
| all roles in one conversation | 3 of 4 | 1.62 |
| the same system turn for all agents, taking turns | 4 of 4 | 2.09 |
| the same system turn, and each task is finished before the next starts | 4 of 4 | **2.31** |

What follows from it:

* **Put everything the agents share into the system turn, word for word the same**, and the task into the user turn. The app then reads the shared part once. In the second row it had to read all 15,699 prompt tokens; in the last row 1,830 of 10,135.
* **Do not send several requests to one console at once** to gain time. It writes for one agent at a time. Two, three and four requests at once were slower (1.60, 1.09 and 1.30 solved per minute) than taking turns.
* **Finish a task with its repairs before starting the next.**
* **Start a new session instead of letting one grow.** Four repairs took 116 s from a new session that held the shared text, the task, the last code and its error, and 219 s in the long conversation. All four were solved both ways. When the connection was cut in the middle of an answer, a new session from the same package finished all four tasks.
* **Always set `max_tokens`.** Without a limit an answer once ran on to 9,000 tokens, which is almost five minutes. We use 4,500 for a file.

## Cluster admission

A hub reserves one whole replica for each active generation. Each model group has a shared queue with 512 waiting requests by default. Set the queue size and per-agent rate limits with `PUT /cluster/config`. The optional `X-Agent-Priority` header accepts 0, 1 or 2. Older requests gain priority as they wait. HTTP 429 and 503 responses from admission include a retry delay in seconds.


Request options such as `keep_alive`, `num_ctx`, `num_predict`, `temperature`, `seed`, `stop` and `think` are honoured by the console app. The response header `X-Native-Ignored-Options` lists unsupported sampling options.
