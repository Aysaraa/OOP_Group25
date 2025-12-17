# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "Assignment_3_Battery_autogen"
  "CMakeFiles\\Assignment_3_Battery_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\Assignment_3_Battery_autogen.dir\\ParseCache.txt"
  )
endif()
