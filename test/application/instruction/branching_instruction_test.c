#include <cpu_bus_interactor.h>
#include <instruction/branching_instruction.h>
#include <instruction/branching_instruction.h>
#include <memory/memory_repository.h>
#include <register/register_handler.h>
#include <stack/stack_handler.h>
#include <program_counter/program_counter_handler.h>
#include <register/flag_register_enum.h>
#include <register_pair/register_pair_interactor.h>
#include <unity.h>
#include <stdbool.h>

void test_jmp_test() {
    // Given
    write_to_memory(1, 0x34);
    write_to_memory(2, 0x12);
    set_program_counter(0);

    // When
    jmp();

    // Then
    TEST_ASSERT_EQUAL_INT(0x1233, get_program_counter());
}

void test_jmp_conditional_true() {
    // Given
    write_to_memory(1, 0x34);
    write_to_memory(2, 0x12);
    set_program_counter(0);
    set_register_bit(REG_F, CARRY, true);

    // When
    jmp_conditional(COND_CARRY);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x1233, get_program_counter());
}

void test_jmp_conditional_false() {
    // Given
    write_to_memory(1, 0x34);
    write_to_memory(2, 0x12);
    set_program_counter(0);
    set_register_bit(REG_F, CARRY, false);

    // When
    jmp_conditional(COND_CARRY);
    
    // Then
    TEST_ASSERT_EQUAL_INT(2, get_program_counter());
}

void test_call_test() {
    // Given
    write_to_memory(1, 0x34);
    write_to_memory(2, 0x12);
    set_program_counter(0);
    set_stack_pointer(10);

    // When
    call();
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x1233, get_program_counter());
    TEST_ASSERT_EQUAL_INT(3, pull_word());
}

void test_call_conditional_true() {
    // Given
    write_to_memory(1, 0x34);
    write_to_memory(2, 0x12);
    set_program_counter(0);
    set_stack_pointer(10);
    set_register_bit(REG_F, CARRY, true);

    // When
    call_conditional(COND_CARRY);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x1233, get_program_counter());
    TEST_ASSERT_EQUAL_INT(3, pull_word());
}

void test_call_conditional_false() {
    // Given
    write_to_memory(1, 0x34);
    write_to_memory(2, 0x12);
    set_program_counter(0);
    set_stack_pointer(10);
    set_register_bit(REG_F, CARRY, false);

    // When
    call_conditional(COND_CARRY);
    
    // Then
    TEST_ASSERT_EQUAL_INT(2, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0, pull_word());
}

void test_ret_test() {
    // Given
    set_stack_pointer(10);
    push_word(3);

    // When
    ret();
    
    // Then
    TEST_ASSERT_EQUAL_INT(2, get_address_bus());
}

void test_ret_conditional_true() {
    // Given
    set_stack_pointer(10);
    push_word(3);
    set_register_bit(REG_F, CARRY, true);

    // When
    ret_conditional(CARRY);
    
    // Then
    TEST_ASSERT_EQUAL_INT(2, get_program_counter());
}

void test_ret_conditional_false() {
    // Given
    set_stack_pointer(10);
    set_program_counter(0);
    push_word(3);
    set_register_bit(REG_F, CARRY, false);

    // When
    ret_conditional(CARRY);

    // Then
    TEST_ASSERT_EQUAL_INT(0, get_program_counter());
}

void test_pchl_test() {
    // Given
    set_register_pair(PAIR_H, 0x1234);
    
    // When
    pchl();

    // Then
    TEST_ASSERT_EQUAL_INT(0x1234, get_register_pair(PAIR_H));
    TEST_ASSERT_EQUAL_INT(0x1233, get_program_counter());
}