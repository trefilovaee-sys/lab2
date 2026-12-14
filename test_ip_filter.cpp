#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MAIN
#define BOOST_TEST_MODULE test_ip_filter

#include "ip_filter.h"
#include <boost/test/unit_test.hpp>
#include <sstream>

BOOST_AUTO_TEST_SUITE(test_ip_filter)

BOOST_AUTO_TEST_CASE(test_split_basic)
{
    auto parts = split("1.2.3.4", '.');
    BOOST_REQUIRE_EQUAL(parts.size(), 4u);
    BOOST_CHECK_EQUAL(parts[0], "1");
    BOOST_CHECK_EQUAL(parts[1], "2");
    BOOST_CHECK_EQUAL(parts[2], "3");
    BOOST_CHECK_EQUAL(parts[3], "4");
}

BOOST_AUTO_TEST_CASE(test_parse_ip)
{
    auto ip = parse_ip("46.70.113.73");
    BOOST_CHECK_EQUAL(std::get<0>(ip), 46);
    BOOST_CHECK_EQUAL(std::get<1>(ip), 70);
    BOOST_CHECK_EQUAL(std::get<2>(ip), 113);
    BOOST_CHECK_EQUAL(std::get<3>(ip), 73);
}

BOOST_AUTO_TEST_CASE(test_parse_ip_invalid)
{
    BOOST_CHECK_THROW(parse_ip("1.2.3"), std::invalid_argument);
    BOOST_CHECK_THROW(parse_ip("1.2.3.4.5"), std::invalid_argument);
    BOOST_CHECK_THROW(parse_ip("256.0.0.1"), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(test_reverse_lexicographic_sort)
{
    IpPool pool = {
        parse_ip("1.1.1.1"),
        parse_ip("1.2.1.1"),
        parse_ip("1.10.1.1")
    };
    sort_reverse_lexicographically(pool);

    BOOST_CHECK(pool[0] == parse_ip("1.10.1.1"));
    BOOST_CHECK(pool[1] == parse_ip("1.2.1.1"));
    BOOST_CHECK(pool[2] == parse_ip("1.1.1.1"));
}

BOOST_AUTO_TEST_CASE(test_filter_by_first_two_bytes)
{
    IpPool pool = {
        parse_ip("46.70.1.1"),
        parse_ip("46.70.113.73"),
        parse_ip("46.71.1.1"),
        parse_ip("1.70.1.1")
    };
    auto filtered = filter_by_first_two_bytes(pool, 46, 70);
    BOOST_REQUIRE_EQUAL(filtered.size(), 2u);
    BOOST_CHECK(filtered[0] == parse_ip("46.70.1.1"));
    BOOST_CHECK(filtered[1] == parse_ip("46.70.113.73"));
}

BOOST_AUTO_TEST_CASE(test_filter_by_any_byte)
{
    IpPool pool = {
        parse_ip("46.70.1.1"),
        parse_ip("1.46.1.1"),
        parse_ip("1.1.46.1"),
        parse_ip("1.1.1.46"),
        parse_ip("2.2.2.2")
    };
    auto filtered = filter_by_any_byte(pool, 46);
    BOOST_CHECK_EQUAL(filtered.size(), 4u);
}

BOOST_AUTO_TEST_SUITE_END()