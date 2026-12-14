//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        iutest_suite.ipp
 * @brief       testsuite implementation
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2011-2020, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================
#ifndef INCG_IRIS_IUTEST_SUITE_IPP_F57C9B7E_7CAA_4429_BE75_FCAAEED1B220_
#define INCG_IRIS_IUTEST_SUITE_IPP_F57C9B7E_7CAA_4429_BE75_FCAAEED1B220_

//======================================================================
// include
#include "../iutest_suite.hpp"

namespace iutest
{

IUTEST_IPP_INLINE bool TestSuite::Run()
{
    if( !should_run() )
    {
        for( iuTestInfos::iterator it = m_testinfos.begin(), end=m_testinfos.end(); it != end; ++it )
        {
            (*it)->Run();
        }
        return true;
    }

    if( TestFlag::IsEnableFlag(TestFlag::SHUFFLE_TESTS) )
    {
        detail::RandomShuffle(m_testinfos, TestEnv::genrand());
    }

    // テスト開始
    bool result=false;

    m_start_timestamp = detail::GetWallTimeInMillis();
    TestEnv::event_listeners().OnTestSuiteStart(*this);
#if IUTEST_HAS_EXCEPTIONS
    if( TestFlag::IsEnableFlag(TestFlag::CATCH_EXCEPTION_EACH) )
    {
        try
        {
            result = RunImpl();
        }
        catch( const TestPartResult::Type& eType )
        {
            CheckSetUpSkipped();

            if( TestPartResult::type_is_failed(eType) && TestFlag::IsEnableFlag(TestFlag::THROW_ON_FAILURE) )
            {
                throw;
            }
        }
        catch( ... )
        {
            throw;
        }
    }
    else
#endif
    {
        result = RunImpl();
    }
    // テスト終了
    TestEnv::event_listeners().OnTestSuiteEnd(*this);

    return result;
}

IUTEST_IPP_INLINE void TestSuite::Skip(bool notify)
{
    if( !should_run() )
    {
        return;
    }
    m_start_timestamp = detail::GetWallTimeInMillis();
    m_elapsedmsec = 0;
    if( notify )
    {
        TestEnv::event_listeners().OnTestSuiteStart(*this);
    }
    for( iuTestInfos::iterator it = m_testinfos.begin(), end = m_testinfos.end(); it != end; ++it )
    {
        (*it)->Skip(notify);
    }
    if( notify )
    {
        TestEnv::event_listeners().OnTestSuiteEnd(*this);
    }
}

IUTEST_IPP_INLINE bool TestSuite::RunImpl()
{
    bool result=true;
    m_elapsedmsec = 0;

    if( m_setup != NULL )
    {
#if IUTEST_HAS_EXCEPTIONS
        if( TestFlag::IsEnableFlag(TestFlag::CATCH_EXCEPTION_EACH) )
        {
            try
            {
                m_setup();
            }
            catch( const TestPartResult::Type& eType )
            {
                if( TestPartResult::type_is_failed(eType) && TestFlag::IsEnableFlag(TestFlag::THROW_ON_FAILURE) )
                {
                    throw;
                }
            }
        }
        else
#endif
        {
            m_setup();
        }
    }

    if( !CheckSetUpSkipped() )
    {
        detail::iuStopWatch sw;
        sw.start();
        for( iuTestInfos::iterator it = m_testinfos.begin(), end=m_testinfos.end(); it != end; ++it )
        {
            // 実行
            if( !(*it)->Run() )
            {
                result = false;
                if( TestFlag::IsEnableFlag(TestFlag::FAIL_FAST) )
                {
                    for( ++it; it != end; ++it )
                    {
                        (*it)->Skip(true);
                    }
                    break;
                }
            }
        }
        m_elapsedmsec = sw.stop();
    }

    if( m_teardown != NULL )
    {
        m_teardown();
    }
    return result && !m_ad_hoc_testresult.Failed();
}

IUTEST_IPP_INLINE bool TestSuite::CheckSetUpSkipped()
{
    if(m_ad_hoc_testresult.Skipped() || m_ad_hoc_testresult.Failed())
    {
        for(iuTestInfos::iterator it = m_testinfos.begin(), end = m_testinfos.end(); it != end; ++it)
        {
            (*it)->skip();
        }
        return true;
    }
    return false;
}

IUTEST_IPP_INLINE void TestSuite::clear()
{
    m_ad_hoc_testresult.Clear();
    for( iuTestInfos::iterator it = m_testinfos.begin(), end=m_testinfos.end(); it != end; ++it )
    {
        (*it)->clear();
    }
}

IUTEST_IPP_INLINE bool TestSuite::filter(int total_shards, int shard_index, int* runnable_test_id)
{
    m_should_run_num = 0;
    m_disable_num = 0;
    for( ::std::vector<TestInfo*>::iterator it = m_registered_testinfos.begin()
        , end = m_registered_testinfos.end(); it != end; ++it )
    {
        if( m_disable )
        {
            // DISABLE の伝搬
            (*it)->m_disable = true;
        }
        if( (*it)->is_disabled_test() )
        {
            ++m_disable_num;
        }
        if( (*it)->filter(total_shards, shard_index, runnable_test_id) )
        {
            ++m_should_run_num;
        }
    }
    return should_run();
}

IUTEST_IPP_INLINE int TestSuite::reportable_test_count() const
{
    return detail::CountIfOverList(m_testinfos, &TestInfo::is_reportable);
}

IUTEST_IPP_INLINE int TestSuite::failed_test_count() const
{
    if( !should_run() )
    {
        return 0;
    }
    // if( m_ad_hoc_testresult.Failed() )
    // {
    //     return reportable_test_count();
    // }
    return detail::CountIf(m_testinfos, IsFailedTest);
}

IUTEST_IPP_INLINE int TestSuite::successful_test_count() const
{
    if( !should_run() )
    {
        return 0;
    }
    // if( m_ad_hoc_testresult.Failed() )
    // {
    //     return 0;
    // }
    return detail::CountIf(m_testinfos, IsSuccessfulTest);
}

IUTEST_IPP_INLINE int TestSuite::skipped_test_count() const
{
    return detail::CountIf(m_testinfos, IsSkippedTest);
}

IUTEST_IPP_INLINE int TestSuite::skip_test_count() const
{
    if( !should_run() )
    {
        return total_test_count();
    }
    return detail::CountIf(m_testinfos, IsSkipTest);
}

IUTEST_IPP_INLINE int TestSuite::reportable_skip_test_count() const
{
    if( !should_run() )
    {
        return reportable_test_count();
    }
    return detail::CountIf(m_testinfos, IsReportableSkipTest);
}

IUTEST_IPP_INLINE int TestSuite::test_run_skipped_count() const
{
    if( !should_run() )
    {
        return 0;
    }
    return detail::CountIf(m_testinfos, IsRunSkippedTest);
}

IUTEST_IPP_INLINE int TestSuite::reportable_test_run_skipped_count() const
{
    if( !should_run() )
    {
        return 0;
    }
    return detail::CountIf(m_testinfos, IsReportableRunSkippedTest);
}

IUTEST_IPP_INLINE int TestSuite::reportable_disabled_test_count() const
{
    return detail::CountIf(m_testinfos, IsReportableDisabledTest);
}

}   // end of namespace iutest

#endif // INCG_IRIS_IUTEST_SUITE_IPP_F57C9B7E_7CAA_4429_BE75_FCAAEED1B220_
