cmake_minimum_required(VERSION 3.20)

project(hello-sys C)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Configure with -A x64 - this driver targets x64 only.")
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
find_package(WDKNuGet REQUIRED)
message(STATUS "WDK (NuGet) SDK version: ${WDKNuGet_SDK_VERSION}")

wdk_add_driver(hello src/hello.c)
