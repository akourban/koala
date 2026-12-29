/**
 * @file add-to-all-decrement.c
 * Adds a constant to each value of a vector starting from its last element.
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
  double * vector;
  double constant;
};

/**
 * @fn void add_to_all_loop_body(void * data, int i)
 * The work to do by the @a i-th iteration of a parallel loop on @a data.
 */
static void add_to_all_loop_body(void * data, int i) {
  struct s_data * this = data;
  this->vector[i] += this->constant;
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

  double * reference = malloc((size_t) size * sizeof(double));
  double * koala = malloc((size_t) size * sizeof(double));

  // Initialization with random values.
  for(int i = 0; i < size; i++) {
    reference[i] = rand() % 10;
    koala[i] = reference[i];
  }

  const int constant = rand() % 10;

  // Reference sequential implementation.
  for(int i = 0; i < size; i++) {
    reference[i] += constant;
  }

  // Parallel implementation using KOALA.
  struct s_data data = { .vector = koala, .constant = constant };
  
  koala_initialize();

  koala_loop(size - 1, 0, LOOP_DECREMENT, add_to_all_loop_body, &data);

  koala_stats();
  koala_finalize();

  if(size <= 32) {
    printf("Reference result: [ ");
    for(int i = 0; i < size; i++)
      printf(" %.2lf ", reference[i]);
    printf("]\n");
    printf("    KOALA result: [ ");
    for(int i = 0; i < size; i++)
      printf(" %.2lf ", koala[i]);
    printf("]\n");
  }
  
  // Results check.
  for(int i = 0; i < size; i++) {
    if(reference[i] != koala[i]) {
      fprintf(stderr, "Bad results :-(\n");
      free(reference); free(koala);
      return 1;
    }
  }

  printf("Good results :-)\n");
  free(reference); free(koala);
  return 0;
}
