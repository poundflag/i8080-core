add_executable(register_pair_test
    register_pair_handler_test.c
    register_pair_handler_test_Runner.c
)

target_link_libraries(register_pair_test unity entity)

add_test(register_pair_test register_pair_test)