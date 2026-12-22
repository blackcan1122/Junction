cmake_minimum_required(VERSION 3.25)
project(Junction LANGUAGES CXX)

set(CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "Supported configurations" FORCE)

set(SONARENGINE_SDK_HINTS
  "${CMAKE_CURRENT_LIST_DIR}/Sonar/dist/msvc"
)

find_package(SONARENGINE CONFIG REQUIRED
  HINTS ${SONARENGINE_SDK_HINTS}
)

add_executable(Junction src/main.cpp)
target_link_libraries(Junction PRIVATE SONARENGINE::SONARENGINE)
set_target_properties(Junction PROPERTIES
  VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:Junction>"
)

# Copy the example's own minimal resource bundle beside the executable.
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/resources")
  add_custom_command(TARGET Junction POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_LIST_DIR}/resources"
            "$<TARGET_FILE_DIR:Junction>/resources"
  )
endif()

# Copy all runtime DLLs required by the executable into its output directory.
# This is needed on Windows so Junction.exe can find SONARENGINE.dll
# when it is launched from build/<configuration>.
add_custom_command(TARGET Junction POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          $<TARGET_RUNTIME_DLLS:Junction>
          $<TARGET_FILE_DIR:Junction>
  COMMAND_EXPAND_LISTS
)

enable_testing()
add_test(NAME Junction COMMAND Junction)
