cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_smartnfc2 LANGUAGES MikroC)
else()
    project(lib_smartnfc2 LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_smartnfc2 STATIC
        src/smartnfc2.c
        include/smartnfc2.h
)
add_library(Click.SmartNFC2  ALIAS lib_smartnfc2)



target_include_directories(lib_smartnfc2 PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_smartnfc2 PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_smartnfc2 PUBLIC MikroSDK.Driver)

