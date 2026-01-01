# N.B. CMake delimits arguments with space - not commas!

cmake_minimum_required(VERSION 3.19)

project("sqdb" LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(libedit REQUIRED IMPORTED_TARGET libedit)

# Including this enables CMake's built-in test system. It will enable the
# BUILD_TESTING variable. This variable allows users to choose if they want to
# enable tests when building this project. By default, this option is on.
include(CTest)

# Will add these directories and load their respective CMakeLists.txt files.
add_subdirectory("src")
add_subdirectory("tools")

if(BUILD_TESTING)
  find_package(Catch2 CONFIG REQUIRED)
  add_subdirectory("test")
endif()
