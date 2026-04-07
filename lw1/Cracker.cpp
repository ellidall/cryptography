#include "Cracker.h"
#include "Utils.h"
#include <map>
#include <cmath>
#include <cwctype>
#include <vector>

namespace Cracker
{
    const std::vector RUS_FREQS = {
        0.0801, 0.0159, 0.0454, 0.0170, 0.0298, 0.0845, 0.0004, 0.0094, 0.0165, 0.0735, 0.0121, 0.0349, 0.0440, 0.0321,
        0.0670, 0.1097, 0.0281, 0.0473, 0.0547, 0.0626, 0.0262, 0.0026, 0.0097, 0.0048, 0.0144, 0.0073, 0.0036, 0.0004,
        0.0190, 0.0174, 0.0032, 0.0064, 0.0201
    };

    double calculateIC(const std::wstring& text)
    {
        if (text.length() <= 1) return 0.0;
        std::map<wchar_t, size_t> counts;
        for (const wchar_t c : text) counts[c]++;
        double ic = 0.0;
        for (auto const& [ch, count] : counts)
        {
            ic += static_cast<double>(count * (count - 1));
        }
        return ic / static_cast<double>(text.length() * (text.length() - 1));
    }

    std::wstring attack(const std::wstring& ciphertext)
    {
        std::wstring filtered;
        for (const wchar_t c : ciphertext)
        {
            if (Utils::isRussian(c))
            {
                filtered += static_cast<wchar_t>(std::towlower(static_cast<wint_t>(c)));
            }
        }

        if (filtered.empty()) return L"";

        int bestLen = 1;
        const double thresholdIC = 0.045;

        for (int len = 1; len <= 20; ++len)
        {
            double avgIC = 0.0;
            for (int i = 0; i < len; ++i)
            {
                std::wstring sub;
                for (size_t j = static_cast<size_t>(i); j < filtered.length(); j += static_cast<size_t>(len))
                {
                    sub += filtered[j];
                }
                avgIC += calculateIC(sub);
            }
            avgIC /= static_cast<double>(len);

            if (avgIC > thresholdIC)
            {
                bestLen = len;
                break;
            }
        }

        std::wstring key = L"";
        const int n = static_cast<int>(Utils::ALPHABET.size());

        for (int i = 0; i < bestLen; ++i)
        {
            std::wstring sub;
            for (size_t j = static_cast<size_t>(i); j < filtered.length(); j += static_cast<size_t>(bestLen))
            {
                sub += filtered[j];
            }

            int bestShift = 0;
            double minChiSq = 1e10;

            for (int shift = 0; shift < n; ++shift)
            {
                double chiSq = 0.0;
                std::vector<double> observedCounts(static_cast<size_t>(n), 0.0);
                for (const wchar_t c : sub)
                {
                    const int p = (Utils::getCharIndex(c) - shift + n) % n;
                    observedCounts[static_cast<size_t>(p)] += 1.0;
                }

                for (int j = 0; j < n; ++j)
                {
                    const double expected = static_cast<double>(sub.length()) * RUS_FREQS[static_cast<size_t>(j)];
                    const double observed = observedCounts[static_cast<size_t>(j)];
                    chiSq += ((observed - expected) * (observed - expected)) / (expected + 0.0001);
                }

                if (chiSq < minChiSq)
                {
                    minChiSq = chiSq;
                    bestShift = shift;
                }
            }
            key += Utils::ALPHABET[static_cast<size_t>(bestShift)];
        }
        return key;
    }
}
