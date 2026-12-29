#include "uxs_testsuite/suite.h"

#include <uxs/dynarray.h>
#include <uxs/iterator.h>

using uxs_testsuite::TestType;

STATIC_VERIFY(std::is_nothrow_default_constructible<uxs::dynarray<TestType, 0>>::value);
STATIC_VERIFY(std::is_copy_constructible<uxs::dynarray<TestType, 0>>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<uxs::dynarray<TestType, 0>>::value);
STATIC_VERIFY(std::is_copy_assignable<uxs::dynarray<TestType, 0>>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<uxs::dynarray<TestType, 0>>::value);
STATIC_VERIFY(est::is_input_iterator<uxs::dynarray<TestType, 0>::iterator>::value);
STATIC_VERIFY(est::is_random_access_iterator<uxs::dynarray<TestType, 0>::iterator>::value);
