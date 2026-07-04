#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED_STEP 20
#define MIN_DELAY 10
#define MAX_DELAY 1000

void init_grid(int grid[HEIGHT][WIDTH]);
void display_grid(int grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int r, int c);
void update_grid(int grid[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]);
void copy_grid(int src[HEIGHT][WIDTH], int dest[HEIGHT][WIDTH]);
int is_grid_empty(int grid[HEIGHT][WIDTH]);
int are_grids_equal(int g1[HEIGHT][WIDTH], int g2[HEIGHT][WIDTH]);
void game_loop(int grid[HEIGHT][WIDTH]);

int main(void) {
    int grid[HEIGHT][WIDTH];

    init_grid(grid);

    // Инициализация ncurses после чтения из stdin
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);

    game_loop(grid);

    endwin();
    return 0;
}

void init_grid(int grid[HEIGHT][WIDTH]) {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (scanf("%d", &grid[r][c]) != 1) {
                grid[r][c] = 0;
            }
        }
    }
    // Перенаправляем stdin обратно на терминал для работы ncurses
    if (!freopen("/dev/tty", "r", stdin)) {
        // Ошибка перенаправления, но ncurses обычно перехватывает ввод
    }
}

void display_grid(int grid[HEIGHT][WIDTH]) {
    clear();
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (grid[r][c] == 1) {
                mvaddch(r, c, '#');
            } else {
                mvaddch(r, c, ' ');
            }
        }
    }
    mvprintw(HEIGHT, 0, "Controls: A - Speed Up | Z - Speed Down | Space - Exit");
    refresh();
}

int count_neighbors(int grid[HEIGHT][WIDTH], int r, int c) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            // Тороидальная геометрия (замыкание поля)
            int nr = (r + i + HEIGHT) % HEIGHT;
            int nc = (c + j + WIDTH) % WIDTH;
            count += grid[nr][nc];
        }
    }
    return count;
}

void update_grid(int grid[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            int neighbors = count_neighbors(grid, r, c);
            if (grid[r][r] == 1) {
                next[r][c] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                next[r][c] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
}

void copy_grid(int src[HEIGHT][WIDTH], int dest[HEIGHT][WIDTH]) {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            dest[r][c] = src[r][c];
        }
    }
}

int is_grid_empty(int grid[HEIGHT][WIDTH]) {
    int empty = 1;
    for (int r = 0; r < HEIGHT && empty; r++) {
        for (int c = 0; c < WIDTH && empty; c++) {
            if (grid[r][c] == 1) empty = 0;
        }
    }
    return empty;
}

int are_grids_equal(int g1[HEIGHT][WIDTH], int g2[HEIGHT][WIDTH]) {
    int equal = 1;
    for (int r = 0; r < HEIGHT && equal; r++) {
        for (int c = 0; c < WIDTH && equal; c++) {
            if (g1[r][c] != g2[r][c]) equal = 0;
        }
    }
    return equal;
}

void game_loop(int grid[HEIGHT][WIDTH]) {
    int next_grid[HEIGHT][WIDTH];
    int prev_grid[HEIGHT][WIDTH];
    int delay = 200;
    int run = 1;

    while (run) {
        display_grid(grid);
        napms(delay);

        int ch = getch();
        if (ch == ' ' || ch == 'q' || ch == 'Q') {
            run = 0;
        } else if ((ch == 'a' || ch == 'A') && delay > MIN_DELAY) {
            delay -= SPEED_STEP;
        } else if ((ch == 'z' || ch == 'Z') && delay < MAX_DELAY) {
            delay += SPEED_STEP;
        }

        update_grid(grid, next_grid);

        if (is_grid_empty(next_grid) ||
            are_grids_equal(grid, next_grid) ||
            are_grids_equal(prev_grid, next_grid)) {
            run = 0;
        }

        copy_grid(grid, prev_grid);
        copy_grid(next_grid, grid);
    }

    // ===== GAME OVER SCREEN =====
    clear();
    mvprintw(HEIGHT / 2, (WIDTH / 2) - 5, "GAME OVER");
    mvprintw(HEIGHT / 2 + 1, (WIDTH / 2) - 12,
             "Press any key to exit...");
    refresh();

    nodelay(stdscr, FALSE);  // ждём ввод
    getch();

    napms(1000);  // маленькая пауза перед выходом (по желанию)
}
