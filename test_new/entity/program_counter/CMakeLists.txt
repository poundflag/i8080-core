add_executable(program_counter_test
    program_counter_handler_test.c
    program_counter_handler_test_Runner.c
)

target_link_libraries(program_counter_test unity)

add_test(program_counter_test program_counter_test)