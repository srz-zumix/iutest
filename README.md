[![GitHub Actions Status](https://github.com/srz-zumix/iutest/workflows/GitHub%20Actions/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions?query=workflow%3A%22GitHub+Actions%22)
[![Linux Tests](https://github.com/srz-zumix/iutest/actions/workflows/linux.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/linux.yml)
[![Windows Tests](https://github.com/srz-zumix/iutest/actions/workflows/windows.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/windows.yml)
[![Apple Platform Tests](https://github.com/srz-zumix/iutest/actions/workflows/apple.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/apple.yml)
[![Compiler Matrix Tests](https://github.com/srz-zumix/iutest/actions/workflows/compiler-matrix.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/compiler-matrix.yml)
[![Config Tests](https://github.com/srz-zumix/iutest/actions/workflows/config-tests.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/config-tests.yml)
[![GitLab CI pipeline status](https://gitlab.com/srz-zumix/iutest-test/badges/master/pipeline.svg)](https://gitlab.com/srz-zumix/iutest-test/commits/master)
  
[![Codacy Badge](https://api.codacy.com/project/badge/Grade/e6407b63c9c844d080ed71c7707bded9?branch=master)](https://www.codacy.com/app/srz-zumix/iutest?utm_source=github.com&amp;utm_medium=referral&amp;utm_content=srz-zumix/iutest&amp;utm_campaign=Badge_Grade)
[![Codecov](https://codecov.io/gh/srz-zumix/iutest/branch/master/graph/badge.svg)](https://codecov.io/gh/srz-zumix/iutest)
[![Coveralls Coverage Status](https://coveralls.io/repos/github/srz-zumix/iutest/badge.svg?branch=master)](https://coveralls.io/github/srz-zumix/iutest?branch=master)
[![Coverity Scan Build Status](https://scan.coverity.com/projects/1316/badge.svg)](https://scan.coverity.com/projects/srz-zumix-iutest)
[![GuardRails badge](https://badges.guardrails.io/srz-zumix/iutest.svg?token=fe1bb5ca5f743800d26e4d2b7282c5b316df83c0b228048f4192510bdd7280f0)](https://dashboard.guardrails.io/default/gh/srz-zumix/iutest)
[![GitHub Actions reviewdog Status](https://github.com/srz-zumix/iutest/workflows/GitHub%20Actions%20-%20reviewdog/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions?query=workflow%3A%22GitHub+Actions+-+reviewdog%22)  
[![New(3-clause) BSD License](https://img.shields.io/badge/license-New_BSD-blue.svg)](https://opensource.org/licenses/BSD-3-Clause)
[![NuGet version](https://badge.fury.io/nu/iutest.svg)](https://badge.fury.io/nu/iutest)  
[![support](https://img.shields.io/badge/%24-support-orange.svg)](https://amzn.asia/6fNxDZU)

iutest
==========

iutest - iris unit test framework

Welcome to the iutest
--------------------------------------------------

iutest is framework for writing C++ tests.

Features
--------------------------------------------------

* An [XUnit](https://en.wikipedia.org/wiki/XUnit) test framework.
* Header only, no external dependencies.
* Test discovery.
* XML/JUnit test report generation.
* Assertions.
  + A rich set of assertions.
  + User-defined assertions.
  + Power-assert (expression-assert).
  + Matchers.
  + Fatal and non-fatal, warning, assume failures.
* Value-parameterized tests.
* Type-parameterized tests.
* Advanced parameter generation.
  + Pairwise parameter.
  + CSV parameter.
  + Any parameter.
  + Random parameter.
  + Multiple parameters can be concatenated.
* Test packages (grouping).
* Skip test.
* Private member test.
* Japanese test name (C++03). 
* Various options for running the tests.
* Compatible with [Google Test](https://github.com/google/googletest). (1.5 or later)

CMake builds of `projects/cmake` default to C++17 unless `CMAKE_CXX_STANDARD` is set.
When linking `iutest::iutest` or `iutest::iutest_main`, build the libraries with
the same C++ standard and settings as the consuming application. For header-only
use, link `iutest::headers` instead.

Using iutest with Cabin
--------------------------------------------------

With [Cabin 0.18.0](https://github.com/cabinpkg/cabin/releases/tag/0.18.0),
add the following to your project's `cabin.toml` for an iutest checkout next
to your project. The path is relative to the consumer manifest.

```toml
[dependencies]
"srz-zumix/iutest" = { path = "../iutest" }

[target.my-tests]
type = "executable"
sources = ["src/main.cpp"]
deps = ["srz-zumix/iutest"]
```

Set `cxx-standard` in your package or target (for example, `c++17`), use
`#include "iutest.hpp"` in `src/main.cpp`, and run `cabin build`. The
dependency exposes `include/` without building or linking an iutest library.
Its C++ interface minimum is C++03, which Cabin treats as an alias for C++98;
your target can still select a newer standard. To try the standalone smoke
project from an iutest checkout:

```sh
cd test/cabin
cabin build --offline
cabin run --offline
```

### Cabin distribution

From the iutest repository root, `cabin package` writes a ZIP and its metadata
to `dist/`. The ZIP contains only `cabin.toml`, `LICENSE` (BSD-3-Clause), and
the complete `include/` tree, including the `.ipp` implementation headers.
It excludes tests, samples, and CI configuration.

To distribute through a local file registry, run
`cabin publish --registry-dir /path/to/registry` from the iutest repository
root. In the consumer manifest, replace the path dependency with a version
requirement matching the published package, for example:

```toml
[dependencies]
"srz-zumix/iutest" = "=1.17.99-rev.14"
```

Then run `cabin build --offline --index-path /path/to/registry` from the
consumer project. Use the version in the iutest manifest for the checkout you
publish; `1.17.99-rev.14` represents the `1.17.99.14` development snapshot in
Cabin's SemVer format. Cabin's
[hosted registry was in private alpha for 0.18.0](https://github.com/cabinpkg/cabin/blob/0.18.0/docs/remote-registry.md).
iutest is not published there; neither workflow requires a hosted registry.

Platforms
--------------------------------------------------

* Windows
* Linux
  * PowerPC: `ppc64le` (little-endian), `ppc64` and 32-bit `ppc` (big-endian).
    CI cross-compiles with GCC on Ubuntu 24.04 and runs the tests with QEMU
    user mode. iutest's bit-based `long double` comparisons, including the
    dedicated assertions and matchers, do not support the IBM double-double ABI: its two
    binary64 components do not have a single IEEE 754 bit layout.
* MacOS
* FreeBSD
* DragonFly BSD
* GNU/kFreeBSD
* Haiku
* OS/2 (GCC with kLIBC)
* Cygwin
* MinGW
* ESP8266 / ESP32 (see the PlatformIO and Arduino CLI builds below)

### DragonFly BSD, Haiku, GNU/kFreeBSD and OS/2 testing

The [DragonFly BSD and Haiku workflow](.github/workflows/dragonfly-haiku.yml)
uses QEMU guests: DragonFly BSD 6.4.2 (x86_64, base GCC) and Haiku r1beta6
(x86_64, packaged GCC). Both jobs log the OS and exact compiler version
and run `make test` (GNU make) in native C++14 mode with no explicit test
exclusions. The workflow does not build the optional compile-error targets
or run Google Test mode in the guests. FreeBSD continues to use its own
[workflow](.github/workflows/freebsd.yml).

DragonFly BSD falls back to UTF-8 when its C-library UTF-16 or UTF-32
conversion produces no output. On Haiku, a rejected per-category locale
change is detected even if `setlocale` returns the previous locale.

* **GNU/kFreeBSD:** There is no GNU/kFreeBSD VM job. The
  [Debian port](https://www.debian.org/ports/kfreebsd-gnu/) is no longer a
  release architecture. An archived Debian installer and matching archived
  compiler and glibc packages would require maintaining a custom QEMU image;
  no reproducible guest with those packages has been verified. A FreeBSD
  guest alone would not test the GNU userland. Build and runtime behavior
  on a GNU/kFreeBSD guest, including XML output paths, remain unverified.
* **OS/2:** The port targets the 32-bit OS/2 GCC runtime
  [kLIBC](https://github.com/bitwiseworks/libc), not the Windows APIs or
  arbitrary OS/2 C libraries. A QEMU or self-hosted guest would still need
  licensed IBM OS/2 or [ArcaOS](https://www.arcanoae.com/arcaos/) installation
  media and an installed compiler. No redistributable, preconfigured guest
  with that toolchain was verified for hosted CI. OS/2 compilation, drive
  paths, and runtime behavior remain unverified.

In native switch mode `GTEST_OS_*` aliases the iutest detection. In Google
Test mode an upstream OS macro takes precedence when supplied; older versions
that omit it do not disable iutest's own detection. The glibc Linux cases in
`platform_tests` check the preprocessor distinction between GNU/kFreeBSD,
FreeBSD and Linux; they do not validate a guest's APIs or runtime.

### ESP8266 and ESP32 PlatformIO builds

With [PlatformIO Core](https://docs.platformio.org/en/stable/core/index.html)
installed, run `pio run --project-dir test/platformio` from the repository root.
This compiles and links the same Google Test compatibility smoke test for both
Arduino targets. No hardware is required, and no firmware is uploaded or run.

### ESP32 Arduino build

Create `iutest_esp32/iutest_esp32.ino` with the following smoke test:

```cpp
#include <Arduino.h>
#include "gtest/iutest_switch.hpp"

#if !defined(IUTEST_OS_ESP32) || !defined(GTEST_OS_ESP32)
#  error ESP32 platform detection failed
#endif

TEST(Esp32Smoke, Addition)
{
    EXPECT_EQ(4, 2 + 2);
}

void setup()
{
    Serial.begin(115200);
    ::testing::InitGoogleTest();
    Serial.printf("iutest result: %d\n", RUN_ALL_TESTS());
}

void loop() {}
```

With [Arduino CLI](https://arduino.github.io/arduino-cli/) installed, run the
following from the repository root, with the sketch directory created there:

```sh
esp32_index=https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index --additional-urls "$esp32_index"
arduino-cli core install esp32:esp32@2.0.17 --additional-urls "$esp32_index"
arduino-cli compile --fqbn esp32:esp32:esp32 \
  --build-property "compiler.cpp.extra_flags=-I\"$PWD/include\"" \
  "$PWD/iutest_esp32"
```

A board is not required to compile and link the sketch. On a board, the final
serial line should be `iutest result: 0`. ESP targets default to plain console
output, without the stdio file backend, environment variables, or socket result
streaming.

Compiler
--------------------------------------------------

* VC++6~
* GCC 3.4.6~
* Clang 3.1~
* Intel Compiler
* Zapcc

Documentation
--------------------------------------------------

* in repository  
  doc/index.html  
* online document  
  [latest released version](https://srz-zumix.github.io/iutest/latest)  
  [GitHub master branch](https://srz-zumix.github.io/iutest/master)  

Project page
--------------------------------------------------

* [GitHub](https://github.com/srz-zumix/iutest)  

Support
--------------------------------------------------

* Use [GitHub issues](https://github.com/srz-zumix/iutest/issues) to report bugs and feature requests.
* Ask questions at the twitter ([@srz_zumix](https://twitter.com/srz_zumix))

Tools
--------------------------------------------------

* fused  
  make fused-src.
* Twilio  
  notifies the test results using Twilio
* Wandbox (deprecated) 
  tools to make use of the iutest in [Wandbox](https://wandbox.org/)

Tests
--------------------------------------------------

|CI|master|develop|Tests|
|:--|:--|:--|:--|
|[Codacy](https://www.codacy.com/)|[![Codacy Badge](https://api.codacy.com/project/badge/Grade/e6407b63c9c844d080ed71c7707bded9?branch=master)](https://www.codacy.com/app/srz-zumix/iutest?utm_source=github.com&amp;utm_medium=referral&amp;utm_content=srz-zumix/iutest&amp;utm_campaign=Badge_Grade)|[![Codacy Badge](https://api.codacy.com/project/badge/Grade/e6407b63c9c844d080ed71c7707bded9?branch=develop)](https://www.codacy.com/app/srz-zumix/iutest?utm_source=github.com&amp;utm_medium=referral&amp;utm_content=srz-zumix/iutest&amp;utm_campaign=Badge_Grade)|Shellcheck, Cppcheck, PyLint, etc...|
|[Coverity Scan](https://scan.coverity.com)|[![Coverity Scan Build Status](https://scan.coverity.com/projects/1316/badge.svg)](https://scan.coverity.com/projects/srz-zumix-iutest)||Coverity Scan|
|[GitHub Actions](https://github.com/srz-zumix/iutest/actions?query=workflow%3A"GitHub+Actions")|[![GitHub Actions Status](https://github.com/srz-zumix/iutest/workflows/GitHub%20Actions/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions?query=workflow%3A%22GitHub+Actions%22+branch%3Amaster)|[![GitHub Actions Status](https://github.com/srz-zumix/iutest/workflows/GitHub%20Actions/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions?query=workflow%3A%22GitHub+Actions%22+branch%3Adevelop)|Basic test (Windows LLVM clang and mingw and [zapcc](https://github.com/yrnkrn/zapcc)), EditorConfig Lint, Include What You Use, arm-none-eabi-gcc build|
|[GitHub Actions - Google Test Compatible](https://github.com/srz-zumix/iutest/actions?query=workflow%3A"Google+Test+Compatible")|[![Google Test Compatible](https://github.com/srz-zumix/iutest/actions/workflows/gtest-compat.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/gtest-compat.yml)|[![Google Test Compatible](https://github.com/srz-zumix/iutest/actions/workflows/gtest-compat.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/gtest-compat.yml)|Google Test/Mock compatible test for released versions|
|[GitHub Actions - reviewdog](https://github.com/srz-zumix/iutest/actions?query=workflow%3A"GitHub+Actions+reviewdog")|[![GitHub Actions Reviewdog Status](https://github.com/srz-zumix/iutest/workflows/GitHub%20Actions%20-%20reviewdog/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions?query=workflow%3A%22GitHub+Actions+-+reviewdog%22+branch%3Amaster)||Reviewdog (shellcheck, cpplint)|
|[GitHub Actions - Update GitHubPages](https://github.com/srz-zumix/iutest/actions?query=workflow%3A"GitHubPages")|[![Update GitHubPages Status](https://github.com/srz-zumix/iutest/workflows/GitHubPages/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions?query=workflow%3A%22GitHubPages%22+branch%3Amaster)||Update documents|
|[GitHub Actions - Linux Tests](https://github.com/srz-zumix/iutest/actions/workflows/linux.yml)|[![Linux Tests](https://github.com/srz-zumix/iutest/actions/workflows/linux.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/linux.yml)|[![Linux Tests](https://github.com/srz-zumix/iutest/actions/workflows/linux.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/linux.yml)|gcc/clang Basic tests, use lib, sample run, scan-build, optimize options, long double, arm64|
|[GitHub Actions - Windows Tests](https://github.com/srz-zumix/iutest/actions/workflows/windows.yml)|[![Windows Tests](https://github.com/srz-zumix/iutest/actions/workflows/windows.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/windows.yml)|[![Windows Tests](https://github.com/srz-zumix/iutest/actions/workflows/windows.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/windows.yml)|Visual Studio, Cygwin, MINGW, NMAKE, PREFAST (Code Analysis), package, NuGet, vcperf, MSVC on Wine|
|[GitHub Actions - Apple Platform Tests](https://github.com/srz-zumix/iutest/actions/workflows/apple.yml)|[![Apple Platform Tests](https://github.com/srz-zumix/iutest/actions/workflows/apple.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/apple.yml)|[![Apple Platform Tests](https://github.com/srz-zumix/iutest/actions/workflows/apple.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/apple.yml)|macOS std version tests, Xcode build, iOS build|
|[GitHub Actions - Android Build](https://github.com/srz-zumix/iutest/actions/workflows/android.yml)|[![Android Build](https://github.com/srz-zumix/iutest/actions/workflows/android.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/android.yml)|[![Android Build](https://github.com/srz-zumix/iutest/actions/workflows/android.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/android.yml)|Android NDK build|
|[GitHub Actions - FreeBSD Tests](https://github.com/srz-zumix/iutest/actions/workflows/freebsd.yml)|[![FreeBSD Tests](https://github.com/srz-zumix/iutest/actions/workflows/freebsd.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/freebsd.yml)|[![FreeBSD Tests](https://github.com/srz-zumix/iutest/actions/workflows/freebsd.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/freebsd.yml)|FreeBSD Basic tests|
|[GitHub Actions - Compiler Matrix Tests](https://github.com/srz-zumix/iutest/actions/workflows/compiler-matrix.yml)|[![Compiler Matrix Tests](https://github.com/srz-zumix/iutest/actions/workflows/compiler-matrix.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/compiler-matrix.yml)|[![Compiler Matrix Tests](https://github.com/srz-zumix/iutest/actions/workflows/compiler-matrix.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/compiler-matrix.yml)|gcc/clang each version Basic test, C++98 syntax test|
|[GitHub Actions - Config Tests](https://github.com/srz-zumix/iutest/actions/workflows/config-tests.yml)|[![Config Tests](https://github.com/srz-zumix/iutest/actions/workflows/config-tests.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/config-tests.yml)|[![Config Tests](https://github.com/srz-zumix/iutest/actions/workflows/config-tests.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/config-tests.yml)|Config matrix test, Visual Studio build option matrix|
|[GitHub Actions - Lint and Checks](https://github.com/srz-zumix/iutest/actions/workflows/lint.yml)|[![Lint and Checks](https://github.com/srz-zumix/iutest/actions/workflows/lint.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/lint.yml)|[![Lint and Checks](https://github.com/srz-zumix/iutest/actions/workflows/lint.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/lint.yml)|cpplint, cppcheck, include guard, documents, EditorConfig, goodcheck, markdown lint, iuwandbox unit tests|
|[GitHub Actions - Benchmark](https://github.com/srz-zumix/iutest/actions/workflows/benchmark.yml)|[![Benchmark](https://github.com/srz-zumix/iutest/actions/workflows/benchmark.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/benchmark.yml)|[![Benchmark](https://github.com/srz-zumix/iutest/actions/workflows/benchmark.yml/badge.svg?branch=develop)](https://github.com/srz-zumix/iutest/actions/workflows/benchmark.yml)|Benchmark test, gcc 8/9 all tests|
|[GitHub Actions - Wandbox](https://github.com/srz-zumix/iutest/actions/workflows/wandbox.yml)|[![Wandbox](https://github.com/srz-zumix/iutest/actions/workflows/wandbox.yml/badge.svg?branch=master)](https://github.com/srz-zumix/iutest/actions/workflows/wandbox.yml)||iuwandbox tests|
|[GitLab CI](https://about.gitlab.com/product/continuous-integration/)|[![GitLab CI pipeline status](https://gitlab.com/srz-zumix/iutest-test/badges/master/pipeline.svg)](https://gitlab.com/srz-zumix/iutest-test/commits/master)|[![GitLab CI pipeline status](https://gitlab.com/srz-zumix/iutest-test/badges/develop/pipeline.svg)](https://gitlab.com/srz-zumix/iutest-test/commits/develop)|Google Test/Google Mock compatibility (HEAD)|

Basic test

[Compiler and OS tests status](./docs/status/compiler_os_ci_status.rst)

Coverage
--------------------------------------------------

[![Coveralls Coverage Status](https://coveralls.io/repos/github/srz-zumix/iutest/badge.svg?branch=master)](https://coveralls.io/github/srz-zumix/iutest?branch=master)  

[![Codecov](https://codecov.io/gh/srz-zumix/iutest/branch/master/graph/badge.svg)](https://codecov.io/gh/srz-zumix/iutest)  
[![Codecov](https://codecov.io/gh/srz-zumix/iutest/branch/master/graphs/icicle.svg)](https://codecov.io/gh/srz-zumix/iutest)  

Contributing change
--------------------------------------------------

Please read the [`CONTRIBUTING.md`](CONTRIBUTING.md) for details on how to contribute to this project.

License
--------------------------------------------------

    Copyright (c) 2011-2021, Takazumi Shirayanagi,
    All rights reserved.

    This software is released under the New(3-clause) BSD License, see LICENSE

    If you distribute iutest, you might enjoy the [LICENSE-MIXING](docs/LICENSE-MIXING) document.
