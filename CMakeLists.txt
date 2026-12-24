cmake_minimum_required(VERSION 3.30)

project(PicoXAC)

if(NOT TARGET pico_stdlib)
    message(FATAL_ERROR "Pico SDK must be initialized before PicoXAC")
endif()

if(NOT TARGET tinyusb_device)
    message(FATAL_ERROR "TinyUSB device target is required")
endif()

add_library(PicoXAC STATIC
    src/inputController.cpp
    src/controllerMapping.cpp
    src/deviceConfig.cpp
    src/usb/descriptors.cpp
    src/usb/usbDevice.cpp
    src/detail/hidUtils.cpp
)

target_compile_features(PicoXAC PUBLIC cxx_std_17)
set_target_properties(PicoXAC PROPERTIES CXX_EXTENSIONS OFF)

target_include_directories(PicoXAC
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/src/usb
)

target_link_libraries(PicoXAC PRIVATE
    pico_stdlib
    tinyusb_device
)

option(PICOXAC_BUILD_EXAMPLES "Build PicoXAC examples" OFF)

if(PICOXAC_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
