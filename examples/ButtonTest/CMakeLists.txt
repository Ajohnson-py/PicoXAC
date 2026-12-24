add_executable(ButtonTest
    main.cpp
)

target_link_libraries(ButtonTest PRIVATE
    PicoXAC
    pico_stdlib
)

pico_add_extra_outputs(ButtonTest)
