#!/usr/bin/env bash
# =============================================================================
# check.sh - automatic checker for the GradeBook C capstone
#
# Usage:   ./check.sh [source.c] [milestone 0-8]
# Examples:
#   ./check.sh                 # checks grade.c against ALL milestones
#   ./check.sh grade.c 1       # only milestones 0 and 1 (use while building)
#
# What it does:
#   1. Static checks  : forbidden functions, required prototypes, structure
#   2. Strict build   : gcc -std=c11 -Wall -Wextra -Wpedantic -Werror
#   3. Sanitizer build: AddressSanitizer + UndefinedBehaviorSanitizer
#   4. Runtime tests  : scripted input (bad input, EOF, long lines, files...)
#
# Tests run in a temporary directory, so your real gradebook.txt is untouched.
# FAIL = must fix.   WARN = check by hand (your output wording may differ).
# =============================================================================

SRC="${1:-grade.c}"
MAXM="${2:-8}"

if [ ! -f "$SRC" ]; then echo "File not found: $SRC"; exit 2; fi
if ! [[ "$MAXM" =~ ^[0-8]$ ]]; then echo "Milestone must be 0-8"; exit 2; fi
command -v gcc >/dev/null || { echo "gcc is not installed"; exit 2; }

SRC_ABS="$(cd "$(dirname "$SRC")" && pwd)/$(basename "$SRC")"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

if [ -t 1 ]; then R=$'\e[31m'; G=$'\e[32m'; Y=$'\e[33m'; B=$'\e[1m'; N=$'\e[0m'; else R=; G=; Y=; B=; N=; fi
PASS=0; FAILS=0; WARNS=0
pass() { PASS=$((PASS+1));   echo "  ${G}PASS${N} $*"; }
fail() { FAILS=$((FAILS+1)); echo "  ${R}FAIL${N} $*"; }
warn() { WARNS=$((WARNS+1)); echo "  ${Y}WARN${N} $*"; }
head_() { echo; echo "${B}== $* ==${N}"; }

# ------------------------------------------------------------------ helpers
# Source with comments and string literals removed (for honest grep checks)
CLEAN="$WORK/clean.c"
sed -e 's://.*$::' "$SRC_ABS" | perl -0pe 's{/\*.*?\*/}{}gs; s{"(?:\\.|[^"\\])*"}{""}g' > "$CLEAN"

has()   { grep -Eq "$1" "$CLEAN"; }
hasraw() { grep -Eq "$1" "$SRC_ABS"; }   # keeps string literals
first_line() { grep -nE "$1" "$CLEAN" | head -1 | cut -d: -f1; }

# Extract body of a function definition by name (needs closing brace in col 0)
func_body() {
  awk -v n="$1" '
    $0 ~ "^[A-Za-z_].*[ *]" n "[ ]*\\(" && $0 !~ /;[ ]*$/ { on=1 }
    on { print }
    on && /^}/ { exit }' "$CLEAN"
}

# Run the sanitizer binary with given input text. Sets OUT ERR RC
run_in() {   # $1 = input (printf %b format), $2 = optional cwd
  local dir="${2:-$WORK/run}"
  mkdir -p "$dir"
  printf '%b' "$1" > "$WORK/in.txt"
  ( cd "$dir" && ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 \
      timeout 5 "$WORK/grade_san" < "$WORK/in.txt" > "$WORK/out.txt" 2> "$WORK/err.txt" )
  RC=$?
  OUT="$(cat "$WORK/out.txt")"; ERR="$(cat "$WORK/err.txt")"
}
san_clean() { ! grep -Eq "AddressSanitizer|runtime error|LeakSanitizer|SUMMARY: " "$WORK/err.txt"; }

# Generic "did not crash / hang / trip sanitizer" verdict
ok_run() {   # $1 = description
  if [ "$RC" -eq 124 ]; then fail "$1 : TIMEOUT (infinite loop?)"; return 1; fi
  if ! san_clean;        then fail "$1 : sanitizer error (see: head $WORK/err.txt)"; echo "$ERR" | head -8 | sed 's/^/        /'; return 1; fi
  if [ "$RC" -ge 128 ];  then fail "$1 : crashed (exit $RC)"; return 1; fi
  pass "$1"; return 0
}
out_has()  { echo "$OUT" | grep -Eiq "$1"; }
all_has()  { printf '%s\n%s' "$OUT" "$ERR" | grep -Eiq "$1"; }

# ======================================================== 1. STATIC CHECKS
head_ "1. Static checks"

for f in gets strcpy strcat sprintf; do
  if has "\\b$f[ ]*\\("; then fail "forbidden function used: $f()"; else pass "no $f()"; fi
done
if grep -Eq 'scanf[ ]*\([ ]*"[^"]*%s' "$SRC_ABS"; then fail 'scanf("%s") is forbidden'; else pass 'no scanf("%s")'; fi
if has '\bstruct\b'; then fail "struct is not allowed in this project"; else pass "no struct"; fi
if has '\b(malloc|calloc|realloc|free)[ ]*\('; then fail "malloc/free not allowed in this project"; else pass "no dynamic memory"; fi

# Heuristic for global variables: declaration at column 0, no '(' and not const
if grep -Eq '^(static[ ]+)?(unsigned[ ]+)?(int|float|double|char|long|short|bool|size_t)[ ]+[^(]*(=[^;]*)?;[ ]*$' "$CLEAN" \
   && grep -E '^(static[ ]+)?(unsigned[ ]+)?(int|float|double|char|long|short|bool|size_t)[ ]+[^(]*(=[^;]*)?;[ ]*$' "$CLEAN" | grep -vq 'const'; then
  warn "possible global variable at file scope (only #define / const allowed)"
else pass "no global variables detected"; fi

grep -Eq 'for[ ]*\(.*\)[ ]*;|while[ ]*\(.*\)[ ]*;[ ]*$' "$CLEAN" && warn "a loop ends with ';' (empty body) - is that intended?"

MAIN_LINE="$(first_line '\bint[ ]+main[ ]*\(')"
if [ -z "$MAIN_LINE" ]; then fail "no main() found"; MAIN_LINE=999999; else pass "main() found"; fi

# required function names per milestone
declare -A REQ
REQ[1]="read_line read_int read_float trim_newline"
REQ[2]="add_student next_student_id find_index_by_id record_score swap_int list_students"
REQ[3]="compute_stats round_to_places is_valid_score clamp_score"
REQ[4]="letter_grade print_comment update_flags"
REQ[5]="sum_scores_recursive binary_search_id"
REQ[6]="curve_none curve_plus5 curve_sqrt apply_curve cmp_asc cmp_desc sort_order"
REQ[7]="save_data load_data write_log"
REQ[8]="print_diagnostics"

for m in 1 2 3 4 5 6 7 8; do
  [ "$m" -le "$MAXM" ] || continue
  for fn in ${REQ[$m]}; do
    n=$(grep -cE "\\b$fn[ ]*\\(" "$CLEAN")
    l=$(first_line "\\b$fn[ ]*\\(")
    case "$fn" in is_valid_score|clamp_score) need=1;; *) need=2;; esac
    if [ "$n" -lt "$need" ]; then fail "M$m: function $fn missing (or no prototype above main)"
    elif [ -n "$l" ] && [ "$l" -gt "$MAIN_LINE" ]; then fail "M$m: $fn first appears after main() - add a prototype above main"
    else pass "M$m: $fn present"; fi
  done
done

# milestone-specific structure checks
if [ "$MAXM" -ge 1 ]; then
  has '\bswitch[ ]*\(' && has '\bdefault[ ]*:' && pass "M1: switch with default" || fail "M1: need switch with a default: branch"
  has '\bwhile[ ]*\(' && pass "M1: while loop present" || fail "M1: no while loop"
  has '\bfgets[ ]*\(' && pass "M1: fgets used" || fail "M1: fgets not used"
  has '\b(strtol|strtof|sscanf)[ ]*\(' && pass "M1: strtol/strtof/sscanf parsing" || fail "M1: no strtol/strtof/sscanf parsing"
fi
if [ "$MAXM" -ge 2 ]; then
  has '\bstatic[ ]+int\b' && pass "M2: static local variable" || fail "M2: need a 'static int' counter in next_student_id"
  has '\bbreak[ ]*;' && has '\bcontinue[ ]*;' && pass "M2: break and continue used" || warn "M2: break/continue not both found"
  has '\b(strncpy|snprintf)[ ]*\(' && pass "M2: bounded copy used" || fail "M2: use strncpy+'\\0' or snprintf for names"
  has '\(\*[A-Za-z_]+\)[ ]*(\+\+|\+=)' && pass "M2: (*count)++ style update" || warn "M2: no '(*count)++' found - is count updated through the pointer?"
fi
if [ "$MAXM" -ge 3 ]; then
  has '\bsqrt[ ]*\(' && has '\bpow[ ]*\(' && has '\bround[ ]*\(' && pass "M3: sqrt, pow, round" || fail "M3: need sqrt, pow and round"
  has '\b(fabs|ceil|floor)[ ]*\(' && pass "M3: fabs/ceil/floor" || fail "M3: use one of fabs/ceil/floor"
  has '\bstatic[ ]+inline\b' && pass "M3: static inline" || fail "M3: helpers must be 'static inline'"
  has '\(int\)' && pass "M3: explicit (int) cast" || warn "M3: no (int) cast found"
  c1=$(grep -cE '\bis_valid_score[ ]*\(' "$CLEAN"); c2=$(grep -cE '\bclamp_score[ ]*\(' "$CLEAN")
  [ $((c1+c2)) -ge 5 ] && pass "M3: inline helpers used in several places" || warn "M3: inline helpers need >= 3 call sites (found $((c1+c2-2)))"
fi
if [ "$MAXM" -ge 4 ]; then
  has '<<' && pass "M4: << used" || fail "M4: use << in at least one flag definition"
  has '&=[ ]*\(?[a-z ]*~|&=[ ]*~' && pass "M4: flag clear with &= ~" || warn "M4: clearing a flag with '&= ~FLAG' not found"
  has '\|=' && pass "M4: flag set with |=" || fail "M4: set flags with |="
  has '\?[^:]*:' && pass "M4: ternary operator" || fail "M4: use the ternary operator in the report"
  has "'A'[ ]*\\+|\\+[ ]*'A'|- *'A'" && pass "M4: char arithmetic" || warn "M4: no char arithmetic like 'A' + i found"
  has 'unsigned char' && pass "M4: unsigned char flags" || fail "M4: flags must be unsigned char"
fi
if [ "$MAXM" -ge 5 ]; then
  for fn in sum_scores_recursive binary_search_id; do
    body="$(func_body "$fn")"
    if [ -z "$body" ]; then warn "M5: could not read body of $fn (closing } must be in column 0)"
    elif echo "$body" | grep -Eq '\b(for|while|do)\b'; then fail "M5: $fn contains a loop - it must be recursive"
    elif [ "$(echo "$body" | grep -cE "\\b$fn[ ]*\\(")" -lt 2 ]; then fail "M5: $fn does not call itself"
    else pass "M5: $fn is recursive without loops"; fi
  done
  has 'low[ ]*\+[ ]*\(.*high[ ]*-[ ]*low' && pass "M5: overflow-safe midpoint" || warn "M5: midpoint should be low + (high - low) / 2"
fi
if [ "$MAXM" -ge 6 ]; then
  has 'float[ ]*\(\*[ ]*[A-Za-z_]+[ ]*\)[ ]*\([ ]*float' && pass "M6: float function-pointer parameter/variable" || fail "M6: no 'float (*curve)(float)' found"
  has 'int[ ]*\(\*[ ]*[A-Za-z_]+[ ]*\)[ ]*\([ ]*float' && pass "M6: comparator function pointer" || fail "M6: no 'int (*cmp)(float, float)' found"
  has '\(float\)' && pass "M6: int->float key conversion" || warn "M6: no (float) cast found for ID keys"
  has '\bswap_int[ ]*\(&' && pass "M6: swap_int called with addresses" || warn "M6: sort_order should call swap_int(&a, &b)"
fi
if [ "$MAXM" -ge 7 ]; then
  hasraw '"r"' && hasraw '"w"' && hasraw '"a"' && pass "M7: modes r, w, a used" || fail "M7: need fopen modes \"r\", \"w\" and \"a\""
  nopen=$(grep -cE '\bfopen[ ]*\(' "$CLEAN"); nclose=$(grep -cE '\bfclose[ ]*\(' "$CLEAN")
  [ "$nclose" -ge "$nopen" ] && pass "M7: fclose calls ($nclose) >= fopen calls ($nopen)" || warn "M7: $nopen fopen but only $nclose fclose - check EVERY return path"
  nlog=$(grep -cE '\bwrite_log[ ]*\(' "$CLEAN")
  [ "$nlog" -ge 6 ] && pass "M7: write_log used in several places" || warn "M7: write_log should be called from >= 4 places (found $((nlog-2)))"
  has '\b(strtok|sscanf)[ ]*\(' && pass "M7: strtok/sscanf parsing" || fail "M7: parse lines with strtok or sscanf"
fi
if [ "$MAXM" -ge 8 ]; then
  hasraw '%p' && has '\((const[ ]+)?void[ ]*\*\)' && pass "M8: %p with (void *) cast" || fail "M8: print addresses with %p and cast to (void *)"
  has 'sizeof' && pass "M8: sizeof used" || fail "M8: use sizeof(float) in the distance check"
  has '\(const[ ]+char[ ]*\*\)|\(char[ ]*\*\)' && pass "M8: char* cast for byte distance" || warn "M8: cast to char * to compute byte distance"
fi

# ======================================================== 2. STRICT BUILD
head_ "2. Strict build (-Wall -Wextra -Wpedantic -Werror)"
if gcc -std=c11 -Wall -Wextra -Wpedantic -Werror "$SRC_ABS" -o "$WORK/grade" -lm 2> "$WORK/build.txt"; then
  pass "compiles with zero warnings"
else
  fail "build failed - first errors:"; head -15 "$WORK/build.txt" | sed 's/^/        /'
  echo; echo "${R}Fix the build first; runtime tests skipped.${N}"
  echo; echo "${B}Result: $PASS passed, $FAILS failed, $WARNS warnings${N}"; exit 1
fi

# ======================================================== 3. SANITIZER BUILD
head_ "3. Sanitizer build (address + undefined)"
if gcc -std=c11 -g -fsanitize=address,undefined -fno-omit-frame-pointer "$SRC_ABS" -o "$WORK/grade_san" -lm 2> "$WORK/build2.txt"; then
  pass "sanitizer build OK"
else
  fail "sanitizer build failed (is libasan installed?)"; head -8 "$WORK/build2.txt" | sed 's/^/        /'
  echo "${B}Result: $PASS passed, $FAILS failed, $WARNS warnings${N}"; exit 1
fi

# ======================================================== 4. RUNTIME TESTS
head_ "4. Runtime tests"

echo "-- Milestone 0"
run_in ""
ok_run "M0: starts and exits on EOF"
[ "$RC" -eq 0 ] && pass "M0: exit status 0 on EOF" || warn "M0: exit status was $RC on EOF (expected 0 for graceful exit)"
out_has "gradebook" && pass "M0: banner printed" || warn "M0: banner with 'GradeBook' not found on stdout"
[ -f "$WORK/run/gradebook.txt" ] && pass "M0/M7: data file created on first run" || { [ "$MAXM" -ge 7 ] && fail "M7: gradebook.txt not created on first run" || true; }

if [ "$MAXM" -ge 1 ]; then
echo "-- Milestone 1 (menu and input)"
rm -rf "$WORK/run"
run_in "0\n";                         ok_run "M1: option 0 exits"
run_in "42\n0\n";                     ok_run "M1: invalid menu number 42";   all_has "invalid|range|unknown|again" && pass "M1: error message for 42" || warn "M1: no visible message for 42"
run_in "abc\n12abc\n\n   \n-5\n0\n";  ok_run "M1: garbage input (abc, 12abc, empty, spaces, -5)"
all_has "invalid|range|again" && pass "M1: re-prompts on bad input" || warn "M1: no re-prompt message seen"
run_in "99999999999999999999\n0\n";   ok_run "M1: huge number"
run_in "nan\n0\n";                    ok_run "M1: 'nan' as menu input"
LONG="$(head -c 600 /dev/zero | tr '\0' 'x')"
run_in "${LONG}\n0\n";                ok_run "M1: 600-char line then 0"
[ "$RC" -eq 0 ] && pass "M1: leftover chars of long line did not break next prompt" || warn "M1: exit $RC after long line (leftover input leaking?)"
run_in "1";                           ok_run "M1: EOF without newline"
run_in "1\n";                         ok_run "M1: EOF in the middle of a prompt"
fi

if [ "$MAXM" -ge 2 ]; then
echo "-- Milestone 2 (students)"
rm -rf "$WORK/run"
run_in "1\nAda Lovelace\n3\n0\n";     ok_run "M2: add and list"
out_has "1001" && pass "M2: first ID is 1001" || fail "M2: ID 1001 not shown"
out_has "Ada Lovelace" && pass "M2: name listed" || fail "M2: name not listed"
rm -rf "$WORK/run"
run_in "1\nAda Lovelace\n1\nada lovelace\n1\n  ADA LOVELACE \n0\n"; ok_run "M2: duplicate names"
n=$(printf '%s\n%s' "$OUT" "$ERR" | grep -Eic "exist|duplicate|already")
[ "$n" -ge 2 ] && pass "M2: duplicates rejected (case and spaces)" || fail "M2: expected 2 duplicate rejections, saw $n"
rm -rf "$WORK/run"
run_in "1\n\n1\n   \n1\nBad;Name\n0\n"; ok_run "M2: empty / spaces / ';' names"
n=$(printf '%s\n%s' "$OUT" "$ERR" | grep -Eic "error|invalid|empty|not allowed|cannot|reserved")
[ "$n" -ge 3 ] && pass "M2: 3 bad names rejected" || fail "M2: expected 3 rejections, saw $n"
rm -rf "$WORK/run"
run_in "1\n${LONG}\n3\n0\n";          ok_run "M2: 600-char name"
rm -rf "$WORK/run"
run_in "3\n0\n";                      ok_run "M2: list on empty class"
out_has "nan|garbage|-1\.0" && fail "M2: strange output on empty class" || pass "M2: empty list output is clean"
rm -rf "$WORK/run"
INP=""; for i in $(seq 1 31); do INP="${INP}1\nStudent$i\n"; done
run_in "${INP}3\n0\n";                ok_run "M2: 31 adds (class holds 30)"
all_has "full|maximum|no more|cannot|limit" && pass "M2: 'class full' message" || warn "M2: no 'full' message seen on 31st add"
out_has "Student31" && fail "M2: 31st student was stored (overflow!)" || pass "M2: 31st student rejected"
fi

if [ "$MAXM" -ge 3 ]; then
echo "-- Milestone 3-4 (stats, grades)"
rm -rf "$WORK/run"
ADA="1\nAda Lovelace\n2\n1001\n1\n95.5\n2\n1001\n2\n88\n"
run_in "${ADA}4\n1001\n0\n";          ok_run "M3: report with 2 scores"
out_has "91\.75" && pass "M3: average 91.75" || fail "M3: average 91.75 not found"
out_has "88\.00" && out_has "95\.50" && pass "M3: min 88.00 and max 95.50" || fail "M3: min/max not printed as 88.00/95.50"
out_has "3\.75" && pass "M3: stddev 3.75" || fail "M3: standard deviation 3.75 not found"
rm -rf "$WORK/run"
run_in "1\nZero Student\n4\n1001\n5\n0\n"; ok_run "M3: student with zero scores"
out_has "\bnan\b|\binf\b|-nan" && fail "M3: nan/inf printed for no-score student" || pass "M3: no nan/inf for zero scores"
rm -rf "$WORK/run"
run_in "1\nOne\n2\n1001\n1\n70\n4\n1001\n0\n"; ok_run "M3: single score"
out_has "0\.00" && pass "M3: stddev 0.00 shown for one score" || warn "M3: stddev 0.00 not seen for a single score"
rm -rf "$WORK/run"
run_in "2\n1001\n1\n50\n0\n";         ok_run "M3: record score for unknown ID"
rm -rf "$WORK/run"
run_in "1\nA\n2\n1001\n1\n130\n-4\nabc\n101\n100\n4\n1001\n0\n"; ok_run "M3: out-of-range scores"
out_has "100\.00" && pass "M3: valid 100 accepted after bad ones" || warn "M3: 100.00 not found after retries"
if [ "$MAXM" -ge 4 ]; then
  rm -rf "$WORK/run"
  run_in "1\nTop\n2\n1001\n1\n95\n2\n1001\n2\n95\n2\n1001\n3\n95\n2\n1001\n4\n95\n2\n1001\n5\n95\n4\n1001\n0\n"; ok_run "M4: all 5 graded at 95"
  out_has "honors" && pass "M4: HONORS shown for full 95 average" || fail "M4: HONORS not shown"
  out_has "grade:?[ ]*A" && pass "M4: letter A" || warn "M4: 'Grade: A' not found"
  rm -rf "$WORK/run"
  run_in "1\nLow\n2\n1001\n1\n40\n4\n1001\n0\n"; ok_run "M4: failing student"
  out_has "at.?risk" && pass "M4: AT_RISK shown" || fail "M4: AT_RISK not shown for 40 average"
  out_has "grade:?[ ]*F" && pass "M4: letter F" || warn "M4: 'Grade: F' not found"
  rm -rf "$WORK/run"
  run_in "1\nB\n2\n1001\n1\n89.99\n4\n1001\n0\n"; ok_run "M4: 89.99 boundary"
  out_has "grade:?[ ]*B" && pass "M4: 89.99 -> B" || fail "M4: 89.99 should be B"
  rm -rf "$WORK/run"
  run_in "1\nD\n2\n1001\n1\n60\n4\n1001\n0\n"
  out_has "grade:?[ ]*D" && pass "M4: 60 -> D" || fail "M4: 60 should be D"
fi
fi

if [ "$MAXM" -ge 5 ]; then
echo "-- Milestone 5 (binary search through the menu)"
rm -rf "$WORK/run"
run_in "1\nA\n1\nB\n1\nC\n2\n1003\n1\n80\n2\n1001\n1\n60\n2\n1002\n1\n70\n4\n1003\n4\n1001\n4\n1002\n0\n"
ok_run "M5: find first, middle and last ID"
[ "$(echo "$OUT" | grep -c 'ID:[ ]*100[123]')" -ge 3 ] && pass "M5: reports found for 1001, 1002, 1003" || warn "M5: could not see 3 reports (check 'ID: 100x' wording)"
run_in "4\n1500\n4\n999\n0\n";        ok_run "M5: unknown IDs on empty/small class"
fi

if [ "$MAXM" -ge 6 ]; then
echo "-- Milestone 6 (curve and sort)"
rm -rf "$WORK/run"
SETUP="1\nA\n1\nB\n2\n1001\n1\n98\n2\n1002\n1\n49\n"
run_in "${SETUP}7\n2\ny\n4\n1001\n4\n1002\n0\n"; ok_run "M6: +5 curve"
out_has "100\.00" && pass "M6: 98 + 5 clamped to 100" || fail "M6: +5 curve did not clamp 98 to 100.00"
out_has "54\.00" && pass "M6: 49 + 5 = 54" || fail "M6: expected 54.00 after +5 on 49"
rm -rf "$WORK/run"
run_in "${SETUP}7\n3\ny\n4\n1002\n0\n"; ok_run "M6: sqrt curve"
out_has "70\.00" && pass "M6: sqrt curve 49 -> 70" || fail "M6: sqrt curve should turn 49 into 70.00"
rm -rf "$WORK/run"
run_in "${SETUP}7\n2\nn\n4\n1002\n0\n"; ok_run "M6: curve answered 'n'"
out_has "49\.00" && pass "M6: 'n' leaves scores unchanged" || fail "M6: scores changed after answering n"
rm -rf "$WORK/run"
run_in "1\nUnscored\n7\n3\ny\n4\n1001\n0\n"; ok_run "M6: curve on student with no scores"
out_has "\bnan\b|-nan" && fail "M6: NOT_SUBMITTED got curved (nan)" || pass "M6: sentinel not curved"
rm -rf "$WORK/run"
run_in "${SETUP}6\n1\n2\n6\n2\n1\n0\n"; ok_run "M6: sort by average desc / ID asc"
rm -rf "$WORK/run"
run_in "6\n1\n1\n0\n";                ok_run "M6: sort on empty class"
fi

if [ "$MAXM" -ge 7 ]; then
echo "-- Milestone 7 (files)"
D="$WORK/files"; rm -rf "$D"; mkdir -p "$D"
run_in "1\nAda Lovelace\n2\n1001\n1\n95.5\n2\n1001\n4\n92.25\n8\n0\n" "$D"; ok_run "M7: add, score, save, exit"
if [ -f "$D/gradebook.txt" ]; then
  head -1 "$D/gradebook.txt" | grep -q '^# GRADEBOOK v1' && pass "M7: header line written" || fail "M7: first line must be '# GRADEBOOK v1'"
  grep -Eq '^1001;Ada Lovelace;[0-9]+;95\.50;-1\.00;-1\.00;92\.25;-1\.00$' "$D/gradebook.txt" && pass "M7: record format correct" || { fail "M7: record line wrong. File contains:"; sed 's/^/        /' "$D/gradebook.txt"; }
else fail "M7: gradebook.txt not written"; fi
[ -f "$D/audit.log" ] && pass "M7: audit.log created" || fail "M7: audit.log missing"
run_in "3\n0\n" "$D"; ok_run "M7: reload"
out_has "Ada Lovelace" && pass "M7: student restored after restart" || fail "M7: student missing after restart"
run_in "1\nBob Stone\n0\n" "$D"
grep -Eq '^1002;Bob Stone' "$D/gradebook.txt" 2>/dev/null && pass "M7: new ID continues at 1002 after load (seeded static counter)" || { run_in "8\n0\n" "$D"; grep -Eq '^1002;Bob Stone' "$D/gradebook.txt" && pass "M7: new ID continues at 1002 after load" || fail "M7: after loading 1001 the next ID must be 1002 (seed next_student_id)"; }
L1=$(wc -l < "$D/audit.log"); run_in "1\nCarl\n2\n1001\n3\n50\n8\n0\n" "$D"; L2=$(wc -l < "$D/audit.log")
[ "$L2" -gt "$L1" ] && pass "M7: log is appended across runs" || fail "M7: audit.log was not appended"

echo "   corrupt files (must warn and continue, never crash):"
corrupt() {  # $1 name, $2 content
  rm -rf "$WORK/c"; mkdir -p "$WORK/c"; printf '%b' "$2" > "$WORK/c/gradebook.txt"
  run_in "3\n0\n" "$WORK/c"; ok_run "M7: $1"
}
corrupt "missing fields"       "# GRADEBOOK v1\n1001;Ada;0;90.00\n1002;Bob;0;1.00;2.00;3.00;4.00;5.00\n"
corrupt "extra ';'"            "# GRADEBOOK v1\n1001;Ada;0;90;1;2;3;4;5;6\n;;;;;;;\n"
corrupt "non-numeric score"    "# GRADEBOOK v1\n1001;Ada;0;abc;-1;-1;-1;-1\n"
corrupt "score out of range"   "# GRADEBOOK v1\n1001;Ada;0;150;-1;-1;-1;-1\n"
corrupt "ID out of order"      "# GRADEBOOK v1\n1005;Eve;0;-1;-1;-1;-1;-1\n1002;Bob;0;-1;-1;-1;-1;-1\n"
corrupt "empty name"           "# GRADEBOOK v1\n1001;;0;-1;-1;-1;-1;-1\n"
corrupt "blank and # lines"    "# GRADEBOOK v1\n\n# note\n\n1001;Ada;0;-1;-1;-1;-1;-1\n\n"
corrupt "no header, binary junk" "\\x01\\x02\\xff\\xfe;;\\n\\x00junk\\n"
corrupt "empty file"           ""
corrupt "very long line"       "# GRADEBOOK v1\n$(head -c 3000 /dev/zero | tr '\0' 'z')\n1001;Ada;0;-1;-1;-1;-1;-1\n"
all_has "line[ ]*[0-9]+|warn" && pass "M7: warnings mention a line number" || warn "M7: corrupt-file warnings with 'line N' not detected"
corrupt "line without trailing newline" "# GRADEBOOK v1\n1001;Ada;0;-1;-1;-1;-1;-1"
out_has "Ada" && pass "M7: last line without newline still loaded" || warn "M7: last line without trailing newline was not loaded"
BIG="# GRADEBOOK v1\n"; for i in $(seq 1 45); do BIG="${BIG}$((1000+i));S$i;0;-1;-1;-1;-1;-1\n"; done
corrupt "45 lines (max is 30)" "$BIG"
[ "$(echo "$OUT" | grep -c 'S[0-9]')" -le 30 ] && pass "M7: never more than 30 students loaded" || fail "M7: more than 30 students loaded!"
if [ "$(id -u)" -ne 0 ]; then
  rm -rf "$WORK/ro"; mkdir -p "$WORK/ro"; printf '# GRADEBOOK v1\n' > "$WORK/ro/gradebook.txt"; chmod 444 "$WORK/ro/gradebook.txt"
  run_in "1\nAda\n8\n0\n" "$WORK/ro"; ok_run "M7: read-only data file (save must fail gracefully)"
  all_has "error|fail|cannot|permission|could not|unable" && pass "M7: user told that save failed" || fail "M7: no error shown when saving to a read-only file"
  chmod 644 "$WORK/ro/gradebook.txt"
else warn "M7: running as root - read-only file test skipped"; fi
fi

if [ "$MAXM" -ge 8 ]; then
echo "-- Milestone 8 (diagnostics)"
rm -rf "$WORK/run"
run_in "9\n0\n";                      ok_run "M8: diagnostics on empty class"
out_has "0x[0-9a-f]+" && pass "M8: addresses printed" || fail "M8: no 0x... addresses in output"
rm -rf "$WORK/run"
run_in "1\nA\n2\n1001\n1\n90\n2\n1001\n2\n80\n9\n0\n"; ok_run "M8: diagnostics with data"
out_has "\b20\b" && pass "M8: distance 20 bytes (5 floats)" || fail "M8: distance of 20 bytes not printed"
out_has "match" && ! out_has "mismatch" && pass "M8: MATCH reported" || warn "M8: MATCH/MISMATCH wording not found or a mismatch was printed"
out_has "\b10\b" && out_has "\b20\b" && pass "M8: shadowing demo prints 10 and 20" || warn "M8: shadowing demo values 10/20 not found"
fi

# ========================================================== SUMMARY
echo
echo "${B}================ RESULT (milestones 0-$MAXM) ================${N}"
echo "  ${G}passed:${N} $PASS    ${R}failed:${N} $FAILS    ${Y}warnings:${N} $WARNS"
if [ "$FAILS" -eq 0 ]; then
  echo "  ${G}${B}All required checks passed.${N} Review the warnings by hand, then paste grade.c for the mentor review."
  exit 0
else
  echo "  ${R}${B}Fix the FAIL lines above, then run again.${N}"
  exit 1
fi
