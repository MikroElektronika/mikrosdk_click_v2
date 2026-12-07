cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_leddriver23 LANGUAGES MikroC)
else()
    project(lib_leddriver23 LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_leddriver23 STATIC
        src/leddriver23.c
        include/leddriver23.h
)
add_library(Click.LEDDriver23  ALIAS lib_leddriver23)



target_include_directories(lib_leddriver23 PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_leddriver23 PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_leddriver23 PUBLIC MikroSDK.Driver)

