#include "uxs_testsuite/types.h"

#include <uxs-legacy/map.h>
#include <uxs/iterator.h>

using namespace uxs_testsuite;

static_assert(std::is_nothrow_default_constructible<uxs::map<T, std::string>>::value, "");
static_assert(std::is_copy_constructible<uxs::map<T, std::string>>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::map<T, std::string>>::value, "");
static_assert(std::is_copy_assignable<uxs::map<T, std::string>>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::map<T, std::string>>::value, "");
static_assert(est::is_input_iterator<uxs::map<T, std::string>::iterator>::value == true, "");
static_assert(est::is_random_access_iterator<uxs::map<T, std::string>::iterator>::value == false, "");
