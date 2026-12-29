/**
 * @file no-tasks.c
 * Does nothing.
 *
 * This is a test program for the KOALA library.
 *
 * This program does not expect any argument.
 */

#include "koala.h"

/**
 * @fn int main(void)
 * Main function.
 */
int main(void) {
  // Test without anything to do.
  koala_initialize();
  koala_stats();
  koala_finalize();
  return 0;
}
