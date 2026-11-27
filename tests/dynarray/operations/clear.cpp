#include "uxs_testsuite/dynarray_tests.h"

using namespace uxs_testsuite;

namespace {

template<typename Ty = T>
int test_clear_empty() {
    test_allocator<void> al;

    {
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(al);
        v.clear();
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(T::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    return 0;
}

template<typename Ty = T>
int test_clear_not_empty() {
    test_allocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        v.clear();
        CHECK_EMPTY(v);
        VERIFY(T::instance_count == 5);
        VERIFY(T::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "dynarray", test_clear_empty);
ADD_TEST_CASE("", "dynarray", test_clear_not_empty);
