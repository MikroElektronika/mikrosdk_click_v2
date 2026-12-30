cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_optoencoder7 LANGUAGES MikroC)
else()
    project(lib_optoencoder7 LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_optoencoder7 STATIC
        src/optoencoder7.c
        include/optoencoder7.h
)
add_library(Click.OptoEncoder7  ALIAS lib_optoencoder7)



target_include_directories(lib_optoencoder7 PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_optoencoder7 PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_optoencoder7 PUBLIC MikroSDK.Driver)

