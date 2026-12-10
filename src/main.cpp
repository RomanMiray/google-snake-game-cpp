#include "app/application.h"

#include <iostream>
#include <stdexcept>

int main()
{
    Application application;

    try
    {
        application.run();
        std::cout << "The program has finished successfully\n";
    }
    catch (const std::runtime_error& e)
    {
        std::cerr << "There is an error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}