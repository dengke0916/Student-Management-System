#pragma once
#include <iostream>
#include <string>
#include <limits>
using namespace std;

namespace InputUtils
{
    int getIntInput(const string& prompt);
    string getNonEmptyStringInput(const std::string& prompt);
    int getBoundedIntInput(const string& prompt, int min, int max);
}