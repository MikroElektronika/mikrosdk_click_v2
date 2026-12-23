cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_gnss19k5rtk LANGUAGES MikroC)
else()
    project(lib_gnss19k5rtk LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_gnss19k5rtk STATIC
        src/gnss19k5rtk.c
        include/gnss19k5rtk.h
)
add_library(Click.GNSS19K5RTK  ALIAS lib_gnss19k5rtk)



target_include_directories(lib_gnss19k5rtk PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_gnss19k5rtk PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_gnss19k5rtk PUBLIC MikroSDK.Driver)
find_package(MikroSDK.GenericPointer REQUIRED)
target_link_libraries(lib_gnss19k5rtk PUBLIC MikroSDK.GenericPointer)

