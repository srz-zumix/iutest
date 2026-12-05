//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        smoke.cpp
 * @brief       Cabin path dependency smoke test
 *
 * @author      t.shirayanagi
 * @par         copyright
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================

#include "iutest.hpp"

IUTEST(CabinSmoke, Addition)
{
    IUTEST_EXPECT_EQ(4, 2 + 2);
}

int main(int argc, char** argv)
{
    IUTEST_INIT(&argc, argv);
    return IUTEST_RUN_ALL_TESTS();
}
