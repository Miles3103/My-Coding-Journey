# My Coding Journey

My practice code while learning C, C++, Python and Assembly, plus 42 School work and Git notes.
Current focus: C and C++ (pointers, memory, data structures), plus Git and the command line.

## Repo structure

| Folder | What's inside |
|---|---|
| `c/` | C practice, following the W3Schools C tutorial order |
| `cpp/` | C++ practice, following the W3Schools C++ tutorial order |
| `python/` | Python practice, following the W3Schools Python tutorial order |
| `Assembly/` | Assembly experiments |
| `42_School/Piscine_2026/` | 42 Piscine: Shell and C exercises (C00-C06 so far) |
| `42_School/Piscine_Reloaded/` | Extra Piscine practice exercises |
| `42_School/Discovery_Pscin/` | Discovery Piscine work |
| `42_School/42_Libft/` | Libft: my own versions of C standard-library functions, with a Makefile |
| `42_School/42_exams/` | Exam practice |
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
The `10-projects/` (and `python/09-projects/`) folders are for bigger programs I build myself.

## How to compile and run

Create the output folder once (it is ignored by git, so it does not exist after a fresh clone):

```bash
mkdir -p bin
```

Then compile and run a file:

```bash
# C
gcc -Wall -Wextra -Werror c/01-basics/variables.c -o bin/variables && ./bin/variables

# C++
g++ -Wall -Wextra -Werror cpp/01-basics/variables.cpp -o bin/variables_cpp && ./bin/variables_cpp

# Python
python3 python/05-oop/inheritance.py
```

Replace the file name with any file from the topic folders.

## Libft

```bash
cd 42_School/42_Libft
make        # builds libft.a
make clean  # removes object files
make fclean # removes object files and libft.a
make re     # rebuilds everything
```

## Setup (Ubuntu)

```bash
sudo apt update && sudo apt install -y build-essential python3
```

For finding memory bugs in C and C++ code, also install valgrind:

```bash
sudo apt install -y valgrind
```

## Notes

- `bin/` only exists on my machine. Compiled files are never committed.
- Source code lives in the topic folders. Everything in `bin/` can be rebuilt.
- Code is compiled with `-Wall -Wextra -Werror` so warnings are treated as errors.
