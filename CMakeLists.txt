cmake_minimum_required(VERSION 3.16)
project(libdll VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GNUInstallDirs)

add_library(dll SHARED src/dll.cpp)
add_library(dll_static STATIC src/dll.cpp)

# Set library properties
set_target_properties(dll PROPERTIES
    VERSION 1.0.0
    SOVERSION 1
)
set_target_properties(dll_static PROPERTIES OUTPUT_NAME dll)

target_include_directories(dll PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_include_directories(dll_static PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

install(TARGETS dll dll_static
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES 
    src/dll.h 
    src/utility_methods.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/dll
)
