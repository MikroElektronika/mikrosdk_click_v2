cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_ps2 LANGUAGES MikroC)
else()
    project(lib_ps2 LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_ps2 STATIC
        src/ps2.c
        include/ps2.h
)
add_library(Click.PS2  ALIAS lib_ps2)



target_include_directories(lib_ps2 PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_ps2 PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_ps2 PUBLIC MikroSDK.Driver)

