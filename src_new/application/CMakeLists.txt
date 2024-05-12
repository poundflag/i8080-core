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

add_library(${PROJECT_NAME} ${STACK_SRC} ${INSTRUCTION_SRC})

target_link_libraries(${PROJECT_NAME} repository entity presentation)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${PROJECT_SOURCE_DIR}/instruction/
        ${PROJECT_SOURCE_DIR}/stack/
)