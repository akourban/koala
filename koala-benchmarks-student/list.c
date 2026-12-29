/**
 * @file list.c
 * Processes a vector of integers.
 *
 * This is a benchmark program for the KOALA library. It has a reference
 * sequential and a room for a parallel implementation using KOALA.
 *
 * This program accepts exactly one optional argument--the size of the vector.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "koala.h"

// Sleep to simulate work.
#define PROCESS(v, i) usleep(v[i] * 10000); v[i]++


/**
 * @fn int main(int argc, char ** argv)
 * @arg argc Number of command-line arguments (including the executable name).
 * @arg argv Values of command-line arguments (including the executable name).
 * Main function.
 */
int main(const int argc, char ** argv) {
  int size = 5;
  if(argc > 1) {
    size = atoi(argv[1]);
  }

  int * reference = malloc((size_t) size * sizeof(int)),
      * koala = malloc((size_t) size * sizeof(int));
  double time_reference = 0.0, time_koala = 0.0;

  // Initialization with random values.
  for(int i = 0; i < size; i++) {
    reference[i] = i + 1;
    koala[i] = i + 1;
  }

  // Reference sequential implementation.
  time_reference = koala_wall_time();
  for(int i = 0; i < size; i++) {
    PROCESS(reference, i);
  }
  time_reference = koala_wall_time() - time_reference;

  // Parallel implementation using KOALA.

  if(size <= 32) {
    printf("Reference result: [");
    for(int i = 0; i < size; i++)
      printf(" %d ", reference[i]);
    printf("]\n");
    printf("    KOALA result: [");
    for(int i = 0; i < size; i++)
      printf(" %d ", koala[i]);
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

  printf("Reference computation time: %g s\n", time_reference);
  printf("    KOALA computation time: %g s\n", time_koala);

  printf("Good results :-)\n");
  free(reference); free(koala);
  return 0;
}
