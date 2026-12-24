add_executable(JoystickTest
    main.cpp
)

target_link_libraries(JoystickTest PRIVATE
    PicoXAC
    pico_stdlib
)

pico_add_extra_outputs(JoystickTest)
