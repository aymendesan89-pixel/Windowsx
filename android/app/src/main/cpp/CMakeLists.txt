cmake_minimum_required(VERSION 3.22.1)
project(windowsx_premo C)

set(FF ${CMAKE_CURRENT_SOURCE_DIR}/ffmpeg/${ANDROID_ABI})
add_library(premo SHARED premo.c rp_player.c jni_bridge.c)
set_target_properties(premo PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
target_compile_definitions(premo PRIVATE RP_PIXFMT=AV_PIX_FMT_RGBA)
target_include_directories(premo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${FF}/include)
find_library(log-lib log)
find_library(android-lib android)
find_library(z-lib z)
target_link_libraries(premo
    ${FF}/lib/libavcodec.a
    ${FF}/lib/libswscale.a
    ${FF}/lib/libswresample.a
    ${FF}/lib/libavutil.a
    ${log-lib} ${android-lib} ${z-lib} m)
target_link_options(premo PRIVATE "-Wl,-Bsymbolic")
