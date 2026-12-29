/**
 * @file vecmul.c
 * @brief Computes the element-wise product of two vectors.
 *
 * This is a benchmark program for the KOALA library. It has a reference
 * sequential and a room for a parallel implementation using KOALA.
 *
 * This program accepts exactly one optional argument--the size of the vectors.
 */

#include <stdio.h>
#include <stdlib.h>
#include "koala.h"


/**
 * @fn int main(int argc, char ** argv)
 * @arg argc Number of command-line arguments (including the executable name).
 * @arg argv Values of command-line arguments (including the executable name).
 * @brief Main function.
 */
int main(int argc, char ** argv) {
  int size = 1024;
  if(argc > 1) {
    size = atoi(argv[1]);
  }
  
  double * rv1 = malloc((size_t) size * sizeof(double)),
         * rv2 = malloc((size_t) size * sizeof(double));
  double * kv1 = malloc((size_t) size * sizeof(double)),
         * kv2 = malloc((size_t) size * sizeof(double));
  double time_reference = 0.0, time_koala = 0.0;

  // Initialization with random values.
  for(int i = 0; i < size; i++) {
    rv1[i] = rand() % 10;
    rv2[i] = rand() % 10;
    kv1[i] = rv1[i];
    kv2[i] = rv2[i];
  }

  // Reference sequential implementation.
  time_reference = koala_wall_time();
  for(int i = 0; i < size; i++) {
    rv1[i] *= rv2[i];
  }
  time_reference = koala_wall_time() - time_reference;

  // Parallel implementation using KOALA.

  if(size <= 32) {
    printf("Reference result: [ ");
    for(int i = 0; i < size; i++)
      printf(" %.2lf ", rv1[i]);
    printf("]\n");
    printf("    KOALA result: [ ");
    for(int i = 0; i < size; i++)
      printf(" %.2lf ", kv1[i]);
    printf("]\n");
  }

  // Results check.
  for(int i = 0; i < size; i++) {
    if(rv1[i] != kv1[i]) {
      fprintf(stderr, "Bad results :-(\n");
      free(rv1); free(rv2); free(kv1); free(kv2);
      return 1;
    }
  }

  printf("Reference computation time: %g s\n", time_reference);
  printf(" KOALA computation time: %g s\n", time_koala);

  printf("Good results :-)\n");
  free(rv1); free(rv2); free(kv1); free(kv2);
  return 0;
}
