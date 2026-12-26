#pragma once

#include <exception>
#include <iostream>
#include <string>
#include <vector>

// A very small test framework, so the project needs no extra library.
//
//     TEST(NameOfTheTest) {
//         CHECK(1 + 1 == 2);
//         CHECK_THROWS(SomethingThatThrows());
//     }
namespace Testing {

    struct TestCase {
        std::string name;
        void (*function)();
    };

    inline std::vector<TestCase>& AllTests() {
        static std::vector<TestCase> tests;
        return tests;
    }

    inline int& FailureCount() {
        static int failures = 0;
        return failures;
    }

    struct Registrar {
        Registrar(const char* name, void (*function)()) { AllTests().push_back({ name, function }); }
    };

    inline void Check(bool passed, const char* expression, const char* file, int line) {
        if (!passed) {
            FailureCount()++;
            std::cout << "  FAILED: " << expression << "  (" << file << ":" << line << ")\n";
        }
    }
}

#define TEST(name) \
    static void name(); \
    static const Testing::Registrar name##Registrar(#name, name); \
    static void name()

#define CHECK(expression) Testing::Check(static_cast<bool>(expression), #expression, __FILE__, __LINE__)

#define CHECK_THROWS(expression) \
    do { \
        bool thrown = false; \
        try { (void)(expression); } catch (const std::exception&) { thrown = true; } \
        Testing::Check(thrown, "should throw: " #expression, __FILE__, __LINE__); \
    } while (false)
