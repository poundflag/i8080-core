add_executable(register_test
    register_handler_test.c
    register_handler_test_Runner.c
)

target_link_libraries(register_test unity entity)

add_test(register_test register_test)

add_executable(flag_register_processor_test
    flag_register_processor_test.c
    flag_register_processor_test_Runner.c
)

target_link_libraries(flag_register_processor_test unity entity)

add_test(flag_register_processor_test flag_register_processor_test)