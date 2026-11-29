#include <iostream>
#include "tarros/core.h"

int main()
{
    std::cout << "TARROS" << '\n';
    std::cout << "Core version: " << tarros_core_version() << '\n';

    return 0;
}
