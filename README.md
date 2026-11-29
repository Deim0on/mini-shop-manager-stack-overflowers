# Mini Shop Manager 2.0 (Zoshyt)

Консольна програма на C++17 для магазину канцтоварів: склад, продажі, знижки та скасування продажу. Команда Stack Overflowers, хакатон.

## Нове в команді? Почніть тут
👉 **[docs/start_here.md](docs/start_here.md)**: де що лежить, хто який файл робить, відповіді на часті питання.

| Що | Файл |
|---|---|
| Що я маю зробити (кроки по людях) | [docs/onboarding_tasks.md](docs/onboarding_tasks.md) |
| Стан проєкту й матеріали до захисту | [docs/team_plan.md](docs/team_plan.md) |
| Сценарій Demo | [docs/demo.md](docs/demo.md) |
| Вимоги й критерії приймання | [docs/spec_i_pytannya.md](docs/spec_i_pytannya.md) |
| Як працювати з Git | [docs/git_guide.md](docs/git_guide.md) |

## Збірка й запуск
```powershell
g++ -std=c++17 -Wall -Wextra -o shop src/*.cpp
.\shop
```

## Тести
```powershell
bash tests/run_tests.sh
```
