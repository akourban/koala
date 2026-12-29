# KOALA Benchmarks

This repository contains four C benchmarks for [KOALA](https://gitlab.com/mfelsoci/koala),
a library for running loops in parallel with POSIX threads. Each benchmark
runs a sequential reference implementation and a KOALA implementation on
the same input, checks that the results agree, and reports both computation
times in seconds.

Use the test suite to check correctness across a range of KOALA settings.
Run the programs individually to see how input size, worker count, and
scheduling affect execution time.

## Build and test

You need a C11 compiler, CMake 3.10 or later, Make, and an
[installed copy of KOALA](https://gitlab.com/mfelsoci/koala#install).

From the repository root, build the benchmarks and run the test suite.

```sh
mkdir -p build
cd build
cmake ..
make
make test
```

If you installed KOALA under a custom prefix, add that prefix to the
`cmake` command. For example, for an installation under `$HOME/.local`, use

```sh
cmake -DCMAKE_PREFIX_PATH="$HOME/.local" ..
```

`make test` runs each benchmark with its default input for every combination
of 1 to 4 workers, static and dynamic scheduling, and chunk sizes from 1 to 5.
That gives 40 tests per benchmark and 160 in total. To see the output of
failed tests, run `ctest --output-on-failure`.

## Run individual benchmarks

Run the programs from the build directory. Omit the arguments to use the
defaults, or supply positive integers to change the input size.

| Command | Computation | Default arguments |
| --- | --- | --- |
| `./dot N` | Compute the dot product of two vectors of length N using a reduction. | `1024` |
| `./vecmul N` | Multiply two vectors of length N element by element. | `1024` |
| `./matmul N K M` | Multiply an N × K matrix by a K × M matrix. | `32 32 32` |
| `./list N` | Increment N list elements, sleeping longer for each successive element to simulate uneven work. | `5` |

For example, the following commands multiply two rectangular matrices and
compute the dot product of two million-element vectors. Both run in parallel
thanks to KOALA. The first program runs using the default number of workers and
the default scheduling settings.

```sh
./matmul 256 128 512
KOALA_WORKER_COUNT=4 KOALA_SCHEDULE=static,1024 ./dot 1000000
```

### Worker count and scheduling

Set KOALA's environment variables on the command line to change the settings
for a single run.

- `KOALA_WORKER_COUNT` sets the number of workers, including the calling
  thread. It defaults to the number of online processors.
- `KOALA_SCHEDULE` takes `static` or `dynamic`, optionally followed by a comma
  and the number of consecutive iterations per chunk. The default is
  `dynamic,1`. Omitting the chunk size selects one iteration per chunk.

With static scheduling, KOALA assigns chunks to workers in round-robin order.
With dynamic scheduling, each worker takes the next available chunk when it
finishes its current one.

To compare the two policies on uneven work, see the `list` benchmark. Keep the 
worker count, chunk size, and list length fixed and change only the policy.

```sh
KOALA_WORKER_COUNT=4 KOALA_SCHEDULE=static,2 ./list 12
KOALA_WORKER_COUNT=4 KOALA_SCHEDULE=dynamic,2 ./list 12
```

Keep `list` inputs small. The first element sleeps for 10 ms, the second
for 20 ms, and so on, so doubling the list length roughly quadruples the
total sleep time in the sequential run.
