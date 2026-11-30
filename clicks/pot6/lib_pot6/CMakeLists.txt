cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_pot6 LANGUAGES MikroC)
else()
    project(lib_pot6 LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_pot6 STATIC
        src/pot6.c
        include/pot6.h
)
add_library(Click.POT6  ALIAS lib_pot6)



target_include_directories(lib_pot6 PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_pot6 PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_pot6 PUBLIC MikroSDK.Driver)

