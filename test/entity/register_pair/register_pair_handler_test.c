#include <unity.h>
#include <register_pair/register_pair_handler.h>
#include <register/register_handler.h>

void test_get_a_register_pair_and_have_the_default_value() { TEST_ASSERT_EQUAL_INT(0, read_register_pair(PAIR_B)); }

void test_set_a_register_pair() {
    write_register_pair(PAIR_D, 0x1234);
    TEST_ASSERT_EQUAL_INT(0x1234, read_register_pair(PAIR_D));
    TEST_ASSERT_EQUAL_INT(0x12, read_register(REG_D));
    TEST_ASSERT_EQUAL_INT(0x34, read_register(REG_E));
}
