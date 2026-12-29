/**
 * @file matmul.c
 * Computes the product of two matrices.
 *
 * This is a benchmark program for the KOALA library. It has a reference
 * sequential and a room for a parallel implementation using KOALA.
 *
 * This program accepts exactly three optional arguments--the dimensions (N, K 
 * and M) of the operands.
 */

#include <stdio.h>
#include <stdlib.h>
#include "koala.h"


/**
 * @fn void matmul_fill(const int n, const int k, const int m, double * a, double * b)
 * Initializes the matrix @a a of size @a n times @a k as well as the matrix @a
 * b of size @a k times @a m with arbitrary values.
 */
static void matmul_fill(
  const int n, const int k, const int m, double * a, double * b
) {
  for(int i = 0; i < n; i++)
    for(int j = 0; j < k; j++)
      a[i * k + j] = (double) (i + j);	
  for(int i = 0; i < k; i++)
    for(int j = 0; j < m; j++)
      b[i * m + j] = (double) (i + j);
}

/**
 * @fn void matmul_product(const int n, const int k, const int m, const double * a, const double * b, double * c)
 * Multiplies the matrix @a a of size @a n times @a k by the matrix @a b of size
 * @a k times @a m and stores the result in the matrix @a c of size @a n times
 * @a m.
 */
static void matmul_product(
  const int n, const int k, const int m, 
  const double * a, const double * b, double * c
) {
  for(int x = 0; x < n; x++) {
    for(int y = 0; y < m; y++) {
      double temp = 0.;			
      for(int z = 0; z < k; z++) {
        temp += a[x * k + z] * b[z * m + y];
      }
      c[x * m + y] = temp;
    }
  }
}

/**
 * @fn int matmul_check(const int n, const int m, const double * r, const double * e)
 * Verifies whether the matrix @a r of size @a n times @a m and the matrix @a e
 * of size @a n times @a m have the same coefficients.
 * @returns 0 if @a r has the same coefficients as @a e
 * @returns 1 otherwise
 */
static int matmul_check(
  const int n, const int m, const double * r, const double * e
) {
  for(int i = 0; i < n; i++)
    for(int j = 0; j < m; j++)
      if(r[i * m + j] != e[i * m + j])
        return 1;
  return 0;
}


/**
 * @fn int main(int argc, char ** argv)
 * @arg argc Number of command-line arguments (including the executable name).
 * @arg argv Values of command-line arguments (including the executable name).
 * Main function.
 */
int main(const int argc, char ** argv) {
  int n = 32, k = 32, m = 32;
  if(argc > 1 && argc < 4) {
    fprintf(
      stderr,
      "Missing arguments!\n"
      "\n"
      "Usage: %s N K M\n\n"
      "Multiply a matrix A of size NxK by a matrix B of size KxM and store the "
      "result in a matrix C of size NxM.\n",
      argv[0]
    );
    return 1;
  }
  if(argc > 3) {
    n = atoi(argv[1]);
    k = atoi(argv[2]);
    m = atoi(argv[3]);
  }
  if(n < 2) {
    n = 2;
  }
  if(k < 2) {
    k = 2;
  }
  if(m < 2) {
    m = 2;
  }
  
  double * a = malloc((size_t) n * k * sizeof(double));
  double * b = malloc((size_t) k * m * sizeof(double));
  double * c_reference = calloc((size_t) n * m, sizeof(double));
  double * c_koala = calloc((size_t) n * m, sizeof(double));
  double time_reference = 0.0, time_koala = 0.0;

  // Initialization with arbitrary values.
  matmul_fill(n, k, m, a, b);

  // Reference sequential implementation.
  time_reference = koala_wall_time();
  matmul_product(n, k, m, a, b, c_reference);
  time_reference = koala_wall_time() - time_reference;

  // Parallel implementation using KOALA.

  if(n <= 16 && m <= 16) {
    printf("Reference result:\n");
    for(int i = 0; i < n; i++) {
      for(int j = 0; j < m; j++)
        printf(" %.2f ", c_reference[i * m + j]);
      printf("\n");
    }
    printf("\n");
    printf("    KOALA result:\n");
    for(int i = 0; i < n; i++) {
      for(int j = 0; j < m; j++)
        printf(" %.2f ", c_koala[i * m + j]);
      printf("\n");
    }
    printf("\n");
  }

  // Results check.
  if(matmul_check(n, m, c_reference, c_koala)) {
    fprintf(stderr, "Bad results :-(\n");
    free(a); free(b); free(c_reference); free(c_koala);
    return 1;
  }

  printf("Reference computation time: %g s\n", time_reference);
  printf(" KOALA computation time: %g s\n", time_koala);

  printf("Good results :-)\n");
  free(a); free(b); free(c_reference); free(c_koala);
  return 0;
}
