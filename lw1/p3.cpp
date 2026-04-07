#include "Utils.h"
#include "Cracker.h"
#include <iostream>

int main(const int argc, char* argv[])
{
    if (argc < 2) return 1;

    const std::wstring encrypted = Utils::readUTF8File(argv[1]);
    const std::wstring key = Cracker::attack(encrypted);
    std::cout << Utils::wstringToString(key) << std::endl;

    return 0;
}
