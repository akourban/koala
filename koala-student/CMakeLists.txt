cmake_minimum_required(VERSION 3.10)
project(KOALA LANGUAGES C VERSION 1.0)

# We will need these to package this project as a library for use by others.
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# Enforce the C11 standard of C.
set(CMAKE_C_STANDARD 11)

# Look for the POSIX threads library.
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# If not found, fail.
if(NOT CMAKE_USE_PTHREADS_INIT)
  message(FATAL_ERROR "POSIX threads (pthread) NOT found")
endif()

# Define the main build target.
add_library(
  koala
  koala.c
  # List any extra source files here.
)

# Define a public alias to the main build target. This is how others will be
# able to use our library in their projects.
add_library(KOALA::koala ALIAS koala)

# Allow the test programs (local usage) and other users of the library
# (external usage) to find the header file (interface) of the library.
target_include_directories(
  koala PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Emit all warnings.
target_compile_options(koala PRIVATE -Wall)

# Include and enable the test suite.
enable_testing()
add_subdirectory(tests)

# Configure the install target.
install(TARGETS koala
  EXPORT KOALATargets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES koala.h reduction.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT KOALATargets
  FILE KOALATargets.cmake
  NAMESPACE KOALA::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/KOALA
)

configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake/KOALAConfig.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/KOALAConfig.cmake"
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/KOALA
)

write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/KOALAConfigVersion.cmake"
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/KOALAConfig.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/KOALAConfigVersion.cmake"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/KOALA
)