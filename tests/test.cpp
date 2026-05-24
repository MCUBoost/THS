#include <gtest/gtest.h>
#include "ths.h"

TEST(THSTests, Create) {
    ths_t ths = ths_create();
    EXPECT_NE(ths, nullptr);
    ths_destroy(ths);
}