add_executable(arithmetic_instruction_test
    arithmetic_instruction_test.c
    arithmetic_instruction_test_Runner.c
)

target_link_libraries(arithmetic_instruction_test unity entity repository application)

add_test(arithmetic_instruction_test arithmetic_instruction_test)

add_executable(logical_instruction_test
    logical_instruction_test.c
    logical_instruction_test_Runner.c
)

target_link_libraries(logical_instruction_test unity repository entity application presentation)

add_test(logical_instruction_test logical_instruction_test)

add_executable(branching_instruction_test
    branching_instruction_test.c
    branching_instruction_test_Runner.c
)

target_link_libraries(branching_instruction_test unity repository entity application presentation)

add_test(branching_instruction_test branching_instruction_test)

add_executable(instruction_interactor_test
    instruction_interactor_test.c
    instruction_interactor_test_Runner.c
)

target_link_libraries(instruction_interactor_test unity application entity)

add_test(instruction_interactor_test instruction_interactor_test)