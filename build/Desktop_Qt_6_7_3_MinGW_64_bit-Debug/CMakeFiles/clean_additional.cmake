# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\projet_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\projet_autogen.dir\\ParseCache.txt"
  "SmtpClient-for-Qt\\SmtpClient-for-Qt\\src\\CMakeFiles\\SmtpClient_autogen.dir\\AutogenUsed.txt"
  "SmtpClient-for-Qt\\SmtpClient-for-Qt\\src\\CMakeFiles\\SmtpClient_autogen.dir\\ParseCache.txt"
  "SmtpClient-for-Qt\\SmtpClient-for-Qt\\src\\SmtpClient_autogen"
  "projet_autogen"
  )
endif()
