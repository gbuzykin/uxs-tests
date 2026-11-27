#include "uxs_testsuite/types.h"

#include <uxs/dynarray.h>
#include <uxs/iterator.h>

using namespace uxs_testsuite;

static_assert(std::is_nothrow_default_constructible<uxs::dynarray<T, 0>>::value, "");
static_assert(std::is_copy_constructible<uxs::dynarray<T, 0>>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::dynarray<T, 0>>::value, "");
static_assert(std::is_copy_assignable<uxs::dynarray<T, 0>>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::dynarray<T, 0>>::value, "");
static_assert(est::is_input_iterator<uxs::dynarray<T, 0>::iterator>::value, "");
static_assert(est::is_random_access_iterator<uxs::dynarray<T, 0>::iterator>::value, "");
