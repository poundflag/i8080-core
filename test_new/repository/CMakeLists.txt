add_executable(repository_test
    memory/memory_repository_ram_test.c
    memory/memory_repository_ram_test_Runner.c
)

target_link_libraries(repository_test unity)

add_test(repository_test repository_test)