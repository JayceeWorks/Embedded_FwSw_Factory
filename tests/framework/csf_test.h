/* Minimal unit test framework. A failed assertion ends the current test only. */
#ifndef CSF_TEST_H
#define CSF_TEST_H

#include <stdbool.h>

typedef void (*csf_test_fn)(void);

void csf_test_run(const char *name, csf_test_fn fn);
/* Prints the totals and returns the process exit code. */
int csf_test_summary(void);

/* Each check returns true on success and records a failure otherwise. */
bool csf_test_check(bool ok, const char *expr, const char *file, int line);
bool csf_test_check_int(long long expected, long long actual, const char *expr, const char *file,
                        int line);
bool csf_test_check_str(const char *expected, const char *actual, const char *expr,
                        const char *file, int line);

#define CSF_TEST(name) static void name(void)
#define CSF_RUN(name) csf_test_run(#name, name)

#define CSF_REQUIRE_(check) \
    do {                    \
        if (!(check)) {     \
            return;         \
        }                   \
    } while (0)

#define ASSERT_TRUE(expr) CSF_REQUIRE_(csf_test_check((expr), #expr, __FILE__, __LINE__))
#define ASSERT_FALSE(expr) CSF_REQUIRE_(csf_test_check(!(expr), "!(" #expr ")", __FILE__, __LINE__))
#define ASSERT_NULL(ptr) \
    CSF_REQUIRE_(csf_test_check((ptr) == NULL, #ptr " == NULL", __FILE__, __LINE__))
#define ASSERT_NOT_NULL(ptr) \
    CSF_REQUIRE_(csf_test_check((ptr) != NULL, #ptr " != NULL", __FILE__, __LINE__))
#define ASSERT_INT_EQ(expected, actual)                                                            \
    CSF_REQUIRE_(csf_test_check_int((long long)(expected), (long long)(actual), #actual, __FILE__, \
                                    __LINE__))
#define ASSERT_STR_EQ(expected, actual) \
    CSF_REQUIRE_(csf_test_check_str((expected), (actual), #actual, __FILE__, __LINE__))

#endif /* CSF_TEST_H */
