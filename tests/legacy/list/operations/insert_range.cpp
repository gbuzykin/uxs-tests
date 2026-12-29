#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty, typename Src>
int test_insert_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {1, 2, 3};
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        Src ins = {1, 2, 3};
        // insert empty
        auto it = l.insert(l.end(), ins.begin(), ins.begin());
        VERIFY(it == l.end());
        CHECK_EMPTY(l);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 3 : 0));
        VERIFY(al.get_alloc_detected() == 0);
        // insert empty to not empty :
        it = l.insert(l.end(), ins.begin(), ins.end());  // prepare not empty
        VERIFY(it == l.begin());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 6 : 3));
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
        // back
        it = l.insert(l.end(), ins.begin(), ins.begin());
        VERIFY(it == l.end());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 6 : 3));
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
        // mid
        it = l.insert(std::next(l.begin(), 1), ins.begin(), ins.begin());
        VERIFY(it == std::next(l.begin(), 1));
        CHECK(l, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 6 : 3));
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
        // front
        it = l.insert(l.begin(), ins.begin(), ins.begin());
        VERIFY(it == l.begin());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 6 : 3));
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_insert() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst1 = {1, 2, 3, 4, 5, 6, 7, 8};
        std::initializer_list<int> tst2 = {1, 2, 3, 6, 7, 8, 4, 5, 6, 7, 8};
        std::initializer_list<int> tst3 = {6, 7, 8, 1, 2, 3, 6, 7, 8, 4, 5, 6, 7, 8};
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        Src ins = {6, 7, 8};
        // back
        auto it = l.insert(l.end(), ins.begin(), ins.end());
        VERIFY(it == std::prev(l.end(), 3));
        CHECK(l, tst1);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 16 : 13));
        VERIFY(al.get_alloc_detected() == 8);
        VERIFY(al.get_alloc_count() == 8);
        // mid
        it = l.insert(std::next(l.begin(), 3), ins.begin(), ins.end());
        VERIFY(it == std::next(l.begin(), 3));
        CHECK(l, tst2);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 19 : 16));
        VERIFY(al.get_alloc_detected() == 11);
        VERIFY(al.get_alloc_count() == 11);
        // front
        it = l.insert(l.begin(), ins.begin(), ins.end());
        VERIFY(it == l.begin());
        CHECK(l, tst3);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 22 : 19));
        VERIFY(al.get_alloc_detected() == 14);
        VERIFY(al.get_alloc_count() == 14);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_insert_empty_assignable() { return test_insert_empty<TestType, std::vector<TestType>>(); }
int test_insert_assignable() { return test_insert<TestType, std::vector<TestType>>(); }
int test_insert_empty_not_assignable() { return test_insert_empty<TestType, std::vector<int>>(); }
int test_insert_not_assignable() { return test_insert<TestType, std::vector<int>>(); }

}  // namespace

ADD_TEST_CASE("", "list", test_insert_empty_assignable);
ADD_TEST_CASE("", "list", test_insert_assignable);
ADD_TEST_CASE("", "list", test_insert_empty_not_assignable);
ADD_TEST_CASE("", "list", test_insert_not_assignable);
