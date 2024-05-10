project(entity)

set(REGISTER_SRC
        register/flag_register_processor.c
        register/register_handler.c)

set(REGISTER_PAIR_SRC
        register_pair/register_pair_handler.c)

set(PROGRAM_COUNTER_SRC
        program_counter/program_counter_handler.c)

set(STACK_SRC
        stack/stack_handler.c
)

add_library(${PROJECT_NAME}
        ${REGISTER_SRC} ${REGISTER_PAIR_SRC} ${PROGRAM_COUNTER_SRC} ${STACK_SRC}
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${PROJECT_SOURCE_DIR}/register
        ${PROJECT_SOURCE_DIR}/register_pair
        ${PROJECT_SOURCE_DIR}/program_counter
        ${PROJECT_SOURCE_DIR}/stack
)