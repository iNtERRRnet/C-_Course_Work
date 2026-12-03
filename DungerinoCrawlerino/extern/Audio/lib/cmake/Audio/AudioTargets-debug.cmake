#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Audio::Audio" for configuration "Debug"
set_property(TARGET Audio::Audio APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(Audio::Audio PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_DEBUG "C"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/Debug/Audio.lib"
  )

list(APPEND _cmake_import_check_targets Audio::Audio )
list(APPEND _cmake_import_check_files_for_Audio::Audio "${_IMPORT_PREFIX}/lib/Debug/Audio.lib" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
