cmake_minimum_required(VERSION 3.10)
project(ShopOOP CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(shop ${SOURCES})
target_include_directories(shop PRIVATE src)

if(MSVC)
    target_compile_options(shop PRIVATE /utf-8)   # šaltiniai UTF-8
endif()
