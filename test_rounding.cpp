// Build with the library, e.g. g++ bigdecimal.cpp test_rounding.cpp -o test_rounding
#include <stdio.h>
#include "bigdecimal.h"

static int check(const char *input, int scale, int mode, const char *expected)
{
    VP_HANDLE value = VpAlloc(input, 48);
    VP_HANDLE result = VpAlloc(expected, 48);
    VpScaleRound2(value, scale, mode);
    int failed = VpCmp(value, result) != 0;
    if (failed) {
        fprintf(stderr, "%s at scale %d with mode %d: expected %s, got ",
                input, scale, mode, expected);
        VpPrintF(stderr, value);
        fprintf(stderr, "\n");
    }
    VpFree(&value);
    VpFree(&result);
    return failed;
}

int main()
{
    int errors = 0;
    errors += check("1.001", 0, VP_ROUND_CEIL, "2");
    errors += check("-1.001", 0, VP_ROUND_FLOOR, "-2");
    errors += check("1.001", 0, VP_ROUND_FLOOR, "1");
    errors += check("-1.001", 0, VP_ROUND_CEIL, "-1");
    errors += check("-0.000001", 2, VP_ROUND_UP, "-0.01");
    errors += check("1.000000000000000001", 0, VP_ROUND_UP, "2");
    errors += check("0.00000000000001", 0, VP_ROUND_UP, "1");
    errors += check("1", -15, VP_ROUND_UP, "1000000000000000");
    errors += check("100", -2, VP_ROUND_UP, "100");
    errors += check("2.5", 0, VP_ROUND_HALF_EVEN, "2");
    errors += check("3.5", 0, VP_ROUND_HALF_EVEN, "4");
    errors += check("2.500000000000000001", 0, VP_ROUND_HALF_EVEN, "3");
    return errors != 0;
}
