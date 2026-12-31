#include <unicode/ucol.h>

int main() {
    UErrorCode status = U_ZERO_ERROR;
    UCollator* collator = ucol_open("de_DE", &status);
    if (U_FAILURE(status))
        return 1;
    ucol_close(collator);
    return 0;
}
