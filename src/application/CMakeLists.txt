project(application)

set(INSTRUCTION_SRC
    instruction/arithmetic_instruction.c
    instruction/instruction_interactor.c
    instruction/logical_instruction.c
    instruction/branching_instruction.c
)

set(STACK_SRC
    stack/stack_handler.c
)

set(DATA_ACCESS_SRC
    data-access/memory_access.c
)

set(STATUS_SRC
    status/status_interactor.c
)

add_library(${PROJECT_NAME} ${STACK_SRC} ${INSTRUCTION_SRC} ${DATA_ACCESS_SRC} ${STATUS_SRC})

target_link_libraries(${PROJECT_NAME} repository entity presentation)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${PROJECT_SOURCE_DIR}/
)