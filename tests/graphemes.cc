#include <unicode/brkiter.h>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <vector>

int main() {
    const char* path = std::getenv("GRAPHEME_TEST");
    if (!path)
        return 1;
    std::ifstream input(path);
    UErrorCode status = U_ZERO_ERROR;
    std::unique_ptr<icu::BreakIterator> it(
        icu::BreakIterator::createCharacterInstance(icu::Locale::getRoot(), status));
    if (!it || U_FAILURE(status))
        return 2;
    unsigned line = 0, cases = 0;
    for (std::string row; std::getline(input, row);) {
        ++line;
        std::istringstream fields(row.substr(0, row.find('#')));
        icu::UnicodeString text;
        std::vector<int32_t> expected;
        for (std::string token; fields >> token;) {
            if (token == "÷")
                expected.push_back(text.length());
            else if (token != "×")
                text.append(static_cast<UChar32>(std::stoul(token, nullptr, 16)));
        }
        if (expected.empty())
            continue;
        ++cases;
        it->setText(text);
        std::vector<int32_t> actual;
        for (int32_t i = it->first(); i != icu::BreakIterator::DONE; i = it->next())
            actual.push_back(i);
        if (actual != expected) {
            std::cerr << "Unexpected boundary on line " << line << '\n';
            return 3;
        }
    }
    std::cout << cases << " grapheme cases\n";
    return !input.eof() || cases == 0;
}
