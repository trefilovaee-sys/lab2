#pragma once

#include <cstdint>
#include <ostream>
#include <string>
#include <tuple>
#include <vector>

using Ip = std::tuple<uint8_t, uint8_t, uint8_t, uint8_t>;
using IpPool = std::vector<Ip>;

std::vector<std::string> split(const std::string &str, char d);

Ip parse_ip(const std::string &ip_str);

void sort_reverse_lexicographically(IpPool &pool);

std::ostream &operator<<(std::ostream &os, const Ip &ip);

IpPool filter_by_first_byte(const IpPool &pool, uint8_t b1);
IpPool filter_by_first_two_bytes(const IpPool &pool, uint8_t b1, uint8_t b2);
IpPool filter_by_any_byte(const IpPool &pool, uint8_t b);