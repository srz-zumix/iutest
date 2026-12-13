//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        skipped_test_count_tests.cpp
 * @brief       Google Test compatible skip count tests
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

#include <cstring>

#if !defined(IUTEST_USE_GTEST) || GTEST_VER >= 0x01100000

IUTEST(SkipCountFirst, Pass)
{
}

IUTEST(SkipCountFirst, Skip)
{
    IUTEST_SKIP();
}

IUTEST(SkipCountFirst, FailThenSkip)
{
    IUTEST_ADD_FAILURE();
    IUTEST_SKIP();
}

IUTEST(SkipCountFirst, DISABLED_Skip)
{
    IUTEST_SKIP();
}

IUTEST(SkipCountFirst, FilteredOut)
{
    IUTEST_SKIP();
}

IUTEST(SkipCountSecond, Skip)
{
    IUTEST_SKIP();
}

IUTEST(SkipCountFiltered, Skip)
{
    IUTEST_SKIP();
}

class BeforeTests : public ::testing::EmptyTestEventListener
{
public:
    virtual void OnTestIterationStart(const ::testing::UnitTest& unit, int) IUTEST_CXX_OVERRIDE
    {
        IUTEST_TERMINATE_ON_FAILURE( unit.test_to_run_count() == 4 );
        IUTEST_TERMINATE_ON_FAILURE( unit.skipped_test_count() == 0 );
    }
};

#ifdef UNICODE
int wmain(int argc, wchar_t* argv[])
#else
int main(int argc, char* argv[])
#endif
{
    IUTEST_INIT(&argc, argv);
#if defined(DISABLE_FALSE_POSITIVE_XML)
    ::iuutil::ReleaseDefaultXmlGenerator();
#endif
    IUTEST_FLAG_SET(filter, "SkipCountFirst.*:SkipCountSecond.*-*.FilteredOut");
    IUTEST_FLAG_SET(also_run_disabled_tests, false);
    ::testing::UnitTest* const unit = ::testing::UnitTest::GetInstance();
    unit->listeners().Append(new BeforeTests);

    IUTEST_TERMINATE_ON_FAILURE( IUTEST_RUN_ALL_TESTS() != 0 );
    IUTEST_TERMINATE_ON_FAILURE( unit->successful_test_count() == 1 );
    IUTEST_TERMINATE_ON_FAILURE( unit->failed_test_count() == 1 );
    IUTEST_TERMINATE_ON_FAILURE( unit->skipped_test_count() == 2 );
    IUTEST_TERMINATE_ON_FAILURE( unit->total_test_suite_count() == 3 );
    for( int i = 0; i < unit->total_test_suite_count(); ++i )
    {
        const ::testing::TestSuite* const suite = unit->GetTestSuite(i);
        const int expected = ::std::strcmp(suite->name(), "SkipCountFiltered") == 0 ? 0 : 1;
        IUTEST_TERMINATE_ON_FAILURE( suite->skipped_test_count() == expected );
#if !defined(IUTEST_USE_GTEST) && IUTEST_HAS_TESTCASE
        const ::iutest::TestCase* const test_case = unit->GetTestCase(i);
        IUTEST_TERMINATE_ON_FAILURE( test_case->skipped_test_count() == expected );
#endif
    }

#if !defined(IUTEST_USE_GTEST)
    IUTEST_TERMINATE_ON_FAILURE( unit->skip_test_count() == 5 );
    IUTEST_TERMINATE_ON_FAILURE( unit->reportable_skip_test_count() == 3 );
    IUTEST_TERMINATE_ON_FAILURE( unit->test_run_skipped_count() == 2 );
    IUTEST_TERMINATE_ON_FAILURE( unit->reportable_test_run_skipped_count() == 2 );
#endif
    printf("*** Successful ***\n");
    return 0;
}

#else
int main()
{
    return 0;
}
#endif
