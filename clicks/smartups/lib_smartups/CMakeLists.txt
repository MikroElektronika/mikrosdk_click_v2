cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_smartups LANGUAGES MikroC)
else()
    project(lib_smartups LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_smartups STATIC
        src/smartups.c
        include/smartups.h
)
add_library(Click.SmartUPS  ALIAS lib_smartups)



target_include_directories(lib_smartups PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_smartups PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_smartups PUBLIC MikroSDK.Driver)

