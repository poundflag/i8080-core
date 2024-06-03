#include <instruction/logical_instruction.h>
#include <memory/memory_repository.h>
#include <io/io_repository.h>
#include <register/register_interactor.h>
#include <program_counter/program_counter_handler.h>
#include <register_pair/register_pair_interactor.h>
#include <stack/stack_handler.h>
#include <cpu_bus_interactor.h>
#include <unity.h>
#include <stdbool.h>

uint8_t io_device_stub(uint8_t port_address, uint8_t value, ACCESS_MODE access_mode) {
    set_register(REG_B, 0xEE);
    return 0xFE;
}

void setUp() {
    set_program_counter(0);
    set_register(REG_A, 0);
    set_register_pair(PAIR_B, 0);
    write_to_memory(0x0010, 0);
    set_io_device(0x20, io_device_stub);
    write_to_memory(0x0011, 0);
}

void test_mov_test() {
    // Given
    set_register(REG_A, 10);
    
    // When
    mov(REG_B, REG_A);

    // Then
    TEST_ASSERT_EQUAL_INT(get_register(REG_B), 10);
    TEST_ASSERT_EQUAL_INT(get_register(REG_A), 10);
}

void test_mvi_test() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 50);

    // When
    mvi(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 1);
    TEST_ASSERT_EQUAL_INT(get_register(REG_B), 50);
}

void test_lxi_test() {
    // Given
    write_to_memory(1, 0x12);
    write_to_memory(2, 0x34);

    // When
    lxi(PAIR_B);

    // Then
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 2);
    TEST_ASSERT_EQUAL_INT(get_register_pair(PAIR_B), 0x3412);
}

void test_lda_test() {
    // Given
    write_to_memory(1, 0x10);
    write_to_memory(2, 0x00);
    write_to_memory(0x0010, 55);

    // When
    lda();

    // Then
    TEST_ASSERT_EQUAL_INT(get_register(REG_A), 55);
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 2);
}

void test_sta_test() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 0x10);
    write_to_memory(2, 0x00);
    set_register(REG_A, 55);

    // When
    sta();

    // Then
    TEST_ASSERT_EQUAL_INT(get_register(REG_A), 55);
    TEST_ASSERT_EQUAL_INT(read_from_memory(0x0010), 55);
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 2);
}

void test_lhld_test() {
    // Given
    write_to_memory(1, 0x10);
    write_to_memory(2, 0x00);
    write_to_memory(0x0010, 0x12);
    write_to_memory(0x0011, 0x34);

    // When
    lhld();

    // Then
    TEST_ASSERT_EQUAL_INT(get_data_bus(), 0);
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 2);
    TEST_ASSERT_EQUAL_INT(get_register_pair(PAIR_H), 0x3412);
}

void test_shld_test() {
    // Given
    write_to_memory(1, 0x10);
    write_to_memory(2, 0x00);
    set_register_pair(PAIR_H, 0x1234);

    // When
    shld();
    
    // Then
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 2);
    TEST_ASSERT_EQUAL_INT(read_from_memory(0x0010), 0x34);
    TEST_ASSERT_EQUAL_INT(read_from_memory(0x0011), 0x12);
}

void test_ldax_test() {
    // Given
    write_to_memory(0x0010, 74);
    set_register_pair(PAIR_B, 0x0010);

    // When
    ldax(PAIR_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 0);
    TEST_ASSERT_EQUAL_INT(get_register(REG_A), 74);
}

void test_stax_test() {
    // Given
    set_register(REG_A, 74);
    set_register_pair(PAIR_B, 0x0010);

    // When
    stax(PAIR_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 0);
    TEST_ASSERT_EQUAL_INT(read_from_memory(0x0010), 74);
}

void test_xchg_test() {
    // Given
    set_register_pair(PAIR_D, 0x1111);
    set_register_pair(PAIR_H, 0x4444);

    // When
    xchg();

    // Then
    TEST_ASSERT_EQUAL_INT(get_register_pair(PAIR_D), 0x4444);
    TEST_ASSERT_EQUAL_INT(get_register_pair(PAIR_H), 0x1111);
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 0);
}

void test_rst_test() {
    // When
    rst(1);

    // Then
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 7);
    TEST_ASSERT_EQUAL_INT(pull_word(), 1);

    // When
    rst(2);

    // Then
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 15);
    TEST_ASSERT_EQUAL_INT(pull_word(), 8);
}

void test_push_test() {
    set_register_pair(PAIR_B, 0x1234);
    set_stack_pointer(10);
    
    push(PAIR_B);
    TEST_ASSERT_EQUAL_INT(get_program_counter(), 0);
    TEST_ASSERT_EQUAL_INT(pull_word(), 0x1234);
}

void test_pop_test() {
    // Given
    set_stack_pointer(10);
    push_word(0x1234);

    // When
    pop(PAIR_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(get_register_pair(PAIR_B), 0x1234);
}

void test_xthl_test() {
    // Given
    push_word(0x5678);
    set_register_pair(PAIR_H, 0x1234);

    // When
    xthl();

    // Then
    TEST_ASSERT_EQUAL_INT(get_register_pair(PAIR_H), 0x5678);
    TEST_ASSERT_EQUAL_INT(pull_word(), 0x1234);
}

void test_sphl_test() {
    // Given
    set_register_pair(PAIR_H, 0x1234);

    // When
    sphl();

    // Then
    TEST_ASSERT_EQUAL_INT(get_stack_pointer(), 0x1234);
}

void test_in_test() {
    // Given
    write_to_memory(1, 0x20);

    // When
    in();

    // Then
    TEST_ASSERT_EQUAL_INT(0xFE, get_register(REG_A));
}

void test_out_test() {
    // Given
    write_to_memory(1, 0x20);

    // When
    out();

    // Then
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0xEE, get_register(REG_B));
    // TODO TEST_ASSERT_EQUAL_INT(0xFF, get_data_bus());
    // TODO TEST_ASSERT_EQUAL_INT(0x2020, get_address_bus());
}

void test_hlt_test() {
    // When
    hlt();
    
    // Then
    // TEST_ASSERT_EQUAL_INT(0xFF, get_address_bus());
    // TEST_ASSERT_EQUAL_INT(0xFF, get_data_bus());
}