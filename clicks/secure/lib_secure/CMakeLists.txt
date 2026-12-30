cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_secure LANGUAGES MikroC)
else()
    project(lib_secure LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_secure STATIC
        src/secure.c
        include/secure.h
)
add_library(Click.Secure  ALIAS lib_secure)



target_include_directories(lib_secure PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_secure PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_secure PUBLIC MikroSDK.Driver)

