#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>
#include <uxs-legacy/set.h>

#include <functional>
#include <initializer_list>

using namespace uxs_testsuite;

namespace {

int test_extract() {
    TestAllocator<void> al;
    uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> s1(
        std::initializer_list<TestType>{1, 2, 3, 4, 5}, al);
    uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> s2(al);

    auto nh = s1.extract(3);
    s2.insert(std::move(nh));

    std::initializer_list<int> tst1 = {1, 2, 4, 5};
    CHECK(s1, tst1);

    std::initializer_list<int> tst2 = {3};
    CHECK(s2, tst2);

    decltype(nh) nh2;
    decltype(nh) nh3{s1.extract(4)};

    uxs::set<TestType, std::less<TestType>, TestAllocator<TestType>> s3(al);
    nh = s1.extract(5);
    auto result = s3.insert(std::move(nh));
    VERIFY(result.inserted);

    s1.emplace(5);
    nh = s1.extract(5);
    result = s3.insert(std::move(nh));
    VERIFY(!result.inserted);

    using value_type = std::decay_t<decltype(nh)>::value_type;
    value_type v = std::move(nh3.value());
    VERIFY(v == 4);

    return 0;
}

}  // namespace

ADD_TEST_CASE("", "multiset", test_extract);
