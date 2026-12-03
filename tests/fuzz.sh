#!/usr/bin/env bash
# Fuzz-тест: випадкові команди меню й випадкові (часто сміттєві) відповіді подаються в ./shop.
# Перевіряємо, що програма: не падає, не зависає, не друкує помилок санітайзера, не показує від'ємних залишків.
#
#   bash tests/fuzz.sh                 200 прогонів, seed 1
#   bash tests/fuzz.sh 1000 42         1000 прогонів, seed 42
#   bash tests/fuzz.sh 500 7 --asan    зі збіркою -fsanitize=address,undefined (clang++ якщо є)
#
# Прогін детермінований: той самий seed дає той самий набір вхідних даних.
# Вхід, що зламав програму, зберігається в tests/fuzz_failures/seedN_runM.in, його можна відтворити:
#   ./shop < tests/fuzz_failures/seedN_runM.in
cd "$(dirname "$0")/.." || exit 1

RUNS=${1:-200}; SEED=${2:-1}; MODE=$3
CXX_BIN=${CXX:-g++}; FLAGS="-std=c++17 -Wall -Wextra"
if [ "$MODE" = "--asan" ]; then
  command -v clang++ >/dev/null 2>&1 && CXX_BIN=clang++
  FLAGS="$FLAGS -g -fsanitize=address,undefined"
fi
BIN=./shop_fuzz
$CXX_BIN $FLAGS -o shop_fuzz src/*.cpp || { echo "BUILD FAILED"; exit 1; }
mkdir -p tests/fuzz_failures

NAMES=("Pen" "pen" "PEN" "Notebook A5" "Glue" "Cup 2" "" " " "  " "Pen " "ABCDEFGHIJKLMNOPQRSTUV" "ABCDEFGHIJKLMNOPQRSTUVW" "Pen!" "Ручка" "a,b" "0" "ghost")
NUMS=("1" "2" "3" "5" "10" "100" "0" "-1" "-0" "0.01" "0.001" "2.50" "99.99" "1000000" "1000001" "2147483647" "2147483648" "99999999999999999999" "-99999999999999999999" "abc" "12abc" "1.5" "2,5" "1e5" "" " " "+5" ".5" "5." "--5" "nan" "inf" "0x10")
CATS=("1" "2" "3" "0" "4" "x" "")

pick() { local -n arr=$1; printf '%s' "${arr[$((RANDOM % ${#arr[@]}))]}"; }

gen() {  # gen SEED -> друкує вхід у stdout
  RANDOM=$1
  local steps=$((RANDOM % 40 + 5)) i choice
  for ((i=0; i<steps; i++)); do
    choice=$((RANDOM % 13))                        # 0..11 пункти меню, 12 = сміття замість пункту
    if [ $choice = 12 ]; then pick NUMS; echo; continue; fi
    [ $choice = 0 ] && choice=$((RANDOM % 11 + 1)) # вихід лише наприкінці
    echo "$choice"
    case $choice in
      1)  pick NAMES; echo; pick NUMS; echo; pick NUMS; echo; pick CATS; echo ;;
      3)  pick NAMES; echo ;;
      4|5) pick NAMES; echo; pick NUMS; echo ;;
      6)  pick NAMES; echo; pick NUMS; echo ;;
      7)  pick NAMES; echo ;;
      9)  pick CATS; echo; pick NUMS; echo ;;
      *)  : ;;
    esac
  done
  [ $((RANDOM % 3)) != 0 ] && echo 0                # у третині прогонів вхід обривається (EOF)
}

fail=0; tmp=$(mktemp)
for ((r=1; r<=RUNS; r++)); do
  s=$((SEED * 100000 + r))
  gen $s > "$tmp"
  out=$(timeout 5 $BIN < "$tmp" 2>&1); code=$?
  why=""
  [ $code = 124 ] && why="HANG (timeout)"
  [ $code -ge 128 ] && why="CRASH (exit $code)"
  [ -z "$why" ] && [ $code != 0 ] && why="non-zero exit ($code)"
  [ -z "$why" ] && printf '%s' "$out" | grep -qE 'Sanitizer|runtime error:' && why="sanitizer error"
  [ -z "$why" ] && printf '%s' "$out" | grep -qE '(^| )-[0-9]+  (PAPER|WRITING|OTHER)' && why="negative stock in table"
  [ -z "$why" ] && printf '%s' "$out" | grep -qiE '(nan|inf) +[0-9]+ +(PAPER|WRITING|OTHER)' && why="nan/inf price in table"
  if [ -n "$why" ]; then
    fail=$((fail+1)); cp "$tmp" "tests/fuzz_failures/seed${SEED}_run${r}.in"
    echo "FAIL  seed=$SEED run=$r: $why  (saved tests/fuzz_failures/seed${SEED}_run${r}.in)"
  fi
done
rm -f "$tmp" shop_fuzz.exe shop_fuzz
echo "---- fuzz: $RUNS runs, seed $SEED, failures: $fail"
[ $fail = 0 ]
