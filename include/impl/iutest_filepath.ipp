//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        iutest_filepath.ipp
 * @brief       iris unit test ファイルパスクラス ファイル
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2012-2018, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================
#ifndef INCG_IRIS_IUTEST_FILEPATH_IPP_D69E7545_BF8A_4EDC_9493_9105C69F9378_
#define INCG_IRIS_IUTEST_FILEPATH_IPP_D69E7545_BF8A_4EDC_9493_9105C69F9378_

//======================================================================
// include
#include "../internal/iutest_filepath.hpp"
#include "../internal/iutest_string.hpp"

#include <vector>

#if defined(IUTEST_OS_WINDOWS) && !defined(IUTEST_OS_WINDOWS_MOBILE)
#  include <direct.h>
#elif defined(IUTEST_OS_CYGWIN)
#  include <fstream>
#elif defined(IUTEST_OS_FREEBSD) || defined(IUTEST_OS_DRAGONFLY) || defined(IUTEST_OS_GNU_KFREEBSD)
#  include <sys/sysctl.h>
#elif defined(IUTEST_OS_MAC) || defined(IUTEST_OS_IOS)
#  include <mach-o/dyld.h>
#elif defined(IUTEST_OS_HAIKU)
#  include <image.h>
#elif defined(IUTEST_OS_OS2)
#  ifndef INCL_DOSPROCESS
#    define INCL_DOSPROCESS
#  endif
#  ifndef INCL_DOSMODULEMGR
#    define INCL_DOSMODULEMGR
#  endif
#  include <os2.h>
#endif


namespace iutest {
namespace detail
{

IUTEST_IPP_INLINE bool iuFilePath::IsDirectory() const
{
    if( m_path.empty() )
    {
        return false;
    }
    const char last = *m_path.rbegin();
    return (IsPathSeparator(last) || last == '.');
}

IUTEST_IPP_INLINE bool iuFilePath::IsRootDirectory() const
{
#if defined(IUTEST_OS_OS2)
    if( length() == 1 && IsPathSeparator(m_path[0]) )
    {
        return true;
    }
#endif
#if defined(IUTEST_OS_WINDOWS) || defined(IUTEST_OS_OS2)
    if( length() != 3 )
    {
        return false;
    }
#else
    if( length() != 1 )
    {
        return false;
    }
#endif
    return IsAbsolutePath();
}

IUTEST_IPP_INLINE bool iuFilePath::IsAbsolutePath() const
{
#if defined(IUTEST_OS_OS2)
    if( !m_path.empty() && IsPathSeparator(m_path[0]) )
    {
        return true;
    }
#endif
#if IUTEST_USE_CXX_FILESYSTEM
    return path().is_absolute();
#else
#if defined(IUTEST_OS_WINDOWS) || defined(IUTEST_OS_OS2)
    if( length() < 3 )
    {
        return false;
    }
    const char* name = m_path.c_str();

    const int drive = toupper(static_cast<unsigned char>(name[0]));
    if( !(drive >= 'A' && drive <= 'Z') )
    {
        return false;
    }
    return (name[1] == ':' && IsPathSeparator(name[2]));
#else
    return !m_path.empty() && IsPathSeparator(m_path[0]);
#endif
#endif
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::RemoveTrailingPathSeparator() const
{
    const ::std::string& path = m_path;
    ::std::string::const_reverse_iterator it = path.rbegin();
    while(it != path.rend() && IsPathSeparator(*it))
    {
        ++it;
    }
    return iuFilePath(path.substr(0, ::std::distance(it, path.rend())));
}

IUTEST_IPP_INLINE ::std::string iuFilePath::GetExtension() const
{
    const char* const path = m_path.c_str();
    const char* const ext = strrchr(path, '.');
    if(ext == NULL)
    {
        return "";
    }
    return ext;
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::RemoveExtension(const char* extension) const
{
    const char* const path = m_path.c_str();
    const char* const ext = strrchr(path, '.');
    if( ext == NULL )
    {
        return *this;
    }
    if( extension != NULL && !IsStringCaseEqual(ext + 1, extension) )
    {
        return *this;
    }
    const size_t length = ext - path;
    return iuFilePath(::std::string(path, length));
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::RemoveDirectoryName() const
{
    const char* const sep = detail::FindLastPathSeparator(m_path.c_str(), m_path.length());
    return sep != NULL ? iuFilePath(sep+1) : *this;
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::RemoveFileName() const
{
    const char* path = m_path.c_str();
    size_t pos = detail::FindLastPathSeparatorPosition(path, m_path.length());
    if( pos == ::std::string::npos )
    {
        return GetRelativeCurrentDir();
    }
    const size_t length = pos + 1;
    return iuFilePath(::std::string(path, length));
}

IUTEST_IPP_INLINE bool iuFilePath::CreateFolder() const
{
#if IUTEST_USE_CXX_FILESYSTEM
    return ::std::filesystem::create_directory(path());
#else
#if IUTEST_HAS_FILE_STAT

#if   defined(IUTEST_OS_WINDOWS_MOBILE)
#elif defined(IUTEST_OS_WINDOWS) && !defined(IUTEST_OS_WINDOWS_WINE)
    if( _mkdir(m_path.c_str()) == 0 )
    {
        return true;
    }
#else
    if( mkdir(m_path.c_str(), 0777) == 0 )
    {
        return true;
    }
#endif

#endif
    return DirectoryExists();
#endif
}

IUTEST_IPP_INLINE bool iuFilePath::CreateDirectoriesRecursively() const
{
#if IUTEST_USE_CXX_FILESYSTEM
    return ::std::filesystem::create_directories(path());
#else
    if( !IsDirectory() )
    {
        return false;
    }

    if( length() == 0 || DirectoryExists() )
    {
        return true;
    }

    const iuFilePath parent = RemoveTrailingPathSeparator().RemoveFileName();
    if( !parent.CreateDirectoriesRecursively() )
    {
        return false;
    }
    return CreateFolder();
#endif
}

IUTEST_IPP_INLINE bool iuFilePath::FileOrDirectoryExists() const
{
#if IUTEST_USE_CXX_FILESYSTEM
    return ::std::filesystem::exists(path());
#else
#if IUTEST_HAS_FILE_STAT
    posix::StatStruct file_stat;
    return posix::Stat(m_path.c_str(), &file_stat) == 0;
#else
    return false;
#endif
#endif
}

IUTEST_IPP_INLINE bool iuFilePath::DirectoryExists() const
{
#if IUTEST_USE_CXX_FILESYSTEM
    return ::std::filesystem::is_directory(status());
#else
#if IUTEST_HAS_FILE_STAT

#if defined(IUTEST_OS_WINDOWS) || defined(IUTEST_OS_OS2)
    const iuFilePath& path = IsRootDirectory() ? *this : RemoveTrailingPathSeparator();
#else
    const iuFilePath& path = *this;
#endif
    posix::StatStruct file_stat;
    if( posix::Stat(path.m_path.c_str(), &file_stat) == 0 )
    {
        return posix::IsDir(file_stat);
    }

#endif
    return false;
#endif
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::GetCurrentDir()
{
    return iuFilePath(internal::posix::GetCWD());
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::GetRelativeCurrentDir()
{
    ::std::string dir(".");
    dir += GetPathSeparator();
    return iuFilePath(dir);
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::GetExecFilePath()
{
#if   defined(IUTEST_OS_WINDOWS)
    char path[IUTEST_MAX_PATH];
    const DWORD length = ::GetModuleFileNameA(NULL, path, sizeof(path));
    if( length == 0 || length >= sizeof(path) )
    {
        return iuFilePath();
    }
    return iuFilePath(path);
#elif defined(IUTEST_OS_CYGWIN)
    // Cygwin exposes the same path as /proc/self/exe in a readable file.
    // Unlike readlink, reading it does not require POSIX feature macros.
    ::std::ifstream file("/proc/self/exename", ::std::ios::binary);
    ::std::string path;
    return ::std::getline(file, path, '\0') ? iuFilePath(path) : iuFilePath();
#elif defined(IUTEST_OS_SOLARIS)
    return iuFilePath(getexecname());
#elif defined(KERN_PROC_PATHNAME) && \
    (defined(IUTEST_OS_FREEBSD) || defined(IUTEST_OS_DRAGONFLY) || defined(IUTEST_OS_GNU_KFREEBSD))
    int exe_path_mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, getpid() };
    char buf[IUTEST_MAX_PATH];
    size_t length = sizeof(buf);
    if( sysctl(exe_path_mib, 4, buf, &length, NULL, 0) != 0 )
    {
        return iuFilePath();
    }
    return iuFilePath(buf);
#elif defined(IUTEST_OS_HAIKU)
    int32 cookie = 0;
    image_info info;
    while( get_next_image_info(0, &cookie, &info) == B_OK )
    {
        if( info.type == B_APP_IMAGE )
        {
            return iuFilePath(info.name);
        }
    }
    return iuFilePath();
#elif defined(IUTEST_OS_OS2)
    PTIB thread;
    PPIB process;
    char buf[IUTEST_MAX_PATH];
    if( DosGetInfoBlocks(&thread, &process) != 0
        || DosQueryModuleName(process->pib_hmte, sizeof(buf), buf) != 0 )
    {
        return iuFilePath();
    }
    return iuFilePath(buf);
#elif defined(IUTEST_OS_MAC) || defined(IUTEST_OS_IOS)
    char buf[IUTEST_MAX_PATH];
    uint32_t length = sizeof(buf);
    return ::_NSGetExecutablePath(buf, &length) == 0 ? iuFilePath(buf) : iuFilePath();
#elif defined(IUTEST_OS_LINUX) && IUTEST_HAS_HDR_UNISTD
#if (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200112L) \
    || (defined(_XOPEN_SOURCE) && _XOPEN_SOURCE >= 500) \
    || (defined(__BSD_VISIBLE) && __BSD_VISIBLE) \
    || (defined(__POSIX_VISIBLE) && __POSIX_VISIBLE >= 200112) \
    || (defined(__XSI_VISIBLE) && __XSI_VISIBLE >= 4)
    ::std::vector<char> buf(1024);
    for( ;; )
    {
        const ssize_t len = ::readlink("/proc/self/exe", &buf[0], buf.size());
        if( len < 0 )
        {
            return iuFilePath();
        }
        if( static_cast<size_t>(len) < buf.size() )
        {
            return iuFilePath(::std::string(&buf[0], static_cast<size_t>(len)));
        }
        buf.resize(buf.size() * 2);
    }
#else
    return iuFilePath();
#endif
#else
    return iuFilePath();
#endif
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::ConcatPaths(const iuFilePath& directory, const iuFilePath& relative_path)
{
    if( directory.IsEmpty() )
    {
        return relative_path;
    }
    ::std::string path = directory.RemoveTrailingPathSeparator().m_path;
    path += GetPathSeparator();
    path += relative_path.m_path;
    return iuFilePath(path);
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::MakeFileName(const iuFilePath& directory, const iuFilePath& base_name,
    int number, const char* extension)
{
    ::std::string name = base_name.m_path;
    if( number != 0 )
    {
        name += '_';
        name += iu_to_string(number);
    }
    name += '.';
    name += extension;
    return ConcatPaths(directory, iuFilePath(name));
}

IUTEST_IPP_INLINE iuFilePath iuFilePath::GenerateUniqueFileName(const iuFilePath& directory, const iuFilePath& base_name,
    const char* extension)
{
    int number = 0;
    iuFilePath candidate;
    do
    {
        candidate = MakeFileName(directory, base_name, number++, extension);
    } while( candidate.FileOrDirectoryExists() );
    return candidate;
}

IUTEST_IPP_INLINE void iuFilePath::Normalize()
{
    const char* src = m_path.c_str();
    char* const dst_top = new char [length()+1];
    char* dst = dst_top;

#if defined(IUTEST_OS_WINDOWS) || defined(IUTEST_OS_OS2)
    // Keep the leading pair of separators in UNC paths.
    if( length() > 2 && IsPathSeparator(src[0]) && IsPathSeparator(src[1]) && !IsPathSeparator(src[2]) )
    {
        *dst++ = GetPathSeparator();
        ++src;
    }
#endif

    while(*src != '\0')
    {
        *dst = *src;
        if( !IsPathSeparator(*src) )
        {
            ++src;
        }
        else
        {
            if( IsAltPathSeparator(*src) )
            {
                *dst = GetPathSeparator();
            }
            ++src;
            while( IsPathSeparator(*src) )
            {
                ++src;
            }
        }
        ++dst;
    }
    *dst = '\0';
    m_path = dst_top;
    delete [] dst_top;
}

#if IUTEST_HAS_SRCDIR || IUTEST_HAS_TEMPDIR

/**
 * @brief   環境変数からディレクトリパスを取得する
 * @details name1, name2 の順に環境変数を参照し、空でない値が設定されていればそれを使用します。
 *          どちらの環境変数も設定されていない場合は fallback を使用します。
 *          戻り値の末尾にはパス区切り文字が付与されます。
*/
IUTEST_IPP_INLINE ::std::string GetDirFromEnv(const char* name1, const char* name2
    , const ::std::string& fallback, char separator)
{
    ::std::string var;
    if( (name1 != NULL && GetEnvironmentVariable(name1, var) && !var.empty())
      || (name2 != NULL && GetEnvironmentVariable(name2, var) && !var.empty()) )
    {
        if( !IsPathSeparator(*var.rbegin()) )
        {
            var += separator;
        }
        return var;
    }
    return fallback;
}

#endif

}   // end of namespace detail

#if IUTEST_HAS_TEMPDIR

IUTEST_IPP_INLINE ::std::string TempDir()
{
#if defined(IUTEST_CUSTOM_TEMPDIR_FUNCTION_)
    return IUTEST_CUSTOM_TEMPDIR_FUNCTION_();
#elif defined(__WANDBOX__)
#if defined(IUTEST_OS_WINDOWS) && !defined(IUTEST_OS_WINDOWS_MOBILE)
    return "\\temp\\";
#else
    return "/tmp/";
#endif
#elif defined(IUTEST_OS_WINDOWS) && !defined(IUTEST_OS_WINDOWS_MOBILE)
    return detail::GetDirFromEnv("TEST_TMPDIR", "TEMP", "\\temp\\", '\\');
#else
    return detail::GetDirFromEnv("TEST_TMPDIR", "TMPDIR", "/tmp/", '/');
#endif
}

#endif

#if IUTEST_HAS_SRCDIR

IUTEST_IPP_INLINE ::std::string SrcDir()
{
#if defined(IUTEST_CUSTOM_SRCDIR_FUNCTION_)
    return IUTEST_CUSTOM_SRCDIR_FUNCTION_();
#else
    const char separator = detail::GetPathSeparator();
    ::std::string curdir = detail::iuFilePath::GetCurrentDir().string();
    if( curdir.empty() || *curdir.rbegin() != separator )
    {
        curdir += separator;
    }
#if defined(__WANDBOX__)
    return curdir;
#else
    return detail::GetDirFromEnv("TEST_SRCDIR", NULL, curdir, separator);
#endif
#endif
}

#endif

}   // end of namespace iutest

#endif // INCG_IRIS_IUTEST_FILEPATH_IPP_D69E7545_BF8A_4EDC_9493_9105C69F9378_
