#include "matrix.h"

#include <pthread.h>
#include <stdlib.h>

typedef struct {
    const double *a;
    const double *b;
    double *c;
    int n;
    int row_start;
    int row_end;
} thread_args_t;

double *alloc_matrix(int n) {
    return (double *)malloc((size_t)n * (size_t)n * sizeof(double));
}

void free_matrix(double *m) {
    free(m);
}

void fill_matrices(double *a, double *b, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[(size_t)i * (size_t)n + (size_t)j] = (double)((i + j) % 10) + 1.0;
            b[(size_t)i * (size_t)n + (size_t)j] = (double)((i * 2 + j) % 10) + 1.0;
        }
    }
}

void multiply_sequential(const double *a, const double *b, double *c, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int k = 0; k < n; k++) {
                sum += a[(size_t)i * (size_t)n + (size_t)k] *
                       b[(size_t)k * (size_t)n + (size_t)j];
            }
            c[(size_t)i * (size_t)n + (size_t)j] = sum;
        }
    }
}

static void *worker(void *arg) {
    thread_args_t *args = (thread_args_t *)arg;

    for (int i = args->row_start; i < args->row_end; i++) {
        for (int j = 0; j < args->n; j++) {
            double sum = 0.0;
            for (int k = 0; k < args->n; k++) {
                sum += args->a[(size_t)i * (size_t)args->n + (size_t)k] *
                       args->b[(size_t)k * (size_t)args->n + (size_t)j];
            }
            args->c[(size_t)i * (size_t)args->n + (size_t)j] = sum;
        }
    }

    return NULL;
}

void multiply_parallel(const double *a, const double *b, double *c, int n, int num_threads) {
    if (num_threads < 1) {
        num_threads = 1;
    }
    if (num_threads > n) {
        num_threads = n;
    }

    pthread_t *threads = (pthread_t *)malloc((size_t)num_threads * sizeof(pthread_t));
    thread_args_t *args = (thread_args_t *)malloc((size_t)num_threads * sizeof(thread_args_t));

    if (threads == NULL || args == NULL) {
        free(threads);
        free(args);
        return;
    }

    int base_rows = n / num_threads;
    int remainder = n % num_threads;
    int current_row = 0;

    for (int t = 0; t < num_threads; t++) {
        int extra = (t < remainder) ? 1 : 0;
        args[t].a = a;
        args[t].b = b;
        args[t].c = c;
        args[t].n = n;
        args[t].row_start = current_row;
        args[t].row_end = current_row + base_rows + extra;
        current_row = args[t].row_end;

        pthread_create(&threads[t], NULL, worker, &args[t]);
    }

    for (int t = 0; t < num_threads; t++) {
        pthread_join(threads[t], NULL);
    }

    free(threads);
    free(args);
}

int compare_matrices(const double *a, const double *b, int n, double tolerance) {
    for (int i = 0; i < n * n; i++) {
        double diff = a[i] - b[i];
        if (diff < 0.0) {
            diff = -diff;
        }
        if (diff > tolerance) {
            return 0;
        }
    }
    return 1;
}

double checksum_matrix(const double *m, int n) {
    double sum = 0.0;
    for (int i = 0; i < n * n; i++) {
        sum += m[i];
    }
    return sum;
}
