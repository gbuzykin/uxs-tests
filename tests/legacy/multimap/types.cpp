#include "uxs_testsuite/suite.h"

#include <uxs-legacy/multimap.h>
#include <uxs/iterator.h>

using uxs_testsuite::TestType;

STATIC_VERIFY(std::is_nothrow_default_constructible<uxs::multimap<TestType, std::string>>::value);
STATIC_VERIFY(std::is_copy_constructible<uxs::multimap<TestType, std::string>>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<uxs::multimap<TestType, std::string>>::value);
STATIC_VERIFY(std::is_copy_assignable<uxs::multimap<TestType, std::string>>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<uxs::multimap<TestType, std::string>>::value);
STATIC_VERIFY(est::is_input_iterator<uxs::multimap<TestType, std::string>::iterator>::value == true);
STATIC_VERIFY(est::is_random_access_iterator<uxs::multimap<TestType, std::string>::iterator>::value == false);
