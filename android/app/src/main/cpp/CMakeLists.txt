cmake_minimum_required(VERSION 3.22.1)
project(windowsx_premo C)

add_library(premo SHARED premo.c)
set_target_properties(premo PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
find_library(log-lib log)
target_link_libraries(premo ${log-lib})
