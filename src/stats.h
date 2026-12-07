#ifndef STATS_H
#define STATS_H

#include <stdbool.h>

#define MAX_POINTS 24

typedef struct {
    double x;
    double y;
} data_point_t;

typedef struct {
    const char * name;
    data_point_t pts[MAX_POINTS];
    int count;
} dataset_t;

typedef struct {
    bool valid;
    int n;
    double x_bar;
    double y_bar;
    double a;       /* pente */
    double b;       /* ordonnee a l'origine */
    double r;       /* correlation */
    double r2;      /* determination */
    double sum_sq;  /* S = sum (MiPi)^2 */
    double min_x;
    double max_x;
    double min_y;
    double max_y;
} stats_result_t;

void stats_load_course_preset(dataset_t * ds);
void stats_load_affine_preset(dataset_t * ds);
bool stats_add_point(dataset_t * ds, double x, double y);
bool stats_delete_point(dataset_t * ds, int index);
void stats_compute(const dataset_t * ds, stats_result_t * res);

/* Returns true if value is inside [min_x, max_x] (interpolation), false if extrapolation */
bool stats_eval_y(const stats_result_t * res, double x, double * out_y);
bool stats_eval_x(const stats_result_t * res, double y, double * out_x, bool * valid_div);

#endif
