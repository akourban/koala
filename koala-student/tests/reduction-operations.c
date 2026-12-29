/**
 * @file reduction-operations.c
 * Performs various operations on a vector to test different reduction 
 * operations.
 *
 * This is a test program for the KOALA library. It has a reference sequential
 * as well as a parallel implementation using KOALA.
 *
 * This program accepts exactly one optional argument--the size of the vector.
 */

#include "koala.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @var struct s_data
 * Structure for passing data to parallel loop iterations.
 */
struct s_data {
  int * vector;
  reduction_op operation;
};

/**
 * @fn void reductions_loop_body(void * data, int i, void * accumulator)
 * The work to do by the @a i-th iteration of a parallel loop on @a data with
 * reduction in @a accumulator.
 */
static void reductions_loop_body(void * data, int i, void * accumulator) {
  struct s_data * this = data;
  int * local = accumulator;
  switch(this->operation) {
    case REDUCTION_SUM:
      *local += this->vector[i];
      break;
    case REDUCTION_DIFFERENCE:
      *local -= this->vector[i];
      break;
    case REDUCTION_PRODUCT:
      *local *= this->vector[i];
      break;
    case REDUCTION_BINARY_AND:
      *local = *local && this->vector[i];
      break;
    case REDUCTION_BINARY_OR:
      *local = *local || this->vector[i];
      break;
    default:
      break;
  }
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

  int * reference_vector = malloc((size_t) size * sizeof(int));
  int * koala_vector = malloc((size_t) size * sizeof(int));

  // Initialization with random values.
  for(int i = 0; i < size; i++) {
    reference_vector[i] = rand() % 10;
    koala_vector[i] = reference_vector[i];
  }

  int reference_results[REDUCTION_BINARY_OR] = { 0, 0, 1, 1, 0 };
  int koala_results[REDUCTION_BINARY_OR];

  // Reference sequential implementation.
  for(int i = 0; i < size; i++) {
    reference_results[REDUCTION_SUM - 1] += reference_vector[i];
    reference_results[REDUCTION_DIFFERENCE - 1] -= reference_vector[i];
    reference_results[REDUCTION_PRODUCT - 1] *= reference_vector[i];
    reference_results[REDUCTION_BINARY_AND - 1] =
      reference_results[REDUCTION_BINARY_AND - 1] && reference_vector[i];
    reference_results[REDUCTION_BINARY_OR - 1] =
      reference_results[REDUCTION_BINARY_OR - 1] || reference_vector[i];
  }

  // Parallel implementation using KOALA.
  struct s_data data = { .vector = koala_vector };
  
  koala_initialize();

  for(int i = REDUCTION_SUM; i <= REDUCTION_BINARY_OR; i++) {
    data.operation = i;
    koala_loop_reduction(
      0, size - 1, LOOP_INCREMENT, reductions_loop_body, &data,
      i, REDUCTION_INT, &koala_results[i - 1]
    );
  }

  koala_stats();
  koala_finalize();

  if(size <= 32) {
    printf("Reference vector: [ ");
    for(int i = 0; i < size; i++)
      printf(" %d ", reference_vector[i]);
    printf("]\n");
    printf("    KOALA vector: [ ");
    for(int i = 0; i < size; i++)
      printf(" %d ", koala_vector[i]);
    printf("]\n");
  }

  printf("Reference result: [ ");
  for(int i = 0; i < REDUCTION_BINARY_OR; i++)
    printf(" %d ", reference_results[i]);
  printf("]\n");
  printf("    KOALA result: [ ");
  for(int i = 0; i < REDUCTION_BINARY_OR; i++)
    printf(" %d ", koala_results[i]);
  printf("]\n");
  
  // Results check.
  for(int i = 0; i < REDUCTION_BINARY_OR; i++) {
    if(reference_results[i] != koala_results[i]) {
      fprintf(stderr, "Bad results :-(\n");
      free(reference_vector); free(koala_vector);
      return 1;
    }
  }

  printf("Good results :-)\n");
  free(reference_vector); free(koala_vector);
  return 0;
}
