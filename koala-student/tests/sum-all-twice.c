/**
 * @file sum-all-twice.c
 * Sum all the elements of a vector (twice).
 *
 * This is a test program for the KOALA library. It has a reference sequential
 * as well as a parallel implementation using KOALA.
 *
 * This program accepts exactly one optional argument--the size of the vector.
 */

#include <stdio.h>
#include <stdlib.h>
#include "koala.h"

/**
 * @fn void sum_all_loop_body(void * data, int i, void * accumulator)
 * The work to do by the @a i-th iteration of a parallel loop on @a data with
 * reduction in @a accumulator.
 */
static void sum_all_loop_body(void * data, int i, void * accumulator) {
  const double * vector = data;
  double * sum = accumulator;
  *sum += vector[i];
}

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

  double * data = malloc((size_t) size * sizeof(double));

  // Initialization with random values.
  for(int i = 0; i < size; i++) {
    data[i] = rand() % 10;
  }

  double reference_sum = 0.0;
  double koala_sum[2] = { 0.0, 0.0 };

  // Reference sequential implementation.
  for(int i = 0; i < size; i++) {
    reference_sum += 2 * data[i];
  }

  // Parallel implementation using KOALA.
  koala_initialize();

  koala_loop_reduction(
    0, size - 1, LOOP_INCREMENT, sum_all_loop_body, data,
    REDUCTION_SUM, REDUCTION_DOUBLE, &koala_sum[0]
  );

  // We add the same constant twice, so we submit the same loop once again.
  koala_loop_reduction(
    0, size - 1, LOOP_INCREMENT, sum_all_loop_body, data,
    REDUCTION_SUM, REDUCTION_DOUBLE, &koala_sum[1]
  );

  koala_stats();
  koala_finalize();

  printf("Reference result: %.2lf\n", reference_sum);
  printf("    KOALA result: %.2lf\n ", koala_sum[0] + koala_sum[1]);

  // Results check.
  if(reference_sum != koala_sum[0] + koala_sum[1]) {
    fprintf(stderr, "Bad results :-(\n");
    free(data);
    return 1;
  }

  printf("Good results :-)\n");
  free(data);
  return 0;
}
