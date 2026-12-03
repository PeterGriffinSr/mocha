cmake_minimum_required(VERSION 3.16...4.3)
project(mocha VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

include(GNUInstallDirs)

add_subdirectory(src)
