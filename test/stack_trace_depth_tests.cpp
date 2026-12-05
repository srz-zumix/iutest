//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        stack_trace_depth_tests.cpp
 * @brief       GoogleTest-compatible stack trace depth flag tests
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2026, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================

#include "../include/gtest/iutest_switch.hpp"

IUTEST(StackTraceDepth, FlagAPI)
{
    const int original = IUTEST_FLAG_GET(stack_trace_depth);
    IUTEST_FLAG_SET(stack_trace_depth, 12);
    IUTEST_EXPECT_EQ(12, GTEST_FLAG_GET(stack_trace_depth));
    GTEST_FLAG_SET(stack_trace_depth, 0);
#if !defined(IUTEST_USE_GTEST)
    const int depth = ::iutest::IUTEST_FLAG(stack_trace_depth);
    IUTEST_EXPECT_EQ(0, depth);
#endif
    IUTEST_EXPECT_EQ(0, static_cast<int>(IUTEST_FLAG_GET(stack_trace_depth)));
    IUTEST_FLAG_SET(stack_trace_depth, original);
}

#if !defined(IUTEST_USE_GTEST)
IUTEST(StackTraceDepth, CommandLine)
{
    char program[] = "stack_trace_depth_tests";
    char gtest_option[] = "--gtest_stack_trace_depth=25";
    char iutest_option[] = "--iutest_stack_trace_depth=0";
    char unrelated[] = "unrelated";
    char* args[] = { program, gtest_option, unrelated, NULL };
    int argc = 3;
    IUTEST_INIT(&argc, args);
    IUTEST_EXPECT_EQ(2, argc);
    IUTEST_EXPECT_STREQ(unrelated, args[1]);
    IUTEST_EXPECT_EQ(25, IUTEST_FLAG_GET(stack_trace_depth));

    args[1] = iutest_option;
    IUTEST_INIT(&argc, args);
    IUTEST_EXPECT_EQ(1, argc);
    IUTEST_EXPECT_EQ(0, static_cast<int>(IUTEST_FLAG_GET(stack_trace_depth)));
}

IUTEST(StackTraceDepth, RejectsInvalidOptions)
{
    const char* options[] = {
        "--gtest_stack_trace_depth",
        "--gtest_stack_trace_depth=",
        "--gtest_stack_trace_depth=41frames",
        "--gtest_stack_trace_depth=999999999999999999999999999999",
        "--gtest_stack_trace_depth_extra=1"
    };
    ::std::vector< ::std::string > args(options, options + sizeof(options)/sizeof(options[0]));
    IUTEST_FLAG_SET(stack_trace_depth, 12);
    ::iutest::TestEnv::ParseCommandLine(args);
    IUTEST_EXPECT_EQ(sizeof(options)/sizeof(options[0]), args.size());
    IUTEST_EXPECT_EQ(12, IUTEST_FLAG_GET(stack_trace_depth));
}
#endif

#ifdef UNICODE
int wmain(int argc, wchar_t* argv[])
#else
int main(int argc, char* argv[])
#endif
{
    IUTEST_INIT(&argc, argv);
#if !defined(IUTEST_USE_GTEST)
    const int initial_depth = IUTEST_FLAG_GET(stack_trace_depth);
#endif
    const int result = IUTEST_RUN_ALL_TESTS();
#if !defined(IUTEST_USE_GTEST)
    IUTEST_TERMINATE_ON_FAILURE(initial_depth == IUTEST_FLAG_GET(stack_trace_depth));
#endif
    return result;
}
