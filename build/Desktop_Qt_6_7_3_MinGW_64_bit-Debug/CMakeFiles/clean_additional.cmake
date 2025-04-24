# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\Gemployee_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\Gemployee_autogen.dir\\ParseCache.txt"
  "Gemployee_autogen"
  )
endif()
