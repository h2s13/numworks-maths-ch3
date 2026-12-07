#ifndef UI_H
#define UI_H

#include "eadk.h"
#include <stdbool.h>
#include <stddef.h>

/* Palette haute lisibilite (3 couleurs + neutres) */
#define COL_BG        RGB565(15, 23, 42)
#define COL_SURFACE   RGB565(30, 41, 59)
#define COL_SURFACE2  RGB565(43, 56, 78)
#define COL_BORDER    RGB565(71, 85, 105)
#define COL_TEXT      RGB565(248, 250, 252)
#define COL_MUTED     RGB565(148, 163, 184)
#define COL_BLUE      RGB565(59, 130, 246)
#define COL_BLUE_LT   RGB565(96, 165, 250)
#define COL_AMBER     RGB565(245, 158, 11)
#define COL_RED       RGB565(239, 68, 68)
#define COL_GREEN     RGB565(34, 197, 94)
#define COL_WHITE     RGB565(255, 255, 255)
#define COL_BLACK     RGB565(0, 0, 0)

/* Keyboard edge detection */
typedef struct {
    eadk_keyboard_state_t prev;
    eadk_keyboard_state_t curr;
} input_state_t;

void input_init(input_state_t * in);
void input_poll(input_state_t * in);
bool key_pressed(const input_state_t * in, eadk_key_t key);
bool key_held(const input_state_t * in, eadk_key_t key);

/* Drawing primitives */
void ui_clear(eadk_color_t color);
void ui_fill_rect(int x, int y, int w, int h, eadk_color_t color);
void ui_draw_rect(int x, int y, int w, int h, eadk_color_t color);
void ui_pixel(int x, int y, eadk_color_t color);
void ui_line(int x0, int y0, int x1, int y1, eadk_color_t color);
void ui_dashed_vline(int x, int y0, int y1, eadk_color_t color);
void ui_cross(int cx, int cy, int r, eadk_color_t color);
void ui_circle_filled(int cx, int cy, int r, eadk_color_t color);

/* Text & layout helpers (strict ASCII only) */
void ui_text(int x, int y, const char * txt, bool large, eadk_color_t fg, eadk_color_t bg);
void ui_text_bar(int x, int y, char letter, eadk_color_t fg, eadk_color_t bg);
void ui_header(const char * title, const char * right_tag);
void ui_footer(const char * hint);
void ui_badge(int x, int y, const char * txt, eadk_color_t fg, eadk_color_t bg);

/* Compact float formatter (safe with nano.specs without _printf_float) */
void fmt_double(char * buf, size_t buf_size, double val, int decimals);
void fmt_int(char * buf, size_t buf_size, int val);

/* Keypad numeric input helper: returns true if buffer changed */
bool ui_handle_num_input(const input_state_t * in, char * buf, size_t max_len);
bool ui_parse_double(const char * buf, double * out_val);

#endif
