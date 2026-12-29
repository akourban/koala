#include "koala.h"

int koala_initialize() {
  return 0;
}

size_t koala_worker_count() {
  return 0;
}

schedule_t koala_schedule_get() {
  return SCHEDULE_DYNAMIC;
}

int koala_chunk_get() {
  return 1;
}

void koala_schedule_set(const schedule_t policy) {
}

void koala_chunk_set(const int size) {
}

int koala_loop(
  const int from, const int to, const loop_t direction,
  void (* body) (void *, int), void * data
) {
  return 0;
}

int koala_loop_reduction(
  const int from, const int to, const loop_t direction,
  void (* body) (void *, int, void *), void * data,
  const reduction_op operation, const reduction_t type, void * accumulator
) {
	return 0;
}

void koala_stats() {
}

double koala_wall_time() {
  return 0.0;
}

int koala_finalize() {
  return 0;
}
