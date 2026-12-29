/**
 * @file dot.c
 * Computes the dot product of two vectors.
 *
 * This is a benchmark program for the KOALA library. It has a reference
 * sequential and a room for a parallel implementation using KOALA.
 *
 * This program accepts exactly one optional argument--the size of the vector.
 */

#include <stdio.h>
#include <stdlib.h>
#include "koala.h"


/**
 * @fn int main(int argc, char ** argv)
 * @arg argc Number of command-line arguments (including the executable name).
 * @arg argv Values of command-line arguments (including the executable name).
 * Main function.
 */
int main(const int argc, char ** argv) {
  int size = 1024;
  if(argc > 1) {
    size = atoi(argv[1]);
  }
  
  double * v1 = malloc((size_t) size * sizeof(double)),
         * v2 = malloc((size_t) size * sizeof(double));
  double sum_reference = 0.0, sum_koala = 0.0;
  double time_reference = 0.0, time_koala = 0.0;

  // Initialization with random values.
  for(int i = 0; i < size; i++) {
    v1[i] = rand() % 10;
    v2[i] = rand() % 10;
  }

  // Reference sequential implementation.
  time_reference = koala_wall_time();
  for(int i = 0; i < size; i++) {
    sum_reference += v1[i] * v2[i];
  }
  time_reference = koala_wall_time() - time_reference;

  // Parallel implementation using KOALA.

  printf("Reference result: %g\n", sum_reference);
  printf("    KOALA result: %g\n", sum_koala);

  // Results check.
  if(sum_reference != sum_koala) {
    fprintf(stderr, "Bad results :-(\n");
    free(v1); free(v2);
    return 1;
  }

  printf("Reference computation time: %g s\n", time_reference);
  printf("    KOALA computation time: %g s\n", time_koala);

  printf("Good results :-)\n");
  free(v1); free(v2);
  return 0;
}
