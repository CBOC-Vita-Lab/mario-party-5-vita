# Standalone build of the audio library + host test (no GX/vgx): 
#   cmake -S port/audio/test -B build/audio_test -G Ninja && ninja -C build/audio_test && build/audio_test/mp5_audio_test --disc $MP5_DISC
# (the same two targets are available from the main port build: include(cmake/audio.cmake) defines mp5_audio and, when
# MP5_AUDIO_TEST is ON, mp5_audio_test.)
cmake_minimum_required(VERSION 3.20)
project(mp5_audio_standalone C CXX)
get_filename_component(PORTD "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
get_filename_component(MP5_ROOT "${PORTD}/.." ABSOLUTE)
set(CMAKE_C_STANDARD 11)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()
add_compile_options(-m32 -fno-pie)
add_link_options(-m32 -no-pie)
set(MP5_DEFS TARGET_PC=1 BYTESWAPPING=1 TARGET_HOST=1 VERSION=0 MTX_USE_C=1 MUSY_VERSION_MAJOR=1 MUSY_VERSION_MINOR=5 MUSY_VERSION_PATCH=4)
set(MP5_INCS ${PORTD}/include ${PORTD}/third_party ${MP5_ROOT}/src)
include(${PORTD}/cmake/audio.cmake)
