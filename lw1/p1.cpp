#include "Utils.h"
#include "Vigenere.h"

int main(const int argc, char* argv[])
{
    if (argc < 4) return 1;
    const std::wstring text = Utils::readUTF8File(argv[1]);
    const std::wstring key = Utils::stringToWstring(argv[3]);
    const std::wstring result = Vigenere::encrypt(text, key);
    Utils::writeUTF8File(argv[2], result);
    return 0;
}
