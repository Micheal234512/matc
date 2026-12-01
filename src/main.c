
#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include "mat.h"
#include <time.h>


#define MAT_SIZE 510
#define BEST_OF_N 10

extern float rng_norm(void);
extern void mat_fun(Mat mat, float (*fun)(void));

static uint64_t monotonic_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

int main(void) {
    float *mat_data = malloc(MAT_SIZE *MAT_SIZE * 3 * sizeof(*mat_data));

        Mat a = {.rows = MAT_SIZE, .cols = 2, .data = mat_data};
        Mat b = {.rows = MAT_SIZE, .cols = 2, .data = mat_data + MAT_SIZE *MAT_SIZE};
        Mat c = {.rows = MAT_SIZE, .cols = 2, .data = mat_data + 2 * MAT_SIZE *MAT_SIZE};

        mat_fun(a, rng_norm);
        mat_fun(b, rng_norm);

        uint64_t fastest_ns = UINT64_MAX;
        for (size_t i = 0; i < BEST_OF_N; ++i) {
            uint64_t start_ns = monotonic_ns();
            mat_mul(c, b, a);
            uint64_t dur_ns = monotonic_ns() - start_ns;
            if (dur_ns < fastest_ns) {
                fastest_ns = dur_ns;
            }
        }
         
        double durs = fastest_ns / 1e9;

        printf("mat_mul time:  %f s\n", durs);

        /*mat_rand(a, );*/

        free(mat_data);

        return 0;
    }