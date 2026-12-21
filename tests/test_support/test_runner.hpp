#pragma once

#include <functional>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <utility>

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

            throw std::runtime_error(message.str());
        }
    }

    struct TestCase
    {
        std::string name;
        std::function<void()> function;
    };

    class TestRunner
    {
    public:
        void add(const std::string& name, std::function<void()> function)
        {
            tests.push_back({name, std::move(function)});
        }

        int run()
        {
            std::size_t passed = 0;
            std::size_t failed = 0;

            std::cout << "\nGRIMOIRE TESTS\n";
            std::cout << "==============\n";

            for(const auto& test : tests) 
            {
                try
                {
                    test.function();

                    passed ++;
                    std::cout << "[PASS] " << test.name << '\n';
                }catch(const std::exception& error)
                {
                    failed ++;
                    std::cout << "[FAIL] " << test.name
                              << ": " << error.what() << '\n';
                }
            }

            std::cout << "\nResults: "
                      << passed << " passed, "
                      << failed << " failed.\n";

            return failed == 0 ? 0 : 1;
        }

    private:
        std::vector<TestCase> tests;
    };
}

#define REQUIRE(expression) \
    ::test::require( \
        static_cast<bool>(expression), \
        #expression, \
        __FILE__, \
        __LINE__ \
    )

#define REQUIRE_THROWS_AS(expression, exceptionType) \
    do \
    { \
        bool caughtExpectedException = false; \
        try \
        { \
            expression; \
        } \
        catch (const exceptionType&) \
        { \
            caughtExpectedException = true; \
        } \
        catch (...) \
        { \
        } \
        REQUIRE(caughtExpectedException); \
    }while(false)
