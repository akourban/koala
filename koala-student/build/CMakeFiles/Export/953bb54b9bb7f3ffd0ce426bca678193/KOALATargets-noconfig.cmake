#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "KOALA::koala" for configuration ""
set_property(TARGET KOALA::koala APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(KOALA::koala PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_NOCONFIG "C"
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libkoala.a"
  )

list(APPEND _cmake_import_check_targets KOALA::koala )
list(APPEND _cmake_import_check_files_for_KOALA::koala "${_IMPORT_PREFIX}/lib/libkoala.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
