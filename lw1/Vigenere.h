#pragma once
#include <string>

namespace Vigenere
{
    std::wstring encrypt(const std::wstring& text, const std::wstring& key);

    std::wstring decrypt(const std::wstring& text, const std::wstring& key);
}
