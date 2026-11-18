#include "uxs_testsuite/types.h"

#include <uxs/dynarray.h>
#include <uxs/iterator.h>

using namespace uxs_testsuite;

static_assert(std::is_nothrow_default_constructible<uxs::dynarray<T>>::value, "");
static_assert(est::is_input_iterator<uxs::dynarray<T>::iterator>::value, "");
static_assert(est::is_random_access_iterator<uxs::dynarray<T>::iterator>::value, "");
