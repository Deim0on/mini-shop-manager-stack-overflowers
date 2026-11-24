#!/usr/bin/env bash
# Запуск: bash tests/run_tests.sh   (з кореня проєкту)
# Кожен тест: tests/cases/NAME.in (вхід для ./shop) і NAME.expect (рядки, які мають бути у виводі).
# Тести з префіксом todo_ описують вимоги, які ще не виконані: вони рахуються як TODO, а не як помилка.
cd "$(dirname "$0")/.." || exit 1
g++ -std=c++17 -Wall -Wextra -o shop src/*.cpp || { echo "BUILD FAILED"; exit 1; }
pass=0; fail=0; todo=0
for in in tests/cases/*.in; do
  name=$(basename "$in" .in)
  out=$(timeout 5 ./shop < "$in" 2>&1)
  ok=1
  while IFS= read -r line; do
    [ -z "$line" ] && continue
    printf '%s' "$out" | grep -qF -- "$line" || { ok=0; missing="$line"; break; }
  done < "tests/cases/$name.expect"
  if [ $ok = 1 ]; then pass=$((pass+1)); echo "PASS  $name"
  elif [[ $name == todo_* ]]; then todo=$((todo+1)); echo "TODO  $name  (not implemented yet: expected \"$missing\")"
  else fail=$((fail+1)); echo "FAIL  $name  (expected \"$missing\")"; fi
done
echo "---- passed: $pass, failed: $fail, todo: $todo"
[ $fail = 0 ]
