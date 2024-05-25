add_executable(io_repository_test
    io_repository_test.c
    io_repository_test_Runner.c
)

target_link_libraries(io_repository_test unity repository)

add_test(io_repository_test io_repository_test)