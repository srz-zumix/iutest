//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        platform_tests.cpp
 * @brief       iutest platform detection tests
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2026, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================

#include "gtest/iutest_switch.hpp"
#include "main.cpp"

IUTEST(Platform, Detection)
{
#if defined(__OS2__)
    IUTEST_EXPECT_EQ(1, IUTEST_OS_OS2);
    IUTEST_EXPECT_STREQ("OS/2", IUTEST_PLATFORM);
#  if !defined(IUTEST_USE_GTEST) || defined(GTEST_OS_OS2)
    IUTEST_EXPECT_EQ(1, GTEST_OS_OS2);
#  endif
#elif defined(__DragonFly__)
    IUTEST_EXPECT_EQ(1, IUTEST_OS_DRAGONFLY);
    IUTEST_EXPECT_STREQ("DragonFly BSD", IUTEST_PLATFORM);
#  if !defined(IUTEST_USE_GTEST) || defined(GTEST_OS_DRAGONFLY)
    IUTEST_EXPECT_EQ(1, GTEST_OS_DRAGONFLY);
#  endif
#elif defined(__FreeBSD__) || (defined(__GLIBC__) && defined(__FreeBSD_kernel__))
#  if defined(__FreeBSD__)
    IUTEST_EXPECT_EQ(1, IUTEST_OS_FREEBSD);
    IUTEST_EXPECT_STREQ("FreeBSD", IUTEST_PLATFORM);
#    if defined(IUTEST_OS_GNU_KFREEBSD) || defined(GTEST_OS_GNU_KFREEBSD)
#      error FreeBSD must not be classified as GNU/kFreeBSD
#    endif
#  else
    IUTEST_EXPECT_EQ(1, IUTEST_OS_GNU_KFREEBSD);
    IUTEST_EXPECT_STREQ("GNU/kFreeBSD", IUTEST_PLATFORM);
#    if !defined(IUTEST_USE_GTEST) || defined(GTEST_OS_GNU_KFREEBSD)
    IUTEST_EXPECT_EQ(1, GTEST_OS_GNU_KFREEBSD);
#    endif
#    if defined(IUTEST_OS_FREEBSD) || defined(GTEST_OS_FREEBSD) || defined(IUTEST_OS_LINUX) || defined(GTEST_OS_LINUX)
#      error GNU/kFreeBSD must not be classified as FreeBSD or Linux
#    endif
#  endif
#elif defined(__HAIKU__)
    IUTEST_EXPECT_EQ(1, IUTEST_OS_HAIKU);
    IUTEST_EXPECT_STREQ("Haiku", IUTEST_PLATFORM);
#  if !defined(IUTEST_USE_GTEST) || defined(GTEST_OS_HAIKU)
    IUTEST_EXPECT_EQ(1, GTEST_OS_HAIKU);
#  endif
#elif defined(__linux__)
#  if defined(IUTEST_OS_GNU_KFREEBSD) || defined(GTEST_OS_GNU_KFREEBSD)
#    error Linux must not be classified as GNU/kFreeBSD
#  endif
    IUTEST_EXPECT_EQ(1, IUTEST_OS_LINUX);
#endif
}

// Re-run only the detector on a glibc Linux host, after all system includes.
// This checks the routing of OS macros, not platform APIs or their ABI.
#if defined(IUTEST_OS_LINUX) && !defined(IUTEST_OS_LINUX_ANDROID) && defined(__GLIBC__)
#undef IUTEST_OS_LINUX
#undef IUTEST_PLATFORM
#if defined(INCG_IRIS_IUTEST_PLATFORM_HPP_38809F61_271D_4B85_A51E_211004A99F5A_)
#undef INCG_IRIS_IUTEST_PLATFORM_HPP_38809F61_271D_4B85_A51E_211004A99F5A_
#endif
#define __FreeBSD_kernel__ 1
#include "../include/internal/iutest_platform.hpp"
#if !defined(IUTEST_OS_GNU_KFREEBSD) || defined(IUTEST_OS_FREEBSD) || defined(IUTEST_OS_LINUX)
#  error glibc with a FreeBSD kernel must be classified as GNU/kFreeBSD
#endif

#undef IUTEST_OS_GNU_KFREEBSD
#undef IUTEST_PLATFORM
#if defined(INCG_IRIS_IUTEST_PLATFORM_HPP_38809F61_271D_4B85_A51E_211004A99F5A_)
#undef INCG_IRIS_IUTEST_PLATFORM_HPP_38809F61_271D_4B85_A51E_211004A99F5A_
#endif
#undef __GLIBC__
#include "../include/internal/iutest_platform.hpp"
#if defined(IUTEST_OS_GNU_KFREEBSD) || defined(IUTEST_OS_FREEBSD) || !defined(IUTEST_OS_LINUX)
#  error The kernel macro alone is insufficient for GNU/kFreeBSD
#endif

#undef IUTEST_OS_LINUX
#undef IUTEST_PLATFORM
#if defined(INCG_IRIS_IUTEST_PLATFORM_HPP_38809F61_271D_4B85_A51E_211004A99F5A_)
#undef INCG_IRIS_IUTEST_PLATFORM_HPP_38809F61_271D_4B85_A51E_211004A99F5A_
#endif
#undef __FreeBSD_kernel__
#define __FreeBSD__ 1
#include "../include/internal/iutest_platform.hpp"
#if !defined(IUTEST_OS_FREEBSD) || defined(IUTEST_OS_GNU_KFREEBSD) || defined(IUTEST_OS_LINUX)
#  error FreeBSD must be classified separately from GNU/kFreeBSD and Linux
#endif
#endif
