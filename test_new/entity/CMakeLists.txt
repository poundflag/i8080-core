add_executable(program_counter_test
    program_counter/program_counter_handler_test.c
    program_counter/program_counter_handler_test_Runner.c
)

add_executable(register_test
    register/register_handler_test.c
    register/register_handler_test_Runner.c
)

add_executable(flag_register_processor_test
    register/flag_register_processor_test.c
    register/flag_register_processor_test_Runner.c
)

add_executable(register_pair_test
    register_pair/register_pair_handler_test.c
    register_pair/register_pair_handler_test_Runner.c
)

target_link_libraries(program_counter_test unity)

target_link_libraries(register_test unity)

target_link_libraries(flag_register_processor_test unity)

target_link_libraries(register_pair_test unity)

add_test(program_counter_test program_counter_test)

add_test(register_test register_test)

add_test(flag_register_processor_test flag_register_processor_test)

add_test(register_pair_test register_pair_test)

add_executable(stack_interactor_test
stack/stack_interactor_test.c
stack/stack_interactor_test_Runner.c
)

target_link_libraries(stack_interactor_test unity repository)

add_test(stack_interactor_test stack_interactor_test)
