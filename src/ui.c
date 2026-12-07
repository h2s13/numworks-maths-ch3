#include "ui.h"
#include <math.h>
#include <string.h>

void input_init(input_state_t * in) {
    in->curr = eadk_keyboard_scan();
    in->prev = in->curr;
}

void input_poll(input_state_t * in) {
    in->prev = in->curr;
    in->curr = eadk_keyboard_scan();
}

bool key_pressed(const input_state_t * in, eadk_key_t key) {
    return eadk_keyboard_key_down(in->curr, key) && !eadk_keyboard_key_down(in->prev, key);
}

bool key_held(const input_state_t * in, eadk_key_t key) {
    return eadk_keyboard_key_down(in->curr, key);
}

void ui_clear(eadk_color_t color) {
    eadk_rect_t r = {0, 0, EADK_SCREEN_WIDTH, EADK_SCREEN_HEIGHT};
    eadk_display_push_rect_uniform(r, color);
}

void ui_fill_rect(int x, int y, int w, int h, eadk_color_t color) {
    if (w <= 0 || h <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x >= EADK_SCREEN_WIDTH || y >= EADK_SCREEN_HEIGHT) return;
    if (x + w > EADK_SCREEN_WIDTH) w = EADK_SCREEN_WIDTH - x;
    if (y + h > EADK_SCREEN_HEIGHT) h = EADK_SCREEN_HEIGHT - y;
    if (w <= 0 || h <= 0) return;
    eadk_rect_t r = {(uint16_t)x, (uint16_t)y, (uint16_t)w, (uint16_t)h};
    eadk_display_push_rect_uniform(r, color);
}

void ui_draw_rect(int x, int y, int w, int h, eadk_color_t color) {
    ui_fill_rect(x, y, w, 1, color);
    ui_fill_rect(x, y + h - 1, w, 1, color);
    ui_fill_rect(x, y, 1, h, color);
    ui_fill_rect(x + w - 1, y, 1, h, color);
}

void ui_pixel(int x, int y, eadk_color_t color) {
    if (x < 0 || y < 0 || x >= EADK_SCREEN_WIDTH || y >= EADK_SCREEN_HEIGHT) return;
    eadk_rect_t r = {(uint16_t)x, (uint16_t)y, 1, 1};
    eadk_display_push_rect_uniform(r, color);
}

void ui_line(int x0, int y0, int x1, int y1, eadk_color_t color) {
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -((y1 > y0) ? (y1 - y0) : (y0 - y1));
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    while (1) {
        ui_pixel(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void ui_dashed_vline(int x, int y0, int y1, eadk_color_t color) {
    if (y0 > y1) { int t = y0; y0 = y1; y1 = t; }
    for (int y = y0; y <= y1; y++) {
        if (((y - y0) & 3) < 2) {
            ui_pixel(x, y, color);
        }
    }
}

void ui_cross(int cx, int cy, int r, eadk_color_t color) {
    ui_fill_rect(cx - r, cy, 2 * r + 1, 1, color);
    ui_fill_rect(cx, cy - r, 1, 2 * r + 1, color);
}

void ui_circle_filled(int cx, int cy, int r, eadk_color_t color) {
    for (int dy = -r; dy <= r; dy++) {
        for (int dx = -r; dx <= r; dx++) {
            if (dx * dx + dy * dy <= r * r) {
                ui_pixel(cx + dx, cy + dy, color);
            }
        }
    }
}

void ui_text(int x, int y, const char * txt, bool large, eadk_color_t fg, eadk_color_t bg) {
    if (!txt) return;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    eadk_point_t pt = {(uint16_t)x, (uint16_t)y};
    eadk_display_draw_string(txt, pt, large, fg, bg);
}

void ui_text_bar(int x, int y, char letter, eadk_color_t fg, eadk_color_t bg) {
    char s[2] = {letter, '\0'};
    ui_text(x, y, s, false, fg, bg);
    ui_fill_rect(x, y, 7, 1, fg);
}

void ui_header(const char * title, const char * right_tag) {
    ui_fill_rect(0, 0, EADK_SCREEN_WIDTH, 26, COL_SURFACE);
    ui_fill_rect(0, 26, EADK_SCREEN_WIDTH, 2, COL_AMBER);
    ui_text(8, 6, title, false, COL_TEXT, COL_SURFACE);
    if (right_tag && right_tag[0] != '\0') {
        int len = (int)strlen(right_tag);
        int rx = EADK_SCREEN_WIDTH - 8 - len * 7;
        if (rx < 160) rx = 160;
        ui_text(rx, 6, right_tag, false, COL_AMBER, COL_SURFACE);
    }
}

void ui_footer(const char * hint) {
    ui_fill_rect(0, EADK_SCREEN_HEIGHT - 20, EADK_SCREEN_WIDTH, 1, COL_BORDER);
    ui_fill_rect(0, EADK_SCREEN_HEIGHT - 19, EADK_SCREEN_WIDTH, 19, COL_SURFACE);
    ui_text(8, EADK_SCREEN_HEIGHT - 16, hint, false, COL_MUTED, COL_SURFACE);
}

void ui_badge(int x, int y, const char * txt, eadk_color_t fg, eadk_color_t bg) {
    int len = (int)strlen(txt);
    int w = len * 7 + 12;
    ui_fill_rect(x, y, w, 18, bg);
    ui_text(x + 6, y + 2, txt, false, fg, bg);
}

void fmt_int(char * buf, size_t buf_size, int val) {
    if (buf_size == 0) return;
    char tmp[16];
    int idx = 0;
    bool neg = (val < 0);
    unsigned int u = neg ? (unsigned int)(-val) : (unsigned int)val;
    if (u == 0) {
        tmp[idx++] = '0';
    } else {
        while (u > 0 && idx < 14) {
            tmp[idx++] = (char)('0' + (u % 10));
            u /= 10;
        }
    }
    size_t pos = 0;
    if (neg && pos + 1 < buf_size) buf[pos++] = '-';
    while (idx > 0 && pos + 1 < buf_size) {
        buf[pos++] = tmp[--idx];
    }
    buf[pos] = '\0';
}

void fmt_double(char * buf, size_t buf_size, double val, int decimals) {
    if (buf_size == 0) return;
    if (isnan(val) || isinf(val)) {
        strncpy(buf, "N/A", buf_size - 1);
        buf[buf_size - 1] = '\0';
        return;
    }
    if (decimals < 0) decimals = 0;
    if (decimals > 4) decimals = 4;

    bool neg = (val < 0.0);
    if (neg) val = -val;

    double mult = 1.0;
    for (int i = 0; i < decimals; i++) mult *= 10.0;

    long long scaled = (long long)(val * mult + 0.5);
    if (scaled == 0) neg = false;

    long long int_part = scaled / (long long)mult;
    long long frac_part = scaled % (long long)mult;

    char rev[24];
    int rlen = 0;
    if (int_part == 0) {
        rev[rlen++] = '0';
    } else {
        while (int_part > 0 && rlen < 20) {
            rev[rlen++] = (char)('0' + (int_part % 10));
            int_part /= 10;
        }
    }

    size_t pos = 0;
    if (neg && pos + 1 < buf_size) buf[pos++] = '-';
    while (rlen > 0 && pos + 1 < buf_size) {
        buf[pos++] = rev[--rlen];
    }

    if (decimals > 0 && pos + 1 < buf_size) {
        buf[pos++] = '.';
        char fbuf[8];
        for (int i = decimals - 1; i >= 0; i--) {
            fbuf[i] = (char)('0' + (frac_part % 10));
            frac_part /= 10;
        }
        /* Trim trailing zeros if decimals >= 2? Keep clean fixed precision for math clarity */
        for (int i = 0; i < decimals && pos + 1 < buf_size; i++) {
            buf[pos++] = fbuf[i];
        }
    }
    buf[pos] = '\0';
}

bool ui_handle_num_input(const input_state_t * in, char * buf, size_t max_len) {
    size_t len = strlen(buf);

    if (key_pressed(in, eadk_key_backspace)) {
        if (len > 0) {
            buf[len - 1] = '\0';
            return true;
        }
        return false;
    }

    if (len + 1 >= max_len) return false;

    char ch = '\0';
    if (key_pressed(in, eadk_key_zero)) ch = '0';
    else if (key_pressed(in, eadk_key_one)) ch = '1';
    else if (key_pressed(in, eadk_key_two)) ch = '2';
    else if (key_pressed(in, eadk_key_three)) ch = '3';
    else if (key_pressed(in, eadk_key_four)) ch = '4';
    else if (key_pressed(in, eadk_key_five)) ch = '5';
    else if (key_pressed(in, eadk_key_six)) ch = '6';
    else if (key_pressed(in, eadk_key_seven)) ch = '7';
    else if (key_pressed(in, eadk_key_eight)) ch = '8';
    else if (key_pressed(in, eadk_key_nine)) ch = '9';
    else if (key_pressed(in, eadk_key_dot) || key_pressed(in, eadk_key_comma)) {
        if (strchr(buf, '.') == NULL) ch = '.';
    } else if (key_pressed(in, eadk_key_minus)) {
        if (len == 0) ch = '-';
    }

    if (ch != '\0') {
        buf[len] = ch;
        buf[len + 1] = '\0';
        return true;
    }
    return false;
}

bool ui_parse_double(const char * buf, double * out_val) {
    if (!buf || buf[0] == '\0') return false;
    int i = 0;
    bool neg = false;
    if (buf[i] == '-') { neg = true; i++; }
    if (buf[i] == '\0') return false;

    double int_part = 0.0;
    double frac_part = 0.0;
    double div = 1.0;
    bool in_frac = false;
    bool has_digit = false;

    while (buf[i] != '\0') {
        char c = buf[i++];
        if (c == '.') {
            if (in_frac) return false;
            in_frac = true;
        } else if (c >= '0' && c <= '9') {
            has_digit = true;
            int d = c - '0';
            if (!in_frac) {
                int_part = int_part * 10.0 + (double)d;
            } else {
                div *= 10.0;
                frac_part += (double)d / div;
            }
        } else {
            return false;
        }
    }
    if (!has_digit) return false;
    double res = int_part + frac_part;
    *out_val = neg ? -res : res;
    return true;
}
