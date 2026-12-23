cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_gnss19syd LANGUAGES MikroC)
else()
    project(lib_gnss19syd LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_gnss19syd STATIC
        src/gnss19syd.c
        include/gnss19syd.h
)
add_library(Click.GNSS19SYD  ALIAS lib_gnss19syd)



target_include_directories(lib_gnss19syd PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_gnss19syd PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_gnss19syd PUBLIC MikroSDK.Driver)
find_package(MikroSDK.GenericPointer REQUIRED)
target_link_libraries(lib_gnss19syd PUBLIC MikroSDK.GenericPointer)

