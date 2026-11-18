#include "uxs_testsuite/types.h"

#include <uxs-legacy/vector.h>
#include <uxs/iterator.h>

using namespace uxs_testsuite;

static_assert(std::is_nothrow_default_constructible<uxs::vector<T>>::value, "");
static_assert(std::is_copy_constructible<uxs::vector<T>>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::vector<T>>::value, "");
static_assert(std::is_copy_assignable<uxs::vector<T>>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::vector<T>>::value, "");
static_assert(est::is_input_iterator<uxs::vector<T>::iterator>::value, "");
static_assert(est::is_random_access_iterator<uxs::vector<T>::iterator>::value, "");
