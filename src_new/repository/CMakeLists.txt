project(repository)

set(MEMORY_SRC
    memory/memory_repository_ram.c
)

set(IO_SRC
    io/io_repository.c
)

add_library(${PROJECT_NAME} ${MEMORY_SRC} ${IO_SRC})

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${PROJECT_SOURCE_DIR}/memory
        ${PROJECT_SOURCE_DIR}/io
)