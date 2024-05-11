project(instruction)

add_library(
    ${PROJECT_NAME}
        arithmetic_instruction.c
        instruction_interactor.c
        logical_instruction.c
        branching_instruction.c
)

target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/)

target_link_libraries(${PROJECT_NAME} repository)