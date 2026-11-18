#include "uxs_testsuite/types.h"

#include <uxs-legacy/set.h>
#include <uxs/iterator.h>

using namespace uxs_testsuite;

static_assert(std::is_nothrow_default_constructible<uxs::set<T>>::value, "");
static_assert(std::is_copy_constructible<uxs::set<T>>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::set<T>>::value, "");
static_assert(std::is_copy_assignable<uxs::set<T>>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::set<T>>::value, "");
static_assert(est::is_input_iterator<uxs::set<T>::iterator>::value == true, "");
static_assert(est::is_random_access_iterator<uxs::set<T>::iterator>::value == false, "");
