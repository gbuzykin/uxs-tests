#include "uxs_testsuite/suite.h"

#include <uxs/db/value.h>
#include <uxs/string_view.h>

#include <exception>
#include <initializer_list>
#include <limits>
#include <list>
#include <vector>

namespace {

int test_exception_safety() {
    std::string_view bad_str("A", std::numeric_limits<size_t>::max());
    // bad string init & assignment
    try {
        uxs::db::value v(bad_str);
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        uxs::db::value v;
        v = bad_str;
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    // initialize with array with bad string (from random access range)
    try {
        std::vector<std::string_view> init{"1", "2", "3", bad_str};
        uxs::db::value v(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::vector<std::string_view> init{"1", "2", "3", bad_str};
        uxs::db::value v(uxs::db::array_tag, init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    // initialize with array with bad string (from generic access range)
    try {
        std::list<std::string_view> init{"1", "2", "3", bad_str};
        uxs::db::value v(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::list<std::string_view> init{"1", "2", "3", bad_str};
        uxs::db::value v(uxs::db::array_tag, init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    // assignment of array with bad string
    try {
        std::vector<std::string_view> init{"1", "2", "3", bad_str};
        uxs::db::value v{"1", "2", "3"};
        v.assign(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::vector<std::string_view> init{"1", bad_str};
        uxs::db::value v{"1", "2", "3"};
        v.assign(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    // initialize with object with bad string
    try {
        std::vector<std::pair<std::string_view, std::string_view>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {bad_str, "D"}};
        uxs::db::value v(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::vector<std::pair<std::string_view, std::string_view>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {bad_str, "D"}};
        uxs::db::value v(uxs::db::object_tag, init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::vector<std::pair<std::string_view, std::string_view>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {"4", bad_str}};
        uxs::db::value v(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::vector<std::pair<std::string_view, std::string_view>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {"4", bad_str}};
        uxs::db::value v(uxs::db::object_tag, init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    // initialize with object initializer with bad string
    try {
        std::initializer_list<std::pair<std::string_view, uxs::db::value>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {bad_str, "D"}};
        uxs::db::value v(uxs::db::object_tag, init);
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    // assignment of object with bad string
    try {
        std::vector<std::pair<std::string_view, std::string_view>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {bad_str, "D"}};
        uxs::db::value v{{"1", "A"}, {"2", "B"}, {"3", "C"}};
        v.assign(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::vector<std::pair<std::string_view, std::string_view>> init{{"1", "A"}, {bad_str, "D"}};
        uxs::db::value v{{"1", "A"}, {"2", "B"}, {"3", "C"}};
        v.assign(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::vector<std::pair<std::string_view, std::string_view>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {"4", bad_str}};
        uxs::db::value v{{"1", "A"}, {"2", "B"}, {"3", "C"}};
        v.assign(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::vector<std::pair<std::string_view, std::string_view>> init{{"1", "A"}, {"4", bad_str}};
        uxs::db::value v{{"1", "A"}, {"2", "B"}, {"3", "C"}};
        v.assign(init.begin(), init.end());
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    // append object initializer with bad string
    try {
        std::initializer_list<std::pair<std::string_view, uxs::db::value>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {bad_str, "D"}};
        uxs::db::value v;
        v.append(uxs::db::object_tag, init);
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    try {
        std::initializer_list<std::pair<std::string_view, uxs::db::value>> init{
            {"1", "A"}, {"2", "B"}, {"3", "C"}, {bad_str, "D"}};
        uxs::db::value v{{"1", "A"}, {"2", "B"}, {"3", "C"}};
        v.append(uxs::db::object_tag, init);
        VERIFY(false);
    } catch (const std::exception& e) { (void)e; }
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "db::value", test_exception_safety);
