#include "Vigenere.h"
#include "Utils.h"
#include <cwctype>

namespace Vigenere
{
    std::wstring process(const std::wstring& text, const std::wstring& key, const bool isEncrypt)
    {
        std::wstring result = text;
        const int n = static_cast<int>(Utils::ALPHABET.size());
        size_t keyIdx = 0;

        for (size_t i = 0; i < text.length(); ++i)
        {
            if (Utils::isRussian(text[i]))
            {
                const int p = Utils::getCharIndex(text[i]);
                const int k = Utils::getCharIndex(key[keyIdx % key.length()]);

                const int shift = isEncrypt ? (p + k) : (p - k + n);
                const wchar_t resChar = Utils::ALPHABET[static_cast<size_t>(shift % n)];

                result[i] = std::iswupper(static_cast<wint_t>(text[i]))
                                ? static_cast<wchar_t>(std::towupper(static_cast<wint_t>(resChar)))
                                : resChar;
                keyIdx++;
            }
        }
        return result;
    }

    std::wstring encrypt(const std::wstring& text, const std::wstring& key)
    {
        return process(text, key, true);
    }

    std::wstring decrypt(const std::wstring& text, const std::wstring& key)
    {
        return process(text, key, false);
    }
}
