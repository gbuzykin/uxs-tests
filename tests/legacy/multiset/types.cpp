#include "uxs_testsuite/types.h"

#include <uxs-legacy/multiset.h>
#include <uxs/iterator.h>

using namespace uxs_testsuite;

static_assert(std::is_nothrow_default_constructible<uxs::multiset<T>>::value, "");
static_assert(std::is_copy_constructible<uxs::multiset<T>>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::multiset<T>>::value, "");
static_assert(std::is_copy_assignable<uxs::multiset<T>>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::multiset<T>>::value, "");
static_assert(est::is_input_iterator<uxs::multiset<T>::iterator>::value == true, "");
static_assert(est::is_random_access_iterator<uxs::multiset<T>::iterator>::value == false, "");
