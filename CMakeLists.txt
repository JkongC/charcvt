cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(chartest)

add_executable(chartest)

target_include_directories(chartest PRIVATE src)
target_sources(chartest PRIVATE src/main.cpp
src/charcvt.h)

if (MSVC)
	target_compile_options(chartest PRIVATE /utf-8)
endif()