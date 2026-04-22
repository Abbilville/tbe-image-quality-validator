cmake_minimum_required(VERSION 3.16)
project(image_quality_validator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs)
find_package(yaml-cpp CONFIG REQUIRED)

find_package(exiv2 CONFIG QUIET)
if(NOT exiv2_FOUND)
    find_package(Exiv2 CONFIG REQUIRED)
endif()

set(EXIV2_TARGET "")
if(TARGET exiv2::exiv2)
    set(EXIV2_TARGET exiv2::exiv2)
elseif(TARGET Exiv2::exiv2)
    set(EXIV2_TARGET Exiv2::exiv2)
elseif(TARGET exiv2lib)
    set(EXIV2_TARGET exiv2lib)
endif()

if(EXIV2_TARGET STREQUAL "")
    message(FATAL_ERROR "Cannot find Exiv2 target. Expected one of: exiv2::exiv2, Exiv2::exiv2, exiv2lib")
endif()

add_library(iqv_core
    src/config.cpp
    src/consistency.cpp
    src/file_handler.cpp
    src/metadata.cpp
    src/models.cpp
    src/scorer.cpp
    src/validator.cpp
    src/validators.cpp
)

target_include_directories(iqv_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(iqv_core
    PUBLIC
        ${OpenCV_LIBS}
    yaml-cpp::yaml-cpp
        ${EXIV2_TARGET}
)

add_executable(image_quality_validator src/main.cpp)
target_link_libraries(image_quality_validator PRIVATE iqv_core)

set_target_properties(image_quality_validator PROPERTIES OUTPUT_NAME "image-quality-validator")
