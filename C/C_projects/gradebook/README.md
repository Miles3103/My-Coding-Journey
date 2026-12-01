# GradeBook

A menu-driven grade tracker for one class, written in **C11** as a capstone for the
basics of C. It runs in the terminal, keeps up to 30 students with 5 assignment
scores each, saves them to a text file, and logs every action.

**Rules of the project:** no structs, no `malloc`/`free`, no global variables.
All data lives in fixed-size arrays declared in `main()` and is passed to functions.

---

## Quick start

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror grade.c -o grade -lm
./grade
```

Needs only `gcc`. The `-lm` at the end links the math library (`sqrt`, `pow`).

---

## What it does

| Menu | Action |
|---|---|
| `1` | Add a student (the ID is assigned automatically: 1001, 1002, ...) |
| `2` | Record a score: student ID, assignment 1-5, score 0-100 |
| `3` | List students (`--` means no score yet) |
| `4` | Student report: average, min, max, standard deviation, grade, status |
| `5` | Class statistics and a grade-distribution chart |
| `6` | Sort and rank by average or by ID, ascending or descending |
| `7` | Apply a curve: none, +5, or square root |
| `8` | Save to `gradebook.txt` |
| `9` | Diagnostics: memory addresses, pointer arithmetic, scope demo |
| `0` | Save and exit |

**Grades:** 90+ A, 80+ B, 70+ C, 60+ D, below 60 F.

**Status flags** (stored as bits in one `unsigned char` per student):

| Flag | Meaning |
|---|---|
| `HONORS` | Average at least 90 and all 5 assignments graded |
| `AT_RISK` | Average below 60 with at least one score |
| `REMOVED` | Hidden from reports (kept so IDs stay sorted). There is no menu item for it yet |

---

## Example session

```
=== GradeBook v1.0 ===
Loaded 0 students from gradebook.txt (file created).
> 1
Name: Ada Lovelace
Added: ID 1001
> 2
Student ID (1000-9999): 1001
Assignment (1-5): 1
Score (0-100): 95.5
Recorded.
> 2
Student ID (1000-9999): 1001
Assignment (1-5): 2
Score (0-100): 88
Recorded.
> 4
Student ID (1000-9999): 1001
------------------------------
ID: 1001   Name: Ada Lovelace
Graded: 2/5   Avg: 91.75   Min: 88.00   Max: 95.50   StdDev: 3.75
Grade: A   Status: -
Great work!
------------------------------
> 0
Saved 1 student(s).
Goodbye.
```

Data is only written to disk when you choose `8` or `0`.

---

## Files the program uses

**`gradebook.txt`** (created on first run, read at startup, written on save):

```
# GRADEBOOK v1
1001;Ada Lovelace;0;95.50;88.00;-1.00;-1.00;-1.00
1002;Alan Turing;0;72.00;-1.00;-1.00;-1.00;-1.00
```

Fields: `id;name;flags;s1;s2;s3;s4;s5`. A score of `-1.00` means "not submitted".
You may edit the file by hand. Bad lines (wrong field count, non-numeric or
out-of-range score, IDs not ascending, duplicate name, too many students, line too
long) are skipped with `Warning: line N skipped (reason)` on stderr.

**`audit.log`** (append-only), one line per action:

```
[Tue Dec  1 10:00:00 2026] ADD id=1001
[Tue Dec  1 10:00:05 2026] SCORE id=1001 a=1 v=95.50
[Tue Dec  1 10:00:20 2026] CURVE type=3 students=1
[Tue Dec  1 10:00:30 2026] SAVE ok
```

---

## How it works

All data is kept in **parallel arrays**: index `i` in each array is the same student.

```c
char          names[MAX_STUDENTS][NAME_LEN];
int           ids[MAX_STUDENTS];                      // always ascending
float         scores[MAX_STUDENTS][NUM_ASSIGNMENTS];  // -1.0f = not submitted
unsigned char flags[MAX_STUDENTS];                    // bit flags
int           count;                                  // students in use
```

Main ideas:

- **Safe input:** every answer goes through `read_line`/`read_int`/`read_float`
  (`fgets` + `strtol`/`strtof`). Garbage like `12abc`, `nan`, empty lines, or
  over-long lines never crash it, and Ctrl-D exits cleanly.
- **Sentinel value:** `NOT_SUBMITTED` (-1) is skipped in every sum, average,
  min/max, curve and sort.
- **Binary search:** students are never deleted, so `ids[]` stays sorted and lookups
  use a recursive binary search.
- **Function pointers:** curves (`float (*)(float)`) and sort comparators
  (`int (*)(float, float)`) are chosen at run time.
- **Sorting the index array:** the sort reorders a separate `order[]` array, never the
  data, so `ids[]` stays sorted.
- **Flags with bit operations:** `|=` sets, `&= ~` clears, `&` tests.
- **Files:** every `fopen` is checked and has a matching `fclose` on every path.

### Source layout (`grade.c`)

| Section | Functions |
|---|---|
| Top of file | headers, constants, flag bits, `is_valid_score`, `clamp_score`, prototypes |
| `main` | startup, menu loop, `switch` dispatch |
| Input | `read_line`, `read_int`, `read_float`, `read_yes_no`, `trim_*` |
| Students | `add_student`, `next_student_id`, `find_*`, `record_score`, `list_students`, `swap_int` |
| Statistics | `compute_stats`, `round_to_places`, `print_student_report`, `print_class_statistics` |
| Grades and flags | `letter_grade`, `print_comment`, `update_flags`, `print_grade_distribution` |
| Recursion | `sum_scores_recursive`, `binary_search_id`, `print_reversed` |
| Function pointers | `curve_*`, `apply_curve`, `cmp_*`, `sort_order`, `sort_and_rank`, `menu_curve` |
| Files | `ensure_data_file`, `load_data`, `parse_line`, `save_data`, `write_log` |
| Diagnostics | `print_diagnostics` |

---

## Commands cheat sheet

```bash
# build (must give zero warnings)
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror grade.c -o grade -lm

# build with memory-error detection (use while testing)
gcc -std=c11 -g -fsanitize=address,undefined grade.c -o grade_san -lm

# run
./grade

# run from a prepared answers file
./grade < input.txt

# hide errors / hide normal output (stderr vs stdout)
./grade 2>/dev/null
./grade >/dev/null

# check the exit status of the last run
echo $?

# look at the data and the log
cat gradebook.txt
cat audit.log
```

### Automatic checker

```bash
chmod +x check.sh
./check.sh                # all milestones (0-8)
./check.sh grade.c 4      # only milestones 0 to 4
```

`check.sh` runs static checks (forbidden functions, required prototypes), the strict
build, the sanitizer build, and runtime tests with scripted input: bad input, EOF,
duplicate names, full class, curves, save and reload, corrupt data files, and
diagnostics. It prints PASS, FAIL or WARN for each item and exits non-zero if
anything failed. Tests run in a temporary folder, so your real data is not touched.

### Git

```bash
printf 'grade\ngrade_san\ngradebook.txt\naudit.log\n' > .gitignore
git add grade.c check.sh .gitignore README.md
git commit -m "Add GradeBook terminal grade tracker (C capstone)"
```

---

## Milestones

| # | Topic | Main skills |
|---|---|---|
| 0 | Skeleton | syntax, output, comments, constants, prototypes |
| 1 | Menu and safe input | `fgets`, loops, `switch`, validation |
| 2 | Managing students | pointers, pass by reference, `static`, arrays |
| 3 | Statistics | math functions, casting, inline functions, out-parameters |
| 4 | Grades and flags | `if/else`, `switch` fall-through, bitwise operators |
| 5 | Recursion | recursive sum, binary search |
| 6 | Function pointers | curves, comparators, sorting |
| 7 | File persistence | `fopen` modes, parsing, error handling |
| 8 | Diagnostics | `%p`, pointer arithmetic, scope and shadowing |

---

## Known limits and ideas

- Maximum 30 students, 5 assignments, names up to 31 characters, no `;` in names.
- Saving rewrites the whole file with mode `"w"`. A crash in the middle of a save
  could lose data. A safer version writes a temporary file and calls `rename()`.
- No menu item to remove a student yet (the `REMOVED` flag already works).
- Ideas: remove/restore student, median score, sort by name, a function-pointer menu
  table, structs and `malloc` for a version with no fixed size limit.

---

## Related files

| File | Purpose |
|---|---|
| `grade.c` | The program |
| `check.sh` | Automatic checker |
| `GradeBook_C_Capstone_Spec.pdf` | The project specification and build guide |
| `GradeBook_Solution_Guide.pdf` | Part-by-part explanation of the finished code |
