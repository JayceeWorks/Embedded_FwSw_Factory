#include "csf_test.h"

#include <stdio.h>
#include <string.h>

static int s_run;
static int s_failed;
static bool s_current_failed;

static void report(const char *expr, const char *file, int line)
{
    s_current_failed = true;
    printf("    %s:%d: assertion failed: %s\n", file, line, expr);
}

void csf_test_run(const char *name, csf_test_fn fn)
{
    s_current_failed = false;
    fn();
    s_run++;
    if (s_current_failed) {
        s_failed++;
    }
    printf("[%s] %s\n", s_current_failed ? "FAIL" : " OK ", name);
    fflush(stdout);
}

int csf_test_summary(void)
{
    printf("%d run, %d failed\n", s_run, s_failed);
    /* A test file that runs nothing is a mistake, not a pass. */
    return (s_run > 0 && s_failed == 0) ? 0 : 1;
}

bool csf_test_check(bool ok, const char *expr, const char *file, int line)
{
    if (!ok) {
        report(expr, file, line);
    }
    return ok;
}

bool csf_test_check_int(long long expected, long long actual, const char *expr, const char *file,
                        int line)
{
    if (expected == actual) {
        return true;
    }
    report(expr, file, line);
    /* %ld: MinGW's msvcrt printf does not reliably support %lld. */
    printf("      expected %ld, got %ld\n", (long)expected, (long)actual);
    return false;
}

bool csf_test_check_str(const char *expected, const char *actual, const char *expr,
                        const char *file, int line)
{
    if (expected != NULL && actual != NULL && strcmp(expected, actual) == 0) {
        return true;
    }
    report(expr, file, line);
    printf("      expected \"%s\", got \"%s\"\n", expected ? expected : "(null)",
           actual ? actual : "(null)");
    return false;
}
