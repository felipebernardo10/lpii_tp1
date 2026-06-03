#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

double *alloc_matrix(int n);
void free_matrix(double *m);
void fill_matrices(double *a, double *b, int n);

void multiply_sequential(const double *a, const double *b, double *c, int n);
void multiply_parallel(const double *a, const double *b, double *c, int n, int num_threads);

int compare_matrices(const double *a, const double *b, int n, double tolerance);
double checksum_matrix(const double *m, int n);

#endif
