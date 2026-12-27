//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        values_gen_tests.cpp
 * @brief       iutest ValuesGen test
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2013-2016, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================

//======================================================================
// include
#include "iutest.hpp"

#if IUTEST_HAS_VALUESGEN

class ValuesGenTest : public ::iutest::TestWithParam<int>
{
public:
    struct Gen
    {
        int i;
        explicit Gen(int n) : i(n) {}
        int operator ()(void) { return i++; }
    };
};

struct ValuesGenEqualityOnly
{
    int value;
    explicit ValuesGenEqualityOnly(int n=0) : value(n) {}
    bool operator == (const ValuesGenEqualityOnly& rhs) const { return value == rhs.value; }
};

struct ValuesGenUniqueSequence
{
    int index;
    ValuesGenUniqueSequence() : index(0) {}
    ValuesGenEqualityOnly operator ()()
    {
        static const int values[] = { 2, 1, 2, 3 };
        const int value = values[index < 4 ? index : 3];
        ++index;
        return ValuesGenEqualityOnly(value);
    }
};

struct ValuesGenConstant
{
    int operator ()() const { return 1; }
};

struct ValuesGenNonComparable
{
    int value;
    explicit ValuesGenNonComparable(int n=0) : value(n) {}
};

struct ValuesGenNonComparableSequence
{
    int value;
    ValuesGenNonComparableSequence() : value(0) {}
    ValuesGenNonComparable operator ()() { return ValuesGenNonComparable(value++); }
};

#if IUTEST_HAS_EXCEPTIONS
::std::string GenerateInsufficientUniqueValues()
{
    try
    {
        ::iutest::detail::iuIParamGenerator<int>* params =
            ::iutest::ValuesGenUnique(2, ValuesGenConstant());
        delete params;
    }
    catch( const ::std::runtime_error& error )
    {
        return error.what();
    }
    return ::std::string();
}
#endif

IUTEST_P(ValuesGenTest, Test)
{
    const int v = GetParam();
    IUTEST_SUCCEED() << v;
}

IUTEST_INSTANTIATE_TEST_SUITE_P(A, ValuesGenTest, ::iutest::ValuesGen(5, ValuesGenTest::Gen(0)));

IUTEST(ValuesGenUniqueTest, RemovesDuplicatesAndKeepsOrder)
{
    ::iutest::detail::iuIParamGenerator<ValuesGenEqualityOnly>* params =
        ::iutest::ValuesGenUnique(3, ValuesGenUniqueSequence());
    params->Begin();
    IUTEST_ASSERT_FALSE(params->IsEnd());
    IUTEST_EXPECT_EQ(2, params->GetCurrent().value);
    params->Next();
    IUTEST_EXPECT_EQ(1, params->GetCurrent().value);
    params->Next();
    IUTEST_EXPECT_EQ(3, params->GetCurrent().value);
    params->Next();
    IUTEST_EXPECT_TRUE(params->IsEnd());
    delete params;
}

IUTEST(ValuesGenUniqueTest, ValuesGenStillAllowsDuplicates)
{
    ::iutest::detail::iuIParamGenerator<int>* params =
        ::iutest::ValuesGen(3, ValuesGenConstant());
    params->Begin();
    for( int i = 0; i < 3; ++i )
    {
        IUTEST_ASSERT_FALSE(params->IsEnd());
        IUTEST_EXPECT_EQ(1, params->GetCurrent());
        params->Next();
    }
    IUTEST_EXPECT_TRUE(params->IsEnd());
    delete params;
}

IUTEST(ValuesGenUniqueTest, ValuesGenDoesNotRequireEquality)
{
    ::iutest::detail::iuIParamGenerator<ValuesGenNonComparable>* params =
        ::iutest::ValuesGen(2, ValuesGenNonComparableSequence());
    params->Begin();
    IUTEST_EXPECT_EQ(0, params->GetCurrent().value);
    params->Next();
    IUTEST_EXPECT_EQ(1, params->GetCurrent().value);
    delete params;
}

#if IUTEST_HAS_EXCEPTIONS
IUTEST(ValuesGenUniqueTest, FailsWhenNotEnoughDistinctValues)
{
    IUTEST_EXPECT_STREQ(
        "ValuesGenUnique could not generate the requested number of unique values",
        GenerateInsufficientUniqueValues().c_str());
}
#endif

#if IUTEST_HAS_LAMBDA && IUTEST_HAS_CXX_HDR_RANDOM

#if !defined(IUTEST_NO_LAMBDA_LOCAL_OBJECT_TEMPLATE_PARAMETERS)

IUTEST_INSTANTIATE_TEST_SUITE_P(Random, ValuesGenTest, ::iutest::ValuesGen(5,
    []() {
        struct {
            ::std::mt19937 engine;
            int operator ()(void)
            {
                ::std::uniform_int_distribution<int> dist(0, 1000);
                for(;;)
                {
                    int n = dist(engine);
                    if( n != 10 && n != 50 && n != 100 && n != 500 ) return n;
                }
            }
        } g;
        return g;
    }()
    ));

#endif

/*
IUTEST_INSTANTIATE_TEST_SUITE_P(Random, ValuesGenTest, ::iutest::ValuesIn(
    [](int n) {
        struct {
            ::std::mt19937 engine;
            int operator ()(void)
            {
                ::std::uniform_int_distribution<int> dist(0, 1000);
                for(;;)
                {
                    int n = dist(engine);
                    if( n != 10 && n != 50 && n != 100 && n != 500 ) return n;
                }
            }
        } g;
        ::std::vector<int> v(n);
        ::std::generate(v.begin(), v.end(), g);
        return v;
    }(5)
    ));
*/

#endif

bool VMExceptMoney(int n) { return n != 10 && n != 50 && n != 100 && n != 500; }

struct RandomVMExceptMoneyGenerator
{
    ::iutest::detail::iuRandom engine;
    int operator ()(void)
    {
        for(;;)
        {
            int n =  engine() % 1000;
            if( VMExceptMoney(n) ) return n;
        }
    }
};

#if IUTEST_HAS_LAMBDA
IUTEST_INSTANTIATE_TEST_SUITE_P(RandomGen_lambda, ValuesGenTest
    , ::iutest::ValuesGen(5, ::iutest::RandomGenerator<int>([](int n){ return n != 10 && n != 50 && n != 100 && n != 500; })));
#endif

IUTEST_INSTANTIATE_TEST_SUITE_P(Random03_00, ValuesGenTest, ::iutest::ValuesGen(5, RandomVMExceptMoneyGenerator()));
IUTEST_INSTANTIATE_TEST_SUITE_P(Random03_01, ValuesGenTest, ::iutest::ValuesGen(5, ::iutest::RandomGenerator<int>(&VMExceptMoney)));

::std::vector<int> RandomVMExceptMoneyParams(int n)
{
    ::std::vector<int> v(n);
    ::std::generate(v.begin(), v.end(), RandomVMExceptMoneyGenerator());
    return v;
}

IUTEST_INSTANTIATE_TEST_SUITE_P(Random03_2, ValuesGenTest, ::iutest::ValuesIn(RandomVMExceptMoneyParams(5)));

#endif
