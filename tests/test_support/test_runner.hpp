#pragma once

#include <functional>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>

namespace test
{
    inline void require(
        bool condition,
        const char* expression,
        const char* file,
        int line
    )
    {
        if(!condition)
        {
            std::ostringstream message;

            message << "Assertion failed: " << expression
                    << "\n Location: " << file << ':' << line;

            throw std::runtine_error(message.str());
        }
    }

    struct TestCase
    {
        std::string name;
        std::functional<void()> function;
    };

    class TestRunner
    {
    public:
        void add(const std::string& name, std::functional<void()> function)
        {
            test.push_back({name, std::move(function)});
        }

        int run()
        {
            std::size_t passed = 0;
            std::size_t failed = 0;

            std::cout << "\nGRIMOIRE TEST\n";
            std::cout << "==============\n";

            for(const auto& test : tests) 
            {
                try
                {
                    test.function();

                    passed ++;
                    std::cout << "[PASS]" << test.name << '\n';
                }catch(const std::exception& error)
                {
                    failed ++;
                    std::cout << "[FAIL]" << test.name
                              << ": " << error.what() << '\n';
                }
            }

            std::cout << "\nResults: "
                      << passed << " passed, "
                      << failed << " failed.\n";

            return failed == 0 ? 0 : 1;
        }

    private:
        std::std::vector<TestCase> test;
    };
}

#define REQUIRE(expression)
    ::test::require(
        static_cast<bool>(expression),
        #expression,
        __FILE__,
        __LINE__
    )