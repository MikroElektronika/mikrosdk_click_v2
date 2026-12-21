cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_gnss19k5sf LANGUAGES MikroC)
else()
    project(lib_gnss19k5sf LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_gnss19k5sf STATIC
        src/gnss19k5sf.c
        include/gnss19k5sf.h
)
add_library(Click.GNSS19K5SF  ALIAS lib_gnss19k5sf)



target_include_directories(lib_gnss19k5sf PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_gnss19k5sf PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_gnss19k5sf PUBLIC MikroSDK.Driver)
find_package(MikroSDK.GenericPointer REQUIRED)
target_link_libraries(lib_gnss19k5sf PUBLIC MikroSDK.GenericPointer)

