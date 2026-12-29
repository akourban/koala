#ifndef __KOALA_H
#define __KOALA_H

#include <stdlib.h>

#include "reduction.h"

typedef enum {
  LOOP_INCREMENT,
  LOOP_DECREMENT
} loop_t;

typedef enum {
  SCHEDULE_DYNAMIC,
  SCHEDULE_STATIC
} schedule_t;

int koala_initialize();

size_t koala_worker_count();

schedule_t koala_schedule_get();

int koala_chunk_get();

void koala_schedule_set(schedule_t);

void koala_chunk_set(int);

int koala_loop(int, int, loop_t, void (*) (void *, int), void *);

int koala_loop_reduction(
  int, int, loop_t, void (*) (void *, int, void *), void *,
  reduction_op, reduction_t, void *
);

void koala_stats();

double koala_wall_time();

int koala_finalize();

#endif
