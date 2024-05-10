#include "../../../unity/src/unity.h"
#include "../../../src_new/entity/register_pair/register_pair_handler.c"
#include "../../../src_new/entity/register/register_handler.c"

void test_get_a_register_pair_and_have_the_default_value() { TEST_ASSERT_EQUAL_INT(0, get_register_pair(PAIR_B)); }

void test_set_a_register_pair() {
    set_register_pair(PAIR_D, 0x1234);
    TEST_ASSERT_EQUAL_INT(0x1234, get_register_pair(PAIR_D));
    TEST_ASSERT_EQUAL_INT(0x12, get_register(REG_D));
    TEST_ASSERT_EQUAL_INT(0x34, get_register(REG_E));
}
