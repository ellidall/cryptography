#pragma once
#include <string>

namespace Utils
{
    inline const std::wstring ALPHABET = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";

    std::wstring readUTF8File(const std::string& filename);

    void writeUTF8File(const std::string& filename, const std::wstring& content);

    std::wstring stringToWstring(const std::string& str);

    std::string wstringToString(const std::wstring& wstr);

    int getCharIndex(wchar_t c);

    bool isRussian(wchar_t c);
}
