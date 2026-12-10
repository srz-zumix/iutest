//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        output_xml_tests.cpp
 * @brief       xml output tests
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2013-2021, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================

//======================================================================
// include
#include "iutest.hpp"

#if !defined(IUTEST_USE_GTEST) && IUTEST_HAS_STRINGSTREAM && IUTEST_HAS_ASSERTION_RETURN
#  define OUTPUT_XML_TEST   1
#else
#  define OUTPUT_XML_TEST   0
#endif

#if OUTPUT_XML_TEST

class FileIO IUTEST_CXX_FINAL : public ::iutest::StringStreamFile
{
public:
    static ::std::string s_io;

    virtual void Close() IUTEST_CXX_OVERRIDE
    {
        s_io = ss.str();
    }
};

::std::string FileIO::s_io;

IUTEST_FILESYSTEM_INSTANTIATE(FileIO);

#endif

IUTEST(Test, Fail)
{
    IUTEST_ASSERT_EQ(2, 3);
}

IUTEST(Fail, Test)
{
    IUTEST_ASSERT_EQ(2, 3);
}

IUTEST(Fail, TestEscape)
{
    IUTEST_ASSERT_EQ(2, 3) << "<>&";
}

#if OUTPUT_XML_TEST
IUTEST(XmlResults, Pass) { RecordProperty("result", "user-value"); }
IUTEST(XmlResults, Skip) { IUTEST_SKIP() << "reason <&\"'\nsecond line ]]>"; }
IUTEST(XmlResults, Fail) { IUTEST_ADD_FAILURE() << "failure"; }
IUTEST(XmlResults, FailThenSkip)
{
    IUTEST_ADD_FAILURE() << "failure before skip";
    IUTEST_SKIP() << "skip after failure";
}
IUTEST(XmlResults, DISABLED_Run) { IUTEST_SKIP() << "disabled but selected"; }
IUTEST(XmlResults, FilteredOut) { IUTEST_FAIL(); }

static ::std::string GetXmlTestCase(const ::std::string& name)
{
    const ::std::string& xml = FileIO::s_io;
    const size_t start = xml.find("<testcase name=\"" + name + "\"");
    if( start == ::std::string::npos ) return "";
    const size_t next = xml.find("<testcase ", start + 1);
    return xml.substr(start, next == ::std::string::npos ? next : next - start);
}

static void CheckXmlResults(bool run_disabled)
{
    ::iutest::IUTEST_FLAG(filter) = "XmlResults.*-XmlResults.FilteredOut";
    ::iutest::IUTEST_FLAG(also_run_disabled_tests) = run_disabled;
    IUTEST_TERMINATE_ON_FAILURE(IUTEST_RUN_ALL_TESTS() != 0);
    const ::std::string& xml = FileIO::s_io;
    const size_t suite = xml.find("XmlResults\" tests=\"5\" failures=\"2\" disabled=\"1\" ");
    IUTEST_TERMINATE_ON_FAILURE(suite != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(GetXmlTestCase("FilteredOut").empty());
    IUTEST_TERMINATE_ON_FAILURE(GetXmlTestCase("Fail").find("<failure ") != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(GetXmlTestCase("Skip").find("<failure ") == ::std::string::npos);
#if IUTEST_HAS_REPORT_SKIPPED
    IUTEST_TERMINATE_ON_FAILURE(xml.find(run_disabled ? "skipped=\"2\"" : "skipped=\"1\"", suite)
        < xml.find('>', suite));
    IUTEST_TERMINATE_ON_FAILURE(GetXmlTestCase("Pass").find("status=\"run\" result=\"completed\"") != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(GetXmlTestCase("Fail").find("status=\"run\" result=\"completed\"") != ::std::string::npos);
    const ::std::string skip = GetXmlTestCase("Skip");
    IUTEST_TERMINATE_ON_FAILURE(skip.find("status=\"run\" result=\"skipped\"") != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(skip.find("&#x0A;Skipped.  reason &lt;&amp;&quot;&apos;&#x0A;second line ]]&gt;\"")
        != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(skip.find("\nSkipped.  reason &lt;&amp;\"'\nsecond line ]]&gt;</skipped>")
        != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(GetXmlTestCase("Pass").find("<property name=\"result\" value=\"user-value\" />")
        != ::std::string::npos);
    const ::std::string mixed = GetXmlTestCase("FailThenSkip");
    IUTEST_TERMINATE_ON_FAILURE(mixed.find("status=\"run\" result=\"completed\"") != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(mixed.find("<skipped ") != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(mixed.find("<failure ") < mixed.find("<skipped "));
    const ::std::string disabled = GetXmlTestCase("DISABLED_Run");
    IUTEST_TERMINATE_ON_FAILURE(disabled.find(run_disabled ? "status=\"run\" result=\"skipped\""
        : "status=\"notrun\" result=\"suppressed\"") != ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE((disabled.find("<skipped ") != ::std::string::npos) == run_disabled);
#else
    IUTEST_TERMINATE_ON_FAILURE(xml.find("skipped=\"") == ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(xml.find("<skipped") == ::std::string::npos);
    IUTEST_TERMINATE_ON_FAILURE(GetXmlTestCase("Pass").find("result=\"user-value\"") != ::std::string::npos);
#endif
}

static void CheckFailFastXml()
{
    IUTEST_FLAG_SET(filter, "Fail.Test:Fail.TestEscape:XmlResults.Pass");
    IUTEST_FLAG_SET(fail_fast, true);
    IUTEST_TERMINATE_ON_FAILURE(IUTEST_RUN_ALL_TESTS() == 1);
    IUTEST_FLAG_SET(fail_fast, false);

    IUTEST_TERMINATE_ON_FAILURE(FileIO::s_io.find("Not Run") == ::std::string::npos);
    const char* skipped_tests[] = { "TestEscape", "Pass" };
    for( size_t i = 0; i < sizeof(skipped_tests) / sizeof(skipped_tests[0]); ++i )
    {
        const ::std::string testcase = GetXmlTestCase(skipped_tests[i]);
        IUTEST_TERMINATE_ON_FAILURE(testcase.find("status=\"run\"") != ::std::string::npos);
        IUTEST_TERMINATE_ON_FAILURE(testcase.find("<failure ") == ::std::string::npos);
#if IUTEST_HAS_REPORT_SKIPPED
        IUTEST_TERMINATE_ON_FAILURE(testcase.find("result=\"skipped\"") != ::std::string::npos);
        IUTEST_TERMINATE_ON_FAILURE(testcase.find("<skipped ") != ::std::string::npos);
#endif
    }
#if IUTEST_HAS_REPORT_SKIPPED
    IUTEST_TERMINATE_ON_FAILURE(FileIO::s_io.find("skipped=\"2\"") < FileIO::s_io.find('>', FileIO::s_io.find("<testsuites ")));
#endif
}
#endif

enum { kFooBarLine = __LINE__ + 1 };
IUTEST(Foo, Bar)
{
    IUTEST_ASSERT_EQ(3, 3);
}

class XmlPropertyFixture : public ::iuutil::backward::Test<XmlPropertyFixture>
{
public:
    static void SetUpTestSuite()
    {
        RecordProperty("suite key", "<&\"");
    }

    static void TearDownTestSuite()
    {
        RecordProperty("teardown", "done");
    }
};

IUTEST_F(XmlPropertyFixture, Test)
{
    RecordProperty("case_key", "case-value");
}

#if IUTEST_HAS_PACKAGE

IUTEST_PACKAGE(test)
{
    IUTEST(Foo, Bar)
    {
        IUTEST_ASSERT_EQ(3, 3);
    }
}

#endif

#ifdef UNICODE
int wmain(int argc, wchar_t* argv[])
#else
int main(int argc, char* argv[])
#endif
{
#if OUTPUT_XML_TEST
    ::iutest::IUTEST_FLAG(output) = "xml:test.xml";

    IUTEST_INIT(&argc, argv);

#if !defined(IUTEST_NO_RECORDPROPERTY_OUTSIDE_TESTMETHOD_LIFESPAN)
    ::iutest::Test::RecordProperty("root key", "<&\"");
#endif

    {
        ::iutest::IUTEST_FLAG(output) = "";
        ::iutest::IUTEST_FLAG(filter) = "-*Fail*:XmlResults.*";
        const int ret = IUTEST_RUN_ALL_TESTS();
        if( ret != 0 ) return 1;
        IUTEST_ASSERT_STRLNEQ(0, FileIO::s_io) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        FileIO::s_io.clear();
    }

    ::iutest::IUTEST_FLAG(output) = "xml:test.xml";
    CheckXmlResults(false);
    CheckXmlResults(true);
    ::iutest::IUTEST_FLAG(also_run_disabled_tests) = false;
    CheckFailFastXml();
    FileIO::s_io.clear();

    {
        ::iutest::IUTEST_FLAG(filter) = "-*Fail*:XmlResults.*";
        const int ret = IUTEST_RUN_ALL_TESTS();

        if( ret != 0 ) return 1;
        IUTEST_ASSERT_EQ( "test.xml"
            , (reinterpret_cast< ::iutest::DefaultXmlGeneratorListener*>(
                ::iutest::TestEnv::event_listeners().default_xml_generator()
            )->GetFilePath()) ) << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_EQ(::std::string::npos, FileIO::s_io.find("Fail")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_EQ(::std::string::npos, FileIO::s_io.find("NonTestSuiteFailure"))
            << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("Foo" )) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find(
            ::std::string("    <testcase name=\"Bar\" file=\"") + __FILE__ + "\" line=\""
            + ::iutest::detail::iu_to_string(kFooBarLine) + "\" "))
            << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_FALSE(::iutest::TestInfo::ValidateTestPropertyName("file"))
            << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_FALSE(::iutest::TestInfo::ValidateTestPropertyName("line"))
            << ::iutest::AssertionReturn<int>(1);
#if !defined(IUTEST_NO_RECORDPROPERTY_OUTSIDE_TESTMETHOD_LIFESPAN)
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find(
            "  <properties>\n    <property name=\"root key\" value=\"&lt;&amp;&quot;\" />\n  </properties>\n  <testsuite"))
            << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
#endif
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find(
            "XmlPropertyFixture\"")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find(
            "    <properties>\n      <property name=\"suite key\" value=\"&lt;&amp;&quot;\" />\n"
            "      <property name=\"teardown\" value=\"done\" />\n    </properties>\n"
            "    <testcase name=\"Test\"")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find(" case_key=\"case-value\""))
            << FileIO::s_io << ::iutest::AssertionReturn<int>(1);

        FileIO::s_io.clear();
    }

    ::iutest::IUTEST_FLAG(output) = "xml";
    {
        ::iutest::IUTEST_FLAG(filter) = "*Fail*";
        const int ret = IUTEST_RUN_ALL_TESTS();

        if( ret == 0 ) return 1;
        IUTEST_ASSERT_EQ( ::iutest::detail::kStrings::DefaultXmlReportFileName
            , (reinterpret_cast< ::iutest::DefaultXmlGeneratorListener*>(
                ::iutest::TestEnv::event_listeners().default_xml_generator()
            )->GetFilePath()) ) << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("Fail")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_EQ(::std::string::npos, FileIO::s_io.find("Foo" )) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);

        FileIO::s_io.clear();
    }

    ::iutest::IUTEST_FLAG(output) = "xml:./report";
    {
        ::iutest::IUTEST_FLAG(filter) = "*TestEscape*";
        const int ret = IUTEST_RUN_ALL_TESTS();

        if( ret == 0 ) return 1;
        IUTEST_ASSERT_EQ( "./report"
            , (reinterpret_cast< ::iutest::DefaultXmlGeneratorListener*>(
                ::iutest::TestEnv::event_listeners().default_xml_generator()
            )->GetFilePath()) ) << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("Fail")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_EQ(::std::string::npos, FileIO::s_io.find("Foo" )) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("&lt;")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("&gt;")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("&amp;")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);

        FileIO::s_io.clear();
    }

    ::iutest::IUTEST_FLAG(output) = "xml:";
    {
        ::iutest::IUTEST_FLAG(filter) = "*Fail*";
        const int ret = IUTEST_RUN_ALL_TESTS();

        if( ret == 0 ) return 1;
        IUTEST_ASSERT_EQ( ::iutest::detail::kStrings::DefaultXmlReportFileName
            , (reinterpret_cast< ::iutest::DefaultXmlGeneratorListener*>(
                ::iutest::TestEnv::event_listeners().default_xml_generator()
            )->GetFilePath()) ) << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("Fail")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_EQ(::std::string::npos, FileIO::s_io.find("Foo" )) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);

        FileIO::s_io.clear();
    }

    {
        ::iutest::IUTEST_FLAG(default_package_name) = "root";
        ::iutest::IUTEST_FLAG(filter) = NULL;
        const int ret = IUTEST_RUN_ALL_TESTS();

        if( ret == 0 ) return 1;
        IUTEST_ASSERT_EQ( ::iutest::detail::kStrings::DefaultXmlReportFileName
            , (reinterpret_cast< ::iutest::DefaultXmlGeneratorListener*>(
                ::iutest::TestEnv::event_listeners().default_xml_generator()
            )->GetFilePath()) ) << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("root.Test" )) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("root.Fail")) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("root.Foo" )) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
        IUTEST_ASSERT_EQ(::std::string::npos, FileIO::s_io.find("root.Bar" )) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
#if IUTEST_HAS_PACKAGE
        IUTEST_ASSERT_NE(::std::string::npos, FileIO::s_io.find("test.Foo" )) << FileIO::s_io << ::iutest::AssertionReturn<int>(1);
#endif

        FileIO::s_io.clear();
    }
    printf("*** Successful ***\n");
#else
    (void)argc;
    (void)argv;
    printf("*** OUTPUT_XML_TEST=0 ***\n");
#endif
    return 0;
}
