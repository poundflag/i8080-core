add_executable(memory_repository_test
    memory_repository_ram_test.c
    memory_repository_ram_test_Runner.c
)

target_link_libraries(memory_repository_test unity repository)

add_test(memory_repository_test memory_repository_test)