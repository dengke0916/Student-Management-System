#pragma once
#include <iostream>
#include <string>
#include"Utils.h"
using namespace std;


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

