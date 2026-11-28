#!/usr/bin/env bash
# Запуск (з кореня проєкту):
#   bash tests/run_tests.sh          звичайна збірка
#   bash tests/run_tests.sh --asan   збірка з -fsanitize=address,undefined (потрібен clang++ або g++ із підтримкою)
#
# Тест = пара файлів tests/cases/NAME.in (вхід для ./shop) і NAME.expect (перевірки виводу).
# Рядки в .expect:
#   текст         цей текст має бути у виводі (дослівно)
#   ~регулярка    вивід має містити збіг (grep -E)
#   !~регулярка   вивід НЕ повинен містити збігу (grep -E)
# Додатково будь-який тест завалюється, якщо вивід містить повідомлення санітайзера.
#
# Тести "на майбутнє": todo_<функції>_<назва>, напр. todo_f3_search, todo_f10+f7_undo_after_delete.
# Поки в src/fNN_*.cpp лишається заглушка (рядок "TODO), тест рахується як TODO і не валить прогін.
# Щойно функцію написано, тест вмикається сам і має проходити (інакше FAIL).
cd "$(dirname "$0")/.." || exit 1

CXX_BIN=${CXX:-g++}
FLAGS="-std=c++17 -Wall -Wextra"
if [ "$1" = "--asan" ]; then
  if command -v clang++ >/dev/null 2>&1; then CXX_BIN=clang++; fi
  FLAGS="$FLAGS -g -fsanitize=address,undefined"
fi
$CXX_BIN $FLAGS -o shop src/*.cpp || { echo "BUILD FAILED"; exit 1; }

implemented() {   # implemented 10 -> 0 якщо src/f10_*.cpp не заглушка
  local f; f=$(ls src/f$(printf '%02d' "$1")_*.cpp 2>/dev/null | head -1)
  [ -n "$f" ] && ! grep -q '"TODO' "$f"
}

pass=0; fail=0; todo=0
for in in tests/cases/*.in; do
  name=$(basename "$in" .in)
  if [[ $name == todo_* ]]; then
    fns=${name#todo_}; fns=${fns%%_*}
    ready=1
    for n in ${fns//+/ }; do implemented "${n#f}" || ready=0; done
    if [ $ready = 0 ]; then todo=$((todo+1)); echo "TODO  $name  (waiting for $fns)"; continue; fi
  fi
  out=$(timeout 5 ./shop < "$in" 2>&1); code=$?
  ok=1; why=""
  if [ $code = 124 ]; then ok=0; why="timeout (program hangs)"; fi
  if printf '%s' "$out" | grep -qE 'AddressSanitizer|LeakSanitizer|runtime error:'; then ok=0; why="sanitizer error"; fi
  if [ $ok = 1 ]; then
    while IFS= read -r line; do
      [ -z "$line" ] && continue
      case "$line" in
        '!~'*) printf '%s' "$out" | grep -qE -- "${line#!~}" && { ok=0; why="unexpected /${line#!~}/"; break; } ;;
        '~'*)  printf '%s' "$out" | grep -qE -- "${line#\~}" || { ok=0; why="missing /${line#\~}/"; break; } ;;
        *)     printf '%s' "$out" | grep -qF -- "$line" || { ok=0; why="missing \"$line\""; break; } ;;
      esac
    done < "tests/cases/$name.expect"
  fi
  if [ $ok = 1 ]; then pass=$((pass+1)); echo "PASS  $name"
  else fail=$((fail+1)); echo "FAIL  $name  ($why)"; fi
done
echo "---- passed: $pass, failed: $fail, todo: $todo"
[ $fail = 0 ]
