#include "ip_filter.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>

// ("",  '.') -> [""]
// ("11", '.') -> ["11"]
// ("..", '.') -> ["", "", ""]
// ("11.", '.') -> ["11", ""]
// (".11", '.') -> ["", "11"]
// ("11.22", '.') -> ["11", "22"]
std::vector<std::string> split(const std::string &str, char d)
{
    std::vector<std::string> r;

    std::string::size_type start = 0;
    std::string::size_type stop = str.find_first_of(d);
    while(stop != std::string::npos)
    {
        r.push_back(str.substr(start, stop - start));

        start = stop + 1;
        stop = str.find_first_of(d, start);
    }

    r.push_back(str.substr(start));

    return r;
}

Ip parse_ip(const std::string &ip_str)
{
    auto parts = split(ip_str, '.');
    if (parts.size() != 4)
    {
        throw std::invalid_argument("Invalid IP: " + ip_str);
    }

    auto to_byte = [](const std::string &s) -> uint8_t {
        auto value = std::stoi(s);
        if (value < 0 || value > 255)
        {
            throw std::invalid_argument("Byte out of range: " + s);
        }
        return static_cast<uint8_t>(value);
    };

    return std::make_tuple(
        to_byte(parts[0]),
        to_byte(parts[1]),
        to_byte(parts[2]),
        to_byte(parts[3])
    );
}

void sort_reverse_lexicographically(IpPool &pool)
{
    // TODO reverse lexicographically sort
    // std::greater<> даёт обратный порядок; сравнение идёт по числам.
    std::sort(pool.begin(), pool.end(), std::greater<>());
}

std::ostream &operator<<(std::ostream &os, const Ip &ip)
{
    os << static_cast<int>(std::get<0>(ip)) << '.'
       << static_cast<int>(std::get<1>(ip)) << '.'
       << static_cast<int>(std::get<2>(ip)) << '.'
       << static_cast<int>(std::get<3>(ip));
    return os;
}

IpPool filter_by_first_byte(const IpPool &pool, uint8_t b1)
{
    // TODO filter by first byte and output
    // ip = filter(1)
    IpPool result;
    auto pred = [b1](const Ip &ip) {
        return std::get<0>(ip) == b1;
    };
    std::copy_if(pool.begin(), pool.end(), std::back_inserter(result), pred);
    return result;
}

IpPool filter_by_first_two_bytes(const IpPool &pool, uint8_t b1, uint8_t b2)
{
    // TODO filter by first and second bytes and output
    // ip = filter(46, 70)
    IpPool result;
    auto pred = [b1, b2](const Ip &ip) {
        return std::get<0>(ip) == b1 && std::get<1>(ip) == b2;
    };
    std::copy_if(pool.begin(), pool.end(), std::back_inserter(result), pred);
    return result;
}

IpPool filter_by_any_byte(const IpPool &pool, uint8_t b)
{
    // TODO filter by any byte and output
    // ip = filter_any(46)
    IpPool result;
    auto pred = [b](const Ip &ip) {
        return std::get<0>(ip) == b || std::get<1>(ip) == b ||
               std::get<2>(ip) == b || std::get<3>(ip) == b;
    };
    std::copy_if(pool.begin(), pool.end(), std::back_inserter(result), pred);
    return result;
}