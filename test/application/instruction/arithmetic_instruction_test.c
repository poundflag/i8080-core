#include <instruction/arithmetic_instruction.h>
#include <memory/memory_repository.h>
#include <register/register_handler.h>
#include <register/register_interactor.h>
#include <register/flag_register_enum.h>
#include <register_pair/register_pair_interactor.h>
#include <program_counter/program_counter_handler.h>
#include <unity.h>
#include <stdbool.h>

void setUp() {
    set_register(REG_A, 0);
    set_register(REG_B, 0);
    set_register(REG_C, 0);
    set_register(REG_D, 0);
    set_register(REG_E, 0);
    set_register(REG_H, 0);
    set_register(REG_L, 0);
    set_register(REG_F, 2);
    set_program_counter(0);
}

void test_add_test() {
    // Given
    set_register(REG_A, 0x12);
    set_register(REG_B, 0x12);

    // When
    add(REG_B);

    // Then
    TEST_ASSERT_EQUAL_INT(0x24, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00000110, get_register(REG_F));
}

void test_add_overflow() {
    // Given
    set_register(REG_A, 0xFF);
    set_register(REG_B, 0x10);

    // When
    add(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0xF, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00000111, get_register(REG_F));
}

void test_adi_test() {
    // Given
    write_to_memory(1, 0x12);
    set_register(REG_A, 0x12);

    // When
    adi();
    
    // Then
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0x24, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00000110, get_register(REG_F));
}

void test_adi_overflow() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 0xFF);
    set_register(REG_A, 0x10);

    // When
    adi();

    // Then
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0xF, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00000111, get_register(REG_F));
}

void test_adc_no_carry() {
    // Given
    set_register(REG_A, 1);
    set_register(REG_B, 1);
    set_register_bit(REG_F, CARRY, false);

    // When
    adc(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x2, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00000010, get_register(REG_F));
}

void test_adc_carry() {
    // Given
    set_register(REG_A, 1);
    set_register(REG_B, 1);
    set_register_bit(REG_F, CARRY, true);

    // When
    adc(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x3, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00000110, get_register(REG_F));
}

void test_aci_no_carry() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 1);
    set_register(REG_A, 1);
    set_register_bit(REG_F, CARRY, false);

    // When
    aci();

    // Then
    TEST_ASSERT_EQUAL_INT(1, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0x2, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00000010, get_register(REG_F));
}

void test_aci_carry() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 1);
    set_register(REG_A, 1);
    set_register_bit(REG_F, CARRY, true);

    // When
    aci();

    // Then
    TEST_ASSERT_EQUAL_INT(1, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0x3, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00000110, get_register(REG_F));
}

void test_sub_test() {
    // Then
    set_register(REG_A, 5);
    set_register(REG_B, 1);

    // When
    sub(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(4, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00010010, get_register(REG_F));
}

void test_sub_overflow() {
    // Given
    set_register(REG_A, 1);
    set_register(REG_B, 5);

    // When
    sub(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0xFC, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b10000111, get_register(REG_F));
}

void test_sui_test() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 1);
    set_register(REG_A, 5);

    // When
    sui();

    // Then
    TEST_ASSERT_EQUAL_INT(1, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(4, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b00010010, get_register(REG_F));
}

void test_sui_overflow() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 5);
    set_register(REG_A, 1);

    // When
    sui();

    // Then
    TEST_ASSERT_EQUAL_INT(5, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0xFC, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(0b10000111, get_register(REG_F));
}

void test_sbb_no_carry() {
    // Given
    set_register(REG_A, 5);
    set_register(REG_B, 1);
    set_register_bit(REG_F, CARRY, false);

    // When
    sbb(REG_B);

    // Then
    TEST_ASSERT_EQUAL_INT(0x4, get_register(REG_A));
}

void test_sbb_carry() {
    // Given
    set_register(REG_A, 5);
    set_register(REG_B, 1);
    set_register_bit(REG_F, CARRY, true);

    // When
    sbb(REG_B);

    // Then
    TEST_ASSERT_EQUAL_INT(0x3, get_register(REG_A));
}

void test_sbi_no_carry() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 1);
    set_register(REG_A, 5);
    set_register_bit(REG_F, CARRY, false);

    // When
    sbi();

    // Then
    TEST_ASSERT_EQUAL_INT(1, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0x4, get_register(REG_A));
}

void test_sbi_carry() {
    // Given
    set_program_counter(0);
    write_to_memory(1, 1);
    set_register(REG_A, 5);
    set_register_bit(REG_F, CARRY, true);

    // When
    sbi();

    // Then
    TEST_ASSERT_EQUAL_INT(1, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
    TEST_ASSERT_EQUAL_INT(0x3, get_register(REG_A));
}

void test_inr_test() {
    // Given
    set_register(REG_B, 1);

    // When
    inr(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(2, get_register(REG_B));
}

void test_inr_overflow() {
    // Given
    set_register(REG_B, 0xFF);

    // When
    inr(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0, get_register(REG_B));
    TEST_ASSERT_EQUAL_INT(0b01010110, get_register(REG_F));
}

void test_dcr_test() {
    // Given
    set_register(REG_B, 1);

    // When
    dcr(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0, get_register(REG_B));
}

void test_dcr_test_1() {
    // Given
    set_register(REG_B, 2);

    // When
    dcr(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(1, get_register(REG_B));
    TEST_ASSERT_EQUAL_INT(1, (get_register(REG_F) >> 4) & 1);
}

void test_dcr_overflow() {
    // Given
    set_register(REG_B, 0);

    // When
    dcr(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0xFF, get_register(REG_B));
    TEST_ASSERT_EQUAL_INT(0b10000110, get_register(REG_F));
}

void test_inx_test() {
    // Given
    set_register_pair(PAIR_B, 0x44);

    // When
    inx(PAIR_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x45, get_register_pair(PAIR_B));
}

void test_dcx_test() {
    // Given
    set_register_pair(PAIR_B, 0x44);

    // When
    dcx(PAIR_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x43, get_register_pair(PAIR_B));
}

void test_dad_test() {
    // Given
    set_register_pair(PAIR_H, 0x1234);
    set_register_pair(PAIR_B, 0x1234);

    // When
    dad(PAIR_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x2468, get_register_pair(PAIR_H));
}

void test_dad_overflow() {
    // Given
    set_register_pair(PAIR_H, 0xFFFF);
    set_register_pair(PAIR_B, 0x4444);

    // When
    dad(PAIR_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0x4443, get_register_pair(PAIR_H));
    TEST_ASSERT_EQUAL_INT(1, get_register(REG_F) & 1);
}

// TODO DAA
void test_daa_test() {
    daa();
}

void test_ana_test() {
    // Given
    set_register(REG_A, 4);
    set_register(REG_B, 6);

    // When
    ana(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(4, get_register(REG_A));
}

void test_ani_test() {
    // Given
    set_register(REG_A, 4);
    write_to_memory(1, 6);

    // When
    ani();
    
    // Then
    TEST_ASSERT_EQUAL_INT(6, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(4, get_register(REG_A));
}

void test_ora_test() {
    // Given
    set_register(REG_A, 1);
    set_register(REG_B, 2);

    // When
    ora(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(3, get_register(REG_A));
}

void test_ori_test() {
    // Given
    set_register(REG_A, 1);
    write_to_memory(1, 2);

    // When
    ori();

    // Then
    TEST_ASSERT_EQUAL_INT(2, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(3, get_register(REG_A));
}

void test_xra_test() {
    // Given
    set_register(REG_A, 2);
    set_register(REG_B, 2);

    // When
    xra(REG_B);
    
    // Then
    TEST_ASSERT_EQUAL_INT(0, get_register(REG_A));
}

void test_xri_test() {
    // Given
    set_register(REG_A, 2);
    write_to_memory(1, 2);

    // When
    xri();

    // Then
    TEST_ASSERT_EQUAL_INT(2, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(0, get_register(REG_A));
}

void test_cmp_test() {
    // Given
    set_register(REG_A, 1);
    set_register(REG_B, 1);

    // When
    cmp(REG_B);
    
    // Then
}

void test_cpi_test() {
    // Given
    set_register(REG_A, 1);
    write_to_memory(1, 1);

    // When
    cpi();

    // Then
    TEST_ASSERT_EQUAL_INT(1, read_from_memory(get_program_counter()));
    TEST_ASSERT_EQUAL_INT(1, get_register(REG_A));
}

void test_rlc_test() {
    // Given
    set_register(REG_A, 0b0001);

    // When
    rlc();
    
    // Then
    TEST_ASSERT_EQUAL_INT(0b0010, get_register(REG_A));
}

void test_rlc_carry() {
    // Given
    set_register(REG_A, 0b10000001);

    // When
    rlc();

    // Then
    TEST_ASSERT_EQUAL_INT(0b00000011, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(1, get_register_bit(REG_F, CARRY));
}

void test_rrc_test() {
    // Given
    set_register(REG_A, 0b0010);

    // When
    rrc();
    
    // Then
    TEST_ASSERT_EQUAL_INT(0b0001, get_register(REG_A));
}

void test_rrc_carry() {
    // Given
    set_register(REG_A, 0b10000001);

    // When
    rrc();
    
    // Then
    TEST_ASSERT_EQUAL_INT(0b11000000, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(1, get_register_bit(REG_F, CARRY));
}

void test_ral_test() {
    // Given
    set_register(REG_A, 0b0001);
    set_register_bit(REG_F, CARRY, false);

    // When
    ral();
    
    // Then
    TEST_ASSERT_EQUAL_INT(0b0010, get_register(REG_A));

    // Given
    set_register_bit(REG_F, CARRY, true);
    // When
    ral();

    // Then
    TEST_ASSERT_EQUAL_INT(0b0101, get_register(REG_A));
}

void test_ral_carry() {
    // Given
    set_register(REG_A, 0b10000001);

    // When
    ral();

    // Then
    TEST_ASSERT_EQUAL_INT(0b00000010, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(1, get_register_bit(REG_F, CARRY));
}

void test_rar_test() {
    // Given
    set_register(REG_A, 0b0100);
    set_register_bit(REG_F, CARRY, false);

    // When
    rar();

    // Then
    TEST_ASSERT_EQUAL_INT(0b0010, get_register(REG_A));

    // Given
    set_register_bit(REG_F, CARRY, true);
    
    // When
    rar();

    // Then
    TEST_ASSERT_EQUAL_INT(0b10000001, get_register(REG_A));
}

void test_rar_carry() {
    // Given
    set_register(REG_A, 0b10000001);

    // When
    rar();
    
    // Then
    TEST_ASSERT_EQUAL_INT(0b01000000, get_register(REG_A));
    TEST_ASSERT_EQUAL_INT(1, get_register_bit(REG_F, CARRY));
}

void test_cma_test() {
    // Given
    set_register(REG_A, 0x0F);
    
    // When
    cma();
    
    // Then
    TEST_ASSERT_EQUAL_INT(0xF0, get_register(REG_A));
}

void test_cmc_test() {
    // Given
    set_register_bit(REG_F, CARRY, true);
    
    // When
    cmc();

    // Then
    TEST_ASSERT_EQUAL_INT(get_register_bit(REG_F, CARRY), false);
}

void test_stc_test() {
    // Given
    set_register_bit(REG_F, CARRY, false);
    
    // When
    stc();

    // Then
    TEST_ASSERT_EQUAL_INT(get_register_bit(REG_F, CARRY), true);
}