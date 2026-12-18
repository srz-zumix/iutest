########################################################################
# CMake build script for iutest.
#

# CMake version required
cmake_minimum_required(VERSION 3.10)

# option
option(build_gtest_samples "gtest sample build." OFF)
option(build_use_gtest_configuration "use gtest build configuration." ON)
option(build_tests "tests build." ON)
option(build_namespace_tests "enable namespace test build." ON)
option(build_for_iwyu "for include-what-you-use." OFF)
option(build_for_clang_tidy "for clang-tidy" OFF)

option(test_output_xml "test result output" ON)
set(TEST_OUTPUT_DIR "." CACHE STRING "test result output directory")

include(xcode_version.cmake)
# Xcode workarounds
if (CMAKE_VERSION VERSION_LESS 3.19)
  if (CMAKE_GENERATOR MATCHES Xcode)
    if (${XCODE_VERSION} VERSION_GREATER 10.0)
      option(RECURSIVE_GENERATE "Recursive call to cmake" OFF)

      if (NOT RECURSIVE_GENERATE)
        message(STATUS "Recursive generate started")
        execute_process(COMMAND ${CMAKE_COMMAND}
            -G "${CMAKE_GENERATOR}"
            -T "${CMAKE_GENERATOR_TOOLSET}"
            -A "${CMAKE_GENERATOR_PLATFORM}" 
            -DRECURSIVE_GENERATE:BOOL=ON
            -Dbuild_gtest_samples:BOOL=${build_gtest_samples}
            -Dbuild_use_gtest_configuration:BOOL=${build_use_gtest_configuration}
            -Dbuild_tests:BOOL=${build_tests}
            -Dbuild_namespace_tests:BOOL=${build_namespace_tests}
            -DTEST_OUTPUT_DIR:STRING=${TEST_OUTPUT_DIR}
            -Dtest_output_xml:BOOL=${test_output_xml}
            -Dbuild_for_iwyu:BOOL=${build_for_iwyu}
            -Dbuild_for_clang_tidy:BOOL=${build_for_clang_tidy}
            ${CMAKE_SOURCE_DIR})
        message(STATUS "Recursive generate done")
    
        # use the new build system workaround
        set(WORKSPACE_FILE iutest.xcodeproj/project.xcworkspace/xcshareddata/WorkspaceSettings.xcsettings)
        message("Deleting workspace file: ${WORKSPACE_FILE}")
        execute_process(COMMAND ${CMAKE_COMMAND} -E remove ${WORKSPACE_FILE}
                      INPUT_FILE ${WORKSPACE_FILE})
        return()
      endif()
    endif()
  endif()
endif()

# Defines pre_project_set_up_hermetic_build() and set_up_hermetic_build().
include(cmake/hermetic_build.cmake OPTIONAL)

if (COMMAND pre_project_set_up_hermetic_build)
  pre_project_set_up_hermetic_build()
endif()

set(default_build_type "Release")
if(EXISTS "${CMAKE_SOURCE_DIR}/.git")
  set(default_build_type "Debug")
endif()

include(apple.cmake)

########################################################################
#
# Project-wide settings

# project name
project(iutest CXX C)

include(GNUInstallDirs)

if (NOT DEFINED CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)

find_path(IUTEST_ROOT_DIR
        NAMES include/iutest.hpp
        HINTS
            ../../
            ${CMAKE_CURRENT_SOURCE_DIR}/../../
        NO_DEFAULT_PATH
        )

set(IUTEST_DIR ${IUTEST_ROOT_DIR})
list(APPEND CMAKE_PREFIX_PATH ${IUTEST_ROOT_DIR})
list(APPEND CMAKE_PREFIX_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../../)

list(APPEND CMAKE_MODULE_PATH ${IUTEST_ROOT_DIR}/cmake)
list(APPEND CMAKE_PREFIX_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../../cmake)

set(IUTEST_BUILDING_LIBRARY TRUE)
find_package(IUTEST REQUIRED)
unset(IUTEST_BUILDING_LIBRARY)

if (COMMAND set_up_hermetic_build)
  set_up_hermetic_build()
endif()

# include
include(internal_utils.cmake)
config_compiler_and_linker()  # Defined in internal_utils.cmake.

if (build_use_gtest_configuration AND (NOT "${CMAKE_CONFIGURATION_TYPES}" STREQUAL ""))
  set(CMAKE_CONFIGURATION_TYPES "${CMAKE_CONFIGURATION_TYPES};Debug_gtest")
  message(STATUS "configuration types: ${CMAKE_CONFIGURATION_TYPES}")
endif()

if (build_for_iwyu)
  add_definitions("-DIUTEST_BUILD_FOR_IWYU")
endif()

if (build_for_clang_tidy)
  set(CMAKE_CXX_CLANG_TIDY "clang-tidy")
endif()

# include path
include_directories(${IUTEST_INCLUDE_DIR})
if (NOT "$ENV{GTEST_ROOT}" STREQUAL "")
  include_directories($ENV{GTEST_ROOT}/include)
endif()

########################################################################
#
# library
#
cxx_library(iutest "${cxx_strict}" ${IUTEST_ROOT_DIR}/src/iutest_all.cpp)
cxx_library(iutest_main "${cxx_strict}" ${IUTEST_ROOT_DIR}/src/iutest_main.cpp)
add_library(iutest::iutest ALIAS iutest)
add_library(iutest::iutest_main ALIAS iutest_main)
add_library(iutest_headers INTERFACE)
add_library(iutest::headers ALIAS iutest_headers)
set_target_properties(iutest_headers PROPERTIES EXPORT_NAME headers)
target_include_directories(iutest_headers INTERFACE
  $<BUILD_INTERFACE:${IUTEST_ROOT_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/iutest>
)

target_include_directories(iutest PUBLIC
  $<BUILD_INTERFACE:${IUTEST_ROOT_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/iutest>
)
target_include_directories(iutest_main PUBLIC
  $<BUILD_INTERFACE:${IUTEST_ROOT_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/iutest>
)
target_compile_definitions(iutest PUBLIC IUTEST_USE_LIB=1)
target_compile_features(iutest PUBLIC cxx_std_17)
target_link_libraries(iutest_main PUBLIC iutest)

########################################################################
#
# Sample
#
cxx_executable_sample(iutest_sample
  ${IUTEST_ROOT_DIR}/samples/main.cpp
  ${IUTEST_ROOT_DIR}/samples/assertion.cpp
  ${IUTEST_ROOT_DIR}/samples/disabledtest.cpp
  ${IUTEST_ROOT_DIR}/samples/exception.cpp
  ${IUTEST_ROOT_DIR}/samples/fixture.cpp
  ${IUTEST_ROOT_DIR}/samples/japanese.cpp
  ${IUTEST_ROOT_DIR}/samples/matcher.cpp
  ${IUTEST_ROOT_DIR}/samples/parameterized.cpp
  ${IUTEST_ROOT_DIR}/samples/printto.cpp
  ${IUTEST_ROOT_DIR}/samples/simple.cpp
  ${IUTEST_ROOT_DIR}/samples/typed.cpp
)

########################################################################
#
# gtest sample
#
if (build_gtest_samples)
  message(STATUS "add gtest samples")
  cxx_executable_gtest_sample(sample1_unittest  ${IUTEST_ROOT_DIR}/samples/gtest sample1.cc main.cc)
  cxx_executable_gtest_sample(sample2_unittest  ${IUTEST_ROOT_DIR}/samples/gtest sample2.cc main.cc)
  cxx_executable_gtest_sample(sample3_unittest  ${IUTEST_ROOT_DIR}/samples/gtest main.cc)
  cxx_executable_gtest_sample(sample4_unittest  ${IUTEST_ROOT_DIR}/samples/gtest sample4.cc main.cc)
  cxx_executable_gtest_sample(sample5_unittest  ${IUTEST_ROOT_DIR}/samples/gtest sample1.cc main.cc)
  cxx_executable_gtest_sample(sample6_unittest  ${IUTEST_ROOT_DIR}/samples/gtest main.cc)
  cxx_executable_gtest_sample(sample7_unittest  ${IUTEST_ROOT_DIR}/samples/gtest main.cc)
  cxx_executable_gtest_sample(sample8_unittest  ${IUTEST_ROOT_DIR}/samples/gtest main.cc)
  cxx_executable_gtest_sample(sample9_unittest  ${IUTEST_ROOT_DIR}/samples/gtest )
  cxx_executable_gtest_sample(sample10_unittest ${IUTEST_ROOT_DIR}/samples/gtest )
endif()

########################################################################
#
# test
#
if (build_tests)
  cxx_executable_test_with_main(all_tests
    assertion_tests.cpp
    basic_tests.cpp
    combine_tests.cpp
    compatibility_tests.cpp
    filepath_tests.cpp
    fixture_tests.cpp
    no_failure_tests.cpp
    nullptr_tests.cpp
    param_test_tests1.cpp
    param_test_tests2.cpp
    pred_tests.cpp
    prod_tests1.cpp
    prod_tests2.cpp
    spi_tests.cpp
    static_assertion_tests.cpp
    string_assertion_tests.cpp
    syntax_tests.cpp
    syntax_gtest_tests.cpp
    type_param_tests1.cpp
    type_param_tests2.cpp
    type_param_tests3.cpp
    typed_test_tests.cpp
    values_tests.cpp
  )
  cxx_executable_test(also_run_disabled_tests)
  cxx_executable_test(assertion_only_tests)
  cxx_executable_test(assertion_return_tests)
  cxx_executable_test(assume_tests)
  cxx_executable_test(break_on_failure_nobreak_tests)
  cxx_executable_test(brief_tests)
  cxx_executable_test(catch_exceptions_tests)
  cxx_executable_test(charcode_tests)
  cxx_executable_test(csvparams_invalid_file_tests)
  cxx_executable_test(commandline_tests)
  cxx_executable_test(convert_generator_tests)
  cxx_executable_test(csvparams_tests)
  cxx_executable_test(cxx_feature_tests)
  cxx_executable_test(optional_tests)
  cxx_executable_test(disabled_tests)
  cxx_executable_test(disabled_listener_tests)
  cxx_executable_test(empty_testname_tests)
  cxx_executable_test(env_var_gtest_tests)
  cxx_executable_test(environment_tests)
  cxx_executable_test(environment_skip_tests)
  cxx_executable_test(environment_failure_tests)
  cxx_executable_test(exception_assertion_tests)
  cxx_executable_test(exception_set_up_testsuite_tests)
  cxx_executable_test(exception_tests)
  cxx_executable_test(expression_assertion_tests)
  cxx_executable_test(fail_if_no_test_linked_tests)
  cxx_executable_test(fail_if_no_test_selected_tests)
  cxx_executable_test(fail_fast_tests)
  cxx_executable_test(fail_at_tests)
  cxx_executable_test_with_main(extension_tests
    concat_tests.cpp
    fixture_alias_tests.cpp
    ignore_tests.cpp
    package_tests1.cpp
    package_tests2.cpp
    pairwise_tests.cpp
    param_method_tests.cpp
    param_test_with_any_tests.cpp
    pp_tests.cpp
    random_values_tests.cpp
    random_values_in_range_tests.cpp
    values_gen_tests.cpp
    variadic_templates_tests.cpp
  )
  cxx_executable_test(file_system_tests)
  cxx_executable_test(filter_tests)
  cxx_executable_test(bazel_environment_tests)
  cxx_executable_test(sharding_tests)
  cxx_executable_test(flag_restore_tests)
  cxx_executable_test(install_failure_signal_handler_tests)
  cxx_executable_test(show_internal_stack_frames_tests)
  cxx_executable_test(stack_trace_depth_tests)
  cxx_executable_test(flagfile_gtest_tests)
  cxx_executable_test(floatingpoint_tests)
  cxx_executable_test(floatingpoint_bits_tests)
  cxx_executable_test(floatingpoint_printers_tests)
  cxx_executable_test(gtest_version_tests)
  cxx_executable_test(gtest_param_macro_tests)
  cxx_executable_test(gtest_stringify_tests)
  cxx_executable_test(esp_platform_tests)
  cxx_executable_test(platform_tests)
  cxx_executable_test(gtest_alias_tests)
  cxx_executable_test(typed_test_name_generator_tests)
  cxx_executable_test(time_in_millis_tests)
  cxx_executable_test(gtest_dont_define_tests)
  cxx_executable_test(stream_capture_tests)
  cxx_executable_test(help_tests)
  cxx_executable_test(inform_tests)
  cxx_executable_test(incomplete_printers_tests)
  cxx_executable_test(int128_printers_tests)
  cxx_executable_test(internal_log_tests)
  cxx_executable_test(invalid_commandline_tests)
  cxx_executable_test(japanese_tests)
  cxx_executable_test(legacy_testcase_api_tests)
  cxx_executable_test(list_test_tests)
  cxx_executable_test(listener_tests)
  cxx_executable_test(matcher_tests)
  cxx_executable_test(comparison_matcher_tests)
  cxx_executable_test(matcher_cast_tests)
  cxx_executable_test(matcher_interface_tests)
  cxx_executable_test(begin_end_distance_is_matcher_tests)
  cxx_executable_test(an_matcher_tests)
  cxx_executable_test(args_matcher_tests)
  cxx_executable_test(logical_array_matcher_tests)
  cxx_executable_test(matcher_explain_tests)
  cxx_executable_test(explain_match_result_tests)
  cxx_executable_test(match_result_listener_tests)
  cxx_executable_test(matches_tests)
  cxx_executable_test(describe_matcher_tests)
  cxx_executable_test(gtest_style_matcher_tests)
  cxx_executable_test(matcher_macro_tests)
  cxx_executable_test(conditional_matcher_tests)
  cxx_executable_test(truly_matcher_tests)
  cxx_executable_test(contains_times_matcher_tests)
  cxx_executable_test(is_subset_of_matcher_tests)
  cxx_executable_test(is_superset_of_matcher_tests)
  cxx_executable_test(unordered_elements_are_matcher_tests)
  cxx_executable_test(unordered_pointwise_matcher_tests)
  cxx_executable_test(base64_matcher_tests)
  cxx_executable_test(string_view_matcher_tests)
  cxx_executable_test(variant_matcher_tests)
  cxx_executable_test(any_matcher_tests)
  cxx_executable_test(throws_matcher_tests)
  cxx_executable_test(distancefrom_matcher_tests)
  cxx_executable_test(address_matcher_tests)
  cxx_executable_test(fieldsare_tests)
  cxx_executable_test(minimum_tests)
  cxx_executable_test(near_message_tests)
  cxx_executable_test(no_failure_fail_tests)
  cxx_executable_test(no_fatalfailure_tests)
  cxx_executable_test(no_test_tests)
  cxx_executable_test(original_working_dir_tests)
  cxx_executable_test(output_env_var_tests)
  cxx_executable_test(output_junit_xml_empty_tests)
  cxx_executable_test(output_junit_xml_tests)
  cxx_executable_test(output_non_test_suite_failure_tests)
  cxx_executable_test(output_xml_tests)
  cxx_executable_test(test_info_location_tests)
  cxx_executable_test(register_test_tests)
  cxx_executable_test(port_tests)
  cxx_executable_test(pointer_matcher_tests)
  cxx_executable_test(named_member_matcher_tests)
  cxx_executable_test(when_dynamic_cast_to_matcher_tests)
  cxx_executable_test(when_sorted_matcher_tests)
  cxx_executable_test(bool_matcher_tests)
  cxx_executable_test(printers_tests)
  cxx_executable_test(compatible_printers_tests)
  cxx_executable_test(string_diff_tests)
  cxx_executable_test(print_utf8_tests)
  cxx_executable_test(container_printers_tests)
  cxx_executable_test(type_name_tests)
  cxx_executable_test(print_to_string_param_name_tests)
  cxx_executable_test(print_to_string_param_name_invalid_tests)
  cxx_executable_test(absl_stringify_tests)
  cxx_executable_test(progress_tests)
  cxx_executable_test(quiet_result_printer_tests)
  cxx_executable_test(random_seed_tests)
  cxx_executable_test(recreate_environments_when_repeating_tests)
  cxx_executable_test(record_property_tests)
  cxx_executable_test(ref_matcher_tests)
  cxx_executable_test(resultof_matcher_tests)
  cxx_executable_test(repeat_tests)
  cxx_executable_test(scoped_trace_exception_tests)
  cxx_executable_test(scoped_trace_tests)
  cxx_executable_test(direct_scoped_trace_tests)
  cxx_executable_test(set_up_failure_tests)
  cxx_executable_test(set_up_global_failure_tests)
  cxx_executable_test(set_up_testcase_failure_tests)
  cxx_executable_test(set_up_testsuite_skip_on_failure_tests)
  cxx_executable_test(shuffle_tests)
  cxx_executable_test(skip_tests)
  cxx_executable_test(skipped_test_count_tests)
  cxx_executable_test(smart_pointer_printers_tests)
  cxx_executable_test(spi_failure_tests)
  cxx_executable_test(srcdir_tempdir_tests)
  cxx_executable_test(span_printers_tests)
  cxx_executable_test(streaming_listener_tests)
  cxx_executable_test(substring_tests)
  cxx_executable_test(throw_on_assertion_failure_tests)
  cxx_executable_test(throw_on_failure_tests)
  cxx_executable_test(assertion_exception_tests)
  cxx_executable_test(tr1_tests)
  cxx_executable_test(uninitialize_tests)
  cxx_executable_test(uninstantiated_param_tests)
  cxx_executable_test(util_release_default_xml_generator_tests)
  cxx_executable_test(util_tests)
  if (build_namespace_tests)
    cxx_executable_test_ns(namespace_tests
      assertion_tests.cpp
      basic_tests.cpp
      combine_tests.cpp
      compatibility_tests.cpp
      filepath_tests.cpp
      fixture_tests.cpp
      no_failure_tests.cpp
      nullptr_tests.cpp
      param_test_tests1.cpp
      param_test_tests2.cpp
      pred_tests.cpp
      prod_tests1.cpp
      prod_tests2.cpp
      spi_tests.cpp
      static_assertion_tests.cpp
      string_assertion_tests.cpp
      syntax_tests.cpp
      syntax_gtest_tests.cpp
      type_param_tests1.cpp
      type_param_tests2.cpp
      type_param_tests3.cpp
      typed_test_tests.cpp
      values_tests.cpp
    )
  endif()
  # iutest only
  cxx_executable_test(debug_tests)
  cxx_executable_test(default_main_tests)
  cxx_executable_test(default_printer_listener_tests)
  cxx_executable_test(env_var_tests)
  cxx_executable_test(exit_tests)
  cxx_executable_test(feature_spec_tests)
  cxx_executable_test(filter_file_invalid_path_tests)
  cxx_executable_test(filter_file_syntax_tests)
  cxx_executable_test(filter_file_tests)
  cxx_executable_test(flagfile_env_var_tests)
  cxx_executable_test(flagfile_invalid_path_tests)
  cxx_executable_test(flagfile_tests)
  cxx_executable_test(invalid_both_suite_and_case_set_up_tests)
  cxx_executable_test(invalid_both_suite_and_case_teardown_tests)
  cxx_executable_test(invalid_locale_ctype_tests)
  cxx_executable_test(ostream_formatter_tests)
  cxx_executable_test(output_long_type_param_tests)
  cxx_executable_test(output_tests)
  cxx_executable_test(output_xml_directory_tests)
  cxx_executable_test(output_xml_invalid_path_tests)
  cxx_executable_test(output_xml_repeat_tests)
  cxx_executable_test(param_test_name_invalid_tests)
  cxx_executable_test(param_test_name_tests)
  cxx_executable_test(no_yoda_tests)
  cxx_executable_test(spec_tests)
  cxx_executable_test(tap_file_generator_listener_tests)
  cxx_executable_test(tap_printer_listener_tests)
  cxx_executable_test(type_param_register_exception_int_tests)
  cxx_executable_test(type_param_register_exception_std_tests)
  cxx_executable_test(type_param_strict_failure_tests)
  cxx_executable_test(type_param_strict_tests)
  cxx_executable_test(unit_own_string_view_tests)
  cxx_executable_test_with_main(unit_tests
    unit_file_tests.cpp
    unit_macro_tests.cpp
    unit_misc_tests.cpp
    unit_string_tests.cpp
    unit_string_view_tests.cpp
    unit_typetraits_tests.cpp
  )
endif()

########################################################################
#
# CTest
#
enable_testing()

if (build_gtest_samples)
  foreach (n RANGE 1 8)
    add_test(NAME sample${n}_unittest COMMAND sample${n}_unittest)
    set_tests_properties(sample${n}_unittest PROPERTIES LABELS gtest_samples)
  endforeach()
  add_test(NAME sample10_unittest COMMAND sample10_unittest)
  set_tests_properties(sample10_unittest PROPERTIES LABELS gtest_samples)

  # Check both the exit status and the intended failure, not just any failure.
  function(add_gtest_sample_check name target expected_exit expected_output)
    add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}"
      "-DSAMPLE=$<TARGET_FILE:${target}>"
      "-DEXPECTED_EXIT=${expected_exit}"
      "-DEXPECTED_OUTPUT=${expected_output}"
      "-DSAMPLE_ARG=${ARGN}"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/check_gtest_sample.cmake")
    set_tests_properties(${name} PROPERTIES LABELS gtest_samples)
  endfunction()
  add_gtest_sample_check(sample9_unittest sample9_unittest 0
    "This test fails in order to demonstrate alternative failure messages.*1 FAILED TEST")
  add_gtest_sample_check(sample9_unittest_terse sample9_unittest 0
    "This test fails in order to demonstrate alternative failure messages.*TEST FAILED" --terse_output)
  add_gtest_sample_check(sample10_unittest_leaks sample10_unittest 1
    "Leaked 1 unit[(]s[)] of Water!" --check_for_leaks)
endif()

if (build_tests)
  cxx_add_test(all_tests)
  cxx_add_test(also_run_disabled_tests)
  cxx_add_test(assertion_only_tests)
  cxx_add_test(assertion_return_tests)
  cxx_add_test(assume_tests)
  cxx_add_test(break_on_failure_nobreak_tests)
  cxx_add_test(brief_tests)
  cxx_add_test(catch_exceptions_tests)
  cxx_add_test(charcode_tests)
  cxx_add_test(commandline_tests)
  cxx_add_test(convert_generator_tests)
  cxx_add_test(csvparams_invalid_file_tests)
  cxx_add_test(csvparams_tests)
  cxx_add_test(cxx_feature_tests)
  cxx_add_test(optional_tests)
  cxx_add_test(disabled_tests)
  cxx_add_test(disabled_listener_tests)
  cxx_add_test(empty_testname_tests)
  cxx_add_test(env_var_gtest_tests)
  cxx_add_test(environment_tests)
  cxx_add_test(environment_skip_tests)
  cxx_add_test(environment_failure_tests)
  cxx_add_test(exception_assertion_tests)
  cxx_add_test(exception_set_up_testsuite_tests)
  cxx_add_test(exception_tests)
  cxx_add_test(expression_assertion_tests)
  cxx_add_test(fail_if_no_test_linked_tests)
  cxx_add_test(fail_if_no_test_selected_tests)
  cxx_add_test(fail_fast_tests)
  cxx_add_test(fail_at_tests)
  cxx_add_test(extension_tests)
  cxx_add_test(file_system_tests)
  cxx_add_test(filter_tests)
  cxx_add_test(bazel_environment_tests)
  cxx_add_test(sharding_tests)
  cxx_add_test(flag_restore_tests)
  cxx_add_test(install_failure_signal_handler_tests)
  cxx_add_test(show_internal_stack_frames_tests)
  cxx_add_test(stack_trace_depth_tests)
  cxx_add_test(flagfile_gtest_tests)
  cxx_add_test(floatingpoint_tests)
  cxx_add_test(floatingpoint_bits_tests)
  cxx_add_test(floatingpoint_printers_tests)
  cxx_add_test(gtest_version_tests)
  cxx_add_test(gtest_param_macro_tests)
  cxx_add_test(gtest_stringify_tests)
  cxx_add_test(esp_platform_tests)
  cxx_add_test(platform_tests)
  cxx_add_test(gtest_alias_tests)
  cxx_add_test(typed_test_name_generator_tests)
  cxx_add_test(time_in_millis_tests)
  cxx_add_test(gtest_dont_define_tests)
  cxx_add_test(stream_capture_tests)
  cxx_add_test(help_tests)
  cxx_add_test(inform_tests)
  cxx_add_test(incomplete_printers_tests)
  cxx_add_test(int128_printers_tests)
  cxx_add_test(internal_log_tests)
  cxx_add_test(invalid_commandline_tests)
  cxx_add_test(japanese_tests)
  cxx_add_test(legacy_testcase_api_tests)
  cxx_add_test(list_test_tests)
  cxx_add_test(listener_tests)
  cxx_add_test(matcher_tests)
  cxx_add_test(comparison_matcher_tests)
  cxx_add_test(matcher_cast_tests)
  cxx_add_test(matcher_interface_tests)
  cxx_add_test(begin_end_distance_is_matcher_tests)
  cxx_add_test(an_matcher_tests)
  cxx_add_test(args_matcher_tests)
  cxx_add_test(logical_array_matcher_tests)
  cxx_add_test(matcher_explain_tests)
  cxx_add_test(explain_match_result_tests)
  cxx_add_test(match_result_listener_tests)
  cxx_add_test(matches_tests)
  cxx_add_test(describe_matcher_tests)
  cxx_add_test(gtest_style_matcher_tests)
  cxx_add_test(matcher_macro_tests)
  cxx_add_test(conditional_matcher_tests)
  cxx_add_test(truly_matcher_tests)
  cxx_add_test(contains_times_matcher_tests)
  cxx_add_test(is_subset_of_matcher_tests)
  cxx_add_test(is_superset_of_matcher_tests)
  cxx_add_test(unordered_elements_are_matcher_tests)
  cxx_add_test(unordered_pointwise_matcher_tests)
  cxx_add_test(base64_matcher_tests)
  cxx_add_test(string_view_matcher_tests)
  cxx_add_test(variant_matcher_tests)
  cxx_add_test(any_matcher_tests)
  cxx_add_test(throws_matcher_tests)
  cxx_add_test(distancefrom_matcher_tests)
  cxx_add_test(address_matcher_tests)
  cxx_add_test(fieldsare_tests)
  cxx_add_test(minimum_tests)
  cxx_add_test(near_message_tests)
  cxx_add_test(no_failure_fail_tests)
  cxx_add_test(no_fatalfailure_tests)
  cxx_add_test(no_test_tests)
  cxx_add_test(original_working_dir_tests)
  cxx_add_test(output_env_var_tests)
  cxx_add_test(output_junit_xml_empty_tests)
  cxx_add_test(output_junit_xml_tests)
  cxx_add_test(output_non_test_suite_failure_tests)
  cxx_add_test(output_xml_tests)
  cxx_add_test(test_info_location_tests)
  cxx_add_test(register_test_tests)
  cxx_add_test(port_tests)
  cxx_add_test(pointer_matcher_tests)
  cxx_add_test(named_member_matcher_tests)
  cxx_add_test(when_dynamic_cast_to_matcher_tests)
  cxx_add_test(when_sorted_matcher_tests)
  cxx_add_test(bool_matcher_tests)
  cxx_add_test(printers_tests)
  cxx_add_test(compatible_printers_tests)
  cxx_add_test(string_diff_tests)
  cxx_add_test(print_utf8_tests)
  cxx_add_test(container_printers_tests)
  cxx_add_test(type_name_tests)
  cxx_add_test(print_to_string_param_name_tests)
  cxx_add_test(print_to_string_param_name_invalid_tests)
  cxx_add_test(absl_stringify_tests)
  cxx_add_test(progress_tests)
  cxx_add_test(quiet_result_printer_tests)
  cxx_add_test(random_seed_tests)
  cxx_add_test(recreate_environments_when_repeating_tests)
  cxx_add_test(record_property_tests)
  cxx_add_test(ref_matcher_tests)
  cxx_add_test(resultof_matcher_tests)
  cxx_add_test(repeat_tests)
  cxx_add_test(scoped_trace_exception_tests)
  cxx_add_test(scoped_trace_tests)
  cxx_add_test(direct_scoped_trace_tests)
  cxx_add_test(set_up_failure_tests)
  cxx_add_test(set_up_global_failure_tests)
  cxx_add_test(set_up_testcase_failure_tests)
  cxx_add_test(set_up_testsuite_skip_on_failure_tests)
  cxx_add_test(shuffle_tests)
  cxx_add_test(skip_tests)
  cxx_add_test(skipped_test_count_tests)
  cxx_add_test(smart_pointer_printers_tests)
  cxx_add_test(spi_failure_tests)
  cxx_add_test(srcdir_tempdir_tests)
  cxx_add_test(span_printers_tests)
  cxx_add_test(streaming_listener_tests)
  cxx_add_test(substring_tests)
  cxx_add_test(throw_on_assertion_failure_tests)
  cxx_add_test(throw_on_failure_tests)
  cxx_add_test(assertion_exception_tests)
  cxx_add_test(tr1_tests)
  cxx_add_test(uninitialize_tests)
  cxx_add_test(uninstantiated_param_tests)
  cxx_add_test(util_release_default_xml_generator_tests)
  cxx_add_test(util_tests)
  if (build_namespace_tests)
    cxx_add_test(namespace_tests)
  endif()
  # iutest only
  cxx_add_test(debug_tests)
  cxx_add_test(default_main_tests)
  cxx_add_test(default_printer_listener_tests)
  cxx_add_test(env_var_tests)
  cxx_add_test(exit_tests)
  cxx_add_test(feature_spec_tests)
  cxx_add_test(filter_file_invalid_path_tests)
  cxx_add_test(filter_file_syntax_tests)
  cxx_add_test(filter_file_tests)
  cxx_add_test(flagfile_env_var_tests)
  cxx_add_test(flagfile_invalid_path_tests)
  cxx_add_test(flagfile_tests)
  cxx_add_test(invalid_both_suite_and_case_set_up_tests)
  cxx_add_test(invalid_both_suite_and_case_teardown_tests)
  cxx_add_test(invalid_locale_ctype_tests)
  cxx_add_test(ostream_formatter_tests)
  cxx_add_test(output_long_type_param_tests)
  cxx_add_test(output_tests)
  cxx_add_test(output_xml_directory_tests)
  cxx_add_test(output_xml_invalid_path_tests)
  cxx_add_test(output_xml_repeat_tests)
  cxx_add_test(param_test_name_invalid_tests)
  cxx_add_test(param_test_name_tests)

  # Build the negative test only from CTest, using the same diagnostics checker as Make.
  unset(compile_error_compiler)
  if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(compile_error_compiler cl)
  elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(compile_error_compiler gcc)
  elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND NOT MSVC)
    set(compile_error_compiler clang)
  endif()
  if (compile_error_compiler AND NOT build_for_iwyu)
    if (CMAKE_VERSION VERSION_LESS 3.12)
      find_package(PythonInterp 2.7 QUIET)
      set(compile_error_python "${PYTHON_EXECUTABLE}")
    else()
      find_package(Python3 QUIET COMPONENTS Interpreter)
      set(compile_error_python "${Python3_EXECUTABLE}")
    endif()
    if (compile_error_python)
      set(negative_test param_test_name_empty_failure_tests)
      set(negative_test_source "${CMAKE_CURRENT_BINARY_DIR}/${negative_test}_input.cpp")
      file(GENERATE OUTPUT "${negative_test_source}"
        CONTENT "#include \"${IUTEST_ROOT_DIR}/test/${negative_test}.cpp\"\n")
      add_library(${negative_test} OBJECT EXCLUDE_FROM_ALL "${negative_test_source}")
      set_target_properties(${negative_test} PROPERTIES COMPILE_FLAGS "${cxx_default}")
      if (NOT MSVC)
        target_compile_options(${negative_test} PRIVATE -Wno-error)
      endif()
      # Force recompilation without relying on generator-specific object paths.
      add_test(NAME ${negative_test}_prepare
        COMMAND "${CMAKE_COMMAND}" -E touch "${negative_test_source}")
      set_tests_properties(${negative_test}_prepare PROPERTIES FIXTURES_SETUP ${negative_test})
      add_test(NAME ${negative_test} COMMAND "${compile_error_python}"
        "${IUTEST_ROOT_DIR}/tools/python/iutest_compile_error_test.py" -c ${compile_error_compiler} --verbose
        --command-args "${CMAKE_COMMAND}" --build "${CMAKE_BINARY_DIR}" --config "$<CONFIG>" --target ${negative_test})
      set_tests_properties(${negative_test} PROPERTIES FIXTURES_REQUIRED ${negative_test})
    endif()
  endif()
  cxx_add_test(no_yoda_tests)
  cxx_add_test(spec_tests)
  cxx_add_test(tap_file_generator_listener_tests)
  cxx_add_test(tap_printer_listener_tests)
  cxx_add_test(type_param_register_exception_int_tests)
  cxx_add_test(type_param_register_exception_std_tests)
  cxx_add_test(type_param_strict_failure_tests)
  cxx_add_test(type_param_strict_tests)
  cxx_add_test(unit_own_string_view_tests)
  cxx_add_test(unit_tests)

  file(COPY ${IUTEST_ROOT_DIR}/test/testdata DESTINATION .)
endif()

install(TARGETS iutest iutest_main iutest_headers
  EXPORT iutest-export
  ARCHIVE   DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY   DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME   DESTINATION ${CMAKE_INSTALL_BINDIR}
  COMPONENT library
)
install(DIRECTORY ${IUTEST_ROOT_DIR}/include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/iutest
)

set(IUTEST_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/iutest")

install(EXPORT iutest-export
  FILE iutest-export.cmake
  NAMESPACE iutest::
  DESTINATION ${IUTEST_INSTALL_CMAKEDIR}
)

include(CMakePackageConfigHelpers)

# Parse "MAJOR.MINOR.MICRO" from include/iutest_ver.hpp (BCD-style hex digits).
file(STRINGS "${IUTEST_ROOT_DIR}/include/iutest_ver.hpp" iutest_version_defines
  REGEX "#define IUTEST_(MAJOR|MINOR|MICRO)VER +0x[0-9A-Fa-f]+u"
)
foreach (ver ${iutest_version_defines})
  if (ver MATCHES "IUTEST_(MAJOR|MINOR|MICRO)VER +0x0*([0-9A-Fa-f]+)u")
    set(IUTEST_VERSION_${CMAKE_MATCH_1} "${CMAKE_MATCH_2}")
  endif()
endforeach()
set(IUTEST_VERSION "${IUTEST_VERSION_MAJOR}.${IUTEST_VERSION_MINOR}.${IUTEST_VERSION_MICRO}")

configure_package_config_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/iutest-config.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/iutest-config.cmake
  INSTALL_DESTINATION ${IUTEST_INSTALL_CMAKEDIR}
)
write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/iutest-config-version.cmake
  VERSION ${IUTEST_VERSION}
  COMPATIBILITY SameMajorVersion
)
install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/iutest-config.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/iutest-config-version.cmake
  DESTINATION ${IUTEST_INSTALL_CMAKEDIR}
)
