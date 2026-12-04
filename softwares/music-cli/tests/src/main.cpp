#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>

#include <ctime>
#include <iostream>
#include <random>
#include <string>

unsigned int TEST_SEED = static_cast<unsigned int>(std::time(nullptr));

int main(int argc, char **argv)
{
    int write = 1;

    for (int read = 1; read < argc; ++read)
    {
        std::string arg(argv[read]);

        if (arg.rfind("--seed=", 0) == 0)
            TEST_SEED = static_cast<unsigned int>(std::stoul(arg.substr(7)));
        else
            argv[write++] = argv[read];
    }

    argc = write;
    argv[argc] = nullptr;

    std::cout << "\e[33m[seed...]\e[0m " << TEST_SEED << '\n';

    doctest::Context context;
    context.applyCommandLine(argc, argv);
    return context.run();
}
