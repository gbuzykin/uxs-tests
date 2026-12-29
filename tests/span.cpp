#include "uxs_testsuite/suite.h"

#include <vector>

namespace {

ADD_TEST_CASE_2("", "span") {
    int* p = nullptr;
    const int* cp = nullptr;
    est::span<int> s(p, 10);
    est::span<const int> s2(p, 10);
    est::span<const int> s3(cp, 10);
    // est::span<int> s4(cp, 10);

    std::vector<int> v;
    est::span<int> s5(v);
    est::span<const int> s6(v);
    est::span<const int> s7(std::as_const(v));
    // est::span<int> s8(std::as_const(v));

    est::span<const int> s9(s5);
    // est::span<int> s10(s6);

    est::span<int> s11(s5);
    s11 = s5;
}

}  // namespace
