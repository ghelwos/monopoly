#include "CGame.hpp"
#include <string>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::cerr << "Usage: monopoly <configuration.csv>" << std::endl;
        return 1;
    }

    // Changes the console output code page to UTF-8 on Windows to support special characters
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    std::string path = argv[1];

    CGame instance(path);

    instance.launch();
}