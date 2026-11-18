#include "uxs_testsuite/types.h"

#include <uxs-legacy/multimap.h>
#include <uxs/iterator.h>

using namespace uxs_testsuite;

static_assert(std::is_nothrow_default_constructible<uxs::multimap<T, std::string>>::value, "");
static_assert(std::is_copy_constructible<uxs::multimap<T, std::string>>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::multimap<T, std::string>>::value, "");
static_assert(std::is_copy_assignable<uxs::multimap<T, std::string>>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::multimap<T, std::string>>::value, "");
static_assert(est::is_input_iterator<uxs::multimap<T, std::string>::iterator>::value == true, "");
static_assert(est::is_random_access_iterator<uxs::multimap<T, std::string>::iterator>::value == false, "");
