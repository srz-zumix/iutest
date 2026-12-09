//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        iutest_default_xml_generator.ipp
 * @brief       output xml event listener implementation
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2011-2025, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================
#ifndef INCG_IRIS_IUTEST_DEFAULT_XML_GENERATOR_IPP_791DCB98_05CC_49BA_8518_0EC9CA2B5450_
#define INCG_IRIS_IUTEST_DEFAULT_XML_GENERATOR_IPP_791DCB98_05CC_49BA_8518_0EC9CA2B5450_

//======================================================================
// include
#include "../internal/iutest_filepath.hpp"
#include "../listener/iutest_default_xml_generator.hpp"

namespace iutest
{

IUTEST_PRAGMA_CRT_SECURE_WARN_DISABLE_BEGIN()

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::SetFilePath(const ::std::string& path)
{
    m_output_path_format = path;
    m_output_is_directory = !path.empty() && (detail::iuFilePath(path).IsDirectory()
        || path.find('.') == ::std::string::npos);
    if( !m_output_is_directory )
    {
        m_output_path = path.empty() ? detail::kStrings::DefaultXmlReportFileName : path;
    }
}

IUTEST_IPP_INLINE ::std::string DefaultXmlGeneratorListener::MakeDirectoryReportPath(const ::std::string& directory)
{
    typedef detail::iuFilePath FilePath;
    FilePath base_name = FilePath::GetExecFilePath().RemoveDirectoryName();
#if defined(IUTEST_OS_WINDOWS) || defined(IUTEST_OS_CYGWIN)
    base_name = base_name.RemoveExtension("exe");
#endif
    if( base_name.IsEmpty() )
    {
        base_name = FilePath(detail::kStrings::DefaultXmlReportFileName).RemoveExtension("xml");
    }
    return FilePath::GenerateUniqueFileName(FilePath(directory), base_name, "xml").string();
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnTestIterationStart(const UnitTest& test, int iteration)
{
    if(!IsReportable(test))
    {
        return;
    }
    if( !m_output_path_format.empty() )
    {
        ::std::string path = m_output_path_format;
        ::std::string strIte = detail::iu_to_string(iteration);
        detail::StringReplace(path, "%d", 2, strIte.c_str());
        detail::StringReplace(path, "{I}", 3, strIte.c_str());
        if( path == m_output_path_format )
        {
            if( m_output_is_directory && m_fp != NULL )
            {
                return;
            }
            if( !m_output_is_directory )
            {
                m_output_path_format.clear();
            }
        }
        m_output_path = m_output_is_directory ? MakeDirectoryReportPath(path) : path;
        if( m_fp != NULL )
        {
            OnReportTest(m_fp, test);
            FileClose();
        }
    }
    if( m_fp == NULL )
    {
        FileOpen(m_output_path.c_str());
    }
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnTestProgramEnd(const UnitTest& test)
{
    if(!IsReportable(test))
    {
        return;
    }
    if( m_fp == NULL )
    {
        if( m_output_is_directory && m_output_path.empty() )
        {
            m_output_path = MakeDirectoryReportPath(m_output_path_format);
        }
        FileOpen(m_output_path.c_str());
        if( m_fp == NULL )
        {
            return;
        }
    }
    OnReportTest(m_fp, test);
    FileClose();
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnListup(int total_test_num, const ::std::vector<TestSuite*>& tests)
{
    if( !FileOpen(m_output_path.c_str()) )
    {
        return;
    }
    m_fp->Printf("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    m_fp->Printf("<testsuites tests=\"%d\" name=\"AllTests\">\n", total_test_num);
    for( ::std::vector<TestSuite*>::const_iterator it = tests.begin(), end=tests.end(); it != end; ++it )
    {
        if( (*it)->reportable_test_count() == 0 ) continue;
        m_fp->Printf("  <testsuite name=\"%s\" tests=\"%d\">\n"
            , EscapeXmlAttribute((*it)->testsuite_name_with_default_package_name()).c_str()
            , (*it)->reportable_test_count());

        for( int i = 0; i < (*it)->total_test_count(); ++i )
        {
            const TestInfo* testinfo = (*it)->GetTestInfo(i);
            if( !testinfo->is_reportable() ) continue;
            std::string value_param, type_param;
            if ( testinfo->value_param() != NULL )
            {
                value_param = " value_param=\"" + EscapeXmlAttribute(testinfo->value_param()) + "\"";
            }
            if ( testinfo->type_param() != NULL )
            {
                type_param = " type_param=\"" + EscapeXmlAttribute(testinfo->type_param()) + "\"";
            }
            m_fp->Printf("    <testcase name=\"%s\"%s%s file=\"%s\" line=\"%d\" />\n"
                , EscapeXmlAttribute(testinfo->name()).c_str()
                , value_param.c_str()
                , type_param.c_str()
                , EscapeXmlAttribute(testinfo->file()).c_str()
                , testinfo->line());
        }

        m_fp->Printf("  </testsuite>\n");
    }
    m_fp->Printf("</testsuites>\n");
    FileClose();
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnReportTest(IFile* file, const UnitTest& test)
{
    file->Printf("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    file->Printf("<testsuites tests=\"%d\" failures=\"%d\" disabled=\"%d\" "
        , test.reportable_test_count()
        , test.failed_test_count()
        , test.reportable_disabled_test_count()
        );
#if IUTEST_HAS_REPORT_SKIPPED
    int skipped = 0;
    for( int i=0, count=test.total_test_suite_count(); i < count; ++i )
    {
        skipped += CountSkippedTests(*test.GetTestSuite(i));
    }
    file->Printf("skipped=\"%d\" ", skipped);
#endif
    file->Printf("errors=\"0\" time=\"%s\" timestamp=\"%s\" "
        , detail::FormatTimeInMillisecAsSecond(test.elapsed_time()).c_str()
        , detail::FormatTimeInMillisecAsIso8601(test.start_timestamp()).c_str()
        );
    if( TestFlag::IsEnableFlag(TestFlag::SHUFFLE_TESTS) )
    {
        file->Printf("random_seed=\"%u\" ", test.random_seed());
    }
    file->Printf("name=\"AllTests\"");
    file->Printf(">\n");

    OnReportTestPropertyElements(file, *test.ad_hoc_test_result(), UnitTest::ValidateTestPropertyName, "  ");

    for( int i=0, count=test.total_test_suite_count(); i < count; ++i )
    {
        OnReportTestSuite(file, *test.GetTestSuite(i));
    }
    if( test.ad_hoc_test_result()->Failed() )
    {
        OnReportNonTestSuiteFailure(file, test);
    }
    file->Printf("</testsuites>\n");
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnReportNonTestSuiteFailure(IFile* file, const UnitTest& test)
{
    const TestResult& result = *test.ad_hoc_test_result();
    file->Printf("  <testsuite name=\"NonTestSuiteFailure\" tests=\"1\" failures=\"1\" "
        "disabled=\"0\" skipped=\"0\" errors=\"0\" time=\"%s\" timestamp=\"%s\">\n"
        , detail::FormatTimeInMillisecAsSecond(result.elapsed_time()).c_str()
        , detail::FormatTimeInMillisecAsIso8601(test.start_timestamp()).c_str());
    file->Printf("    <testcase name=\"\" status=\"run\" result=\"completed\" classname=\"\" "
        "time=\"%s\" timestamp=\"%s\">\n"
        , detail::FormatTimeInMillisecAsSecond(result.elapsed_time()).c_str()
        , detail::FormatTimeInMillisecAsIso8601(test.start_timestamp()).c_str());
    for( int i=0, count=result.total_part_count(); i < count; ++i )
    {
        const TestPartResult& part = result.GetTestPartResult(i);
        if( !part.failed() )
        {
            continue;
        }
        file->Printf("      <failure ");
        OutputXmlAttribute(file, "message", EscapeXmlAttribute(part.summary()).c_str());
        file->Printf("type=\"\">");
        ::std::string message = detail::FormatCompilerIndependentFileLocation(part.file_name(), part.line_number());
        message += "\n";
        message += detail::MultiByteStringToUTF8(part.summary());
        OutputXmlCDataSection(file, message.c_str());
        file->Printf("\n      </failure>\n");
    }
    file->Printf("    </testcase>\n");
    file->Printf("  </testsuite>\n");
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnReportTestSuite(IFile* file, const TestSuite& test_suite)
{
    if( test_suite.reportable_test_count() <= 0 )
    {
        return;
    }

    file->Printf("  <testsuite ");
    OutputXmlAttribute(file, "name"
        , EscapeXmlAttribute(test_suite.testsuite_name_with_default_package_name()).c_str());
    file->Printf("tests=\"%d\" failures=\"%d\" disabled=\"%d\" "
        , test_suite.reportable_test_count()
        , test_suite.failed_test_count()
        , test_suite.reportable_disabled_test_count()
        );
#if IUTEST_HAS_REPORT_SKIPPED
    file->Printf("skipped=\"%d\" ", CountSkippedTests(test_suite));
#endif
    file->Printf("errors=\"0\" time=\"%s\" timestamp=\"%s\""
        , detail::FormatTimeInMillisecAsSecond(test_suite.elapsed_time()).c_str()
        , detail::FormatTimeInMillisecAsIso8601(test_suite.start_timestamp()).c_str()
        );

    file->Printf(">\n");

    OnReportTestPropertyElements(file, *test_suite.ad_hoc_test_result()
        , TestSuite::ValidateTestPropertyName, "    ");

    for( int i=0, count=test_suite.total_test_count(); i < count; ++i )
    {
        OnReportTestInfo(file, *test_suite.GetTestInfo(i));
    }
    file->Printf("  </testsuite>\n");
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnReportTestInfo(IFile* file, const TestInfo& test_info)
{
    if( !test_info.is_reportable() )
    {
        return;
    }

    file->Printf("    <testcase ");
    OutputXmlAttribute(file, "name", EscapeXmlAttribute(test_info.name()).c_str() );
    OutputXmlAttribute(file, "file", EscapeXmlAttribute(test_info.file()).c_str());
    file->Printf("line=\"%d\" ", test_info.line());

    {
        const char* type_param = test_info.type_param();
        if( type_param != NULL )
        {
            OutputXmlAttribute(file, "type_param"
                , EscapeXmlAttribute(type_param).c_str() );
        }
    }
    {
        const char* value_param = test_info.value_param();
        if( value_param != NULL )
        {
            OutputXmlAttribute(file, "value_param"
                , EscapeXmlAttribute(value_param).c_str() );
        }
    }

    const TestResult& result = *test_info.result();
#if IUTEST_HAS_REPORT_SKIPPED
    const bool skipped = test_info.should_run() && result.Skipped();
    // The runner can record a skip without starting the testcase.
    const bool ran = test_info.is_ran() || skipped;
#else
    const bool ran = test_info.is_ran();
#endif
    file->Printf("status=\"%s\" ", ran ? "run" : "notrun");
#if IUTEST_HAS_REPORT_SKIPPED
    file->Printf("result=\"%s\" ", skipped ? "skipped" : (ran ? "completed" : "suppressed"));
#endif
    file->Printf("time=\"%s\" "
        , detail::FormatTimeInMillisecAsSecond(test_info.elapsed_time()).c_str()
        );
    OutputXmlAttribute(file, "classname"
        , EscapeXmlAttribute(test_info.testsuite_name_with_default_package_name()).c_str());

    const TestProperty* result_property = OnReportTestProperty(file, result);
    bool has_children = false;
    for( int i=0, count=result.total_part_count(); i < count; ++i )
    {
        const TestPartResult& part = result.GetTestPartResult(i);
#if IUTEST_HAS_REPORT_SKIPPED
        if( part.skipped() || part.assume_failed() )
        {
            if( !has_children ) file->Printf(">\n");
            has_children = true;
            OnReportTestSkipped(file, part);
            continue;
        }
#endif
        if( part.failed() )
        {
            if( !has_children ) file->Printf(">\n");
            has_children = true;
            file->Printf("      <failure ");
            OutputXmlAttribute(file, "message", EscapeXmlAttribute(part.summary()).c_str());
            file->Printf("type=\"\">");
            ::std::string message = detail::FormatCompilerIndependentFileLocation(part.file_name(), part.line_number());
            message += "\n";
            message += detail::MultiByteStringToUTF8(part.summary());
            OutputXmlCDataSection(file, message.c_str());
            file->Printf("\n      </failure>\n");
        }
    }
    if( test_info.should_run() && !ran && !test_info.is_skipped() )
    {
        if( !has_children ) file->Printf(">\n");
        has_children = true;
        file->Printf("      <failure message=\"Not Run\" type=\"\">");
        OutputXmlCDataSection(file, "Not Run");
        file->Printf("\n      </failure>\n");
    }
    if( result_property != NULL )
    {
        if( !has_children ) file->Printf(">\n");
        has_children = true;
        file->Printf("      <properties>\n        <property name=\"result\" value=\"%s\" />\n      </properties>\n"
            , EscapeXmlAttribute(result_property->value()).c_str());
    }
    if( has_children )
    {
        file->Printf("    </testcase>\n");
    }
    else
    {
        file->Printf(" />\n");
    }
}

#if IUTEST_HAS_REPORT_SKIPPED
IUTEST_IPP_INLINE int DefaultXmlGeneratorListener::CountSkippedTests(const TestSuite& test_suite)
{
    int skipped = 0;
    for( int i=0, count=test_suite.total_test_count(); i < count; ++i )
    {
        const TestInfo& info = *test_suite.GetTestInfo(i);
        if( info.is_reportable() && info.should_run() && info.result()->Skipped() )
        {
            ++skipped;
        }
    }
    return skipped;
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnReportTestSkipped(IFile* file, const TestPartResult& part)
{
    const ::std::string location = detail::FormatCompilerIndependentFileLocation(part.file_name(), part.line_number()) + "\n";
    file->Printf("      <skipped message=\"%s\">%s</skipped>\n"
        , EscapeXmlAttribute(location + part.summary()).c_str()
        , EscapeXmlText((location + part.message()).c_str()).c_str());
}
#endif

IUTEST_IPP_INLINE const TestProperty* DefaultXmlGeneratorListener::OnReportTestProperty(IFile* file, const TestResult& test_result)
{
    const TestProperty* result_property = NULL;
    for( int i=0, count=test_result.test_property_count(); i < count; ++i )
    {
        const TestProperty& prop = test_result.GetTestProperty(i);
#if IUTEST_HAS_REPORT_SKIPPED
        // Preserve a user property named "result" without duplicating the testcase attribute.
        if( strcmp(prop.key(), "result") == 0 )
        {
            result_property = &prop;
            continue;
        }
#endif
        if( TestInfo::ValidateTestPropertyName(prop.key()) )
        {
            file->Printf(" %s=\"%s\""
                , EscapeXmlAttribute(prop.key()).c_str()
                , EscapeXmlAttribute(prop.value()).c_str()
                );
        }
    }
    return result_property;
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OnReportTestPropertyElements(IFile* file
    , const TestResult& test_result, bool (*pfnValidate)(const ::std::string&), const char* indent)
{
    if( test_result.test_property_count() == 0 )
    {
        return;
    }
    file->Printf("%s<properties>\n", indent);
    for( int i=0, count=test_result.test_property_count(); i < count; ++i )
    {
        const TestProperty& prop = test_result.GetTestProperty(i);
        if( (*pfnValidate)(prop.key()) )
        {
            file->Printf("%s  <property name=\"%s\" value=\"%s\" />\n"
                , indent
                , EscapeXmlAttribute(prop.key()).c_str()
                , EscapeXmlAttribute(prop.value()).c_str());
        }
    }
    file->Printf("%s</properties>\n", indent);
}

IUTEST_IPP_INLINE bool DefaultXmlGeneratorListener::FileOpen(const char* path)
{
    m_fp = detail::IFileSystem::New();
    if( m_fp == NULL )
    {
        return false;
    }

    if( !m_fp->Open(path, IFile::OpenWrite) )
    {
        fprintf(stderr, "Unable to open file \"%s\".\n", m_output_path.c_str());
        fflush(stderr);
        detail::IFileSystem::Free(m_fp);
        m_fp = NULL;
        return false;
    }
    return true;
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::FileClose()
{
    if( m_fp == NULL )
    {
        return;
    }
    m_fp->Close();
    detail::IFileSystem::Free(m_fp);
    m_fp = NULL;
}

IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OutputXmlCDataSection(IFile* file, const char* data)
{
    file->Printf("<![CDATA[");
    file->Write(data, strlen(data), 1);
    file->Printf("]]>");
}
IUTEST_IPP_INLINE void DefaultXmlGeneratorListener::OutputXmlAttribute(IFile* file, const char* name, const char* value)
{
    file->Printf("%s=\"", name);
    file->Write(value, strlen(value), 1 );
    file->Printf("\" ");
}

IUTEST_PRAGMA_CONSTEXPR_CALLED_AT_RUNTIME_WARN_DISABLE_BEGIN()

IUTEST_IPP_INLINE ::std::string DefaultXmlGeneratorListener::EscapeXml(const char* str, bool is_attribute)
{
    ::std::string msg;
    if( str != NULL )
    {
        for( const char* src = str; *src; ++src )
        {
            const char s = *src;
            switch(s)
            {
            case '<':
                msg += "&lt;";
                break;
            case '>':
                msg += "&gt;";
                break;
            case '&':
                msg += "&amp;";
                break;
            case '\'':
                msg += is_attribute ? "&apos;" : "\'";
                break;
            case '\"':
                msg += is_attribute ? "&quot;" : "\"";
                break;
            default:
                {
#if !defined(IUTEST_OS_WINDOWS_MOBILE)
                    wchar_t wc = 0;
                    const int len = detail::iu_mbtowc(&wc, src, static_cast<size_t>(IU_MB_CUR_MAX));
                    if( len > 1 )
                    {
                        msg += detail::AnyStringToUTF8(&wc, 1);
                        src += len-1;
                    }
                    else if( IsValidXmlCharacter(s) )
#else
                    if( IsValidXmlCharacter(s) )
#endif
                    {
                        if( is_attribute && IsWhitespace(s) )
                        {
                            char tmp[8];
                            detail::iu_snprintf(tmp, sizeof(tmp), "&#x%02X;", static_cast<unsigned int>(s));
                            msg += tmp;
                        }
                        else
                        {
                            msg += s;
                        }
                    }
                }
                break;
            }
        }
    }
    return msg;
}

IUTEST_PRAGMA_CONSTEXPR_CALLED_AT_RUNTIME_WARN_DISABLE_END()

IUTEST_PRAGMA_CRT_SECURE_WARN_DISABLE_END()

}   // end of namespace iutest

#endif // INCG_IRIS_IUTEST_DEFAULT_XML_GENERATOR_IPP_791DCB98_05CC_49BA_8518_0EC9CA2B5450_
