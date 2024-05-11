add_executable(arithmetic_instruction_test
    arithmetic_instruction_test.c
    arithmetic_instruction_test_Runner.c
)

target_link_libraries(arithmetic_instruction_test unity entity repository)

add_test(arithmetic_instruction_test arithmetic_instruction_test)

add_executable(logical_instruction_test
    logical_instruction_test.c
    logical_instruction_test_Runner.c
)

target_link_libraries(logical_instruction_test unity repository entity presentation)

add_test(logical_instruction_test logical_instruction_test)