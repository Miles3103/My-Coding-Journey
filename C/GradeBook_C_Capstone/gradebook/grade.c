/*
 * ============================================================================
 *  File:      grade.c
 *  Project:   GradeBook - Terminal Grade Tracker
 *  Author:    Reference solution (written by Claude, your C mentor)
 *  Date:      2026-12-01
 *
 *  Purpose:   A menu-driven grade tracker for one class. It loads students
 *             from gradebook.txt on startup, lets the user add students and
 *             record scores for 5 assignments, computes statistics, letter
 *             grades and status flags, applies curves, sorts and ranks
 *             students, and saves everything back to disk. All actions are
 *             appended to audit.log.
 *
 *  Compile:   gcc -std=c11 -Wall -Wextra -Wpedantic -Werror grade.c -o grade -lm
 *  Sanitize:  gcc -std=c11 -g -fsanitize=address,undefined grade.c -o grade_san -lm
 *  Run:       ./grade
 *
 *  Notes:     No structs, no malloc/free, no global variables.
 *             All data lives in fixed-size arrays declared in main().
 * ============================================================================
 */

/* ---------- Standard library headers ---------- */
#include <stdio.h>     /* printf, fprintf, fgets, fopen, fclose, snprintf */
#include <stdlib.h>    /* strtol, strtof */
#include <string.h>    /* strchr, strlen, strtok, memmove, strerror */
#include <ctype.h>     /* tolower, isspace */
#include <math.h>      /* sqrt, pow, round, fabs, isfinite */
#include <stdbool.h>   /* bool, true, false */
#include <errno.h>     /* errno (for fopen error messages) */
#include <stddef.h>    /* ptrdiff_t, size_t */
#include <time.h>      /* time, ctime (audit log timestamps) */

/* ---------- Project constants ---------- */
#define MAX_STUDENTS      30
#define NAME_LEN          32
#define NUM_ASSIGNMENTS    5
#define NOT_SUBMITTED    -1.0f              /* sentinel: "no score yet" */
#define DATA_FILE        "gradebook.txt"
#define LOG_FILE         "audit.log"
#define MIN_ID          1000                /* smallest ID a user can type */
#define MAX_ID          9999                /* largest ID a user can type  */
#define LINE_LEN         256                /* buffer for one file line    */

/* ---------- Status flag bits (one unsigned char per student) ---------- */
#define FLAG_REMOVED     0x01               /* bit 0 */
#define FLAG_HONORS      (1 << 1)           /* bit 1 */
#define FLAG_AT_RISK     (1 << 2)           /* bit 2 */

const float PASS_MARK = 60.0f;              /* constant, not a variable */

/* ---------- Inline helpers (Milestone 3) ---------- */

/* is_valid_score: true when s is a legal score (0..100 inclusive). */
static inline bool is_valid_score(float s)
{
    return s >= 0.0f && s <= 100.0f;
}

/* clamp_score: force s into the range 0..100. */
static inline float clamp_score(float s)
{
    if (s < 0.0f) {
        return 0.0f;
    }
    if (s > 100.0f) {
        return 100.0f;
    }
    return s;
}

/* ---------- Prototypes (definitions come after main) ---------- */

/* Milestone 1: input */
bool read_line(const char *prompt, char *buf, int size);
bool read_int(const char *prompt, int *out, int min, int max);
bool read_float(const char *prompt, float *out, float min, float max);
bool read_yes_no(const char *prompt, bool *yes);
void trim_newline(char *s);
void trim_spaces(char *s);
void print_menu(void);

/* Milestone 2: students */
bool add_student(char names[][NAME_LEN], int ids[],
                 float scores[][NUM_ASSIGNMENTS],
                 unsigned char flags[], int *count);
int  next_student_id(int seed);
int  find_index_by_id(const int ids[], int count, int id);
bool record_score(float scores[][NUM_ASSIGNMENTS], int idx,
                  int assignment, float value);
void swap_int(int *a, int *b);
bool names_equal_ci(const char *a, const char *b);
void copy_name(char *dst, const char *src);
void list_students(char names[][NAME_LEN], const int ids[],
                   float scores[][NUM_ASSIGNMENTS],
                   const unsigned char flags[], int count);
int  find_active_student(const int ids[], const unsigned char flags[],
                         int count, int id);

/* Milestone 3: statistics */
int   compute_stats(const float row[], int n,
                    float *avg, float *min, float *max, float *stddev);
float round_to_places(float value, int places);
void  print_student_report(char names[][NAME_LEN], const int ids[],
                           float scores[][NUM_ASSIGNMENTS],
                           const unsigned char flags[], int idx);
void  print_class_statistics(float scores[][NUM_ASSIGNMENTS],
                             const unsigned char flags[], int count);

/* Milestone 4: grades and flags */
char letter_grade(float avg);
void print_comment(char grade);
void update_flags(unsigned char *flag, float avg, int graded);
void refresh_all_flags(float scores[][NUM_ASSIGNMENTS],
                       unsigned char flags[], int count);
void print_grade_distribution(float scores[][NUM_ASSIGNMENTS],
                              const unsigned char flags[], int count);

/* Milestone 5: recursion */
float sum_scores_recursive(const float row[], int n, int index);
int   binary_search_id(const int sorted_ids[], int low, int high, int target);
void  print_reversed(const char *s);

/* Milestone 6: function pointers */
float curve_none(float s);
float curve_plus5(float s);
float curve_sqrt(float s);
void  apply_curve(float scores[][NUM_ASSIGNMENTS], int count,
                  float (*curve)(float));
int   cmp_asc(float a, float b);
int   cmp_desc(float a, float b);
void  sort_order(int order[], int n, const float keys[],
                 int (*cmp)(float, float));
void  sort_and_rank(char names[][NAME_LEN], const int ids[],
                    float scores[][NUM_ASSIGNMENTS],
                    const unsigned char flags[], int count);
void  menu_curve(float scores[][NUM_ASSIGNMENTS], unsigned char flags[],
                 int count);

/* Milestone 7: files */
bool save_data(const char *path, char names[][NAME_LEN], const int ids[],
               float scores[][NUM_ASSIGNMENTS],
               const unsigned char flags[], int count);
int  load_data(const char *path, char names[][NAME_LEN], int ids[],
               float scores[][NUM_ASSIGNMENTS],
               unsigned char flags[], int *count);
void write_log(const char *message);
bool create_empty_file(const char *path);
int  ensure_data_file(const char *path);
const char *parse_line(char *line, char *name_out, int *id_out,
                       unsigned char *flags_out, float scores_out[]);

/* Milestone 8: diagnostics */
void print_diagnostics(const int ids[], float scores[][NUM_ASSIGNMENTS],
                       const int *count);

/* Menu handlers (glue between the menu and the functions above) */
void menu_add(char names[][NAME_LEN], int ids[],
              float scores[][NUM_ASSIGNMENTS], unsigned char flags[],
              int *count);
void menu_record(const int ids[], float scores[][NUM_ASSIGNMENTS],
                 unsigned char flags[], int count);
void menu_report(char names[][NAME_LEN], const int ids[],
                 float scores[][NUM_ASSIGNMENTS],
                 const unsigned char flags[], int count);
bool menu_save(char names[][NAME_LEN], const int ids[],
               float scores[][NUM_ASSIGNMENTS],
               const unsigned char flags[], int count);

/* ========================================================================== */

int main(void)
{
    /* Data model: parallel arrays, index i describes the same student. */
    char          names[MAX_STUDENTS][NAME_LEN]         = {{0}};
    int           ids[MAX_STUDENTS]                     = {0};
    float         scores[MAX_STUDENTS][NUM_ASSIGNMENTS] = {{0}};
    unsigned char flags[MAX_STUDENTS]                   = {0};
    int           count = 0;                /* students currently in use */

    printf("=== GradeBook v1.0 ===\n");

    /* ---------- Startup: create or load the data file ---------- */
    bool startup_ok = true;
    int  created = ensure_data_file(DATA_FILE);
    if (created < 0) {
        startup_ok = false;
    } else if (load_data(DATA_FILE, names, ids, scores, flags, &count) < 0) {
        startup_ok = false;
    }
    if (!startup_ok) {
        fprintf(stderr, "Error: startup failed (cannot use %s)\n", DATA_FILE);
        return 1;
    }

    /* Seed the static ID counter so new IDs continue after the loaded ones. */
    next_student_id((count > 0) ? ids[count - 1] + 1 : MIN_ID + 1);
    refresh_all_flags(scores, flags, count);
    printf("Loaded %d students from %s%s.\n", count, DATA_FILE,
           (created == 1) ? " (file created)" : "");

    /* ---------- Menu loop ---------- */
    bool running = true;
    while (running) {
        int choice = 0;
        print_menu();
        if (!read_int("> ", &choice, 0, 9)) {
            break;                           /* EOF: leave gracefully */
        }
        switch (choice) {
        case 1:
            menu_add(names, ids, scores, flags, &count);
            break;
        case 2:
            menu_record(ids, scores, flags, count);
            break;
        case 3:
            list_students(names, ids, scores, flags, count);
            break;
        case 4:
            menu_report(names, ids, scores, flags, count);
            break;
        case 5:
            print_class_statistics(scores, flags, count);
            break;
        case 6:
            sort_and_rank(names, ids, scores, flags, count);
            break;
        case 7:
            menu_curve(scores, flags, count);
            break;
        case 8:
            menu_save(names, ids, scores, flags, count);
            break;
        case 9:
            print_diagnostics(ids, scores, &count);
            break;
        case 0:
            if (menu_save(names, ids, scores, flags, count)) {
                printf("Goodbye.\n");
                running = false;
            } else {
                bool leave = false;
                if (!read_yes_no("Save failed. Exit anyway? (y/n): ", &leave)
                    || leave) {
                    running = false;
                }
            }
            break;
        default:                             /* cannot happen: range-checked */
            fprintf(stderr, "Error: unknown menu option.\n");
            break;
        }
    }
    return 0;
}

/* ========================================================================== */
/*  Milestone 1: input helpers                                                */
/* ========================================================================== */

/*
 * trim_newline
 *   Removes the trailing '\n' (and a '\r' before it) from a string.
 *   Parameters: s - modifiable string
 *   Returns:    nothing
 */
void trim_newline(char *s)
{
    char *nl = strchr(s, '\n');
    if (nl != NULL) {
        *nl = '\0';
    }
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\r') {     /* files made on Windows */
        s[len - 1] = '\0';
    }
}

/*
 * trim_spaces
 *   Removes leading and trailing whitespace in place.
 *   Parameters: s - modifiable string
 */
void trim_spaces(char *s)
{
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        len--;
        s[len] = '\0';
    }
    size_t start = 0;
    while (s[start] != '\0' && isspace((unsigned char)s[start])) {
        start++;
    }
    if (start > 0) {
        memmove(s, s + start, len - start + 1);   /* +1 copies the '\0' */
    }
}

/*
 * read_line
 *   Prints a prompt and reads one line safely with fgets.
 *   Parameters: prompt - text to show; buf - destination; size - its size
 *   Returns:    true on success, false on EOF / read error
 *   Note:       a line longer than the buffer is cut, and the rest of it is
 *               thrown away so it cannot leak into the next prompt.
 */
bool read_line(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    fflush(stdout);                          /* show the prompt before waiting */
    if (fgets(buf, size, stdin) == NULL) {
        return false;                        /* EOF (Ctrl-D) or error */
    }
    if (strchr(buf, '\n') == NULL) {         /* no newline: line was too long */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* discard the rest of the line */
        }
    }
    trim_newline(buf);
    return true;
}

/*
 * read_int
 *   Asks until the user types a whole number in [min, max].
 *   Parameters: prompt; out - receives the value; min, max - inclusive range
 *   Returns:    true on success, false on EOF
 */
bool read_int(const char *prompt, int *out, int min, int max)
{
    char buf[64];
    while (true) {
        if (!read_line(prompt, buf, (int)sizeof buf)) {
            return false;
        }
        char *end;
        long v = strtol(buf, &end, 10);
        if (end == buf) {                    /* no digits at all */
            printf("Invalid number, try again.\n");
            continue;
        }
        while (isspace((unsigned char)*end)) {
            end++;                           /* allow trailing spaces */
        }
        if (*end != '\0') {                  /* garbage such as "12abc" */
            printf("Invalid number, try again.\n");
            continue;
        }
        if (v < min || v > max) {
            printf("Out of range, try again.\n");
            continue;
        }
        *out = (int)v;                       /* safe: v is inside [min, max] */
        return true;
    }
}

/*
 * read_float
 *   Same as read_int but for floats. Rejects nan and inf.
 */
bool read_float(const char *prompt, float *out, float min, float max)
{
    char buf[64];
    while (true) {
        if (!read_line(prompt, buf, (int)sizeof buf)) {
            return false;
        }
        char *end;
        float v = strtof(buf, &end);
        if (end == buf) {
            printf("Invalid number, try again.\n");
            continue;
        }
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0' || !isfinite(v)) {
            printf("Invalid number, try again.\n");
            continue;
        }
        if (v < min || v > max) {
            printf("Out of range, try again.\n");
            continue;
        }
        *out = v;
        return true;
    }
}

/*
 * read_yes_no
 *   Asks a y/n question until the answer is valid.
 *   Returns: true on success (answer in *yes), false on EOF
 */
bool read_yes_no(const char *prompt, bool *yes)
{
    char buf[32];
    while (true) {
        if (!read_line(prompt, buf, (int)sizeof buf)) {
            return false;
        }
        trim_spaces(buf);
        if (tolower((unsigned char)buf[0]) == 'y' && (buf[1] == '\0'
            || strcmp(buf + 1, "es") == 0)) {
            *yes = true;
            return true;
        }
        if (tolower((unsigned char)buf[0]) == 'n' && (buf[1] == '\0'
            || strcmp(buf + 1, "o") == 0)) {
            *yes = false;
            return true;
        }
        printf("Please answer y or n.\n");
    }
}

/* print_menu: shows the main menu. */
void print_menu(void)
{
    printf("\n");
    printf("1) Add student        6) Sort & rank\n");
    printf("2) Record score       7) Apply curve\n");
    printf("3) List students      8) Save\n");
    printf("4) Student report     9) Diagnostics\n");
    printf("5) Class statistics   0) Save & exit\n");
}

/* ========================================================================== */
/*  Milestone 2: managing students                                            */
/* ========================================================================== */

/*
 * next_student_id
 *   Hands out 1001, 1002, ... one per call.
 *   Parameters: seed - if > 0, set the counter to seed (and do not use it up);
 *                      if 0, return the next ID and advance.
 *   SCOPE NOTE: 'next' is a static local. It lives for the whole program, not
 *   just for one call, so it keeps its value between calls (a normal local
 *   would be recreated on every call). It is still only VISIBLE inside this
 *   function, unlike a global variable.
 */
int next_student_id(int seed)
{
    static int next = MIN_ID + 1;
    if (seed > 0) {
        next = seed;
        return next;
    }
    return next++;
}

/*
 * names_equal_ci
 *   Case-insensitive string comparison.
 *   Returns: true when a and b are equal ignoring case
 */
bool names_equal_ci(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return false;
        }
        a++;
        b++;
    }
    return *a == *b;                         /* both must have ended */
}

/*
 * copy_name
 *   Bounded copy of a name into a NAME_LEN buffer. Always null-terminates.
 *   (We copy by length with memcpy so the compiler can prove it is safe.)
 */
void copy_name(char *dst, const char *src)
{
    size_t n = strlen(src);
    if (n >= NAME_LEN) {
        n = NAME_LEN - 1;                    /* truncate, never overflow */
    }
    memcpy(dst, src, n);
    dst[n] = '\0';
}

/*
 * add_student
 *   Reads a name and adds a student at index *count.
 *   Parameters: the parallel arrays; count - number of students (by pointer
 *               because this function must change it)
 *   Returns:    true if a student was added
 */
bool add_student(char names[][NAME_LEN], int ids[],
                 float scores[][NUM_ASSIGNMENTS],
                 unsigned char flags[], int *count)
{
    char buf[128];                           /* bigger than NAME_LEN on purpose */

    if (*count >= MAX_STUDENTS) {
        fprintf(stderr, "Error: class is full (%d students).\n", MAX_STUDENTS);
        return false;
    }
    if (!read_line("Name: ", buf, (int)sizeof buf)) {
        return false;
    }
    trim_spaces(buf);
    if (buf[0] == '\0') {
        fprintf(stderr, "Error: name cannot be empty.\n");
        return false;
    }
    if (strlen(buf) >= NAME_LEN) {
        fprintf(stderr, "Error: name too long (max %d characters).\n",
                NAME_LEN - 1);
        return false;
    }
    if (strchr(buf, ';') != NULL) {
        fprintf(stderr, "Error: ';' is reserved and not allowed in names.\n");
        return false;
    }
    for (int i = 0; i < *count; i++) {
        if (names_equal_ci(names[i], buf)) {
            fprintf(stderr, "Error: a student with that name already exists.\n");
            return false;
        }
    }

    int id = next_student_id(0);
    if (id > MAX_ID) {
        fprintf(stderr, "Error: no more student IDs available.\n");
        return false;
    }

    copy_name(names[*count], buf);                     /* bounded copy */
    ids[*count] = id;
    for (int j = 0; j < NUM_ASSIGNMENTS; j++) {
        scores[*count][j] = NOT_SUBMITTED;
    }
    flags[*count] = 0;
    (*count)++;                              /* change the caller's variable */
    printf("Added: ID %d\n", id);
    return true;
}

/*
 * find_index_by_id
 *   Linear search. Returns the index of id, or -1 when not found.
 */
int find_index_by_id(const int ids[], int count, int id)
{
    int found = -1;
    for (int i = 0; i < count; i++) {
        if (ids[i] == id) {
            found = i;
            break;                           /* stop at the first match */
        }
    }
    return found;
}

/*
 * find_active_student
 *   Binary search by ID, but a removed student counts as "not found".
 */
int find_active_student(const int ids[], const unsigned char flags[],
                        int count, int id)
{
    int idx = binary_search_id(ids, 0, count - 1, id);
    if (idx >= 0 && (flags[idx] & FLAG_REMOVED)) {
        return -1;
    }
    return idx;
}

/*
 * record_score
 *   Stores a score. assignment is 0-based here (the menu shows 1-based).
 *   Returns: false when the arguments are invalid
 */
bool record_score(float scores[][NUM_ASSIGNMENTS], int idx,
                  int assignment, float value)
{
    if (idx < 0 || assignment < 0 || assignment >= NUM_ASSIGNMENTS) {
        return false;
    }
    if (!is_valid_score(value)) {
        return false;
    }
    scores[idx][assignment] = value;
    return true;
}

/* swap_int: swaps two ints through pointers (pass by reference). */
void swap_int(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/*
 * list_students
 *   Prints a table of all non-removed students.
 */
void list_students(char names[][NAME_LEN], const int ids[],
                   float scores[][NUM_ASSIGNMENTS],
                   const unsigned char flags[], int count)
{
    int shown = 0;
    printf("%-6s %-20s", "ID", "Name");
    for (int j = 0; j < NUM_ASSIGNMENTS; j++) {
        printf(" %6s%d", "A", j + 1);
    }
    printf("\n");
    for (int i = 0; i < count; i++) {
        if (flags[i] & FLAG_REMOVED) {
            continue;                        /* skip removed students */
        }
        printf("%-6d %-20s", ids[i], names[i]);
        for (int j = 0; j < NUM_ASSIGNMENTS; j++) {
            if (scores[i][j] == NOT_SUBMITTED) {
                printf(" %7s", "--");
            } else {
                printf(" %7.2f", scores[i][j]);
            }
        }
        printf("\n");
        shown++;
    }
    if (shown == 0) {
        printf("(no students yet)\n");
    }
}

/* ========================================================================== */
/*  Milestone 3: statistics                                                   */
/* ========================================================================== */

/*
 * compute_stats
 *   Statistics over the GRADED entries of one score row.
 *   Parameters: row - scores; n - length; avg/min/max/stddev - out-parameters
 *   Returns:    number of graded entries (0 means all outputs are 0.0f)
 */
int compute_stats(const float row[], int n,
                  float *avg, float *min, float *max, float *stddev)
{
    float sum = 0.0f;
    float lo = 0.0f;
    float hi = 0.0f;
    int graded = 0;

    for (int i = 0; i < n; i++) {
        if (row[i] == NOT_SUBMITTED) {
            continue;                        /* never count the sentinel */
        }
        if (graded == 0 || row[i] < lo) {
            lo = row[i];
        }
        if (graded == 0 || row[i] > hi) {
            hi = row[i];
        }
        sum += row[i];
        graded++;
    }

    if (graded == 0) {                       /* avoid dividing by zero */
        *avg = 0.0f;
        *min = 0.0f;
        *max = 0.0f;
        *stddev = 0.0f;
        return 0;
    }

    /* (float)graded: without the cast both operands could be treated as
       whole numbers in other formulas; here it makes the intent explicit. */
    *avg = sum / (float)graded;
    *min = lo;
    *max = hi;

    float sq = 0.0f;                         /* sum of squared differences */
    for (int i = 0; i < n; i++) {
        if (row[i] == NOT_SUBMITTED) {
            continue;
        }
        sq += (float)pow(row[i] - *avg, 2);
    }
    float variance = sq / (float)graded;     /* population variance */
    if (variance < 0.0f) {
        variance = 0.0f;                     /* guard against tiny rounding */
    }
    *stddev = (float)sqrt(variance);
    return graded;
}

/* round_to_places: rounds value to the given number of decimals. */
float round_to_places(float value, int places)
{
    double factor = pow(10.0, places);
    return (float)(round((double)value * factor) / factor);
}

/* print_student_report: one student's report (see sample session). */
void print_student_report(char names[][NAME_LEN], const int ids[],
                          float scores[][NUM_ASSIGNMENTS],
                          const unsigned char flags[], int idx)
{
    float avg, min, max, sd;
    int graded = compute_stats(scores[idx], NUM_ASSIGNMENTS,
                               &avg, &min, &max, &sd);

    printf("------------------------------\n");
    printf("ID: %d   Name: %s\n", ids[idx], names[idx]);
    if (graded == 0) {
        printf("Graded: 0/%d   (no scores yet)\n", NUM_ASSIGNMENTS);
        printf("Grade: -   Status: -\n");
    } else {
        char grade = letter_grade(avg);
        printf("Graded: %d/%d   Avg: %.2f   Min: %.2f   Max: %.2f   "
               "StdDev: %.2f\n", graded, NUM_ASSIGNMENTS,
               round_to_places(avg, 2), min, max, round_to_places(sd, 2));
        /* ternary: pick the text for the status flags */
        printf("Grade: %c   Status: %s\n", grade,
               (flags[idx] & FLAG_HONORS) ? "HONORS"
               : ((flags[idx] & FLAG_AT_RISK) ? "AT_RISK" : "-"));
        print_comment(grade);
    }
    printf("------------------------------\n");
}

/* print_class_statistics: class-wide numbers and the grade distribution. */
void print_class_statistics(float scores[][NUM_ASSIGNMENTS],
                            const unsigned char flags[], int count)
{
    float total = 0.0f;
    float best = 0.0f;
    float worst = 0.0f;
    int with_scores = 0;
    int active = 0;

    for (int i = 0; i < count; i++) {
        if (flags[i] & FLAG_REMOVED) {
            continue;
        }
        active++;
        float avg, min, max, sd;
        if (compute_stats(scores[i], NUM_ASSIGNMENTS, &avg, &min, &max, &sd)
            == 0) {
            continue;
        }
        if (with_scores == 0 || avg > best) {
            best = avg;
        }
        if (with_scores == 0 || avg < worst) {
            worst = avg;
        }
        total += avg;
        with_scores++;
    }

    if (active == 0) {
        printf("No students yet.\n");
        return;
    }
    if (with_scores == 0) {
        printf("%d student(s), but no scores recorded yet.\n", active);
        return;
    }
    float class_avg = total / (float)with_scores;
    printf("Students: %d (%d with scores)\n", active, with_scores);
    printf("Class average: %.2f   Highest: %.2f   Lowest: %.2f\n",
           class_avg, best, worst);
    /* (int) cast: converting a float to int TRUNCATES toward zero, it does
       not round. (int)91.75f is 91, and (int)91.99f is also 91. */
    printf("Class average as whole percent (truncated): %d%%\n",
           (int)class_avg);
    print_grade_distribution(scores, flags, count);
}

/* ========================================================================== */
/*  Milestone 4: letter grades and flags                                      */
/* ========================================================================== */

/* letter_grade: converts an average to 'A'..'D' or 'F'. */
char letter_grade(float avg)
{
    if (avg >= 90.0f) {
        return 'A';
    } else if (avg >= 80.0f) {
        return 'B';
    } else if (avg >= 70.0f) {
        return 'C';
    } else if (avg >= 60.0f) {
        return 'D';
    }
    return 'F';
}

/* print_comment: a short message per letter grade. */
void print_comment(char grade)
{
    switch (grade) {
    case 'A':                                /* A and B share a message: */
    case 'B':                                /* intentional fall-through  */
        printf("Great work!\n");
        break;
    case 'C':
        printf("Solid effort, keep pushing.\n");
        break;
    case 'D':
        printf("Passing, but there is room to improve.\n");
        break;
    default:
        printf("Needs attention: please talk to the teacher.\n");
        break;
    }
}

/*
 * update_flags
 *   Sets or clears HONORS and AT_RISK from the numbers. Never touches the
 *   REMOVED bit. 'flag' is a pointer because we modify the caller's byte.
 */
void update_flags(unsigned char *flag, float avg, int graded)
{
    if (graded == NUM_ASSIGNMENTS && avg >= 90.0f) {
        *flag |= FLAG_HONORS;                /* set bit */
    } else {
        *flag &= ~FLAG_HONORS;               /* clear bit */
    }
    if (graded >= 1 && avg < PASS_MARK) {
        *flag |= FLAG_AT_RISK;
    } else {
        *flag &= ~FLAG_AT_RISK;
    }
}

/* refresh_all_flags: recompute the flags of every student. */
void refresh_all_flags(float scores[][NUM_ASSIGNMENTS],
                       unsigned char flags[], int count)
{
    for (int i = 0; i < count; i++) {
        float avg, min, max, sd;
        int graded = compute_stats(scores[i], NUM_ASSIGNMENTS,
                                   &avg, &min, &max, &sd);
        update_flags(&flags[i], avg, graded);
    }
}

/* print_grade_distribution: a bar per letter grade. */
void print_grade_distribution(float scores[][NUM_ASSIGNMENTS],
                              const unsigned char flags[], int count)
{
    int counts[5] = {0};                     /* A, B, C, D, F */
    for (int i = 0; i < count; i++) {
        if (flags[i] & FLAG_REMOVED) {
            continue;
        }
        float avg, min, max, sd;
        if (compute_stats(scores[i], NUM_ASSIGNMENTS, &avg, &min, &max, &sd)
            == 0) {
            continue;
        }
        char g = letter_grade(avg);
        int slot = (g == 'F') ? 4 : (g - 'A');   /* char -> int arithmetic */
        counts[slot]++;
    }
    printf("Grade distribution:\n");
    for (int i = 0; i < 5; i++) {
        char label = (i == 4) ? 'F' : (char)('A' + i);   /* int -> char */
        printf("  %c | ", label);
        for (int k = 0; k < counts[i]; k++) {
            printf("*");
        }
        printf(" (%d)\n", counts[i]);
    }
}

/* ========================================================================== */
/*  Milestone 5: recursion (no loops allowed inside these two functions)      */
/* ========================================================================== */

/*
 * sum_scores_recursive
 *   Sum of graded scores from index to n-1.
 *   Base case: index >= n means nothing is left, so the sum is 0.
 */
float sum_scores_recursive(const float row[], int n, int index)
{
    if (index >= n) {
        return 0.0f;                         /* base case */
    }
    float here = (row[index] == NOT_SUBMITTED) ? 0.0f : row[index];
    return here + sum_scores_recursive(row, n, index + 1);
}

/*
 * binary_search_id
 *   Searches the inclusive range [low, high] of a sorted array.
 *   Returns: index of target, or -1
 */
int binary_search_id(const int sorted_ids[], int low, int high, int target)
{
    if (low > high) {
        return -1;                           /* base case: empty range */
    }
    int mid = low + (high - low) / 2;        /* cannot overflow */
    if (sorted_ids[mid] == target) {
        return mid;
    }
    if (target < sorted_ids[mid]) {
        return binary_search_id(sorted_ids, low, mid - 1, target);
    }
    return binary_search_id(sorted_ids, mid + 1, high, target);
}

/* print_reversed: prints a string backwards using recursion (bonus). */
void print_reversed(const char *s)
{
    if (*s == '\0') {
        return;                              /* base case */
    }
    print_reversed(s + 1);                   /* the rest first ... */
    printf("%c", *s);                        /* ... then this character */
}

/* ========================================================================== */
/*  Milestone 6: function pointers                                            */
/* ========================================================================== */

/* curve_none: leaves the score unchanged (still clamped). */
float curve_none(float s)
{
    return clamp_score(s);
}

/* curve_plus5: adds 5 points, clamped to 100. */
float curve_plus5(float s)
{
    return clamp_score(s + 5.0f);
}

/* curve_sqrt: 10 * sqrt(s), so 49 becomes 70 and 100 stays 100. */
float curve_sqrt(float s)
{
    return clamp_score(10.0f * (float)sqrt(clamp_score(s)));
}

/*
 * apply_curve
 *   Applies curve() to every graded score. 'curve' is a pointer to a
 *   function taking and returning a float.
 */
void apply_curve(float scores[][NUM_ASSIGNMENTS], int count,
                 float (*curve)(float))
{
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < NUM_ASSIGNMENTS; j++) {
            if (scores[i][j] == NOT_SUBMITTED) {
                continue;                    /* never curve the sentinel */
            }
            scores[i][j] = curve(scores[i][j]);
        }
    }
}

/* cmp_asc: negative if a<b, 0 if equal, positive if a>b. */
int cmp_asc(float a, float b)
{
    return (a > b) - (a < b);
}

/* cmp_desc: the reverse order of cmp_asc. */
int cmp_desc(float a, float b)
{
    return (b > a) - (b < a);
}

/*
 * sort_order
 *   Bubble-sorts the INDEX array order[] (the data never moves) using the
 *   comparator passed in. Equal keys keep their order (stable).
 */
void sort_order(int order[], int n, const float keys[],
                int (*cmp)(float, float))
{
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            if (cmp(keys[order[j]], keys[order[j + 1]]) > 0) {
                swap_int(&order[j], &order[j + 1]);
            }
        }
    }
}

/* sort_and_rank: menu option 6. */
void sort_and_rank(char names[][NAME_LEN], const int ids[],
                   float scores[][NUM_ASSIGNMENTS],
                   const unsigned char flags[], int count)
{
    int   order[MAX_STUDENTS];
    float keys[MAX_STUDENTS];
    int   n = 0;
    int   by = 1;
    int   dir = 1;

    for (int i = 0; i < count; i++) {
        if (flags[i] & FLAG_REMOVED) {
            continue;
        }
        order[n] = i;
        n++;
    }
    if (n == 0) {
        printf("No students to rank.\n");
        return;
    }
    if (!read_int("Sort by: 1) average  2) ID > ", &by, 1, 2)) {
        return;
    }
    if (!read_int("Order: 1) ascending  2) descending > ", &dir, 1, 2)) {
        return;
    }

    for (int i = 0; i < count; i++) {
        if (by == 1) {
            float avg, min, max, sd;
            compute_stats(scores[i], NUM_ASSIGNMENTS, &avg, &min, &max, &sd);
            keys[i] = avg;
        } else {
            keys[i] = (float)ids[i];         /* int -> float conversion */
        }
    }

    int (*cmp)(float, float) = (dir == 1) ? cmp_asc : cmp_desc;
    sort_order(order, n, keys, cmp);

    printf("Rank  ID    Name                 Avg\n");
    for (int r = 0; r < n; r++) {
        int i = order[r];
        float avg, min, max, sd;
        int graded = compute_stats(scores[i], NUM_ASSIGNMENTS,
                                   &avg, &min, &max, &sd);
        if (graded == 0) {
            printf("%3d   %-4d  %-20s %6s\n", r + 1, ids[i], names[i], "--");
        } else {
            printf("%3d   %-4d  %-20s %6.2f\n", r + 1, ids[i], names[i], avg);
        }
    }
}

/* menu_curve: menu option 7 (choose a curve, confirm, apply). */
void menu_curve(float scores[][NUM_ASSIGNMENTS], unsigned char flags[],
                int count)
{
    int choice = 1;
    bool yes = false;
    float (*curve)(float) = curve_none;      /* pointer to a function */

    if (count == 0) {
        printf("No students yet.\n");
        return;
    }
    if (!read_int("Curve: 1) none  2) +5  3) sqrt  > ", &choice, 1, 3)) {
        return;
    }
    switch (choice) {
    case 2:
        curve = curve_plus5;
        break;
    case 3:
        curve = curve_sqrt;
        break;
    default:
        curve = curve_none;
        break;
    }
    if (!read_yes_no("This modifies all graded scores. Continue? (y/n): ",
                     &yes) || !yes) {
        printf("Cancelled.\n");
        return;
    }

    apply_curve(scores, count, curve);
    refresh_all_flags(scores, flags, count);

    int changed = 0;
    for (int i = 0; i < count; i++) {
        float avg, min, max, sd;
        if (!(flags[i] & FLAG_REMOVED)
            && compute_stats(scores[i], NUM_ASSIGNMENTS, &avg, &min, &max, &sd)
               > 0) {
            changed++;
        }
    }
    char msg[64];
    snprintf(msg, sizeof msg, "CURVE type=%d students=%d", choice, changed);
    write_log(msg);
    printf("Curve applied to %d student(s).\n", changed);
}

/* ========================================================================== */
/*  Milestone 7: files                                                        */
/* ========================================================================== */

/*
 * write_log
 *   Appends one timestamped line to LOG_FILE. Logging problems are ignored
 *   on purpose: a broken log must never stop the program.
 */
void write_log(const char *message)
{
    FILE *fp = fopen(LOG_FILE, "a");         /* "a" = append */
    if (fp == NULL) {
        return;
    }
    char stamp[40] = "";
    time_t now = time(NULL);
    const char *text = ctime(&now);          /* e.g. "Tue Dec  1 10:00:00 2026\n" */
    if (text != NULL) {
        snprintf(stamp, sizeof stamp, "%s", text);
        trim_newline(stamp);
    }
    fprintf(fp, "[%s] %s\n", stamp, message);
    fclose(fp);
}

/* create_empty_file: creates path containing only the header line. */
bool create_empty_file(const char *path)
{
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot create %s: %s\n", path, strerror(errno));
        return false;
    }
    fprintf(fp, "# GRADEBOOK v1\n");
    bool ok = (ferror(fp) == 0);
    if (fclose(fp) != 0) {
        ok = false;
    }
    return ok;
}

/*
 * ensure_data_file
 *   Returns: 0 file already existed, 1 file was created, -1 failure
 */
int ensure_data_file(const char *path)
{
    FILE *fp = fopen(path, "r");
    if (fp != NULL) {
        fclose(fp);
        return 0;
    }
    return create_empty_file(path) ? 1 : -1;
}

/*
 * save_data
 *   Writes the header and one line per student (removed students too).
 *   Returns: true on success, false if anything failed
 */
bool save_data(const char *path, char names[][NAME_LEN], const int ids[],
               float scores[][NUM_ASSIGNMENTS],
               const unsigned char flags[], int count)
{
    FILE *fp = fopen(path, "w");             /* "w" = create / overwrite */
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open %s for writing: %s\n",
                path, strerror(errno));
        return false;
    }
    fprintf(fp, "# GRADEBOOK v1\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d;%s;%u", ids[i], names[i], (unsigned)flags[i]);
        for (int j = 0; j < NUM_ASSIGNMENTS; j++) {
            fprintf(fp, ";%.2f", scores[i][j]);
        }
        fprintf(fp, "\n");
    }
    bool ok = (ferror(fp) == 0);             /* did any write fail? */
    if (fclose(fp) != 0) {
        ok = false;
    }
    if (!ok) {
        fprintf(stderr, "Error: failed while writing %s\n", path);
    }
    return ok;
}

/* ---- small strict parsers used by parse_line ---- */

/* parse_whole: whole number with optional trailing spaces. */
static bool parse_whole(const char *s, long *out)
{
    char *end;
    long v = strtol(s, &end, 10);
    if (end == s) {
        return false;
    }
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0') {
        return false;
    }
    *out = v;
    return true;
}

/* parse_real: finite floating-point number with optional trailing spaces. */
static bool parse_real(const char *s, float *out)
{
    char *end;
    float v = strtof(s, &end);
    if (end == s) {
        return false;
    }
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0' || !isfinite(v)) {
        return false;
    }
    *out = v;
    return true;
}

/*
 * parse_line
 *   Parses "id;name;flags;s1;s2;s3;s4;s5" (the line is modified by strtok).
 *   Returns: NULL on success, otherwise a short text explaining the problem.
 */
const char *parse_line(char *line, char *name_out, int *id_out,
                       unsigned char *flags_out, float scores_out[])
{
    int semicolons = 0;
    for (const char *p = line; *p != '\0'; p++) {
        if (*p == ';') {
            semicolons++;
        }
    }
    if (semicolons != 7) {
        return "expected exactly 8 fields";
    }

    char *fields[8];
    int nf = 0;
    char *tok = strtok(line, ";");
    while (tok != NULL && nf < 8) {
        fields[nf] = tok;
        nf++;
        tok = strtok(NULL, ";");
    }
    if (nf != 8) {
        return "empty or missing field";
    }

    long id;
    if (!parse_whole(fields[0], &id) || id < MIN_ID || id > MAX_ID) {
        return "bad ID";
    }
    trim_spaces(fields[1]);
    if (fields[1][0] == '\0' || strlen(fields[1]) >= NAME_LEN) {
        return "bad name";
    }
    long fl;
    if (!parse_whole(fields[2], &fl) || fl < 0 || fl > 255) {
        return "bad flags";
    }
    for (int j = 0; j < NUM_ASSIGNMENTS; j++) {
        float v;
        if (!parse_real(fields[3 + j], &v)) {
            return "score is not a number";
        }
        if (fabs((double)v - (double)NOT_SUBMITTED) < 0.001) {
            v = NOT_SUBMITTED;
        } else if (!is_valid_score(v)) {
            return "score out of range";
        }
        scores_out[j] = v;
    }

    *id_out = (int)id;
    *flags_out = (unsigned char)fl;
    copy_name(name_out, fields[1]);
    return NULL;
}

/*
 * load_data
 *   Reads the data file line by line. Bad lines are skipped with a warning.
 *   Returns: number of students loaded, or -1 if the file cannot be opened
 */
int load_data(const char *path, char names[][NAME_LEN], int ids[],
              float scores[][NUM_ASSIGNMENTS],
              unsigned char flags[], int *count)
{
    FILE *fp = fopen(path, "r");             /* "r" = read only */
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open %s: %s\n", path, strerror(errno));
        return -1;
    }

    char line[LINE_LEN];
    int lineno = 0;
    int loaded = 0;
    int prev_id = 0;
    *count = 0;

    while (fgets(line, sizeof line, fp) != NULL) {
        lineno++;
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] != '\n' && !feof(fp)) {
            fprintf(stderr, "Warning: line %d skipped (line too long)\n",
                    lineno);
            int ch;
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                /* throw away the rest of the long line */
            }
            continue;
        }
        trim_newline(line);
        char *p = line;
        while (isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0' || *p == '#') {
            continue;                        /* blank line or comment */
        }
        if (*count >= MAX_STUDENTS) {
            fprintf(stderr, "Warning: line %d: more than %d students, "
                    "ignoring the rest of the file\n", lineno, MAX_STUDENTS);
            break;
        }

        char name[NAME_LEN];
        int id = 0;
        unsigned char fl = 0;
        float row[NUM_ASSIGNMENTS];
        const char *why = parse_line(p, name, &id, &fl, row);
        if (why != NULL) {
            fprintf(stderr, "Warning: line %d skipped (%s)\n", lineno, why);
            continue;
        }
        if (id <= prev_id) {
            fprintf(stderr, "Warning: line %d skipped (ID not ascending)\n",
                    lineno);
            continue;
        }
        bool dup = false;
        for (int i = 0; i < *count; i++) {
            if (names_equal_ci(names[i], name)) {
                dup = true;
                break;
            }
        }
        if (dup) {
            fprintf(stderr, "Warning: line %d skipped (duplicate name)\n",
                    lineno);
            continue;
        }

        copy_name(names[*count], name);
        ids[*count] = id;
        flags[*count] = fl;
        for (int j = 0; j < NUM_ASSIGNMENTS; j++) {
            scores[*count][j] = row[j];
        }
        (*count)++;
        prev_id = id;
        loaded++;
    }
    fclose(fp);                              /* the only exit after fopen */
    return loaded;
}

/* ========================================================================== */
/*  Milestone 8: diagnostics                                                  */
/* ========================================================================== */

/*
 * print_diagnostics
 *   Shows addresses, array layout, two ways of walking an array, a recursion
 *   check and a scope (shadowing) demo.
 */
void print_diagnostics(const int ids[], float scores[][NUM_ASSIGNMENTS],
                       const int *count)
{
    printf("--- Memory addresses ---\n");
    printf("count        @ %p\n", (const void *)count);
    printf("&ids[0]      @ %p\n", (const void *)&ids[0]);
    printf("&ids[1]      @ %p\n", (const void *)&ids[1]);
    printf("&scores[0][0]@ %p\n", (const void *)&scores[0][0]);
    printf("&scores[1][0]@ %p\n", (const void *)&scores[1][0]);

    /* Casting to char * makes pointer subtraction count BYTES. */
    ptrdiff_t row_bytes = (const char *)&scores[1][0]
                        - (const char *)&scores[0][0];
    size_t expected = NUM_ASSIGNMENTS * sizeof(float);
    printf("Distance between score rows: %td bytes (expected %zu): %s\n",
           row_bytes, expected,
           ((size_t)row_bytes == expected) ? "MATCH" : "MISMATCH");
    ptrdiff_t id_bytes = (const char *)&ids[1] - (const char *)&ids[0];
    printf("Distance between ids:        %td bytes (sizeof(int) = %zu)\n",
           id_bytes, sizeof(int));

    if (*count > 0) {
        printf("--- First student's row, two ways ---\n");
        const float *row = scores[0];
        float sum_index = 0.0f;
        float sum_ptr = 0.0f;
        for (int i = 0; i < NUM_ASSIGNMENTS; i++) {
            if (row[i] == NOT_SUBMITTED) {
                continue;
            }
            sum_index += row[i];             /* array indexing */
        }
        const float *p = row;
        for (int i = 0; i < NUM_ASSIGNMENTS; i++) {
            if (*(p + i) != NOT_SUBMITTED) {
                sum_ptr += *(p + i);         /* pointer arithmetic */
            }
        }
        printf("Sum with row[i]:   %.2f\n", sum_index);
        printf("Sum with *(p + i): %.2f  -> %s\n", sum_ptr,
               (fabs((double)sum_index - (double)sum_ptr) < 0.001)
               ? "same result" : "DIFFERENT");

        printf("--- Recursive vs loop sums ---\n");
        int bad = 0;
        for (int s = 0; s < *count; s++) {
            float loop_sum = 0.0f;
            for (int j = 0; j < NUM_ASSIGNMENTS; j++) {
                if (scores[s][j] != NOT_SUBMITTED) {
                    loop_sum += scores[s][j];
                }
            }
            float rec_sum = sum_scores_recursive(scores[s], NUM_ASSIGNMENTS, 0);
            if (fabs((double)loop_sum - (double)rec_sum) > 0.001) {
                printf("Student %d: loop sum %.2f but recursive sum %.2f\n",
                       ids[s], loop_sum, rec_sum);
                bad++;
            }
        }
        if (bad == 0) {
            printf("All recursive sums agree with the loop sums.\n");
        }
    } else {
        printf("(no students: row walks skipped)\n");
    }

    printf("--- Scope demo ---\n");
    int x = 10;                              /* outer x */
    {
        int x = 20;   /* this x SHADOWS the outer one inside the braces */
        printf("inner x = %d\n", x);
    }                 /* inner x ends here; the outer x is visible again */
    printf("outer x = %d\n", x);

    printf("Bonus, recursion: ");
    print_reversed("GradeBook");
    printf("\n");
}

/* ========================================================================== */
/*  Menu handlers                                                             */
/* ========================================================================== */

/* menu_add: option 1. */
void menu_add(char names[][NAME_LEN], int ids[],
              float scores[][NUM_ASSIGNMENTS], unsigned char flags[],
              int *count)
{
    if (add_student(names, ids, scores, flags, count)) {
        char msg[64];
        snprintf(msg, sizeof msg, "ADD id=%d", ids[*count - 1]);
        write_log(msg);
    }
}

/* menu_record: option 2. */
void menu_record(const int ids[], float scores[][NUM_ASSIGNMENTS],
                 unsigned char flags[], int count)
{
    int id = 0;
    int assignment = 1;
    float value = 0.0f;

    if (count == 0) {
        printf("No students yet. Add one first.\n");
        return;
    }
    if (!read_int("Student ID (1000-9999): ", &id, MIN_ID, MAX_ID)) {
        return;
    }
    int idx = find_active_student(ids, flags, count, id);
    if (idx < 0) {
        fprintf(stderr, "Error: student %d not found.\n", id);
        return;
    }
    if (!read_int("Assignment (1-5): ", &assignment, 1, NUM_ASSIGNMENTS)) {
        return;
    }
    if (!read_float("Score (0-100): ", &value, 0.0f, 100.0f)) {
        return;
    }
    if (!record_score(scores, idx, assignment - 1, value)) {
        fprintf(stderr, "Error: could not record the score.\n");
        return;
    }
    float avg, min, max, sd;
    int graded = compute_stats(scores[idx], NUM_ASSIGNMENTS,
                               &avg, &min, &max, &sd);
    update_flags(&flags[idx], avg, graded);
    char msg[80];
    snprintf(msg, sizeof msg, "SCORE id=%d a=%d v=%.2f", id, assignment, value);
    write_log(msg);
    printf("Recorded.\n");
}

/* menu_report: option 4. */
void menu_report(char names[][NAME_LEN], const int ids[],
                 float scores[][NUM_ASSIGNMENTS],
                 const unsigned char flags[], int count)
{
    int id = 0;
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }
    if (!read_int("Student ID (1000-9999): ", &id, MIN_ID, MAX_ID)) {
        return;
    }
    int idx = find_active_student(ids, flags, count, id);
    if (idx < 0) {
        fprintf(stderr, "Error: student %d not found.\n", id);
        return;
    }
    print_student_report(names, ids, scores, flags, idx);
}

/* menu_save: option 8 (also used by option 0). */
bool menu_save(char names[][NAME_LEN], const int ids[],
               float scores[][NUM_ASSIGNMENTS],
               const unsigned char flags[], int count)
{
    if (save_data(DATA_FILE, names, ids, scores, flags, count)) {
        write_log("SAVE ok");
        printf("Saved %d student(s).\n", count);
        return true;
    }
    write_log("SAVE failed");
    return false;
}
