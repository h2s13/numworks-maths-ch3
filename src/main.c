#include "eadk.h"
#include "ui.h"
#include "stats.h"
#include "lessons.h"
#include <math.h>
#include <string.h>

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Maths Ch3";
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

typedef enum {
    SCREEN_HOME,
    SCREEN_FUTURE_CHAPTERS,
    SCREEN_CH3_MENU,
    SCREEN_LESSONS,
    SCREEN_CALC,
    SCREEN_EDIT_POINT,
    SCREEN_GRAPH,
    SCREEN_INTERP
} screen_t;

typedef struct {
    screen_t screen;
    int home_sel;
    int ch3_sel;
    int lesson_page;

    dataset_t ds;
    stats_result_t stats;
    int preset_id;      /* 0 = course, 1 = affine */
    int table_sel;
    int table_scroll;

    /* Point editor */
    bool edit_is_new;
    int edit_field;     /* 0 = x, 1 = y */
    char edit_x[16];
    char edit_y[16];
    const char * edit_err;

    /* Graph options */
    bool show_residuals;

    /* Interpolation / Extrapolation */
    int interp_mode;    /* 0 = find y from x, 1 = find x from y */
    char interp_in[16];
    bool interp_has_res;
    double interp_val_in;
    double interp_val_out;
    bool interp_is_inside;
    const char * interp_err;

    bool dirty;
} app_state_t;

/* ---------- Drawing Screens ---------- */

static void draw_home(const app_state_t * app) {
    ui_clear(COL_BG);
    ui_header("Maths NumWorks - Cours", "N0120");

    ui_text(14, 38, "Choisissez un chapitre :", false, COL_MUTED, COL_BG);

    static const char * items[2] = {
        "Chapitre 3 : Stats a 2 variables",
        "Autres chapitres (architecture prete)"
    };
    static const char * subs[2] = {
        "Cours, Nuage, Moindres carres, Interp.",
        "Menu extensible pour ajouter des cours"
    };

    for (int i = 0; i < 2; i++) {
        int y = 60 + i * 64;
        bool sel = (app->home_sel == i);
        eadk_color_t bg = sel ? COL_SURFACE2 : COL_SURFACE;
        eadk_color_t bd = sel ? COL_AMBER : COL_BORDER;
        ui_fill_rect(12, y, 296, 54, bg);
        ui_draw_rect(12, y, 296, 54, bd);
        if (sel) ui_fill_rect(12, y, 4, 54, COL_AMBER);
        ui_text(24, y + 10, items[i], false, sel ? COL_AMBER : COL_TEXT, bg);
        ui_text(24, y + 30, subs[i], false, COL_MUTED, bg);
    }

    ui_text(14, 198, "App C/EADK - Version classe", false, COL_MUTED, COL_BG);
    ui_footer("Haut/Bas: Choisir | OK: Ouvrir | HOME: Quitter");
}

static void draw_future_chapters(void) {
    ui_clear(COL_BG);
    ui_header("Extension multi-chapitres", "Info");

    ui_fill_rect(12, 42, 296, 152, COL_SURFACE);
    ui_draw_rect(12, 42, 296, 152, COL_BORDER);
    ui_text(22, 54, "Structure modulaire prete !", false, COL_AMBER, COL_SURFACE);
    ui_text(22, 78, "Cette app peut contenir tous les", false, COL_TEXT, COL_SURFACE);
    ui_text(22, 94, "chapitres du programme :", false, COL_TEXT, COL_SURFACE);
    ui_text(26, 116, "- Derivees & Primitives", false, COL_BLUE_LT, COL_SURFACE);
    ui_text(26, 132, "- Suites & Exponentielle", false, COL_BLUE_LT, COL_SURFACE);
    ui_text(26, 148, "- Integrales & Probabilites", false, COL_BLUE_LT, COL_SURFACE);
    ui_text(22, 170, "Ajoutez vos fiches dans src/lessons.c", false, COL_MUTED, COL_SURFACE);

    ui_footer("BACK: Retour au menu principal");
}

static void draw_ch3_menu(const app_state_t * app) {
    ui_clear(COL_BG);
    ui_header("Ch.3 - Stats a 2 variables", "Menu");

    static const char * titles[4] = {
        "1. Fiches de cours (5 pages)",
        "2. Calculateur & Tableau (xi;yi)",
        "3. Grapheur (Nuage + Droite + G)",
        "4. Interpolation / Extrapolation"
    };
    static const char * descs[4] = {
        "Nuage, G, 3 formes, Moindres carres",
        "Presets cours/affine + saisie libre",
        "Trace auto + residus MiPi (touche OK)",
        "Estimer y ou x + badge auto"
    };

    for (int i = 0; i < 4; i++) {
        int y = 36 + i * 44;
        bool sel = (app->ch3_sel == i);
        eadk_color_t bg = sel ? COL_SURFACE2 : COL_SURFACE;
        eadk_color_t bd = sel ? COL_AMBER : COL_BORDER;
        ui_fill_rect(10, y, 300, 38, bg);
        ui_draw_rect(10, y, 300, 38, bd);
        if (sel) ui_fill_rect(10, y, 4, 38, COL_AMBER);
        ui_text(20, y + 4, titles[i], false, sel ? COL_AMBER : COL_TEXT, bg);
        ui_text(20, y + 20, descs[i], false, COL_MUTED, bg);
    }

    ui_footer("Haut/Bas + OK: Ouvrir | BACK: Chapitres");
}

static void draw_calc(const app_state_t * app) {
    ui_clear(COL_BG);
    ui_header("Calculateur & Serie", app->ds.name);

    /* Left panel: Points list */
    ui_fill_rect(8, 34, 134, 178, COL_SURFACE);
    ui_draw_rect(8, 34, 134, 178, COL_BORDER);
    ui_text(14, 38, "i   xi      yi", false, COL_AMBER, COL_SURFACE);
    ui_fill_rect(8, 54, 134, 1, COL_BORDER);

    int visible = 8;
    for (int row = 0; row < visible; row++) {
        int idx = app->table_scroll + row;
        if (idx >= app->ds.count) break;
        int ry = 58 + row * 18;
        bool sel = (idx == app->table_sel);
        eadk_color_t bg = sel ? COL_BLUE : COL_SURFACE;
        eadk_color_t fg = sel ? COL_WHITE : COL_TEXT;
        if (sel) ui_fill_rect(10, ry - 1, 130, 17, bg);

        char nbuf[8], xbuf[12], ybuf[12];
        fmt_int(nbuf, sizeof(nbuf), idx + 1);
        fmt_double(xbuf, sizeof(xbuf), app->ds.pts[idx].x, 1);
        fmt_double(ybuf, sizeof(ybuf), app->ds.pts[idx].y, 1);

        ui_text(13, ry, nbuf, false, fg, bg);
        ui_text(34, ry, xbuf, false, fg, bg);
        ui_text(86, ry, ybuf, false, fg, bg);
    }

    /* Right panel: Stats results */
    ui_fill_rect(148, 34, 164, 178, COL_SURFACE);
    ui_draw_rect(148, 34, 164, 178, COL_BORDER);

    if (!app->stats.valid) {
        ui_text(156, 60, "Donnees invalides", false, COL_RED, COL_SURFACE);
        ui_text(156, 78, "(min 2 points, x", false, COL_MUTED, COL_SURFACE);
        ui_text(156, 94, "non tous egaux)", false, COL_MUTED, COL_SURFACE);
    } else {
        char b1[16], b2[16];
        fmt_int(b1, sizeof(b1), app->stats.n);
        ui_text(156, 40, "n =", false, COL_MUTED, COL_SURFACE);
        ui_text(182, 40, b1, false, COL_TEXT, COL_SURFACE);

        /* Point moyen G */
        ui_text(156, 58, "Point moyen G :", false, COL_AMBER, COL_SURFACE);
        fmt_double(b1, sizeof(b1), app->stats.x_bar, 2);
        fmt_double(b2, sizeof(b2), app->stats.y_bar, 2);
        ui_text_bar(156, 74, 'x', COL_TEXT, COL_SURFACE);
        ui_text(165, 74, "=", false, COL_MUTED, COL_SURFACE);
        ui_text(175, 74, b1, false, COL_TEXT, COL_SURFACE);

        ui_text_bar(156, 90, 'y', COL_TEXT, COL_SURFACE);
        ui_text(165, 90, "=", false, COL_MUTED, COL_SURFACE);
        ui_text(175, 90, b2, false, COL_TEXT, COL_SURFACE);

        /* Droite y = ax + b */
        ui_text(156, 110, "Droite y = ax + b :", false, COL_BLUE_LT, COL_SURFACE);
        fmt_double(b1, sizeof(b1), app->stats.a, 4);
        ui_text(156, 126, "a =", false, COL_MUTED, COL_SURFACE);
        ui_text(182, 126, b1, false, COL_TEXT, COL_SURFACE);

        fmt_double(b1, sizeof(b1), app->stats.b, 3);
        ui_text(156, 142, "b =", false, COL_MUTED, COL_SURFACE);
        ui_text(182, 142, b1, false, COL_TEXT, COL_SURFACE);

        /* r, r^2, S */
        fmt_double(b1, sizeof(b1), app->stats.r, 4);
        ui_text(156, 162, "r  =", false, COL_MUTED, COL_SURFACE);
        ui_text(188, 162, b1, false, COL_TEXT, COL_SURFACE);

        fmt_double(b1, sizeof(b1), app->stats.r2, 4);
        ui_text(156, 178, "r2 =", false, COL_MUTED, COL_SURFACE);
        ui_text(188, 178, b1, false, (app->stats.r2 >= 0.85) ? COL_GREEN : COL_AMBER, COL_SURFACE);

        fmt_double(b1, sizeof(b1), app->stats.sum_sq, 2);
        ui_text(156, 194, "S  =", false, COL_MUTED, COL_SURFACE);
        ui_text(188, 194, b1, false, COL_TEXT, COL_SURFACE);
    }

    ui_footer("OK:Editer | +:Ajout | DEL:Suppr | SHIFT:Preset");
}

static void draw_edit_point(const app_state_t * app) {
    ui_clear(COL_BG);
    ui_header(app->edit_is_new ? "Ajouter un point" : "Modifier le point", "Clavier");

    ui_fill_rect(24, 46, 272, 146, COL_SURFACE);
    ui_draw_rect(24, 46, 272, 146, COL_BORDER);

    for (int f = 0; f < 2; f++) {
        int y = 64 + f * 48;
        bool active = (app->edit_field == f);
        ui_text(38, y + 6, (f == 0) ? "Valeur x :" : "Valeur y :", false, COL_TEXT, COL_SURFACE);
        ui_fill_rect(120, y, 160, 26, COL_BG);
        ui_draw_rect(120, y, 160, 26, active ? COL_AMBER : COL_BORDER);
        const char * val = (f == 0) ? app->edit_x : app->edit_y;
        ui_text(128, y + 6, val, false, COL_TEXT, COL_BG);
        if (active) {
            int cx = 128 + (int)strlen(val) * 7;
            if (cx < 272) ui_fill_rect(cx, y + 5, 2, 16, COL_AMBER);
        }
    }

    if (app->edit_err) {
        ui_text(38, 166, app->edit_err, false, COL_RED, COL_SURFACE);
    } else {
        ui_text(38, 166, "Chiffres, '.', '-' puis OK/EXE", false, COL_MUTED, COL_SURFACE);
    }

    ui_footer("Haut/Bas: Champ | OK/EXE: Valider | BACK: Annuler");
}

static void draw_graph(const app_state_t * app) {
    ui_clear(COL_BG);
    ui_header("Grapheur - Nuage & Droite", app->show_residuals ? "Residus ON" : "Residus OFF");

    if (!app->stats.valid) {
        ui_text(60, 110, "Serie invalide pour le trace.", false, COL_RED, COL_BG);
        ui_footer("BACK: Retour");
        return;
    }

    /* Plot area */
    int gx = 42, gy = 34, gw = 266, gh = 160;
    ui_fill_rect(gx, gy, gw, gh, COL_SURFACE);
    ui_draw_rect(gx, gy, gw, gh, COL_BORDER);

    double dx = app->stats.max_x - app->stats.min_x;
    double dy = app->stats.max_y - app->stats.min_y;
    if (dx < 1e-6) dx = 1.0;
    if (dy < 1e-6) dy = 1.0;

    double xmin = app->stats.min_x - dx * 0.12;
    double xmax = app->stats.max_x + dx * 0.12;
    double ymin = app->stats.min_y - dy * 0.15;
    double ymax = app->stats.max_y + dy * 0.15;

    /* Ensure regression line endpoints stay comfortably visible */
    double y_left = app->stats.a * xmin + app->stats.b;
    double y_right = app->stats.a * xmax + app->stats.b;

    /* Helper macro to map math coords to pixels */
    #define MAP_X(vx) (gx + 4 + (int)(((vx) - xmin) / (xmax - xmin) * (gw - 8)))
    #define MAP_Y(vy) (gy + gh - 4 - (int)(((vy) - ymin) / (ymax - ymin) * (gh - 8)))

    /* Axes x=0 / y=0 if inside viewport */
    if (xmin <= 0.0 && xmax >= 0.0) {
        int ax = MAP_X(0.0);
        ui_line(ax, gy + 1, ax, gy + gh - 2, COL_BORDER);
    }
    if (ymin <= 0.0 && ymax >= 0.0) {
        int ay = MAP_Y(0.0);
        ui_line(gx + 1, ay, gx + gw - 2, ay, COL_BORDER);
    }

    /* Clip and draw regression line y = ax + b */
    double lx0 = xmin, ly0 = y_left;
    double lx1 = xmax, ly1 = y_right;
    if (ly0 < ymin) { ly0 = ymin; if (fabs(app->stats.a) > 1e-9) lx0 = (ly0 - app->stats.b) / app->stats.a; }
    if (ly0 > ymax) { ly0 = ymax; if (fabs(app->stats.a) > 1e-9) lx0 = (ly0 - app->stats.b) / app->stats.a; }
    if (ly1 < ymin) { ly1 = ymin; if (fabs(app->stats.a) > 1e-9) lx1 = (ly1 - app->stats.b) / app->stats.a; }
    if (ly1 > ymax) { ly1 = ymax; if (fabs(app->stats.a) > 1e-9) lx1 = (ly1 - app->stats.b) / app->stats.a; }

    ui_line(MAP_X(lx0), MAP_Y(ly0), MAP_X(lx1), MAP_Y(ly1), COL_RED);

    /* Optional residuals MiPi */
    if (app->show_residuals) {
        for (int i = 0; i < app->ds.count; i++) {
            double x = app->ds.pts[i].x;
            double y = app->ds.pts[i].y;
            double yp = app->stats.a * x + app->stats.b;
            int px = MAP_X(x);
            int py = MAP_Y(y);
            int pyp = MAP_Y(yp);
            if (pyp < gy + 2) pyp = gy + 2;
            if (pyp > gy + gh - 2) pyp = gy + gh - 2;
            ui_dashed_vline(px, py, pyp, COL_GREEN);
        }
    }

    /* Scatter points Mi */
    for (int i = 0; i < app->ds.count; i++) {
        int px = MAP_X(app->ds.pts[i].x);
        int py = MAP_Y(app->ds.pts[i].y);
        ui_cross(px, py, 3, COL_BLUE_LT);
    }

    /* Point moyen G */
    int pgx = MAP_X(app->stats.x_bar);
    int pgy = MAP_Y(app->stats.y_bar);
    ui_circle_filled(pgx, pgy, 4, COL_AMBER);
    ui_pixel(pgx, pgy, COL_BLACK);

    #undef MAP_X
    #undef MAP_Y

    /* Axis bounds labels */
    char b1[12], b2[12];
    fmt_double(b1, sizeof(b1), ymax, 1);
    fmt_double(b2, sizeof(b2), ymin, 1);
    ui_text(2, gy, b1, false, COL_MUTED, COL_BG);
    ui_text(2, gy + gh - 12, b2, false, COL_MUTED, COL_BG);

    fmt_double(b1, sizeof(b1), xmin, 1);
    fmt_double(b2, sizeof(b2), xmax, 1);
    ui_text(gx, gy + gh + 2, b1, false, COL_MUTED, COL_BG);
    ui_text(gx + gw - (int)strlen(b2) * 7, gy + gh + 2, b2, false, COL_MUTED, COL_BG);

    /* Mini legend */
    ui_text(112, gy + gh + 2, "x:Mi  o:G  -:D", false, COL_TEXT, COL_BG);

    ui_footer("OK:Residus MiPi | SHIFT:Preset | BACK:Menu");
}

static void draw_interp(const app_state_t * app) {
    ui_clear(COL_BG);
    ui_header("Interpolation / Extrapolation", app->ds.name);

    /* Mode tabs */
    bool m0 = (app->interp_mode == 0);
    ui_fill_rect(10, 34, 146, 24, m0 ? COL_BLUE : COL_SURFACE);
    ui_draw_rect(10, 34, 146, 24, m0 ? COL_BLUE_LT : COL_BORDER);
    ui_text(22, 39, "Trouver y (x)", false, m0 ? COL_WHITE : COL_MUTED, m0 ? COL_BLUE : COL_SURFACE);

    ui_fill_rect(164, 34, 146, 24, !m0 ? COL_BLUE : COL_SURFACE);
    ui_draw_rect(164, 34, 146, 24, !m0 ? COL_BLUE_LT : COL_BORDER);
    ui_text(176, 39, "Trouver x (y)", false, !m0 ? COL_WHITE : COL_MUTED, !m0 ? COL_BLUE : COL_SURFACE);

    /* Input box */
    ui_text(12, 70, m0 ? "Entrer x :" : "Entrer y :", false, COL_TEXT, COL_BG);
    ui_fill_rect(96, 65, 130, 24, COL_SURFACE);
    ui_draw_rect(96, 65, 130, 24, COL_AMBER);
    ui_text(104, 70, app->interp_in, false, COL_TEXT, COL_SURFACE);
    int cx = 104 + (int)strlen(app->interp_in) * 7;
    if (cx < 220) ui_fill_rect(cx, 69, 2, 16, COL_AMBER);

    /* Interval info */
    char minb[12], maxb[12];
    fmt_double(minb, sizeof(minb), app->stats.min_x, 1);
    fmt_double(maxb, sizeof(maxb), app->stats.max_x, 1);
    ui_text(12, 96, "Intervalle x : [", false, COL_MUTED, COL_BG);
    ui_text(124, 96, minb, false, COL_TEXT, COL_BG);
    int p1 = 124 + (int)strlen(minb) * 7;
    ui_text(p1, 96, " ; ", false, COL_MUTED, COL_BG);
    ui_text(p1 + 21, 96, maxb, false, COL_TEXT, COL_BG);
    ui_text(p1 + 21 + (int)strlen(maxb) * 7, 96, "]", false, COL_MUTED, COL_BG);

    /* Result card */
    ui_fill_rect(10, 118, 300, 92, COL_SURFACE);
    ui_draw_rect(10, 118, 300, 92, COL_BORDER);

    if (app->interp_err) {
        ui_text(20, 146, app->interp_err, false, COL_RED, COL_SURFACE);
    } else if (app->interp_has_res) {
        char rb[16];
        fmt_double(rb, sizeof(rb), app->interp_val_out, 3);
        ui_text(20, 128, m0 ? "Valeur estimee y =" : "Valeur estimee x =", false, COL_MUTED, COL_SURFACE);
        ui_text(158, 126, rb, true, COL_WHITE, COL_SURFACE);

        if (app->interp_is_inside) {
            ui_badge(20, 156, "INTERPOLATION", COL_BLACK, COL_GREEN);
            ui_text(132, 158, "Dans [min_x;max_x]", false, COL_TEXT, COL_SURFACE);
        } else {
            ui_badge(20, 156, "EXTRAPOLATION", COL_BLACK, COL_AMBER);
            ui_text(132, 158, "Hors intervalle !", false, COL_AMBER, COL_SURFACE);
        }
        ui_text(20, 184, "Calcul via y = ax + b de la serie.", false, COL_MUTED, COL_SURFACE);
    } else {
        ui_text(20, 146, "Saisissez une valeur puis OK / EXE", false, COL_MUTED, COL_SURFACE);
        ui_text(20, 166, "Gauche/Droite pour changer de mode.", false, COL_MUTED, COL_SURFACE);
    }

    ui_footer("G/D:Mode | OK/EXE:Calculer | SHIFT:Preset");
}

/* ---------- Helper Actions ---------- */

static void toggle_preset(app_state_t * app) {
    app->preset_id = 1 - app->preset_id;
    if (app->preset_id == 0) stats_load_course_preset(&app->ds);
    else stats_load_affine_preset(&app->ds);
    stats_compute(&app->ds, &app->stats);
    app->table_sel = 0;
    app->table_scroll = 0;
    app->interp_has_res = false;
    app->interp_err = NULL;
    app->dirty = true;
}

static void start_edit_point(app_state_t * app, bool is_new) {
    app->edit_is_new = is_new;
    app->edit_field = 0;
    app->edit_err = NULL;
    if (is_new) {
        app->edit_x[0] = '\0';
        app->edit_y[0] = '\0';
    } else {
        fmt_double(app->edit_x, sizeof(app->edit_x), app->ds.pts[app->table_sel].x, 2);
        fmt_double(app->edit_y, sizeof(app->edit_y), app->ds.pts[app->table_sel].y, 2);
    }
    app->screen = SCREEN_EDIT_POINT;
    app->dirty = true;
}

/* ---------- Main Loop ---------- */

int main(void) {
    app_state_t app;
    memset(&app, 0, sizeof(app));
    app.screen = SCREEN_HOME;
    app.show_residuals = true;
    app.dirty = true;

    stats_load_course_preset(&app.ds);
    stats_compute(&app.ds, &app.stats);

    input_state_t in;
    input_init(&in);

    while (1) {
        if (app.dirty) {
            eadk_display_wait_for_vblank();
            switch (app.screen) {
                case SCREEN_HOME:            draw_home(&app); break;
                case SCREEN_FUTURE_CHAPTERS: draw_future_chapters(); break;
                case SCREEN_CH3_MENU:        draw_ch3_menu(&app); break;
                case SCREEN_LESSONS:         lessons_draw_ch3(app.lesson_page); break;
                case SCREEN_CALC:            draw_calc(&app); break;
                case SCREEN_EDIT_POINT:      draw_edit_point(&app); break;
                case SCREEN_GRAPH:           draw_graph(&app); break;
                case SCREEN_INTERP:          draw_interp(&app); break;
            }
            app.dirty = false;
        }

        eadk_timing_msleep(20);
        input_poll(&in);

        if (key_pressed(&in, eadk_key_home)) {
            break;
        }

        switch (app.screen) {
            case SCREEN_HOME:
                if (key_pressed(&in, eadk_key_up) && app.home_sel > 0) {
                    app.home_sel--; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_down) && app.home_sel < 1) {
                    app.home_sel++; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_ok) || key_pressed(&in, eadk_key_exe)) {
                    app.screen = (app.home_sel == 0) ? SCREEN_CH3_MENU : SCREEN_FUTURE_CHAPTERS;
                    app.dirty = true;
                }
                break;

            case SCREEN_FUTURE_CHAPTERS:
                if (key_pressed(&in, eadk_key_back)) {
                    app.screen = SCREEN_HOME; app.dirty = true;
                }
                break;

            case SCREEN_CH3_MENU:
                if (key_pressed(&in, eadk_key_up) && app.ch3_sel > 0) {
                    app.ch3_sel--; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_down) && app.ch3_sel < 3) {
                    app.ch3_sel++; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_back)) {
                    app.screen = SCREEN_HOME; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_ok) || key_pressed(&in, eadk_key_exe)) {
                    if (app.ch3_sel == 0) app.screen = SCREEN_LESSONS;
                    else if (app.ch3_sel == 1) app.screen = SCREEN_CALC;
                    else if (app.ch3_sel == 2) app.screen = SCREEN_GRAPH;
                    else app.screen = SCREEN_INTERP;
                    app.dirty = true;
                }
                break;

            case SCREEN_LESSONS:
                if (key_pressed(&in, eadk_key_right) || key_pressed(&in, eadk_key_down)) {
                    if (app.lesson_page < CH3_LESSON_COUNT - 1) {
                        app.lesson_page++; app.dirty = true;
                    }
                } else if (key_pressed(&in, eadk_key_left) || key_pressed(&in, eadk_key_up)) {
                    if (app.lesson_page > 0) {
                        app.lesson_page--; app.dirty = true;
                    }
                } else if (key_pressed(&in, eadk_key_back)) {
                    app.screen = SCREEN_CH3_MENU; app.dirty = true;
                }
                break;

            case SCREEN_CALC:
                if (key_pressed(&in, eadk_key_back)) {
                    app.screen = SCREEN_CH3_MENU; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_up) && app.table_sel > 0) {
                    app.table_sel--;
                    if (app.table_sel < app.table_scroll) app.table_scroll = app.table_sel;
                    app.dirty = true;
                } else if (key_pressed(&in, eadk_key_down) && app.table_sel < app.ds.count - 1) {
                    app.table_sel++;
                    if (app.table_sel >= app.table_scroll + 8) app.table_scroll = app.table_sel - 7;
                    app.dirty = true;
                } else if (key_pressed(&in, eadk_key_shift)) {
                    toggle_preset(&app);
                } else if (key_pressed(&in, eadk_key_ok) || key_pressed(&in, eadk_key_exe)) {
                    start_edit_point(&app, false);
                } else if (key_pressed(&in, eadk_key_plus)) {
                    if (app.ds.count < MAX_POINTS) start_edit_point(&app, true);
                } else if (key_pressed(&in, eadk_key_backspace)) {
                    if (stats_delete_point(&app.ds, app.table_sel)) {
                        if (app.table_sel >= app.ds.count) app.table_sel = app.ds.count - 1;
                        if (app.table_scroll > 0 && app.table_scroll + 8 > app.ds.count) app.table_scroll--;
                        stats_compute(&app.ds, &app.stats);
                        app.dirty = true;
                    }
                }
                break;

            case SCREEN_EDIT_POINT:
                if (key_pressed(&in, eadk_key_back)) {
                    app.screen = SCREEN_CALC; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_up) || key_pressed(&in, eadk_key_down)) {
                    app.edit_field = 1 - app.edit_field; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_ok) || key_pressed(&in, eadk_key_exe)) {
                    double vx = 0.0, vy = 0.0;
                    if (!ui_parse_double(app.edit_x, &vx) || !ui_parse_double(app.edit_y, &vy)) {
                        app.edit_err = "Nombre invalide !";
                        app.dirty = true;
                    } else {
                        if (app.edit_is_new) {
                            stats_add_point(&app.ds, vx, vy);
                            app.table_sel = app.ds.count - 1;
                            if (app.table_sel >= app.table_scroll + 8) app.table_scroll = app.table_sel - 7;
                        } else {
                            app.ds.pts[app.table_sel].x = vx;
                            app.ds.pts[app.table_sel].y = vy;
                        }
                        stats_compute(&app.ds, &app.stats);
                        app.screen = SCREEN_CALC;
                        app.dirty = true;
                    }
                } else {
                    char * target = (app.edit_field == 0) ? app.edit_x : app.edit_y;
                    if (ui_handle_num_input(&in, target, 14)) {
                        app.edit_err = NULL;
                        app.dirty = true;
                    }
                }
                break;

            case SCREEN_GRAPH:
                if (key_pressed(&in, eadk_key_back)) {
                    app.screen = SCREEN_CH3_MENU; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_ok) || key_pressed(&in, eadk_key_toolbox)) {
                    app.show_residuals = !app.show_residuals; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_shift)) {
                    toggle_preset(&app);
                }
                break;

            case SCREEN_INTERP:
                if (key_pressed(&in, eadk_key_back)) {
                    app.screen = SCREEN_CH3_MENU; app.dirty = true;
                } else if (key_pressed(&in, eadk_key_left) || key_pressed(&in, eadk_key_right)) {
                    app.interp_mode = 1 - app.interp_mode;
                    app.interp_has_res = false;
                    app.interp_err = NULL;
                    app.dirty = true;
                } else if (key_pressed(&in, eadk_key_shift)) {
                    toggle_preset(&app);
                } else if (key_pressed(&in, eadk_key_ok) || key_pressed(&in, eadk_key_exe)) {
                    double v = 0.0;
                    if (!app.stats.valid) {
                        app.interp_err = "Serie statistique invalide.";
                    } else if (!ui_parse_double(app.interp_in, &v)) {
                        app.interp_err = "Saisissez un nombre valide.";
                    } else {
                        app.interp_val_in = v;
                        app.interp_err = NULL;
                        if (app.interp_mode == 0) {
                            app.interp_is_inside = stats_eval_y(&app.stats, v, &app.interp_val_out);
                            app.interp_has_res = true;
                        } else {
                            bool ok_div = false;
                            app.interp_is_inside = stats_eval_x(&app.stats, v, &app.interp_val_out, &ok_div);
                            if (!ok_div) {
                                app.interp_err = "Pente a = 0 : impossible d'inverser.";
                                app.interp_has_res = false;
                            } else {
                                app.interp_has_res = true;
                            }
                        }
                    }
                    app.dirty = true;
                } else {
                    if (ui_handle_num_input(&in, app.interp_in, 14)) {
                        app.interp_err = NULL;
                        app.dirty = true;
                    }
                }
                break;
        }
    }

    return 0;
}
