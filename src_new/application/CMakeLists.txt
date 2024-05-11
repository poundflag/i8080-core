project(application)

add_subdirectory(instruction)

add_library(${PROJECT_NAME} instruction stack/stack_handler.c)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${PROJECT_SOURCE_DIR}/instruction/
        ${PROJECT_SOURCE_DIR}/stack/
)