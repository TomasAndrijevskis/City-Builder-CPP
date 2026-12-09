
#include "TestRunner.h"

void TestRunner::Check(bool condition, const std::string& testName)
{
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << testName << '\n';

    if (!condition) ++FailedTests;
}