cmake_minimum_required(VERSION 3.21)
if (${TOOLCHAIN_LANGUAGE} MATCHES "MikroC")
    project(lib_hallswitch7 LANGUAGES MikroC)
else()
    project(lib_hallswitch7 LANGUAGES C ASM)
endif()

if (NOT PROJECT_TYPE)
    set(PROJECT_TYPE "mikrosdk" CACHE STRING "" FORCE)
endif()

add_library(lib_hallswitch7 STATIC
        src/hallswitch7.c
        include/hallswitch7.h
)
add_library(Click.HallSwitch7  ALIAS lib_hallswitch7)



target_include_directories(lib_hallswitch7 PUBLIC 
        include
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(lib_hallswitch7 PUBLIC MikroC.Core)
find_package(MikroSDK.Driver REQUIRED)
target_link_libraries(lib_hallswitch7 PUBLIC MikroSDK.Driver)

