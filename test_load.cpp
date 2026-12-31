// Build with the library, e.g. g++ bigdecimal.cpp test_load.cpp -o test_load
#include <stdio.h>
#include <string.h>
#include "bigdecimal.h"

static int check(const char *first, const char *next, const char *scientific)
{
    VP_HANDLE value = VpMemAlloc(64);
    VP_HANDLE fresh = VpAlloc(next, 64);
    char fixed[128], exp[128];
    int failed = VpIsInvalid(value) || VpIsInvalid(fresh)
              || VpLoad(value, first) != value || VpLoad(value, next) != value;
    if (!failed) {
        VpToStringF(value, fixed);
        VpToStringE(value, exp);
        failed = VpCmp(value, fresh) != 0 || strcmp(fixed, next) != 0
              || strcmp(exp, scientific) != 0;
    }
    if (failed)
        fprintf(stderr, "loading %s after %s differs from a fresh value\n", next, first);
    VpFree(&value);
    VpFree(&fresh);
    return failed;
}

int main()
{
    VpSetDigitLeader(0);
    VpSetDigitSeparationCount(0);
    // Normalizing a leading zero group can leave digits beyond the current precision.
    int errors = check("0.000000001", "2.01", "0.201E1");
    errors += check("0.0001", "-1234567891", "-0.1234567891E10");
    errors += check("0.1", "2.01", "0.201E1");
    errors += check("1.000000001", "2.01", "0.201E1");
    return errors != 0;
}
