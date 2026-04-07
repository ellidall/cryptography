#include "Utils.h"
#include <fstream>
#include <codecvt>
#include <locale>
#include <cwctype>

namespace Utils
{
    std::wstring readUTF8File(const std::string& filename)
    {
        std::wifstream wif(filename, std::ios::binary);
        wif.imbue(std::locale(std::locale(), new std::codecvt_utf8<wchar_t>));
        return std::wstring((std::istreambuf_iterator<wchar_t>(wif)), std::istreambuf_iterator<wchar_t>());
    }

    void writeUTF8File(const std::string& filename, const std::wstring& content)
    {
        std::wofstream wof(filename, std::ios::binary);
        wof.imbue(std::locale(std::locale(), new std::codecvt_utf8<wchar_t>));
        wof << content;
    }

    std::wstring stringToWstring(const std::string& str)
    {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
        return converter.from_bytes(str);
    }

    std::string wstringToString(const std::wstring& wstr)
    {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
        return converter.to_bytes(wstr);
    }

    int getCharIndex(const wchar_t c)
    {
        const size_t pos = ALPHABET.find(static_cast<wchar_t>(std::towlower(c)));
        return (pos == std::wstring::npos) ? -1 : static_cast<int>(pos);
    }

    bool isRussian(const wchar_t c)
    {
        return getCharIndex(c) != -1;
    }
}
