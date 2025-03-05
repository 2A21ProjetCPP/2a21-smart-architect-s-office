# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/Gchantier_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/Gchantier_autogen.dir/ParseCache.txt"
  "Gchantier_autogen"
  )
endif()
