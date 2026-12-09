
#pragma once

#include <iostream>
#include <string>


class TestRunner
{
public:

    void Check(bool condition, const std::string& testName);

private:
    int FailedTests = 0;
};

