cmake_minimum_required(VERSION 3.16)
project(dualsense-controller VERSION 1.3.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(include)

find_package(PkgConfig)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(HIDAPI hidapi-hidraw)
endif()

if(NOT HIDAPI_FOUND)
    find_library(HIDAPI_LIBRARIES NAMES hidapi-hidraw hidapi)
    find_path(HIDAPI_INCLUDE_DIRS NAMES hidapi.h PATH_SUFFIXES hidapi)
endif()

include_directories(${HIDAPI_INCLUDE_DIRS})

set(DUALSENSE_SOURCES
    src/crc32.c
    src/dualsense.c
    src/virtual_controller.c
)

if(UNIX AND NOT APPLE)
    list(APPEND DUALSENSE_SOURCES src/virtual_controller_linux.c)
elseif(WIN32)
    list(APPEND DUALSENSE_SOURCES src/virtual_controller_win.c)
endif()

add_library(dualsense STATIC ${DUALSENSE_SOURCES})

target_include_directories(dualsense PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(dualsense PUBLIC ${HIDAPI_LIBRARIES})
if(UNIX AND NOT APPLE)
    target_link_libraries(dualsense PUBLIC udev)
endif()

add_executable(dualsense_ctl
    src/main.c
)
set_target_properties(dualsense_ctl PROPERTIES OUTPUT_NAME "dualsense-ctl")
target_link_libraries(dualsense_ctl PRIVATE dualsense)
