add_subdirectory(instruction)

add_executable(stack_interactor_test
    stack/stack_interactor_test.c
    stack/stack_interactor_test_Runner.c
)

add_executable(memory_access_test
    data-access/memory_access_test.c
    data-access/memory_access_test_Runner.c
)

add_executable(cpu_core_test
    cpu_core_test.c
    cpu_core_test_Runner.c
)

target_link_libraries(stack_interactor_test unity repository application)

target_link_libraries(memory_access_test unity application)

target_link_libraries(cpu_core_test unity application entity repository)

add_test(stack_interactor_test stack_interactor_test)

add_test(memory_access_test memory_access_test)

add_test(cpu_core_test cpu_core_test)