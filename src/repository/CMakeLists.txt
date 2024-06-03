project(repository)

set(MEMORY_SRC
    memory/memory_repository_ram.c
    memory/memory_repository.h
)

set(IO_SRC
    io/io_repository.c
    io/io_repository.h
)

set(FILE_SRC
    file/file_repository.c
)

add_library(${PROJECT_NAME} ${MEMORY_SRC} ${IO_SRC} ${FILE_SRC})

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${PROJECT_SOURCE_DIR}/
)