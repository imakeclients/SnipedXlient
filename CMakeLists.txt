cmake_minimum_required(VERSION 3.22.1)
project(SnipedXlient VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(snipedxlient SHARED
    src/main.cpp
)

find_library(log-lib log)

target_link_libraries(snipedxlient
    ${log-lib}
)
