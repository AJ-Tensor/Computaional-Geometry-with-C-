#include "tests/TestFramework.h"

#include <cstddef>
#include <exception>

// Runs every TEST. The exit code is 0 only if all of them pass.
int main() {
    std::size_t failedTests = 0;
    for (const Testing::TestCase& test : Testing::AllTests()) {
        const int before = Testing::FailureCount();
        try {
            test.function();
        }
        catch (const std::exception& error) {
            Testing::FailureCount()++;
            std::cout << "  FAILED: unexpected exception: " << error.what() << '\n';
        }
        const bool passed = Testing::FailureCount() == before;
        failedTests += passed ? 0u : 1u;
        std::cout << (passed ? "[ ok ] " : "[FAIL] ") << test.name << '\n';
    }
    std::cout << '\n' << Testing::AllTests().size() - failedTests << " of " << Testing::AllTests().size() << " tests passed\n";
    return failedTests == 0 ? 0 : 1;
}
