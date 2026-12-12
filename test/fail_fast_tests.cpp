//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        fail_fast_tests.cpp
 * @brief       fail_fast flag tests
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

#if defined(IUTEST_USE_GTEST) && GTEST_VER < 0x01110000 && !GTEST_LATEST
int main()
{
    return 0;
}
#else

namespace
{

::std::string events;
bool fail_fast;
int iteration;

class FailFastFixture : public ::iutest::Test
{
public:
    FailFastFixture() { events += '+'; }
    virtual ~FailFastFixture() { events += '-'; }
    static void SetUpTestSuite() { events += 'A'; }
    static void TearDownTestSuite() { events += 'a'; }
    virtual void SetUp() IUTEST_CXX_OVERRIDE { events += 'u'; }
    virtual void TearDown() IUTEST_CXX_OVERRIDE { events += 't'; }
};

class FailFastNextSuite : public FailFastFixture
{
public:
    static void SetUpTestSuite() { events += 'B'; }
    static void TearDownTestSuite() { events += 'b'; }
};

class FailFastEnvironment : public ::iutest::Environment
{
public:
    virtual void SetUp() IUTEST_CXX_OVERRIDE { events += 'E'; }
    virtual void TearDown() IUTEST_CXX_OVERRIDE { events += 'e'; }
};

class FailFastListener : public ::iutest::EmptyTestEventListener
{
public:
    virtual void OnTestIterationStart(const ::iutest::UnitTest&, int index) IUTEST_CXX_OVERRIDE
    {
        iteration = index;
        events += 'I';
    }
    virtual void OnTestSuiteStart(const ::iutest::TestSuite&) IUTEST_CXX_OVERRIDE { events += '['; }
    virtual void OnTestSuiteEnd(const ::iutest::TestSuite&) IUTEST_CXX_OVERRIDE { events += ']'; }
    virtual void OnTestStart(const ::iutest::TestInfo& info) IUTEST_CXX_OVERRIDE
    {
        IUTEST_TERMINATE_ON_FAILURE(!info.result()->Skipped());
        events += strcmp(info.name(), "First") == 0 ? '1'
            : strcmp(info.name(), "Second") == 0 ? '2' : strcmp(info.name(), "Third") == 0 ? '3' : '?';
    }
    virtual void OnTestPartResult(const ::iutest::TestPartResult& part) IUTEST_CXX_OVERRIDE
    {
        events += part.skipped() ? 's' : '!';
    }
    virtual void OnTestEnd(const ::iutest::TestInfo&) IUTEST_CXX_OVERRIDE { events += '.'; }
    virtual void OnTestIterationEnd(const ::iutest::UnitTest& unit, int index) IUTEST_CXX_OVERRIDE
    {
        const bool skipped = fail_fast && index == 0;
        IUTEST_TERMINATE_ON_FAILURE(unit.test_to_run_count() == 3);
        IUTEST_TERMINATE_ON_FAILURE(unit.failed_test_count() == (index == 0 ? 1 : 0));
#if defined(IUTEST_USE_GTEST)
        IUTEST_TERMINATE_ON_FAILURE(unit.skipped_test_count() == (skipped ? 2 : 0));
#else
        IUTEST_TERMINATE_ON_FAILURE(unit.test_run_skipped_count() == (skipped ? 2 : 0));
#endif
        for( int s = 0; s < unit.total_test_suite_count(); ++s )
        {
            const ::iutest::TestSuite* suite = unit.GetTestSuite(s);
            for( int t = 0; t < suite->total_test_count(); ++t )
            {
                const ::iutest::TestInfo* info = suite->GetTestInfo(t);
                const bool expected_skip = skipped && (strcmp(info->name(), "Second") == 0
                    || strcmp(info->name(), "Third") == 0);
                IUTEST_TERMINATE_ON_FAILURE(info->result()->Skipped() == expected_skip);
            }
        }
        events += 'i';
    }
};

bool SetShards()
{
#if !defined(IUTEST_USE_GTEST)
    return ::iutest::detail::SetEnvironmentVariable("GTEST_SHARD_INDEX", "0")
        && ::iutest::detail::SetEnvironmentVariable("GTEST_TOTAL_SHARDS", "2");
#else
#if GTEST_VER >= 0x01180000 || GTEST_LATEST
    GTEST_FLAG_SET(shard_index, 0);
    GTEST_FLAG_SET(total_shards, 2);
    return true;
#elif defined(GTEST_OS_WINDOWS)
    return ::_putenv("GTEST_SHARD_INDEX=0") == 0 && ::_putenv("GTEST_TOTAL_SHARDS=2") == 0;
#else
    return ::setenv("GTEST_SHARD_INDEX", "0", 1) == 0 && ::setenv("GTEST_TOTAL_SHARDS", "2", 1) == 0;
#endif
#endif
}

}   // namespace

IUTEST_F(FailFastFixture, First)
{
    events += 'f';
    if( iteration == 0 )
    {
        IUTEST_ADD_FAILURE();
    }
}

IUTEST_F(FailFastFixture, DISABLED_Test) { IUTEST_FAIL(); }
IUTEST_F(FailFastFixture, Excluded) { IUTEST_FAIL(); }
IUTEST_F(FailFastFixture, OtherShard) { IUTEST_FAIL(); }
IUTEST_F(FailFastFixture, Second) { events += 'r'; }

IUTEST_F(FailFastNextSuite, OtherShard) { IUTEST_FAIL(); }
IUTEST_F(FailFastNextSuite, Third) { events += 'n'; }

static void CheckRepeat(bool enabled, bool recreate)
{
#if defined(IUTEST_USE_GTEST) && (GTEST_VER >= 0x01150000 || GTEST_LATEST)
    ::iutest::AddGlobalTestEnvironment(new FailFastEnvironment);
#endif
    fail_fast = enabled;
    events.clear();
    IUTEST_FLAG_SET(fail_fast, enabled);
#if !defined(IUTEST_USE_GTEST) || GTEST_VER >= 0x01120000 || GTEST_LATEST
    IUTEST_FLAG_SET(recreate_environments_when_repeating, recreate);
#endif
    IUTEST_TERMINATE_ON_FAILURE(IUTEST_RUN_ALL_TESTS() == 1);

    ::std::string expected = enabled ? "IE[A1+uf!t-.2s.a][3s.]" : "IE[A1+uf!t-.2+urt-.a][B3+unt-.b]";
    expected += recreate ? "eiIE" : "iI";
    expected += "[A1+uft-.2+urt-.a][B3+unt-.b]ei";
    if( events != expected )
    {
        fprintf(stderr, "Expected events: %s\nActual events:   %s\n", expected.c_str(), events.c_str());
    }
    IUTEST_TERMINATE_ON_FAILURE(events == expected);
}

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
    IUTEST_FLAG_SET(filter, SetShards() ? "*-*.Excluded" : "*-*.Excluded:*.OtherShard");
    IUTEST_FLAG_SET(also_run_disabled_tests, false);
    IUTEST_FLAG_SET(shuffle, false);
    IUTEST_FLAG_SET(repeat, 2);
#if !defined(IUTEST_USE_GTEST) || (GTEST_VER < 0x01150000 && !GTEST_LATEST)
    ::iutest::AddGlobalTestEnvironment(new FailFastEnvironment);
#endif
    ::iutest::UnitTest::GetInstance()->listeners().Append(new FailFastListener);
    CheckRepeat(true, true);
    CheckRepeat(false, true);
#if !defined(IUTEST_USE_GTEST) || GTEST_VER >= 0x01120000 || GTEST_LATEST
    CheckRepeat(true, false);
#endif

    printf("*** Successful ***\n");
    return 0;
}

#endif
