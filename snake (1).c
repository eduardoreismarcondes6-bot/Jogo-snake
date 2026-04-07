/*
 * SNAKE GAME - Edicao Visual
 * Fluxo: Nome -> Dificuldade -> Jogar
 * Cobra: quadrados coloridos (cabeca verde-escuro, corpo verde-claro, cauda amarela)
 * Emojis via UTF-8 (Windows Terminal)
 *
 * Compile: gcc snake.c -o snake.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

/* ========================= DIMENSOES ========================= */

#define WIDTH        40
#define HEIGHT       26
#define TOP           3

#define ARENA_LEFT    1
#define ARENA_RIGHT  (ARENA_LEFT + WIDTH * 2 + 1)

#define PANEL_X      (ARENA_RIGHT + 3)
#define PANEL_W       26

#define CON_COLS     (PANEL_X + PANEL_W + 2)
#define CON_ROWS      36

/* ========================= JOGO ========================= */

#define FRUIT_COUNT    6
#define MAX_SNAKE    800
#define MAX_RANKING    5
#define RANKING_FILE  "ranking.txt"
#define OBSTACLE_COUNT 15

#define SPEED_EASY   180
#define SPEED_NORMAL 130
#define SPEED_HARD    80
#define MIN_SPEED      45
#define LEVEL_STEP     80

/* ========================= EMOJIS / UNICODE ========================= */

/* Cobra - quadrados via cor do console */
#define SYM_BLOCK       "\xE2\x96\xA0"   /* ■ */

/* Frutas: maca, pera, laranja */
#define SYM_APPLE       "\xF0\x9F\x8D\x8E"   /* 🍎 maca    */
#define SYM_PEAR        "\xF0\x9F\x8D\x90"   /* 🍐 pera    */
#define SYM_ORANGE      "\xF0\x9F\x8D\x8A"   /* 🍊 laranja */

/* HUD */
#define SYM_PAUSE       "\xE2\x8F\xB8"        /* ⏸ */
#define SYM_SKULL       "\xF0\x9F\x92\x80"   /* 💀 */
#define SYM_TROPHY      "\xF0\x9F\x8F\x86"   /* 🏆 */
#define SYM_CROWN       "\xF0\x9F\x91\x91"   /* 👑 */
#define SYM_CLOCK       "\xE2\x8F\xB1"        /* ⏱ */
#define SYM_CTRL        "\xF0\x9F\x8E\xAE"   /* 🎮 */
#define SYM_FIRE        "\xF0\x9F\x94\xA5"   /* 🔥 */
#define SYM_HEART       "\xE2\x9D\xA4"        /* ❤ */
#define SYM_SNAKE_TITLE "\xF0\x9F\x90\x8D"   /* 🐍 */
#define SYM_SPEED_SLOW  "\xF0\x9F\x90\xA2"   /* 🐢 */
#define SYM_SPEED_MED   "\xF0\x9F\x9A\xB6"   /* 🚶 */
#define SYM_SPEED_FAST  "\xF0\x9F\x9A\x80"   /* 🚀 */
#define SYM_OBSTACLE    "\xE2\x96\xA0"        /* ■ */
#define SYM_PERSON      "\xF0\x9F\x91\xA4"   /* 👤 */
#define SYM_LEVEL       "\xE2\x9A\xA1"        /* ⚡ */

/* Bordas box-drawing */
#define BOX_TL   "\xE2\x94\x8C"
#define BOX_TR   "\xE2\x94\x90"
#define BOX_BL   "\xE2\x94\x94"
#define BOX_BR   "\xE2\x94\x98"
#define BOX_H    "\xE2\x94\x80"
#define BOX_V    "\xE2\x94\x82"
#define BOX_TLH  "\xE2\x95\x94"
#define BOX_TRH  "\xE2\x95\x97"
#define BOX_BLH  "\xE2\x95\x9A"
#define BOX_BRH  "\xE2\x95\x9D"
#define BOX_DH   "\xE2\x95\x90"
#define BOX_DV   "\xE2\x95\x91"
#define BOX_LM   "\xE2\x95\xA0"
#define BOX_RM   "\xE2\x95\xA3"
#define BLOCK    "\xE2\x96\x93"
#define DOT_BG   "\xC2\xB7"
#define BAR_FULL "\xE2\x96\x88"
#define BAR_HALF "\xE2\x96\x91"

/* ========================= CORES ========================= */

#define C_RESET      7
#define C_BORDER     11
#define C_PANEL      11
#define C_PANEL_HDR  14
#define C_PANEL_VAL  15
#define C_SCORE      14
#define C_LEVEL      10
#define C_TIME       13
#define C_SPEED      12
#define C_RECORD     10
#define C_BG         8
#define C_TITLE      14
#define C_NORMAL     7
#define C_FLASH      15
#define C_GAMEOVER   12
#define C_BEST       10
#define C_COMBO      12
#define C_BAR_FILL   10
#define C_BAR_EMPTY  8
#define C_PAUSED     12
#define C_OBSTACLE   4

/* Cores da cobra */
#define C_HEAD       2    /* verde escuro - cabeca */
#define C_BODY       10   /* verde claro  - corpo  */
#define C_TAIL_COL   14   /* amarelo      - cauda  */

/* Bordas por nivel */
#define C_BORDER_L1  11
#define C_BORDER_L2  10
#define C_BORDER_L3  14
#define C_BORDER_L4  12
#define C_BORDER_L5  13

/* ========================= TIPOS ========================= */

typedef struct { int x, y; } Segment;

typedef struct {
    int x, y, value, color, rarity;
    const char *symbol;
} Fruit;

typedef struct {
    char name[32];
    int  score;
} RankEntry;

typedef enum { STATE_NAME=0, STATE_DIFF, STATE_PLAYING, STATE_GAMEOVER, STATE_RANKING, STATE_EXIT } GameState;
typedef enum { DIR_UP=0, DIR_RIGHT, DIR_DOWN, DIR_LEFT } Direction;

/* ========================= GLOBAIS ========================= */

HANDLE hConsole;

Segment   snake[MAX_SNAKE];
Fruit     fruits[FRUIT_COUNT];
RankEntry ranking[MAX_RANKING];
Segment   obstacles[OBSTACLE_COUNT];

int snakeLen      = 0;
int obstacleCount = 0;

Direction dir     = DIR_RIGHT;
Direction nextDir = DIR_RIGHT;

int score         = 0;
int level         = 1;
int speedMs       = SPEED_NORMAL;
int paused        = 0;
int gameOver      = 0;
int fruitsEaten   = 0;
int comboCount    = 0;
int difficulty    = 2;   /* 1=facil 2=normal 3=dificil */

int menuIndex     = 0;
int gameOverIndex = 0;

static int goNeedsRedraw = 1;
static int goLastIndex   = -1;

time_t startTime;
time_t pauseStart;
int    pausedSeconds = 0;

static int lastElapsed = -1;
static int lastScore   = -1;
static int lastLevel   = -1;
static int lastCombo   = -1;

char playerName[32] = "Jogador";

/* ========================= CONSOLE ========================= */

void gotoxy(int x, int y) {
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hConsole, c);
}

void set_color(int color) {
    SetConsoleTextAttribute(hConsole, (WORD)color);
}

void hide_cursor(void) {
    CONSOLE_CURSOR_INFO ci = { 1, FALSE };
    SetConsoleCursorInfo(hConsole, &ci);
}

void show_cursor(void) {
    CONSOLE_CURSOR_INFO ci = { 20, TRUE };
    SetConsoleCursorInfo(hConsole, &ci);
}

void clear_screen(void) { system("cls"); }

void write_at(int x, int y, int color, const char *text) {
    gotoxy(x, y); set_color(color); printf("%s", text);
    set_color(C_RESET); fflush(stdout);
}

void fill_spaces(int x, int y, int n) {
    gotoxy(x, y);
    for (int i = 0; i < n; i++) putchar(' ');
    fflush(stdout);
}

void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1]=='\n'||s[n-1]=='\r')) s[--n] = '\0';
}

/* ========================= CAIXAS ========================= */

void draw_box_double(int L, int T, int R, int B, int color) {
    set_color(color);
    gotoxy(L, T); printf("%s", BOX_TLH);
    for (int x=L+1;x<R;x++) printf("%s", BOX_DH);
    printf("%s", BOX_TRH);
    gotoxy(L, B); printf("%s", BOX_BLH);
    for (int x=L+1;x<R;x++) printf("%s", BOX_DH);
    printf("%s", BOX_BRH);
    for (int y=T+1;y<B;y++) {
        gotoxy(L, y); printf("%s", BOX_DV);
        gotoxy(R, y); printf("%s", BOX_DV);
    }
    set_color(C_RESET); fflush(stdout);
}

void draw_box_single(int L, int T, int R, int B, int color) {
    set_color(color);
    gotoxy(L, T); printf("%s", BOX_TL);
    for (int x=L+1;x<R;x++) printf("%s", BOX_H);
    printf("%s", BOX_TR);
    gotoxy(L, B); printf("%s", BOX_BL);
    for (int x=L+1;x<R;x++) printf("%s", BOX_H);
    printf("%s", BOX_BR);
    for (int y=T+1;y<B;y++) {
        gotoxy(L, y); printf("%s", BOX_V);
        gotoxy(R, y); printf("%s", BOX_V);
    }
    set_color(C_RESET); fflush(stdout);
}

void draw_sep(int L, int y, int R, int color) {
    set_color(color);
    gotoxy(L, y); printf("%s", BOX_LM);
    for (int x=L+1;x<R;x++) printf("%s", BOX_DH);
    printf("%s", BOX_RM);
    set_color(C_RESET); fflush(stdout);
}

void clear_inside(int L, int T, int R, int B) {
    for (int y=T+1;y<B;y++) {
        gotoxy(L+1, y);
        for (int x=L+1;x<R;x++) putchar(' ');
    }
    fflush(stdout);
}

void center_text(int L, int R, int y, int color, const char *text) {
    int w   = R - L - 1;
    int len = (int)strlen(text);
    int x   = L + 1 + (w - len) / 2;
    if (x < L+1) x = L+1;
    write_at(x, y, color, text);
}

/* ========================= RANKING ========================= */

void load_ranking(int *count) {
    FILE *f = fopen(RANKING_FILE, "r");
    *count = 0;
    if (!f) return;
    while (*count < MAX_RANKING &&
           fscanf(f, "%31[^;];%d\n", ranking[*count].name, &ranking[*count].score) == 2)
        (*count)++;
    fclose(f);
}

void save_ranking_file(int count) {
    FILE *f = fopen(RANKING_FILE, "w");
    if (!f) return;
    for (int i=0;i<count;i++)
        fprintf(f, "%s;%d\n", ranking[i].name, ranking[i].score);
    fclose(f);
}

int best_score(void) {
    int count = 0;
    load_ranking(&count);
    return count ? ranking[0].score : 0;
}

void insert_ranking(const char *name, int sc) {
    int count = 0;
    load_ranking(&count);
    if (count < MAX_RANKING) {
        strncpy(ranking[count].name, name, 31);
        ranking[count].name[31] = '\0';
        ranking[count].score    = sc;
        count++;
    } else if (sc > ranking[count-1].score) {
        strncpy(ranking[count-1].name, name, 31);
        ranking[count-1].score = sc;
    } else return;

    for (int i=0;i<count-1;i++)
        for (int j=i+1;j<count;j++)
            if (ranking[j].score > ranking[i].score) {
                RankEntry t = ranking[i]; ranking[i] = ranking[j]; ranking[j] = t;
            }
    if (count > MAX_RANKING) count = MAX_RANKING;
    save_ranking_file(count);
}

/* ========================= UTIL ========================= */

int is_on_snake(int x, int y) {
    for (int i=0;i<snakeLen;i++)
        if (snake[i].x==x && snake[i].y==y) return 1;
    return 0;
}

int is_obstacle(int x, int y) {
    for (int i=0;i<obstacleCount;i++)
        if (obstacles[i].x==x && obstacles[i].y==y) return 1;
    return 0;
}

int fruit_at(int x, int y) {
    for (int i=0;i<FRUIT_COUNT;i++)
        if (fruits[i].x==x && fruits[i].y==y) return i;
    return -1;
}

static int arena_col(int lx) { return ARENA_LEFT + 1 + (lx - 1) * 2; }

/* ========================= BARRA DE PROGRESSO ========================= */

void draw_progress_bar(int x, int y, int w, int val, int maxval) {
    if (maxval <= 0) maxval = 1;
    int filled = (val * w) / maxval;
    if (filled > w) filled = w;
    gotoxy(x, y);
    set_color(C_BAR_FILL);
    for (int i=0;i<filled;i++)   printf("%s", BAR_FULL);
    set_color(C_BAR_EMPTY);
    for (int i=filled;i<w;i++)   printf("%s", BAR_HALF);
    set_color(C_RESET); fflush(stdout);
}

/* ========================= BORDA DA ARENA ========================= */

int border_color_for_level(void) {
    int cols[] = {C_BORDER_L1,C_BORDER_L2,C_BORDER_L3,C_BORDER_L4,C_BORDER_L5};
    return cols[(level-1) % 5];
}

void draw_board_border(void) {
    int bc = border_color_for_level();
    set_color(bc);
    gotoxy(ARENA_LEFT, TOP);
    printf("%s", BOX_TL);
    for (int x=0;x<WIDTH*2;x++) printf("%s", BOX_H);
    printf("%s", BOX_TR);
    for (int y=TOP+1;y<HEIGHT;y++) {
        gotoxy(ARENA_LEFT,  y); printf("%s", BLOCK);
        gotoxy(ARENA_RIGHT, y); printf("%s", BLOCK);
    }
    gotoxy(ARENA_LEFT, HEIGHT);
    printf("%s", BOX_BL);
    for (int x=0;x<WIDTH*2;x++) printf("%s", BOX_H);
    printf("%s", BOX_BR);
    set_color(C_RESET); fflush(stdout);
}

void draw_board_background(void) {
    for (int y=TOP+1;y<HEIGHT;y++) {
        gotoxy(ARENA_LEFT+1, y);
        set_color(C_BG);
        for (int x=0;x<WIDTH;x++) {
            if ((x+y)%4==0) printf("%s ", DOT_BG);
            else             printf("  ");
        }
    }
    set_color(C_RESET); fflush(stdout);
}

/* ========================= OBSTACULOS ========================= */

void spawn_obstacles(void) {
    /* Obstaculos apenas no modo dificil */
    if (difficulty < 3) { obstacleCount = 0; return; }
    obstacleCount = OBSTACLE_COUNT;
    int mx = WIDTH/2, my = (TOP+HEIGHT)/2;
    int placed = 0;
    for (int i=0;i<200 && placed<obstacleCount;i++) {
        int x = rand()%WIDTH + 1;
        int y = rand()%(HEIGHT-TOP-1) + TOP+1;
        if (abs(x-mx)<=5 && abs(y-my)<=2) continue;
        if (is_on_snake(x,y)) continue;
        if (is_obstacle(x,y)) continue;
        obstacles[placed].x = x;
        obstacles[placed].y = y;
        placed++;
    }
    obstacleCount = placed;
}

void draw_obstacle(int x, int y) {
    gotoxy(arena_col(x), y);
    set_color(C_OBSTACLE);
    printf("%s ", SYM_OBSTACLE);
    set_color(C_RESET); fflush(stdout);
}

void draw_all_obstacles(void) {
    for (int i=0;i<obstacleCount;i++) draw_obstacle(obstacles[i].x, obstacles[i].y);
}

/* ========================= COBRA ========================= */

void draw_head(int x, int y) {
    gotoxy(arena_col(x), y);
    set_color(C_HEAD);
    printf("%s", SYM_BLOCK);
    set_color(C_RESET); fflush(stdout);
}

void draw_body(int x, int y) {
    gotoxy(arena_col(x), y);
    set_color(C_BODY);
    printf("%s", SYM_BLOCK);
    set_color(C_RESET); fflush(stdout);
}

void draw_tail_seg(int x, int y) {
    gotoxy(arena_col(x), y);
    set_color(C_TAIL_COL);
    printf("%s", SYM_BLOCK);
    set_color(C_RESET); fflush(stdout);
}

void erase_cell(int x, int y) {
    int col = arena_col(x);
    gotoxy(col, y);
    set_color(C_BG);
    if ((x+y)%4==0) printf("%s ", DOT_BG);
    else             printf("  ");
    set_color(C_RESET); fflush(stdout);
}

/* ========================= FRUTAS ========================= */

/* Maca +10, Pera +15, Laranja +20 */
static const struct { int value; const char *symbol; int color; int rarity; }
FRUIT_TABLE[] = {
    { 10, SYM_APPLE,  12, 0 },   /* 🍎 maca    - vermelho */
    { 15, SYM_PEAR,   10, 0 },   /* 🍐 pera    - verde   */
    { 20, SYM_ORANGE,  6, 0 },   /* 🍊 laranja - amarelo */
};
#define FRUIT_TABLE_LEN 3

void draw_fruit(int i) {
    gotoxy(arena_col(fruits[i].x), fruits[i].y);
    set_color(fruits[i].color);
    printf("%s", fruits[i].symbol);
    set_color(C_RESET); fflush(stdout);
}

void spawn_fruit(int i) {
    int x, y, ok;
    do {
        ok = 1;
        x = rand()%WIDTH + 1;
        y = rand()%(HEIGHT-TOP-1) + TOP+1;
        if (is_on_snake(x,y)) { ok=0; continue; }
        if (is_obstacle(x,y)) { ok=0; continue; }
        for (int j=0;j<FRUIT_COUNT;j++)
            if (j!=i && fruits[j].x==x && fruits[j].y==y) { ok=0; break; }
    } while (!ok);

    int fi = rand() % FRUIT_TABLE_LEN;

    fruits[i].x      = x;
    fruits[i].y      = y;
    fruits[i].value  = FRUIT_TABLE[fi].value;
    fruits[i].symbol = FRUIT_TABLE[fi].symbol;
    fruits[i].color  = FRUIT_TABLE[fi].color;
    fruits[i].rarity = FRUIT_TABLE[fi].rarity;

    /* mini flash ao aparecer */
    for (int f=0;f<2;f++) {
        gotoxy(arena_col(x), y);
        set_color(C_FLASH); printf("* "); fflush(stdout);
        Sleep(40);
        erase_cell(x, y);
        Sleep(25);
    }
    draw_fruit(i);
}

/* ========================= EFEITOS ========================= */

void flash_eat(int rarity) {
    int fc = (rarity==2) ? 11 : (rarity==1 ? 14 : 10);
    int bc = border_color_for_level();
    for (int f=0;f<rarity+1;f++) {
        draw_box_single(ARENA_LEFT, TOP, ARENA_RIGHT, HEIGHT, fc);
        Sleep(25);
        draw_box_single(ARENA_LEFT, TOP, ARENA_RIGHT, HEIGHT, bc);
        Sleep(25);
    }
    draw_board_border();
}

void anim_death(void) {
    int cx = ARENA_LEFT + WIDTH;
    int cy = (TOP+HEIGHT)/2;
    char msg[48];
    snprintf(msg, sizeof(msg), " %s  G A M E   O V E R  %s ", SYM_SKULL, SYM_SKULL);
    for (int i=0;i<4;i++) {
        draw_box_single(ARENA_LEFT, TOP, ARENA_RIGHT, HEIGHT, C_GAMEOVER);
        if (i%2==0)
            write_at(cx-(int)strlen(msg)/2, cy, C_GAMEOVER, msg);
        else
            fill_spaces(cx-(int)strlen(msg)/2, cy, (int)strlen(msg));
        Sleep(160);
    }
    draw_board_border();
}

void anim_level_up(void) {
    int cx = ARENA_LEFT + WIDTH;
    int cy = (TOP+HEIGHT)/2;
    char msg[32];
    snprintf(msg, sizeof(msg), "  %s LEVEL %d! %s  ", SYM_LEVEL, level, SYM_LEVEL);
    for (int i=0;i<3;i++) {
        write_at(cx-(int)strlen(msg)/2, cy, C_FLASH, msg);
        Sleep(120);
        fill_spaces(cx-(int)strlen(msg)/2, cy, (int)strlen(msg));
        Sleep(80);
    }
    /* restaura celulas da linha */
    for (int x=1;x<=WIDTH;x++) erase_cell(x, cy);
    for (int i=0;i<FRUIT_COUNT;i++) if (fruits[i].y==cy) draw_fruit(i);
    for (int i=0;i<obstacleCount;i++) if (obstacles[i].y==cy) draw_obstacle(obstacles[i].x, obstacles[i].y);
    for (int i=snakeLen-1;i>=0;i--) {
        if (snake[i].y!=cy) continue;
        if (i==0)            draw_head(snake[i].x, snake[i].y);
        else                 draw_body(snake[i].x, snake[i].y);
    }
    draw_board_border();
}

/* ========================= OVERLAY PAUSA ========================= */

void draw_pause_overlay(void) {
    int bW=22, L=ARENA_LEFT+1+(WIDTH*2-bW)/2, R=L+bW;
    int T=(TOP+HEIGHT)/2-2, B=T+4;
    draw_box_double(L, T, R, B, C_PAUSED);
    clear_inside(L, T, R, B);
    char pt[32];
    snprintf(pt, sizeof(pt), "%s  PAUSADO", SYM_PAUSE);
    center_text(L, R, T+1, C_PAUSED, pt);
    center_text(L, R, T+2, C_NORMAL, "P para retomar");
}

void clear_pause_overlay(void) {
    int bW=22, L=ARENA_LEFT+1+(WIDTH*2-bW)/2, R=L+bW;
    int T=(TOP+HEIGHT)/2-2, B=T+4;
    for (int y=T;y<=B;y++) { gotoxy(L, y); for (int x=L;x<=R+1;x++) putchar(' '); }
    fflush(stdout);
    draw_board_border();
    for (int y=T;y<=B;y++)
        for (int lx=1;lx<=WIDTH;lx++) {
            int col=arena_col(lx);
            if (col>=L && col<=R+1) erase_cell(lx, y);
        }
    draw_all_obstacles();
    for (int i=0;i<FRUIT_COUNT;i++) draw_fruit(i);
    for (int i=snakeLen-1;i>=0;i--) {
        if (i==0) draw_head(snake[i].x, snake[i].y);
        else      draw_body(snake[i].x, snake[i].y);
    }
}

/* ========================= PAINEL LATERAL ========================= */

const char *speed_icon(void) {
    if (speedMs > 120) return SYM_SPEED_SLOW;
    if (speedMs >  80) return SYM_SPEED_MED;
    return SYM_SPEED_FAST;
}

const char *speed_label(void) {
    if (speedMs > 120) return "LENTO ";
    if (speedMs >  80) return "NORMAL";
    return "RAPIDO";
}

void draw_panel_frame(void) {
    int L=PANEL_X, R=PANEL_X+PANEL_W;
    draw_box_double(L, TOP, R, HEIGHT, C_PANEL);

    char title[48];
    snprintf(title, sizeof(title), "%s  SNAKE  %s", SYM_SNAKE_TITLE, SYM_SNAKE_TITLE);
    center_text(L, R, TOP+1, C_TITLE, title);
    draw_sep(L, TOP+2, R, C_PANEL);

    /* Cabecalhos fixos */
    char buf[48];
    snprintf(buf, sizeof(buf), "%s JOGADOR", SYM_PERSON);
    write_at(L+2, TOP+3,  C_PANEL_HDR, buf);
    snprintf(buf, sizeof(buf), "%s SCORE", SYM_FIRE);
    write_at(L+2, TOP+5,  C_PANEL_HDR, buf);
    snprintf(buf, sizeof(buf), "%s NIVEL", SYM_LEVEL);
    write_at(L+2, TOP+8,  C_PANEL_HDR, buf);
    snprintf(buf, sizeof(buf), "%s SPEED", SYM_SPEED_SLOW);
    write_at(L+2, TOP+11, C_PANEL_HDR, buf);
    snprintf(buf, sizeof(buf), "%s TEMPO", SYM_CLOCK);
    write_at(L+2, TOP+13, C_PANEL_HDR, buf);
    snprintf(buf, sizeof(buf), "%s RECORDE", SYM_TROPHY);
    write_at(L+2, TOP+15, C_PANEL_HDR, buf);

    draw_sep(L, TOP+17, R, C_PANEL);

    /* Legenda frutas */
    snprintf(buf, sizeof(buf), "%s FRUTAS", SYM_APPLE);
    write_at(L+2, TOP+18, C_PANEL_HDR, buf);

    write_at(L+2, TOP+19, 12, SYM_APPLE);  write_at(L+5, TOP+19, C_NORMAL, "Maca    +10");
    write_at(L+2, TOP+20, 10, SYM_PEAR);   write_at(L+5, TOP+20, C_NORMAL, "Pera    +15");
    write_at(L+2, TOP+21,  6, SYM_ORANGE); write_at(L+5, TOP+21, C_NORMAL, "Laranja +20");
    /* limpa linhas extras que nao sao mais usadas */
    fill_spaces(L+2, TOP+22, PANEL_W-3);
    fill_spaces(L+2, TOP+23, PANEL_W-3);

    draw_sep(L, TOP+24, R, C_PANEL);

    /* Legenda cobra */
    snprintf(buf, sizeof(buf), "%s COBRA", SYM_SNAKE_TITLE);
    write_at(L+2, TOP+25, C_PANEL_HDR, buf);

    set_color(C_HEAD);  gotoxy(L+2, TOP+26); printf("%s", SYM_BLOCK);
    set_color(C_NORMAL); printf("  Cabeca");
    set_color(C_BODY);  gotoxy(L+2, TOP+27); printf("%s", SYM_BLOCK);
    set_color(C_NORMAL); printf("  Corpo");
    set_color(C_TAIL_COL); gotoxy(L+2, TOP+28); printf("%s", SYM_BLOCK);
    set_color(C_NORMAL); printf("  Cauda");

    draw_sep(L, TOP+29, R, C_PANEL);

    /* Controles */
    snprintf(buf, sizeof(buf), "%s CONTROLES", SYM_CTRL);
    write_at(L+2, TOP+30, C_PANEL_HDR, buf);
    write_at(L+2, TOP+31, C_NORMAL, "WASD / Setas");
    write_at(L+2, TOP+32, C_NORMAL, "P  Pausar");

    set_color(C_RESET);
}

void update_panel(void) {
    int L=PANEL_X;
    char buf[64];

    /* Nome do jogador */
    snprintf(buf, sizeof(buf), "%-16.16s", playerName);
    write_at(L+2, TOP+4, C_PANEL_VAL, buf);

    /* Score */
    if (lastScore != score) {
        snprintf(buf, sizeof(buf), "%06d", score);
        write_at(L+2, TOP+6, C_SCORE, buf);
        lastScore = score;
    }
    /* Barra score */
    draw_progress_bar(L+2, TOP+7, PANEL_W-3, score % LEVEL_STEP, LEVEL_STEP);

    /* Nivel */
    if (lastLevel != level) {
        snprintf(buf, sizeof(buf), "%d  ", level);
        write_at(L+2, TOP+9, C_LEVEL, buf);
        draw_progress_bar(L+2, TOP+10, PANEL_W-3, score%LEVEL_STEP, LEVEL_STEP);
        lastLevel = level;
    }

    /* Speed */
    snprintf(buf, sizeof(buf), "%s %s (%dms)", speed_icon(), speed_label(), speedMs);
    write_at(L+2, TOP+12, C_SPEED, buf);

    /* Tempo */
    int elapsed = (int)(time(NULL) - startTime) - pausedSeconds;
    if (paused) elapsed = (int)(pauseStart - startTime) - pausedSeconds;
    if (elapsed < 0) elapsed = 0;
    if (elapsed != lastElapsed) {
        snprintf(buf, sizeof(buf), "%02d:%02d  ", elapsed/60, elapsed%60);
        write_at(L+2, TOP+14, C_TIME, buf);
        lastElapsed = elapsed;
    }

    /* Recorde */
    int rec = best_score();
    snprintf(buf, sizeof(buf), "%06d", rec);
    int recCol = (score > 0 && score >= rec) ? C_BEST : C_PANEL_VAL;
    write_at(L+2, TOP+16, recCol, buf);
    if (score > 0 && score >= rec)
        write_at(L+10, TOP+16, C_BEST, SYM_CROWN);
    else
        fill_spaces(L+10, TOP+16, 4);

    /* Combo */
    if (lastCombo != comboCount) {
        if (comboCount >= 3) {
            snprintf(buf, sizeof(buf), "%s x%d COMBO!  ", SYM_FIRE, comboCount);
            write_at(L+2, HEIGHT+1, C_COMBO, buf);
        } else {
            fill_spaces(L+2, HEIGHT+1, PANEL_W-3);
        }
        lastCombo = comboCount;
    }

    /* Pausado */
    if (paused) {
        snprintf(buf, sizeof(buf), "%s PAUSADO ", SYM_PAUSE);
        write_at(L+2, HEIGHT+2, C_PAUSED, buf);
    } else {
        fill_spaces(L+2, HEIGHT+2, 12);
    }
}

/* ========================= INIT GAME ========================= */

void init_game(void) {
    snakeLen      = 5;
    score         = 0;
    level         = 1;
    paused        = 0;
    gameOver      = 0;
    pausedSeconds = 0;
    fruitsEaten   = 0;
    comboCount    = 0;
    lastElapsed   = -1;
    lastScore     = -1;
    lastLevel     = -1;
    lastCombo     = -1;

    if      (difficulty==1) speedMs = SPEED_EASY;
    else if (difficulty==2) speedMs = SPEED_NORMAL;
    else                    speedMs = SPEED_HARD;

    int mx=WIDTH/2, my=(TOP+HEIGHT)/2;
    for (int i=0;i<snakeLen;i++) { snake[i].x=mx-i; snake[i].y=my; }
    dir = nextDir = DIR_RIGHT;

    clear_screen();
    spawn_obstacles();
    draw_board_border();
    draw_board_background();
    draw_all_obstacles();
    draw_panel_frame();

    for (int i=snakeLen-1;i>=0;i--) {
        if (i==0)             draw_head(snake[i].x, snake[i].y);
        else if (i==snakeLen-1) draw_tail_seg(snake[i].x, snake[i].y);
        else                  draw_body(snake[i].x, snake[i].y);
    }

    for (int i=0;i<FRUIT_COUNT;i++) spawn_fruit(i);

    startTime = time(NULL);
    update_panel();
}

/* ========================= UPDATE GAME ========================= */

void update_game(void) {
    if (paused || gameOver) return;

    dir = nextDir;
    int nx=snake[0].x, ny=snake[0].y;
    if      (dir==DIR_UP)    ny--;
    else if (dir==DIR_RIGHT) nx++;
    else if (dir==DIR_DOWN)  ny++;
    else if (dir==DIR_LEFT)  nx--;

    /* colisao parede */
    if (nx<1||nx>WIDTH||ny<=TOP||ny>=HEIGHT) { gameOver=1; return; }
    /* colisao obstaculo */
    if (is_obstacle(nx, ny)) { gameOver=1; return; }

    int fi = fruit_at(nx, ny);

    if (fi==-1) {
        for (int i=0;i<snakeLen-1;i++)
            if (snake[i].x==nx && snake[i].y==ny) { gameOver=1; return; }
    } else {
        for (int i=0;i<snakeLen;i++)
            if (snake[i].x==nx && snake[i].y==ny) { gameOver=1; return; }
    }

    draw_body(snake[0].x, snake[0].y);
    Segment oldTail = snake[snakeLen-1];
    for (int i=snakeLen;i>0;i--) snake[i]=snake[i-1];
    snake[0].x=nx; snake[0].y=ny;

    if (fi != -1) {
        int rarity = fruits[fi].rarity;
        score   += fruits[fi].value;
        snakeLen++;
        if (snakeLen >= MAX_SNAKE) snakeLen = MAX_SNAKE-1;
        fruitsEaten++;
        comboCount++;

        int newLevel = score/LEVEL_STEP + 1;
        int didLevel = (newLevel > level);
        if (didLevel) {
            level = newLevel;
            speedMs -= 8;
            if (speedMs < MIN_SPEED) speedMs = MIN_SPEED;
        }

        spawn_fruit(fi);
        draw_tail_seg(snake[snakeLen-1].x, snake[snakeLen-1].y);
        draw_head(nx, ny);
        update_panel();
        flash_eat(rarity);
        if (didLevel) anim_level_up();
    } else {
        erase_cell(oldTail.x, oldTail.y);
        draw_tail_seg(snake[snakeLen-1].x, snake[snakeLen-1].y);
        draw_head(nx, ny);

        int elapsed=(int)(time(NULL)-startTime)-pausedSeconds;
        if (elapsed!=lastElapsed || lastScore!=score) update_panel();
    }
}

/* ========================= INPUT GAME ========================= */

void input_game(GameState *state) {
    if (!_kbhit()) return;
    int k = _getch();
    if (k==0||k==224) {
        k = _getch();
        if      (k==72 && dir!=DIR_DOWN)  nextDir=DIR_UP;
        else if (k==77 && dir!=DIR_LEFT)  nextDir=DIR_RIGHT;
        else if (k==80 && dir!=DIR_UP)    nextDir=DIR_DOWN;
        else if (k==75 && dir!=DIR_RIGHT) nextDir=DIR_LEFT;
        return;
    }
    if      ((k=='w'||k=='W') && dir!=DIR_DOWN)  nextDir=DIR_UP;
    else if ((k=='d'||k=='D') && dir!=DIR_LEFT)  nextDir=DIR_RIGHT;
    else if ((k=='s'||k=='S') && dir!=DIR_UP)    nextDir=DIR_DOWN;
    else if ((k=='a'||k=='A') && dir!=DIR_RIGHT) nextDir=DIR_LEFT;
    else if (k=='p'||k=='P') {
        if (!paused) {
            paused=1; pauseStart=time(NULL);
            update_panel(); draw_pause_overlay();
        } else {
            paused=0; pausedSeconds+=(int)(time(NULL)-pauseStart);
            clear_pause_overlay(); update_panel();
        }
    } else if (k==27) { /* ESC volta ao menu */
        *state = STATE_NAME;
    }
}

/* ========================= TELA: NOME ========================= */

static const char *TITLE_ART[6] = {
    "  _____ _   _          _  _______",
    " / ____| \\ | |   /\\   | |/ /  ___|",
    "| (___ |  \\| |  /  \\  | ' /| |__  ",
    " \\___ \\| . ` | / /\\ \\ |  < |  __| ",
    " ____) | |\\  |/ ____ \\| . \\| |___ ",
    "|_____/|_| \\_/_/    \\_\\_|\\_\\_____|",
};

void render_name_screen(void) {
    clear_screen();
    int L=10, R=69, T=1, B=24, cx=(L+R)/2;

    draw_box_double(L, T, R, B, 10);
    clear_inside(L, T, R, B);

    /* ASCII art */
    int cols[6]={10,10,11,11,10,10};
    for (int r=0;r<6;r++) {
        int len=(int)strlen(TITLE_ART[r]);
        gotoxy(cx-len/2, T+2+r);
        set_color(cols[r]); printf("%s", TITLE_ART[r]);
    }
    set_color(C_RESET);

    /* subtitulo */
    char sub[64];
    snprintf(sub, sizeof(sub), "%s  Digite seu nome  %s", SYM_SNAKE_TITLE, SYM_SNAKE_TITLE);
    center_text(L, R, T+9, C_TITLE, sub);
    draw_sep(L, T+10, R, 10);

    /* campo nome */
    center_text(L, R, T+12, C_NORMAL, "Digite seu nome e pressione ENTER para confirmar");

    /* box de input */
    int bL=cx-14, bR=cx+14;
    draw_box_single(bL, T+13, bR, T+15, 11);
    gotoxy(bL+2, T+14);
    set_color(C_PANEL_VAL);

    /* highscore */
    {
        int rec=best_score();
        char rs[48];
        snprintf(rs, sizeof(rs), "%s  Recorde atual:  %06d", SYM_TROPHY, rec);
        center_text(L, R, T+17, rec>0?14:8, rs);
    }

    show_cursor();
    fflush(stdout);

    /* Leitura do nome char a char via _getch para evitar bugs do stdin no console */
    int pos = 0;
    memset(playerName, 0, sizeof(playerName));
    while (1) {
        int k = _getch();
        if (k == 13) { /* ENTER */
            break;
        } else if ((k == 8 || k == 127) && pos > 0) { /* BACKSPACE */
            pos--;
            playerName[pos] = '\0';
            gotoxy(bL+2+pos, T+14);
            putchar(' ');
            gotoxy(bL+2+pos, T+14);
            fflush(stdout);
        } else if (k >= 32 && k <= 126 && pos < 24) { /* char imprimivel */
            playerName[pos] = (char)k;
            pos++;
            playerName[pos] = '\0';
            gotoxy(bL+2+pos-1, T+14);
            set_color(C_PANEL_VAL);
            putchar(k);
            fflush(stdout);
        }
    }
    if (pos == 0) strcpy(playerName, "Jogador");
    hide_cursor();
}

/* ========================= TELA: DIFICULDADE ========================= */

static int diffNeedsRedraw  = 1;
static int diffLastIndex    = -1;

void render_diff_screen(void) {
    if (diffNeedsRedraw) {
        clear_screen();
        int L=10, R=69, T=1, B=24, cx=(L+R)/2;

        draw_box_double(L, T, R, B, 11);
        clear_inside(L, T, R, B);

        /* titulo */
        char title[64];
        snprintf(title, sizeof(title), "%s  SNAKE GAME  %s", SYM_SNAKE_TITLE, SYM_SNAKE_TITLE);
        center_text(L, R, T+2, C_TITLE, title);

        char sub[48];
        snprintf(sub, sizeof(sub), "%s  Escolha a dificuldade  %s", SYM_CTRL, SYM_CTRL);
        center_text(L, R, T+3, 8, sub);
        draw_sep(L, T+4, R, 11);

        /* descricoes */
        center_text(L, R, T+13, 8, "Facil   = cobra lenta");
        center_text(L, R, T+14, 8, "Normal  = velocidade media");
        center_text(L, R, T+15, 8, "Dificil = cobra rapida, com obstaculos");
        draw_sep(L, T+16, R, 11);

        center_text(L, R, T+17, 8, "W / S  ou Setas     MOVER");
        center_text(L, R, T+18, 8, "ENTER               CONFIRMAR");

        /* nome do jogador */
        char nm[48];
        snprintf(nm, sizeof(nm), "%s  Jogador: %s", SYM_PERSON, playerName);
        center_text(L, R, T+20, 11, nm);

        /* recorde */
        int rec=best_score();
        char rs[48];
        snprintf(rs, sizeof(rs), "%s  Recorde: %06d", SYM_TROPHY, rec);
        center_text(L, R, T+21, rec>0?14:8, rs);

        diffNeedsRedraw = 0;
        diffLastIndex   = -1;
    }

    if (diffLastIndex != menuIndex) {
        int L=10, R=69, T=1;
        const char *opts[]  = { "FACIL", "NORMAL", "DIFICIL" };
        const char *icons[] = { SYM_SPEED_SLOW, SYM_SPEED_MED, SYM_SPEED_FAST };
        int hiCol[] = { 10, 14, 12 };

        for (int i=0;i<3;i++) {
            int oy = T+6 + i*2;
            gotoxy(L+2, oy);
            for (int x=L+2;x<R-1;x++) putchar(' ');

            if (i==menuIndex) {
                char line[48];
                snprintf(line, sizeof(line), "[ %s  %s ]", icons[i], opts[i]);
                gotoxy(L+3, oy); set_color(hiCol[i]); printf("<<");
                gotoxy(R-4, oy); set_color(hiCol[i]); printf(">>");
                center_text(L, R, oy, hiCol[i], line);
            } else {
                char line[48];
                snprintf(line, sizeof(line), "%s  %s", icons[i], opts[i]);
                center_text(L, R, oy, 8, line);
            }
        }
        diffLastIndex = menuIndex;
    }
}

void input_diff(GameState *state) {
    if (!_kbhit()) return;
    int k = _getch();
    if (k==0||k==224) {
        k = _getch();
        if      (k==72) { menuIndex--; if (menuIndex<0) menuIndex=2; diffLastIndex=-1; }
        else if (k==80) { menuIndex++; if (menuIndex>2) menuIndex=0; diffLastIndex=-1; }
        return;
    }
    if      (k=='w'||k=='W') { menuIndex--; if (menuIndex<0) menuIndex=2; diffLastIndex=-1; }
    else if (k=='s'||k=='S') { menuIndex++; if (menuIndex>2) menuIndex=0; diffLastIndex=-1; }
    else if (k==13) {
        difficulty = menuIndex+1;
        menuIndex  = 0;
        goNeedsRedraw=1; goLastIndex=-1;
        init_game();
        *state = STATE_PLAYING;
    }
}

/* ========================= TELA: GAME OVER ========================= */

void render_gameover_screen(void) {
    if (goNeedsRedraw) {
        clear_screen();
        int L=10, R=69, T=1, B=24;

        draw_box_double(L, T, R, B, 12);
        clear_inside(L, T, R, B);

        char go[64];
        snprintf(go, sizeof(go), "%s  G A M E   O V E R  %s", SYM_SKULL, SYM_SKULL);
        center_text(L, R, T+1, 12, go);
        draw_sep(L, T+2, R, 12);

        int elapsed=(int)(pauseStart>startTime ? pauseStart-startTime : time(NULL)-startTime)-pausedSeconds;
        if (elapsed<0) elapsed=0;

        char buf[64];
        snprintf(buf, sizeof(buf), "%s  Jogador  >>  %s", SYM_PERSON, playerName);
        center_text(L, R, T+4,  11, buf);
        snprintf(buf, sizeof(buf), "%s  Score    >>  %06d", SYM_FIRE,  score);
        center_text(L, R, T+6,  14, buf);
        snprintf(buf, sizeof(buf), "%s  Nivel    >>  %d",   SYM_LEVEL, level);
        center_text(L, R, T+8,  10, buf);
        snprintf(buf, sizeof(buf), "%s  Tempo    >>  %02d:%02d", SYM_CLOCK, elapsed/60, elapsed%60);
        center_text(L, R, T+10, 13, buf);
        snprintf(buf, sizeof(buf), "%s  Frutas   >>  %d",   SYM_APPLE, fruitsEaten);
        center_text(L, R, T+12, 11, buf);
        snprintf(buf, sizeof(buf), "%s  Combo    >>  %dx",  SYM_HEART, comboCount);
        center_text(L, R, T+14, 12, buf);

        if (score>0 && score>=best_score()) {
            draw_sep(L, T+15, R, 14);
            char rec[64];
            snprintf(rec, sizeof(rec), "%s  N O V O   R E C O R D E  %s", SYM_TROPHY, SYM_TROPHY);
            center_text(L, R, T+16, 14, rec);
        }

        draw_sep(L, B-3, R, 12);
        center_text(L, R, B-2, 8, "W / S   MOVER        ENTER   CONFIRMAR");

        goNeedsRedraw = 0;
        goLastIndex   = -1;
    }

    if (goLastIndex != gameOverIndex) {
        int L=10, R=69, B=24;
        const char *opts[] = { "JOGAR  NOVAMENTE", "VOLTAR  AO  MENU" };
        const char *icons[] = { SYM_CTRL, SYM_SNAKE_TITLE };
        int hiCol[] = { 10, 8 };

        for (int i=0;i<2;i++) {
            int oy=B-5+i*2;
            gotoxy(L+2, oy);
            for (int x=L+2;x<R-1;x++) putchar(' ');
            if (i==gameOverIndex) {
                char line[48];
                snprintf(line, sizeof(line), "[ %s %s ]", icons[i], opts[i]);
                gotoxy(L+3, oy); set_color(hiCol[i]); printf("<<");
                gotoxy(R-4, oy); set_color(hiCol[i]); printf(">>");
                center_text(L, R, oy, hiCol[i], line);
            } else {
                char line[48];
                snprintf(line, sizeof(line), "%s %s", icons[i], opts[i]);
                center_text(L, R, oy, 8, line);
            }
        }
        goLastIndex = gameOverIndex;
    }
}

void input_gameover(GameState *state) {
    if (!_kbhit()) return;
    int k=_getch();
    if (k==0||k==224) {
        k=_getch();
        if      (k==72) gameOverIndex=0;
        else if (k==80) gameOverIndex=1;
        goLastIndex=-1; return;
    }
    if      (k=='w'||k=='W') { gameOverIndex=0; goLastIndex=-1; }
    else if (k=='s'||k=='S') { gameOverIndex=1; goLastIndex=-1; }
    else if (k==13) {
        if (gameOverIndex==0) {
            goNeedsRedraw=1; goLastIndex=-1;
            menuIndex=0; diffNeedsRedraw=1; diffLastIndex=-1;
            *state = STATE_DIFF;
        } else {
            goNeedsRedraw=1;
            menuIndex=0; diffNeedsRedraw=1; diffLastIndex=-1;
            *state = STATE_NAME;
        }
    }
}

/* ========================= TELA: RANKING ========================= */

static int rankNeedsRedraw = 1;

void render_ranking_screen(void) {
    if (!rankNeedsRedraw) return;
    clear_screen();
    int L=10, R=69, T=1, B=24;
    draw_box_double(L, T, R, B, 14);
    clear_inside(L, T, R, B);

    char hof[64];
    snprintf(hof, sizeof(hof), "%s  H A L L   O F   F A M E  %s", SYM_TROPHY, SYM_TROPHY);
    center_text(L, R, T+1, 14, hof);
    draw_sep(L, T+2, R, 14);
    center_text(L, R, T+3, 8, "#      NOME                     SCORE");
    draw_sep(L, T+4, R, 8);

    int count=0; load_ranking(&count);
    if (count==0) {
        center_text(L, R, T+13, 8, "- - -  SEM SCORES  - - -");
    } else {
        const char *pos[]    = {"1ST","2ND","3RD","4TH","5TH"};
        const char *medals[] = {SYM_CROWN, SYM_TROPHY, SYM_HEART, "", ""};
        int posCol[]         = {14, 11, 13, 7, 7};
        for (int i=0;i<count;i++) {
            char line[80];
            int y=T+6+i*3;
            if (i==0) {
                set_color(14);
                gotoxy(L+2, y-1); for (int x=L+2;x<R-1;x++) printf("%s", BOX_DH);
                gotoxy(L+2, y+1); for (int x=L+2;x<R-1;x++) printf("%s", BOX_DH);
                set_color(C_RESET); fflush(stdout);
            }
            snprintf(line, sizeof(line), "%s [%s]   %-18s   %06d",
                     medals[i], pos[i], ranking[i].name, ranking[i].score);
            center_text(L, R, y, posCol[i], line);
        }
    }
    draw_sep(L, B-2, R, 14);
    center_text(L, R, B-1, 8, "ENTER / ESC     VOLTAR AO MENU");
    rankNeedsRedraw=0;
}

void input_ranking(GameState *state) {
    if (!_kbhit()) return;
    int k=_getch();
    if (k==13||k==27) {
        rankNeedsRedraw=1;
        diffNeedsRedraw=1; diffLastIndex=-1;
        *state = STATE_NAME;
    }
}

/* ========================= MAIN ========================= */

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hConsole==INVALID_HANDLE_VALUE) { printf("Erro console.\n"); return 1; }

    COORD bufSize = { (SHORT)CON_COLS, (SHORT)CON_ROWS };
    SetConsoleScreenBufferSize(hConsole, bufSize);
    SMALL_RECT wr = { 0, 0, (SHORT)(CON_COLS-1), (SHORT)(CON_ROWS-1) };
    SetConsoleWindowInfo(hConsole, TRUE, &wr);
    SetConsoleTitleA("SNAKE GAME");

    srand((unsigned int)time(NULL));
    hide_cursor();

    GameState state = STATE_NAME;

    while (state != STATE_EXIT) {

        if (state == STATE_NAME) {
            render_name_screen();   /* bloqueia ate ENTER */
            diffNeedsRedraw=1; diffLastIndex=-1;
            menuIndex=0;
            state = STATE_DIFF;
        }

        else if (state == STATE_DIFF) {
            render_diff_screen();
            input_diff(&state);
            Sleep(30);
        }

        else if (state == STATE_PLAYING) {
            input_game(&state);
            if (state != STATE_PLAYING) {
                diffNeedsRedraw=1; diffLastIndex=-1;
                menuIndex=0;
                continue;
            }
            if (!paused) {
                update_game();
                if (gameOver) {
                    anim_death();
                    insert_ranking(playerName, score);
                    gameOverIndex=0; goNeedsRedraw=1; goLastIndex=-1;
                    state = STATE_GAMEOVER;
                } else {
                    Sleep(speedMs);
                }
            } else {
                Sleep(50);
            }
        }

        else if (state == STATE_GAMEOVER) {
            render_gameover_screen();
            input_gameover(&state);
            Sleep(50);
        }

        else if (state == STATE_RANKING) {
            render_ranking_screen();
            input_ranking(&state);
            Sleep(50);
        }
    }

    show_cursor();
    clear_screen();
    set_color(C_RESET);
    return 0;
}
