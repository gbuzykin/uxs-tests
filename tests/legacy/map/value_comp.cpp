#include "uxs_testsuite/suite.h"

#include <uxs-legacy/map.h>

namespace {

ADD_TEST_CASE_2("", "map") {
    uxs::map<int, int> m;
    auto comp = m.value_comp();
    auto b = comp(std::make_pair(4, 2), std::make_pair(2, 3));
    (void)b;
}

}  // namespace
