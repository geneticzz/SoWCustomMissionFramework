cmake_minimum_required(VERSION 3.20)
project(SoWCustomMissionFramework VERSION 0.1.0 LANGUAGES CXX)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "The framework is a 64-bit Windows DLL: build it with MSVC for x64.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# No runtime DLLs to install next to the game.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_compile_options(/W4 /utf-8)
add_compile_definitions(NOMINMAX WIN32_LEAN_AND_MEAN)

add_library(SoWCustomMissionFramework SHARED
  src/dllmain.cpp
  src/Game.cpp
  src/GameDb.cpp
  src/GameThread.cpp
  src/Markers.cpp
  src/Mission.cpp
  src/PauseMenu.cpp
  src/Strings.cpp
  src/World.cpp)
# The name the DLL gives itself in its log (the release it belongs to).
target_compile_definitions(SoWCustomMissionFramework PRIVATE CMF_VERSION="0.3-Alpha")

enable_testing()
add_executable(MissionFileTests tests/MissionFileTests.cpp)
target_include_directories(MissionFileTests PRIVATE src)
add_test(NAME MissionFile COMMAND MissionFileTests)
# The pause menu screen against a fake game (the test brings its own game).
add_executable(PauseMenuTests tests/PauseMenuTests.cpp src/PauseMenu.cpp)
target_include_directories(PauseMenuTests PRIVATE src)
add_test(NAME PauseMenu COMMAND PauseMenuTests)

# For mission authors: checks .mission files without the game.
add_executable(MissionCheck tools/MissionCheck.cpp)
target_include_directories(MissionCheck PRIVATE src)

# Every game address in the sources needs its pattern row (docs/internals.md).
find_package(Python3 COMPONENTS Interpreter)
if(Python3_FOUND)
  add_test(NAME AddressPatterns
           COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_CURRENT_SOURCE_DIR}/tools/check_addresses.py
                   ${CMAKE_CURRENT_SOURCE_DIR}/src)
endif()
