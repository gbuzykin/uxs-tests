#include "uxs_testsuite/types.h"

#include <uxs-legacy/list.h>
#include <uxs/iterator.h>

using namespace uxs_testsuite;

static_assert(std::is_nothrow_default_constructible<uxs::list<T>>::value, "");
static_assert(std::is_copy_constructible<uxs::list<T>>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::list<T>>::value, "");
static_assert(std::is_copy_assignable<uxs::list<T>>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::list<T>>::value, "");
static_assert(est::is_input_iterator<uxs::list<T>::iterator>::value == true, "");
static_assert(est::is_random_access_iterator<uxs::list<T>::iterator>::value == false, "");
