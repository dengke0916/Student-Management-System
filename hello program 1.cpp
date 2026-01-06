#include <iostream>
#include "Person.h"
#include "Book.h"

int main()
{
    Person d("dengke", 21);

    Book s("Living", "Yu Hua", 20);
    s.printinfo();
    d.printInfo();
    return 0;
}
