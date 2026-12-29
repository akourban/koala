/**
 * @file one-iteration.c
 * Performs two single-iteration loops, one ascending and one descending.
 *
 * This is a test program for the KOALA library.
 *
 * This program does not expect any argument.
 */

#include <stdio.h>

#include "koala.h"

/**
 * @fn void one_iteration_loop_body(void * data, int i)
 * The work to do by the @a i-th iteration of a parallel loop on @a data.
 */
static void one_iteration_loop_body(void * data, int i) {
  printf("Just trying to run a single-iteration loop.\n");
}

/**
 * @fn int main(void)
 * Main function.
 */
int main(void) {
  // Test without anything to do.
  koala_initialize();
  koala_loop(0, 0, LOOP_INCREMENT, one_iteration_loop_body, NULL);
  koala_loop(0, 0, LOOP_DECREMENT, one_iteration_loop_body, NULL);
  koala_stats();
  koala_finalize();
  return 0;
}
