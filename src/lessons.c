#include "lessons.h"

static void draw_page_1_intro(void) {
    ui_header("Ch.3 - Stats a 2 variables", "1/5");

    ui_text(10, 34, "Definition : Serie a 2 variables", false, COL_AMBER, COL_BG);
    ui_text(10, 50, "A chaque individu on associe un", false, COL_TEXT, COL_BG);
    ui_text(10, 64, "couple (xi ; yi) de deux caracteres.", false, COL_TEXT, COL_BG);

    ui_text(10, 84, "Exemple du cours (vehicule utilitaire) :", false, COL_BLUE_LT, COL_BG);

    /* Mini table: 9 points from course sheet */
    int tx = 8, ty = 102, cw = 30, rh = 20;
    ui_fill_rect(tx, ty, 304, rh * 2 + 1, COL_SURFACE);
    ui_draw_rect(tx, ty, 304, rh * 2 + 1, COL_BORDER);
    ui_fill_rect(tx, ty + rh, 304, 1, COL_BORDER);

    ui_text(tx + 4, ty + 3, "xi", false, COL_AMBER, COL_SURFACE);
    ui_text(tx + 4, ty + rh + 3, "yi", false, COL_AMBER, COL_SURFACE);

    static const char * xs[9] = {"10", "20", "30", "40", "50", "60", "70", "80", "90"};
    static const char * ys[9] = {"16.5", "11.5", "9", "7.5", "6.8", "6.6", "7", "7.5", "9"};

    for (int i = 0; i < 9; i++) {
        int cx = tx + 28 + i * cw;
        ui_fill_rect(cx, ty, 1, rh * 2 + 1, COL_BORDER);
        ui_text(cx + 3, ty + 3, xs[i], false, COL_TEXT, COL_SURFACE);
        ui_text(cx + 2, ty + rh + 3, ys[i], false, COL_TEXT, COL_SURFACE);
    }

    ui_text(10, 152, "xi : Vitesse (km/h)", false, COL_MUTED, COL_BG);
    ui_text(10, 166, "yi : Consommation (L/100 km)", false, COL_MUTED, COL_BG);
    ui_text(10, 184, "1er point : M1(10 ; 16.5)  (9 points)", false, COL_GREEN, COL_BG);
    ui_text(10, 198, "Nuage non affine : conso min a 60km/h", false, COL_MUTED, COL_BG);

    ui_footer("Gauche/Droite: Page  |  BACK: Menu");
}

static void draw_page_2_point_moyen(void) {
    ui_header("I - Nuage & Point moyen", "2/5");

    ui_text(10, 34, "Nuage de points :", false, COL_AMBER, COL_BG);
    ui_text(10, 50, "Dans un repere orthogonal, ensemble", false, COL_TEXT, COL_BG);
    ui_text(10, 64, "des points Mi(xi ; yi) de la serie.", false, COL_TEXT, COL_BG);

    /* Card for G(x_bar ; y_bar) */
    ui_fill_rect(10, 86, 300, 96, COL_SURFACE);
    ui_draw_rect(10, 86, 300, 96, COL_BLUE);

    ui_text(18, 94, "Point moyen G(", false, COL_AMBER, COL_SURFACE);
    ui_text_bar(116, 94, 'x', COL_AMBER, COL_SURFACE);
    ui_text(124, 94, " ; ", false, COL_AMBER, COL_SURFACE);
    ui_text_bar(145, 94, 'y', COL_AMBER, COL_SURFACE);
    ui_text(153, 94, ") :", false, COL_AMBER, COL_SURFACE);

    ui_text_bar(20, 118, 'x', COL_TEXT, COL_SURFACE);
    ui_text(30, 118, "= (x1 + x2 + ... + xn) / n", false, COL_TEXT, COL_SURFACE);

    ui_text_bar(20, 140, 'y', COL_TEXT, COL_SURFACE);
    ui_text(30, 140, "= (y1 + y2 + ... + yn) / n", false, COL_TEXT, COL_SURFACE);

    ui_text(20, 162, "Sur l'exemple : G(50 ; 9.04)", false, COL_GREEN, COL_SURFACE);

    ui_text(10, 192, "Astuce : G est le centre de gravite", false, COL_MUTED, COL_BG);
    ui_text(10, 206, "du nuage de points.", false, COL_MUTED, COL_BG);

    ui_footer("Gauche/Droite: Page  |  BACK: Menu");
}

static void draw_page_3_ajustements(void) {
    ui_header("II-1 - Ajustement de y en x", "3/5");

    ui_text(10, 34, "Definition :", false, COL_AMBER, COL_BG);
    ui_text(10, 49, "Chercher une fonction f dont la courbe", false, COL_TEXT, COL_BG);
    ui_text(10, 63, "est la plus proche possible du nuage.", false, COL_TEXT, COL_BG);

    /* 3 mini-boxes for the 3 shapes from page 2 of course sheet */
    int bw = 94, bh = 104, by = 84;
    int bx[3] = {10, 113, 216};
    static const char * labels[3] = {"Affine", "2nd degre", "Inverse"};

    for (int k = 0; k < 3; k++) {
        ui_fill_rect(bx[k], by, bw, bh, COL_SURFACE);
        ui_draw_rect(bx[k], by, bw, bh, COL_BORDER);
        /* Axes inside box */
        int ox = bx[k] + 12;
        int oy = by + 76;
        ui_line(ox, oy, bx[k] + bw - 8, oy, COL_MUTED);
        ui_line(ox, oy, ox, by + 10, COL_MUTED);

        if (k == 0) {
            /* Affine: straight line + scattered crosses */
            ui_line(ox + 4, oy - 6, ox + 70, oy - 58, COL_RED);
            int px[6] = {10, 22, 34, 46, 56, 66};
            int py[6] = {13, 18, 32, 36, 48, 53};
            for (int i = 0; i < 6; i++) ui_cross(ox + px[i], oy - py[i], 2, COL_BLUE_LT);
        } else if (k == 1) {
            /* 2nd degre: parabola */
            for (int t = 0; t < 62; t += 2) {
                int y1 = (t * t) / 68;
                int y2 = ((t + 2) * (t + 2)) / 68;
                ui_line(ox + 4 + t, oy - 4 - y1, ox + 6 + t, oy - 4 - y2, COL_RED);
            }
            int px[5] = {12, 26, 38, 50, 60};
            int py[5] = {7, 13, 25, 42, 55};
            for (int i = 0; i < 5; i++) ui_cross(ox + px[i], oy - py[i], 2, COL_BLUE_LT);
        } else {
            /* Inverse: hyperbola */
            for (int t = 6; t < 64; t += 3) {
                int y1 = 360 / t;
                int y2 = 360 / (t + 3);
                if (y1 > 60) y1 = 60;
                if (y2 > 60) y2 = 60;
                ui_line(ox + t, oy - y1, ox + t + 3, oy - y2, COL_RED);
            }
            int px[5] = {10, 18, 30, 44, 58};
            int py[5] = {38, 22, 14, 10, 8};
            for (int i = 0; i < 5; i++) ui_cross(ox + px[i], oy - py[i], 2, COL_BLUE_LT);
        }

        ui_text(bx[k] + 10, by + 84, labels[k], false, COL_TEXT, COL_SURFACE);
    }

    ui_text(10, 196, "On choisit le modele selon l'allure.", false, COL_MUTED, COL_BG);
    ui_footer("Gauche/Droite: Page  |  BACK: Menu");
}

static void draw_page_4_moindres_carres(void) {
    ui_header("II-2 - Moindres carres", "4/5");

    /* Left text column */
    ui_text(8, 34, "On minimise la somme :", false, COL_AMBER, COL_BG);
    ui_text(8, 50, "S = M1P1^2 + ... + MnPn^2", false, COL_TEXT, COL_BG);
    ui_text(8, 66, "ecarts verticaux entre", false, COL_MUTED, COL_BG);
    ui_text(8, 80, "Mi(xi;yi) et Pi sur D.", false, COL_MUTED, COL_BG);

    /* Right diagram box */
    int dx = 186, dy = 34, dw = 126, dh = 98;
    ui_fill_rect(dx, dy, dw, dh, COL_SURFACE);
    ui_draw_rect(dx, dy, dw, dh, COL_BORDER);
    int ox = dx + 12, oy = dy + dh - 14;
    ui_line(ox, oy, dx + dw - 8, oy, COL_MUTED);
    ui_line(ox, oy, ox, dy + 8, COL_MUTED);

    /* Regression line D */
    ui_line(ox + 4, oy - 12, ox + 100, oy - 68, COL_RED);
    ui_text(ox + 92, oy - 78, "D", false, COL_RED, COL_SURFACE);

    /* Points Mi and vertical segments MiPi */
    int pxs[4] = {18, 42, 68, 90};
    int pys[4] = {38, 16, 66, 50};
    for (int i = 0; i < 4; i++) {
        int line_y = 12 + (56 * (pxs[i] - 4)) / 96;
        ui_dashed_vline(ox + pxs[i], oy - pys[i], oy - line_y, COL_GREEN);
        ui_cross(ox + pxs[i], oy - pys[i], 2, COL_BLUE_LT);
        ui_pixel(ox + pxs[i], oy - line_y, COL_WHITE);
    }
    /* Point moyen G on line */
    ui_circle_filled(ox + 54, oy - 41, 3, COL_AMBER);
    ui_text(ox + 58, oy - 38, "G", false, COL_AMBER, COL_SURFACE);
    ui_text(ox + 12, oy - 52, "M1", false, COL_BLUE_LT, COL_SURFACE);

    /* Theorem box */
    ui_fill_rect(8, 140, 304, 72, COL_SURFACE);
    ui_draw_rect(8, 140, 304, 72, COL_AMBER);
    ui_text(14, 146, "Theoreme (admis) :", false, COL_AMBER, COL_SURFACE);
    ui_text(14, 162, "La droite de regression y = ax + b", false, COL_TEXT, COL_SURFACE);
    ui_text(14, 176, "passe toujours par le point moyen G.", false, COL_TEXT, COL_SURFACE);
    ui_text(14, 193, "a et b sont calcules a la calculatrice.", false, COL_MUTED, COL_SURFACE);

    ui_footer("Gauche/Droite: Page  |  BACK: Menu");
}

static void draw_page_5_interp(void) {
    ui_header("III - Qualite & Previsions", "5/5");

    ui_fill_rect(8, 34, 304, 52, COL_SURFACE);
    ui_draw_rect(8, 34, 304, 52, COL_BORDER);
    ui_text(14, 40, "Qualite de l'ajustement (r et r^2) :", false, COL_AMBER, COL_SURFACE);
    ui_text(14, 56, "Plus |r| ou r^2 est proche de 1,", false, COL_TEXT, COL_SURFACE);
    ui_text(14, 70, "plus l'ajustement affine est fiable.", false, COL_TEXT, COL_SURFACE);

    ui_fill_rect(8, 94, 304, 118, COL_SURFACE);
    ui_draw_rect(8, 94, 304, 118, COL_BLUE);
    ui_text(14, 100, "Estimer une valeur avec y = ax + b :", false, COL_BLUE_LT, COL_SURFACE);

    ui_badge(14, 118, "INTERPOLATION", COL_BLACK, COL_GREEN);
    ui_text(124, 120, "x dans [min(xi);max(xi)]", false, COL_TEXT, COL_SURFACE);

    ui_badge(14, 142, "EXTRAPOLATION", COL_BLACK, COL_AMBER);
    ui_text(124, 144, "x hors de l'intervalle", false, COL_TEXT, COL_SURFACE);

    ui_text(14, 168, "Trouver y depuis x : y = a * x + b", false, COL_TEXT, COL_SURFACE);
    ui_text(14, 184, "Trouver x depuis y : x = (y - b) / a", false, COL_TEXT, COL_SURFACE);
    ui_text(14, 198, "Testez-le dans le module 4 !", false, COL_MUTED, COL_SURFACE);

    ui_footer("Gauche/Droite: Page  |  BACK: Menu");
}

void lessons_draw_ch3(int page) {
    ui_clear(COL_BG);
    switch (page) {
        case 0: draw_page_1_intro(); break;
        case 1: draw_page_2_point_moyen(); break;
        case 2: draw_page_3_ajustements(); break;
        case 3: draw_page_4_moindres_carres(); break;
        default: draw_page_5_interp(); break;
    }
}
