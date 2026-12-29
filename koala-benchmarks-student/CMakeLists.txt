cmake_minimum_required(VERSION 3.10)
project(KOALA_Benchmarks C)

# Enforce the C11 standard of C.
set(CMAKE_C_STANDARD 11)

# Look for the KOALA library.
find_package(KOALA REQUIRED)

# Define the build targets.
add_executable(dot dot.c)
add_executable(list list.c)
add_executable(matmul matmul.c)
add_executable(vecmul vecmul.c)

# Link against the KOALA library
target_link_libraries(dot PRIVATE KOALA::koala)
target_link_libraries(list PRIVATE KOALA::koala)
target_link_libraries(matmul PRIVATE KOALA::koala)
target_link_libraries(vecmul PRIVATE KOALA::koala)

# Emit all warnings!
target_compile_options(dot PRIVATE -Wall)
target_compile_options(list PRIVATE -Wall)
target_compile_options(matmul PRIVATE -Wall)
target_compile_options(vecmul PRIVATE -Wall)

# Define a test suite.
enable_testing()

set(BENCHMARKS "dot;list;matmul;vecmul")
set(WORKERS 4)
set(SCHEDULES dynamic static)
set(CHUNKS 5)

foreach(BENCHMARK IN LISTS BENCHMARKS)
  foreach(WORKER RANGE 1 ${WORKERS})
  	foreach(SCHEDULE IN LISTS SCHEDULES)
      foreach(CHUNK RANGE 1 ${CHUNKS})
        add_test(
        	NAME "${BENCHMARK}-${WORKER}-${SCHEDULE}-${CHUNK}" 
        	COMMAND ${BENCHMARK}
        )
        set_tests_properties(
          "${BENCHMARK}-${WORKER}-${SCHEDULE}-${CHUNK}" PROPERTIES ENVIRONMENT
          "KOALA_WORKER_COUNT=${WORKER};KOALA_SCHEDULE=${SCHEDULE},${CHUNK}"
        )
      endforeach()
  	endforeach()
  endforeach()
endforeach()