# Game of Life (ncurses)

## Описание
Консольная реализация "Game of Life" с использованием библиотеки ncurses.  
Поле: 80x25, тороидальная геометрия (края замкнуты).

---


Компиляция:
gcc -Wall -Werror -Wextra game_of_life.c -o game_of_life -lncurses -ltinfo

Запуск:
./game_of_life < grid(1-5).txt