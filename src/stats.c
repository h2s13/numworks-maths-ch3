#include "stats.h"
#include <math.h>

void stats_load_course_preset(dataset_t * ds) {
    /* Exemple exact de la feuille de cours : Vitesse (km/h) / Conso (L/100km) */
    static const double xs[9] = {10, 20, 30, 40, 50, 60, 70, 80, 90};
    static const double ys[9] = {16.5, 11.5, 9.0, 7.5, 6.8, 6.6, 7.0, 7.5, 9.0};
    ds->name = "Cours: Vitesse/Conso";
    ds->count = 9;
    for (int i = 0; i < 9; i++) {
        ds->pts[i].x = xs[i];
        ds->pts[i].y = ys[i];
    }
}

void stats_load_affine_preset(dataset_t * ds) {
    /* Serie quasi-affine (r^2 > 0.99) pour demontrer un bon ajustement */
    static const double xs[7] = {1, 2, 3, 4, 5, 6, 7};
    static const double ys[7] = {12.2, 14.8, 17.5, 19.9, 22.8, 25.1, 28.0};
    ds->name = "Demo: Serie Affine";
    ds->count = 7;
    for (int i = 0; i < 7; i++) {
        ds->pts[i].x = xs[i];
        ds->pts[i].y = ys[i];
    }
}

bool stats_add_point(dataset_t * ds, double x, double y) {
    if (ds->count >= MAX_POINTS) return false;
    ds->pts[ds->count].x = x;
    ds->pts[ds->count].y = y;
    ds->count++;
    return true;
}

bool stats_delete_point(dataset_t * ds, int index) {
    if (index < 0 || index >= ds->count || ds->count <= 2) return false;
    for (int i = index; i < ds->count - 1; i++) {
        ds->pts[i] = ds->pts[i + 1];
    }
    ds->count--;
    return true;
}

void stats_compute(const dataset_t * ds, stats_result_t * res) {
    res->valid = false;
    res->n = ds->count;
    if (ds->count < 2) return;

    double sx = 0.0, sy = 0.0;
    double min_x = ds->pts[0].x, max_x = ds->pts[0].x;
    double min_y = ds->pts[0].y, max_y = ds->pts[0].y;

    for (int i = 0; i < ds->count; i++) {
        double x = ds->pts[i].x;
        double y = ds->pts[i].y;
        sx += x;
        sy += y;
        if (x < min_x) min_x = x;
        if (x > max_x) max_x = x;
        if (y < min_y) min_y = y;
        if (y > max_y) max_y = y;
    }

    double n = (double)ds->count;
    double xb = sx / n;
    double yb = sy / n;

    double sxx = 0.0, syy = 0.0, sxy = 0.0;
    for (int i = 0; i < ds->count; i++) {
        double dx = ds->pts[i].x - xb;
        double dy = ds->pts[i].y - yb;
        sxx += dx * dx;
        syy += dy * dy;
        sxy += dx * dy;
    }

    if (sxx < 1e-12) return;

    double a = sxy / sxx;
    double b = yb - a * xb;

    double r = 0.0;
    if (syy > 1e-12) {
        r = sxy / sqrt(sxx * syy);
        if (r > 1.0) r = 1.0;
        if (r < -1.0) r = -1.0;
    }

    double sum_sq = 0.0;
    for (int i = 0; i < ds->count; i++) {
        double pred = a * ds->pts[i].x + b;
        double diff = ds->pts[i].y - pred;
        sum_sq += diff * diff;
    }

    res->valid = true;
    res->x_bar = xb;
    res->y_bar = yb;
    res->a = a;
    res->b = b;
    res->r = r;
    res->r2 = r * r;
    res->sum_sq = sum_sq;
    res->min_x = min_x;
    res->max_x = max_x;
    res->min_y = min_y;
    res->max_y = max_y;
}

bool stats_eval_y(const stats_result_t * res, double x, double * out_y) {
    *out_y = res->a * x + res->b;
    return (x >= res->min_x && x <= res->max_x);
}

bool stats_eval_x(const stats_result_t * res, double y, double * out_x, bool * valid_div) {
    if (fabs(res->a) < 1e-12) {
        *valid_div = false;
        *out_x = 0.0;
        return false;
    }
    *valid_div = true;
    double x = (y - res->b) / res->a;
    *out_x = x;
    return (x >= res->min_x && x <= res->max_x);
}
