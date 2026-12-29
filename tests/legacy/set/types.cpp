#include "uxs_testsuite/suite.h"

#include <uxs-legacy/set.h>
#include <uxs/iterator.h>

using uxs_testsuite::TestType;

STATIC_VERIFY(std::is_nothrow_default_constructible<uxs::set<TestType>>::value);
STATIC_VERIFY(std::is_copy_constructible<uxs::set<TestType>>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<uxs::set<TestType>>::value);
STATIC_VERIFY(std::is_copy_assignable<uxs::set<TestType>>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<uxs::set<TestType>>::value);
STATIC_VERIFY(est::is_input_iterator<uxs::set<TestType>::iterator>::value == true);
STATIC_VERIFY(est::is_random_access_iterator<uxs::set<TestType>::iterator>::value == false);
