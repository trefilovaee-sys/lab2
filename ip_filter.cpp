#include "ip_filter.h"

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>

int main(int, char const *[])
{
    try
    {
        IpPool ip_pool;

        for(std::string line; std::getline(std::cin, line);)
        {
            auto v = split(line, '\t');
            if (v.empty())
            {
                continue;
            }
            ip_pool.push_back(parse_ip(v.at(0)));
        }

        sort_reverse_lexicographically(ip_pool);

        for (const auto &ip : ip_pool)
        {
            std::cout << ip << std::endl;
        }

        // 222.173.235.246
        // 222.130.177.64
        // 222.82.198.61
        // ...
        // 1.70.44.170
        // 1.29.168.152
        // 1.1.234.8

        auto filtered1 = filter_by_first_byte(ip_pool, 1);
        for (const auto &ip : filtered1)
        {
            std::cout << ip << std::endl;
        }

        // 1.231.69.33
        // 1.87.203.225
        // 1.70.44.170
        // 1.29.168.152
        // 1.1.234.8

        auto filtered2 = filter_by_first_two_bytes(ip_pool, 46, 70);
        for (const auto &ip : filtered2)
        {
            std::cout << ip << std::endl;
        }

        // 46.70.225.39
        // 46.70.147.26
        // 46.70.113.73
        // 46.70.29.76

        auto filtered3 = filter_by_any_byte(ip_pool, 46);
        for (const auto &ip : filtered3)
        {
            std::cout << ip << std::endl;
        }

        // 186.204.34.46
        // 186.46.222.194
        // 185.46.87.231
        // 185.46.86.132
        // 185.46.86.131
        // 185.46.86.131
        // 185.46.86.22
        // 185.46.85.204
        // 185.46.85.78
        // 68.46.218.208
        // 46.251.197.23
        // 46.223.254.56
        // 46.223.254.56
        // 46.182.19.219
        // 46.161.63.66
        // 46.161.61.51
        // 46.161.60.92
        // 46.161.60.35
        // 46.161.58.202
        // 46.161.56.241
        // 46.161.56.203
        // 46.161.56.174
        // 46.161.56.106
        // 46.161.56.106
        // 46.101.163.119
        // 46.101.127.145
        // 46.70.225.39
        // 46.70.147.26
        // 46.70.113.73
        // 46.70.29.76
        // 46.55.46.98
        // 46.49.43.85
        // 39.46.86.85
        // 5.189.203.46
    }
    catch(const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}