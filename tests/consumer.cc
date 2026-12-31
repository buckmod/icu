#include <unicode/regex.h>
#include <unicode/ucol.h>
#include <memory>

int main() {
    UErrorCode status = U_ZERO_ERROR;
    std::unique_ptr<UCollator, decltype(&ucol_close)> col(ucol_open("de_DE", &status), ucol_close);
    if (U_FAILURE(status) || ucol_strcoll(col.get(), u"ä", -1, u"z", -1) != UCOL_LESS)
        return 1;
    icu::RegexMatcher matcher(u"\\p{L}+", 0, status);
    const icu::UnicodeString text(u"東京");
    matcher.reset(text);
    return matcher.matches(status) && U_SUCCESS(status) ? 0 : 2;
}
