#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_insert_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {10, 10, 10};
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        // insert empty
        auto it = l.insert(l.end(), 0, 20);
        VERIFY(it == l.end());
        CHECK_EMPTY(l);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
        // insert empty to not empty :
        it = l.insert(l.end(), 3, 10);  // prepare not empty
        VERIFY(it == l.begin());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 3);
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
        // back
        it = l.insert(l.end(), 0, 20);
        VERIFY(it == l.end());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 3);
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
        // mid
        it = l.insert(std::next(l.begin(), 1), 0, 20);
        VERIFY(it == std::next(l.begin(), 1));
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 3);
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
        // front
        it = l.insert(l.begin(), 0, 20);
        VERIFY(it == l.begin());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 3);
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_insert() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst1 = {1, 2, 3, 4, 5, 10, 10, 10};
        std::initializer_list<int> tst2 = {1, 2, 3, 20, 20, 20, 4, 5, 10, 10, 10};
        std::initializer_list<int> tst3 = {30, 30, 30, 1, 2, 3, 20, 20, 20, 4, 5, 10, 10, 10};
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        // back
        auto it = l.insert(l.end(), 3, 10);
        VERIFY(it == std::prev(l.end(), 3));
        CHECK(l, tst1);
        VERIFY(Ty::instance_count == 13);
        VERIFY(al.get_alloc_detected() == 8);
        VERIFY(al.get_alloc_count() == 8);
        // mid
        it = l.insert(std::next(l.begin(), 3), 3, 20);
        VERIFY(it == std::next(l.begin(), 3));
        CHECK(l, tst2);
        VERIFY(Ty::instance_count == 16);
        VERIFY(al.get_alloc_detected() == 11);
        VERIFY(al.get_alloc_count() == 11);
        // front
        it = l.insert(l.begin(), 3, 30);
        VERIFY(it == l.begin());
        CHECK(l, tst3);
        VERIFY(Ty::instance_count == 19);
        VERIFY(al.get_alloc_detected() == 14);
        VERIFY(al.get_alloc_count() == 14);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_insert_empty);
ADD_TEST_CASE("", "list", test_insert);
