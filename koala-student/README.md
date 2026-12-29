# KOALA

KOALA (for Kind Of Amazing Loop Accelerator) is a C11 library for running loops 
in parallel with POSIX threads. It splits a range of integer indices into 
chunks and distributes them among a reusable pool of workers. Each iteration 
calls a function you provide. For loops that compute a single result, such as 
the sum of an array, KOALA can combine partial results from all workers in a 
reduction.

See [tests](tests) for complete examples. Start with
[add-to-all.c](tests/add-to-all.c) for a parallel loop or
[sum-all.c](tests/sum-all.c) for a reduction.

## Build and test

You need CMake 3.10 or later, a C11 compiler, and a POSIX threads (pthread)
library with barrier support.

From the repository root, run the following commands to build the library
and run the tests.

```sh
mkdir -p build
cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

The test suite runs each program with several worker counts, scheduling
policies, and chunk sizes.

## Install

To install under CMake's default prefix, run the following from the build
directory.

```sh
cmake --build . --target install
```

To choose a custom prefix instead, set `CMAKE_INSTALL_PREFIX` when configuring
the build. You can also reconfigure an existing build directory.

```sh
cmake -DCMAKE_INSTALL_PREFIX="$HOME/.local" ..
cmake --build . --target install
```

## API

Call `koala_initialize()` once before the first loop and `koala_finalize()`
after the last. Both functions and both loop calls return zero on success
and a nonzero value on failure. Each loop finishes before control returns
to the caller.

### Parallel loops

```c
int koala_loop(int from, int to, loop_t direction,
               void (*body)(void *data, int i), void *data);
```

- `from` and `to` are **inclusive**. For an array of length `n`, use
  `0` through `n - 1`.
- `direction` sets the step. Use `LOOP_INCREMENT` for +1 or
  `LOOP_DECREMENT` for −1. A range that runs against the direction is empty.
- `body` runs once per index `i`. Workers may execute iterations concurrently
  and in any order.
- `data` is the same pointer passed to every invocation of `body`. Use it
  to share an array or a struct containing the loop inputs. Synchronize
  conflicting accesses to shared data.

### Parallel loops with reduction

```c
int koala_loop_reduction(int from, int to, loop_t direction,
                         void (*body)(void *data, int i, void *local),
                         void *data, reduction_op operation,
                         reduction_t type, void *accumulator);
```

The callback receives a third argument pointing to the worker's private
reduction variable. Cast `local` to `int *` for `REDUCTION_INT` or
`double *` for `REDUCTION_DOUBLE`. Pass the address of a variable of the
same type as `accumulator`.

All five operations support both `int` and `double`.
Your callback updates the local value for each iteration. KOALA uses
`operation` to initialize those values and combine them at the end.
The table uses `x` for the current iteration's contribution and `p` for
the typed pointer to the local value.

| Operation | Initial local value | Callback update | How KOALA combines workers |
| --- | ---: | --- | --- |
| `REDUCTION_SUM` | 0 | `*p += x` | Addition |
| `REDUCTION_DIFFERENCE` | 0 | `*p -= x` | Addition of the negative partial sums |
| `REDUCTION_PRODUCT` | 1 | `*p *= x` | Multiplication |
| `REDUCTION_BINARY_AND` | 1 | `*p = *p && x` | Logical AND |
| `REDUCTION_BINARY_OR` | 0 | <code>*p = *p &#124;&#124; x</code> | Logical OR |

For a nonempty loop, KOALA overwrites `*accumulator`. Its previous value
does not contribute to the result. An empty loop leaves it unchanged.

See [reduction-operations.c](tests/reduction-operations.c) for examples
of all five operations.

## Workers and scheduling

KOALA reads two environment variables during `koala_initialize()`.

| Variable | Accepted values | Default |
| --- | --- | --- |
| `KOALA_WORKER_COUNT` | Positive integer, including the calling thread | Number of online processors |
| `KOALA_SCHEDULE` | `dynamic` or `static`, optionally followed by a comma and a positive chunk size | `dynamic,1` |

For example, run the installed library's client with four workers and
statically assigned chunks of 32 iterations each.

```sh
KOALA_WORKER_COUNT=4 KOALA_SCHEDULE=static,32 ./example
```

A chunk contains consecutive iterations. The last chunk may be smaller.
Omitting the chunk size selects one iteration per chunk.

- **Dynamic** (`SCHEDULE_DYNAMIC`) lets workers take the next available
  chunk from a shared queue. This helps balance uneven iteration costs.
- **Static** (`SCHEDULE_STATIC`) assigns chunks to workers in round-robin
  order before the loop starts. This works well when iterations take
  roughly the same amount of time.

Larger chunks reduce scheduling overhead. Smaller chunks give workers
more opportunities to share uneven workloads.

### Runtime controls and diagnostics

Use the getters to inspect the current settings. You can change the
policy and chunk size between loops.

| Function | Purpose |
| --- | --- |
| `size_t koala_worker_count()` | Get the total number of workers. |
| `schedule_t koala_schedule_get()` | Get the scheduling policy. |
| `void koala_schedule_set(schedule_t policy)` | Select static or dynamic scheduling. |
| `int koala_chunk_get()` | Get the chunk size. |
| `void koala_chunk_set(int size)` | Set a positive number of iterations per chunk. |
| `void koala_stats()` | Print task counts per worker and summary statistics before finalization. |
| `double koala_wall_time()` | Read a monotonic clock in seconds. Subtract two readings to measure elapsed time. |

## Use KOALA in another CMake project

Include `<koala.h>` in your C source files. In your project's `CMakeLists.txt`, 
link your executable against the installed `KOALA::koala` target.

```cmake
cmake_minimum_required(VERSION 3.10)
project(example LANGUAGES C)

find_package(KOALA REQUIRED)

add_executable(example main.c)
target_link_libraries(example PRIVATE KOALA::koala)
```

If you installed KOALA under a custom prefix, pass the same directory to
`CMAKE_PREFIX_PATH` when configuring your project. For the prefix above,
run these commands from your project's root.

```sh
mkdir -p build
cd build
cmake -DCMAKE_PREFIX_PATH="$HOME/.local" ..
cmake --build .
```