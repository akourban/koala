/**
 * @file one-iteration-reduction.c
 * Performs two single-iteration loops with reduction, one ascending and one
 * descending.
 *
 * This is a test program for the KOALA library.
 *
 * This program does not expect any argument.
 */

#include <stdio.h>

#include "koala.h"

/**
 * @fn void one_iteration_loop_body(void * data, int i, void * accumulator)
 * The work to do by the @a i-th iteration of a parallel loop on @a data with
 * reduction in @a accumulator.
 */
static void one_iteration_loop_body(void * data, int i, void * accumulator) {
  int * a = accumulator;
  *a = i;
}

/**
 * @fn int main(void)
 * Main function.
 */
int main(void) {
  int koala1 = 0, koala2 = 0;
  // Test without anything to do.
  koala_initialize();
  koala_loop_reduction(
    42, 42, LOOP_INCREMENT, one_iteration_loop_body, NULL,
    REDUCTION_SUM, REDUCTION_INT, &koala1
  );
  koala_loop_reduction(
    43, 43, LOOP_DECREMENT, one_iteration_loop_body, NULL,
    REDUCTION_SUM, REDUCTION_INT, &koala2
  );

  koala_stats();
  koala_finalize();

  printf("Expected results: 42, 43\n");
  printf("   KOALA results: %d, %d\n ", koala1, koala2);

  if(koala1 != 42 || koala2 != 43) {
    printf("Bad results :-(\n");
    return 0;
  }

  printf("Good results :-)\n");
  return 0;
}
