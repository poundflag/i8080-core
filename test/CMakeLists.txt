add_subdirectory(entity)

add_subdirectory(repository)

add_subdirectory(application)

#add_executable(repository_test1
  #  repository/memory/memory_repository_ram.c
 #   repository/memory/memory_repository_ram_Runner.c
#)

# target_link_libraries(repository_test1 unity)

# add_test(repository_test1 repository_test1)

# add_executable(i8080-core-test main.c main_Runner.c)

# target_link_libraries(i8080-core-test unity)

# add_test(i8080-core-test i8080-core-test)