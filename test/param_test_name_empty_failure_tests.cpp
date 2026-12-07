//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        param_test_name_empty_failure_tests.cpp
 * @brief       Explicitly empty parameter name generators must not compile
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2026, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================

#include "iutest.hpp"
#include "../include/gtest/iutest_switch.hpp"
#include "main.cpp"

#if !defined(IUTEST_USE_GTEST) && IUTEST_HAS_PARAM_TEST && IUTEST_HAS_PARAM_TEST_PARAM_NAME_GENERATOR

class EmptyParamNameTest : public ::testing::TestWithParam<int> {};

TEST_P(EmptyParamNameTest, Test) {}

#define EMPTY_PARAM_NAME_GENERATOR

IUTEST_TEST_COMPILEERROR("")
IUTEST_INSTANTIATE_TEST_SUITE_P(NativeEmpty, EmptyParamNameTest, ::iutest::Values(1), );
IUTEST_TEST_COMPILEERROR("")
IUTEST_INSTANTIATE_TEST_SUITE_P(NativeExpandedEmpty, EmptyParamNameTest, ::iutest::Values(1), EMPTY_PARAM_NAME_GENERATOR);

IUTEST_TEST_COMPILEERROR("")
INSTANTIATE_TEST_SUITE_P(SwitchEmpty, EmptyParamNameTest, ::testing::Values(1), );
IUTEST_TEST_COMPILEERROR("")
INSTANTIATE_TEST_SUITE_P(SwitchExpandedEmpty, EmptyParamNameTest, ::testing::Values(1), EMPTY_PARAM_NAME_GENERATOR);

#ifdef IUTEST_INSTANTIATE_TEST_CASE_P
IUTEST_TEST_COMPILEERROR("")
IUTEST_INSTANTIATE_TEST_CASE_P(NativeCaseEmpty, EmptyParamNameTest, ::iutest::Values(1), );
IUTEST_TEST_COMPILEERROR("")
IUTEST_INSTANTIATE_TEST_CASE_P(NativeCaseExpandedEmpty, EmptyParamNameTest, ::iutest::Values(1), EMPTY_PARAM_NAME_GENERATOR);
#endif

#ifdef INSTANTIATE_TEST_CASE_P
IUTEST_TEST_COMPILEERROR("")
INSTANTIATE_TEST_CASE_P(SwitchCaseEmpty, EmptyParamNameTest, ::testing::Values(1), );
IUTEST_TEST_COMPILEERROR("")
INSTANTIATE_TEST_CASE_P(SwitchCaseExpandedEmpty, EmptyParamNameTest, ::testing::Values(1), EMPTY_PARAM_NAME_GENERATOR);
#endif

#undef EMPTY_PARAM_NAME_GENERATOR

#endif
