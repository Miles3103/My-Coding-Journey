# My Coding Journey

My practice code while learning C, C++, Python and Assembly, plus 42 School work and Git notes.

## Repo structure

| Folder | What's inside |
|---|---|
| `c/` | C practice, following the W3Schools C tutorial order |
| `cpp/` | C++ practice, following the W3Schools C++ tutorial order |
| `python/` | Python practice, following the W3Schools Python tutorial order |
| `Assembly/` | Assembly experiments |
| `42_School/` | 42 School exercises and projects |
| `Git_Notes/` | My notes on Git commands and workflow |
| `bin/` | Compiled programs (created locally, ignored by git) |
| `.gitignore` | Files git should not track (binaries, caches, editor files) |
| `LICENSE` | License for this repo |

## Topic folders (inside `c/`, `cpp/`, `python/`)

Each language has numbered folders that follow the tutorial order:

```
c/
  01-basics/
  02-control-flow/
  03-arrays-strings/
  04-pointers-memory/
  05-functions/
  06-files/
  07-structs-enums/
  08-memory-management/
  09-errors-debugging/
  10-projects/
```

`cpp/` and `python/` use the same idea with topics that match their own tutorials.

## How to compile and run

```bash
# C
gcc -Wall -Wextra c/01-basics/hello.c -o bin/hello && ./bin/hello

# C++
g++ -Wall -Wextra cpp/01-basics/hello.cpp -o bin/hello_cpp && ./bin/hello_cpp

# Python
python3 python/01-basics/hello.py
```

## Setup (Ubuntu)

```bash
sudo apt update && sudo apt install -y build-essential python3
```

## Notes

- `bin/` only exists on my machine. Compiled files are never committed.
- Source code lives in the topic folders. Everything in `bin/` can be rebuilt.
