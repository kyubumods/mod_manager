// Text for the Mods page: its sizes, and strings cut or wrapped to fit a width that the caller measures.
#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace text {

constexpr float kTitleSize = 24.0f;        // the page's title
constexpr float kBodySize = 18.0f;

// The longest prefix of `s` that fits in `max_width` with "..." after it, or `s` whole when it fits. `width_of(wstring)` gives
// a width; it is monotone enough that a binary search on the length finds the cut.
template <typename WidthFn>
std::wstring fit(const std::wstring& s, float max_width, WidthFn width_of) {
    if (width_of(s) <= max_width) return s;
    const std::wstring dots = L"...";
    if (width_of(dots) > max_width) return L"";
    size_t lo = 0, hi = s.size();   // the prefix of length lo fits; hi does not
    while (hi - lo > 1) {
        const size_t mid = (lo + hi) / 2;
        if (width_of(s.substr(0, mid) + dots) <= max_width) lo = mid;
        else hi = mid;
    }
    return s.substr(0, lo) + dots;
}

// `s` broken into lines no wider than `max_width` at word gaps (a word wider than the line is cut with fit()). Newlines in `s` end a line.
template <typename WidthFn>
std::vector<std::wstring> wrap(const std::wstring& s, float max_width, WidthFn width_of) {
    std::vector<std::wstring> out;
    size_t pos = 0;
    while (pos <= s.size()) {
        size_t nl = s.find(L'\n', pos);
        if (nl == std::wstring::npos) nl = s.size();
        const std::wstring para = s.substr(pos, nl - pos);
        std::wstring line;
        size_t at = 0;
        while (at < para.size()) {
            size_t sp = para.find(L' ', at);
            if (sp == std::wstring::npos) sp = para.size();
            const std::wstring word = para.substr(at, sp - at);
            at = sp + 1;
            if (word.empty()) continue;
            const std::wstring tryline = line.empty() ? word : line + L" " + word;
            if (line.empty() || width_of(tryline) <= max_width) {
                line = tryline;
            } else {
                out.push_back(line);
                line = word;
            }
            if (width_of(line) > max_width) {   // one word wider than the line
                out.push_back(fit(line, max_width, width_of));
                line.clear();
            }
        }
        if (!line.empty() || para.empty()) out.push_back(line);
        if (nl == s.size()) break;
        pos = nl + 1;
    }
    return out;
}

// wrap(), but in at most `max_lines` lines: what does not fit is cut from the last line, which ends in "...".
template <typename WidthFn>
std::vector<std::wstring> wrap_capped(const std::wstring& s, float max_width, size_t max_lines, WidthFn width_of) {
    std::vector<std::wstring> out = wrap(s, max_width, width_of);
    if (max_lines == 0 || out.size() <= max_lines) return out;
    std::wstring rest = out[max_lines - 1];
    for (size_t i = max_lines; i < out.size(); ++i) rest += L" " + out[i];
    out.resize(max_lines);
    out.back() = fit(rest, max_width, width_of);   // rest is wider than the line, since the next word did not fit
    return out;
}

}  // namespace text
