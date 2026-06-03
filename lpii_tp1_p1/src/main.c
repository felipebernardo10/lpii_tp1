#include "matrix.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double elapsed_seconds(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}

static double timed_sequential(const double *a, const double *b, double *c, int n) {
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    multiply_sequential(a, b, c, n);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    return elapsed_seconds(t0, t1);
}

static double timed_parallel(const double *a, const double *b, double *c, int n, int num_threads) {
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    multiply_parallel(a, b, c, n, num_threads);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    return elapsed_seconds(t0, t1);
}

static double average_without_first(const double *values, int count) {
    if (count <= 1) {
        return values[0];
    }

    double sum = 0.0;
    for (int i = 1; i < count; i++) {
        sum += values[i];
    }
    return sum / (double)(count - 1);
}

static void print_result_sample(const double *c, int n) {
    int mid = n / 2;
    printf("Amostras: C[0][0]=%.2f, C[%d][%d]=%.2f, checksum=%.2f\n",
           c[0], mid, mid, c[(size_t)mid * (size_t)n + (size_t)mid], checksum_matrix(c, n));
}

static int parse_int_arg(const char *s, int fallback) {
    char *end = NULL;
    long value = strtol(s, &end, 10);
    if (end == s || *end != '\0' || value < 1 || value > 100000) {
        return fallback;
    }
    return (int)value;
}

int main(int argc, char **argv) {
    int n = 1000;
    int num_threads = 4;
    int runs = 6;

    if (argc >= 2) {
        n = parse_int_arg(argv[1], n);
    }
    if (argc >= 3) {
        num_threads = parse_int_arg(argv[2], num_threads);
    }
    if (argc >= 4) {
        runs = parse_int_arg(argv[3], runs);
    }
    if (runs < 2) {
        runs = 2;
    }

    double *a = alloc_matrix(n);
    double *b = alloc_matrix(n);
    double *c_seq = alloc_matrix(n);
    double *c_par = alloc_matrix(n);

    if (a == NULL || b == NULL || c_seq == NULL || c_par == NULL) {
        fprintf(stderr, "Erro ao alocar memória.\n");
        free_matrix(a);
        free_matrix(b);
        free_matrix(c_seq);
        free_matrix(c_par);
        return 1;
    }

    fill_matrices(a, b, n);

    double *seq_times = (double *)malloc((size_t)runs * sizeof(double));
    double *par_times = (double *)malloc((size_t)runs * sizeof(double));

    if (seq_times == NULL || par_times == NULL) {
        fprintf(stderr, "Erro ao alocar memória para tempos.\n");
        free(seq_times);
        free(par_times);
        free_matrix(a);
        free_matrix(b);
        free_matrix(c_seq);
        free_matrix(c_par);
        return 1;
    }

    for (int i = 0; i < runs; i++) {
        seq_times[i] = timed_sequential(a, b, c_seq, n);
    }

    for (int i = 0; i < runs; i++) {
        par_times[i] = timed_parallel(a, b, c_par, n, num_threads);
    }

    double seq_avg = average_without_first(seq_times, runs);
    double par_avg = average_without_first(par_times, runs);
    double speedup = seq_avg / par_avg;

    int ok = compare_matrices(c_seq, c_par, n, 1e-6);

    printf("n=%d, threads=%d, runs=%d\n", n, num_threads, runs);
    printf("Sequencial: %.6f s\n", seq_avg);
    printf("Paralela:   %.6f s\n", par_avg);
    printf("Speedup:    %.2fx\n", speedup);
    printf("Corretude:  %s\n", ok ? "OK" : "FALHA");
    print_result_sample(c_seq, n);

    free(seq_times);
    free(par_times);
    free_matrix(a);
    free_matrix(b);
    free_matrix(c_seq);
    free_matrix(c_par);

    return ok ? 0 : 2;
}
