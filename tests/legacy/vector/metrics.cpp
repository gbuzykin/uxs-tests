#include "uxs_testsuite/suite.h"

#include <uxs-legacy/vector.h>

#include <vector>

namespace {

using uxs_testsuite::TestType;

#define ADD_VECTOR_TEST_CASE(...) \
    ADD_TEST_CASE_2("3-metrics <legacy>", "sizeof(" #__VA_ARGS__ ")") { \
        uxs_testsuite::TestSystem::instance().set_result(static_cast<int>(sizeof(uxs::__VA_ARGS__))); \
    } \
    static_assert(true, "")

#define ADD_VECTOR_TEST_CASE_STL(...) \
    ADD_TEST_CASE_2("3-metrics <legacy>", "sizeof(" #__VA_ARGS__ ")") { \
        uxs_testsuite::TestSystem::instance().set_result(static_cast<int>(sizeof(std::__VA_ARGS__)), "STL"); \
    } \
    static_assert(true, "")

ADD_VECTOR_TEST_CASE(vector<TestType>);
ADD_VECTOR_TEST_CASE(vector<TestType>::iterator);

ADD_VECTOR_TEST_CASE_STL(vector<TestType>);
ADD_VECTOR_TEST_CASE_STL(vector<TestType>::iterator);

}  // namespace
