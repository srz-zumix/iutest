//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        gtest_param_macro_tests.cpp
 * @brief       legacy parameter-test feature macro compatibility
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2026, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================

#if defined(IUTEST_USE_GTEST)
#include <gtest/internal/gtest-port.h>
#if defined(GTEST_HAS_PARAM_TEST)
static const int kUpstreamHasParamTest = GTEST_HAS_PARAM_TEST;
#else
static const int kUpstreamHasParamTest = 1;
#endif
#endif

#include "iutest.hpp"
#include "../include/gtest/iutest_switch.hpp"
#include "main.cpp"

#ifndef GTEST_HAS_PARAM_TEST
#  error GTEST_HAS_PARAM_TEST must remain defined for legacy source compatibility
#endif

#if GTEST_HAS_PARAM_TEST != IUTEST_HAS_PARAM_TEST
#  error The legacy macro must match IUTEST_HAS_PARAM_TEST
#endif

IUTEST(GTestParamMacro, LegacyPresence)
{
#ifdef GTEST_HAS_PARAM_TEST
    IUTEST_EXPECT_TRUE(true);
#else
    IUTEST_FAIL();
#endif
}

IUTEST(GTestParamMacro, FeatureValue)
{
    IUTEST_EXPECT_EQ(IUTEST_HAS_PARAM_TEST, GTEST_HAS_PARAM_TEST);
#if defined(IUTEST_USE_GTEST)
    IUTEST_EXPECT_EQ(kUpstreamHasParamTest, IUTEST_HAS_PARAM_TEST);
#endif
#if GTEST_HAS_PARAM_TEST
    IUTEST_EXPECT_EQ(1, IUTEST_HAS_PARAM_TEST);
#else
    IUTEST_EXPECT_EQ(0, IUTEST_HAS_PARAM_TEST);
#endif
}

#if defined(IUTEST_USE_GTEST)
IUTEST(GTestParamMacro, GeneratorFeatures)
{
    IUTEST_EXPECT_EQ((IUTEST_HAS_PARAM_TEST && GTEST_VER >= 0x01140000), IUTEST_HAS_CONVERT_GENERATOR);
    IUTEST_EXPECT_EQ((IUTEST_HAS_PARAM_TEST && GTEST_VER >= 0x01170000), IUTEST_HAS_CONVERT_GENERATOR_FUNC);
}
#endif

#if IUTEST_HAS_PARAM_TEST
class GTestParamMacroTest : public ::testing::TestWithParam<int> {};

TEST_P(GTestParamMacroTest, ParameterizedTest)
{
    const char* expected = GetParam() == 42 ? "ParameterizedTest/0" : "ParameterizedTest/custom";
    EXPECT_STREQ(expected, ::testing::UnitTest::GetInstance()->current_test_info()->name());
}

// Older Google Test versions only have the TEST_CASE spelling.
#ifdef INSTANTIATE_TEST_SUITE_P
INSTANTIATE_TEST_SUITE_P(LegacyMacro, GTestParamMacroTest, ::testing::Values(42));
#else
INSTANTIATE_TEST_CASE_P(LegacyMacro, GTestParamMacroTest, ::testing::Values(42));
#endif

#if IUTEST_HAS_PARAM_TEST_PARAM_NAME_GENERATOR
static ::std::string GTestParamMacroName(const ::testing::TestParamInfo<int>&)
{
    return "custom";
}

#ifdef INSTANTIATE_TEST_SUITE_P
INSTANTIATE_TEST_SUITE_P(CustomName, GTestParamMacroTest, ::testing::Values(43), GTestParamMacroName);
#else
INSTANTIATE_TEST_CASE_P(CustomName, GTestParamMacroTest, ::testing::Values(43), GTestParamMacroName);
#endif
#endif
#endif
