#include "../../../unity/src/unity.h"
#include "../../../src_new/entity/register/register_handler.c"

void setUp() {
    set_register(REG_A, 0);
    set_register(REG_B, 0);
}

void test_get_a_register_and_have_the_default_value() { TEST_ASSERT_EQUAL_INT(0, get_register(REG_A)); }

void test_set_a_register_with_an_8_bit_value() {
    set_register(REG_A, 15);
    TEST_ASSERT_EQUAL_INT(15, get_register(REG_A));
}

void test_set_a_register_with_an_16_bit_value() {
    set_register(REG_A, 0xFFA);
    TEST_ASSERT_EQUAL_INT(0xFA, get_register(REG_A));
}

void test_have_the_default_flag_value() { TEST_ASSERT_EQUAL_INT(0b00000010, get_register(REG_F)); }

void test_set_the_bit_for_the_register() {
    set_register_bit(REG_A, 2, true);
    TEST_ASSERT_EQUAL_INT(true, get_register_bit(REG_A, 2));
    TEST_ASSERT_EQUAL_INT(0b00000100, get_register(REG_A));
}

void test_reset_the_bit_for_the_register() {
    set_register_bit(REG_B, 2, false);
    TEST_ASSERT_EQUAL_INT(false, get_register_bit(REG_B, 2));
    TEST_ASSERT_EQUAL_INT(0b00000000, get_register(REG_B));
}