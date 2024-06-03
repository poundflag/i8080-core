#include "data_access/memory_access.h"
#include "program_counter/program_counter_handler.h"
#include <register/register_interactor.h>
#include <unity.h>
#include <instruction/instruction_interactor.h>

void should_decode_an_instruction() {
    // Given
    set_program_counter(0);
    access_memory_write(1, 0x10);
    
    // When
    decode_execute_instruction(0x3E);

    // Then
    TEST_ASSERT_EQUAL(1, get_program_counter());
    TEST_ASSERT_EQUAL(0x10, get_register(REG_A));
}

void should_decode_a_jump_instruction() {
    // Given
    set_program_counter(0);
    access_memory_write(1, 0x34);
    access_memory_write(2, 0x12);
    
    // When
    decode_execute_instruction(0xC3);

    // Then
    TEST_ASSERT_EQUAL(0x1233, get_program_counter());
}