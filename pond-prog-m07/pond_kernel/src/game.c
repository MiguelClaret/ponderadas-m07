#include "game.h"
#include "vga.h"
#include "keyboard.h"
#include "util.h"

#define ROWS 6
#define COLS 5

#define COL_TEXT    0x0F
#define COL_NOTE    0x07
#define COL_CORRECT 0x20
#define COL_PRESENT 0x60
#define COL_ABSENT  0x08

static const char* wordlist[] = {
    "mundo","carta", "tango","plano","nuvem"
};
#define NWORDS (sizeof(wordlist)/sizeof(wordlist[0]))
static int secret_idx = 0;
static const char* secret = 0;

static char grid[ROWS][COLS];
static uint8_t colors[ROWS][COLS];
static int cur_r = 0, cur_c = 0;
static int game_over = 0;

static const int GRID_ROW0 = 4;
static const int GRID_COL0 = 30;

static void draw_cell(int r, int c, char ch, uint8_t attr) {
    vga_put_at(GRID_ROW0 + r, GRID_COL0 + c*2, ch, attr);
}

static void draw_board(void) {
    vga_print_at(0, 0, "Termo do Claret", COL_TEXT);
    vga_print_at(1, 0, "Digite algo no teclado...", COL_TEXT);
    vga_print_at(2, 0, "TERMO: 5 letras, 6 tentativas. ENTER --> envia, BKSP --> apaga", COL_NOTE);
    for (int r=0;r<ROWS;r++)
        for (int c=0;c<COLS;c++)
            draw_cell(r, c, ' ', COL_TEXT);
}

static void evaluate_and_color(int row) {
    uint8_t mark[COLS] = {0};
    int freq[26] = {0};

    for (int i=0;i<COLS;i++) {
        if (grid[row][i] == secret[i]) mark[i]=2;
        else { int idx = secret[i]-'a'; if (idx>=0&&idx<26) freq[idx]++; }
    }
    for (int i=0;i<COLS;i++) if (!mark[i]) {
        int gi = grid[row][i]-'a';
        if (gi>=0 && gi<26 && freq[gi]>0) { mark[i]=1; freq[gi]--; }
        else mark[i]=0;
    }
    int all_ok = 1;
    for (int i=0;i<COLS;i++) {
        uint8_t col = (mark[i]==2)?COL_CORRECT: (mark[i]==1)?COL_PRESENT:COL_ABSENT;
        colors[row][i]=col;
        draw_cell(row,i,grid[row][i]?grid[row][i]:' ',col);
        if (mark[i]!=2) all_ok=0;
    }
    if (all_ok) {
        vga_print_at(ROWS+6,0,"Parabens! Você acertou. Pressione 'r' para jogar de novo.",COL_NOTE);
        game_over=1;
    } else if (row==ROWS-1) {
        char msg[64] = "Fim! A palavra era: ";
        int k=0;
        while (msg[k] != '\0') k++;
        for (int i=0;i<COLS;i++) msg[k++] = secret[i];
        msg[k]=0;
        vga_print_at(ROWS+6,0,msg,COL_NOTE);
        vga_print_at(ROWS+7,0,"Pressione 'r' para jogar de novo.",COL_NOTE);
        game_over=1;
    }
}

void game_init() {
    for (int r=0;r<ROWS;r++)
        for (int c=0;c<COLS;c++) { grid[r][c]=0; colors[r][c]=COL_TEXT; }
    cur_r=0; cur_c=0; game_over=0;
    secret=wordlist[secret_idx];
    secret_idx=(secret_idx+1)%NWORDS;
    vga_clear(0x07);
    draw_board();
}

void game_step(char ch) {
    if (game_over) { if (ch=='r') game_init(); return; }

    if (ch=='\b') {
        if (cur_c>0) { cur_c--; grid[cur_r][cur_c]=0; draw_cell(cur_r,cur_c,' ',COL_TEXT); }
    } else if (ch=='\n') {
        if (cur_c==COLS) {
            evaluate_and_color(cur_r);
            if (!game_over) { cur_r++; cur_c=0; }
        }
    } else {
        if (ch>='a'&&ch<='z') {
            if (cur_c<COLS) {
                grid[cur_r][cur_c]=ch;
                draw_cell(cur_r,cur_c,ch,COL_TEXT);
                cur_c++;
            }
        }
    }
}
