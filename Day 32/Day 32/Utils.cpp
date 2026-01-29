#pragma once
#include <iostream>
#include <string>
#include"Utils.h"
using namespace std;

 /*
 安全输入整数
 参数 prompt 是提示信息
 会一直循环直到用户输入合法整数
 */
namespace InputUtils
{
    int getIntInput(const string& prompt)
    {
        int value;
        while (true)
        {
            cout << prompt;
            cin >> value;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input, please enter a number.\n";
            }
            else
            {
                cin.ignore();
                return value;
            }
        }
    }

    /*
    输入指定范围内的整数
    参数 prompt 是提示信息，min 和 max 是范围
    会一直循环直到输入在 [min, max] 内
    */
    int getBoundedIntInput(const string& prompt, int minVal, int maxVal)
    {
        int value;
        while (true)
        {
            value = getIntInput(prompt);
            if (value >= minVal && value <= maxVal)
            {
                return value;
            }
            else 
            {
                cout << "Please enter a number between " << minVal << " and " << maxVal << ".\n";
            }
        }
    }

    /*
    输入非空字符串
    参数 prompt 是提示信息
    会一直循环直到用户输入非空内容
    */
    string getNonEmptyStringInput(const string& prompt)
    {
        string value;
        while (true)
        {
            cout << prompt;
            getline(cin, value);
            if (value.empty())
            {
                cout << "Input cannot be empty, please try again.\n";
            }
            else
            {
                return value;
            }    
        }
    }

}

