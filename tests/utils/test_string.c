#include "csf/csf_string.h"
#include "csf_test.h"

CSF_TEST(copy_fits_or_truncates)
{
    char dst[6];
    ASSERT_INT_EQ(CSF_OK, csf_str_copy(dst, sizeof(dst), "hello"));
    ASSERT_STR_EQ("hello", dst);
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_str_copy(dst, sizeof(dst), "goodbye"));
    ASSERT_STR_EQ("goodb", dst);
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_str_copy(dst, 0, "x"));
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_str_copy(dst, sizeof(dst), NULL));
}

CSF_TEST(reverse_odd_even_empty)
{
    char odd[] = "KALAIMANI";
    char even[] = "abcd";
    char empty[] = "";
    ASSERT_INT_EQ(CSF_OK, csf_str_reverse(odd));
    ASSERT_STR_EQ("INAMIALAK", odd);
    ASSERT_INT_EQ(CSF_OK, csf_str_reverse(even));
    ASSERT_STR_EQ("dcba", even);
    ASSERT_INT_EQ(CSF_OK, csf_str_reverse(empty));
    ASSERT_STR_EQ("", empty);
}

CSF_TEST(trim_both_ends)
{
    char padded[] = " \t a b \n";
    char blank[] = "   ";
    ASSERT_INT_EQ(CSF_OK, csf_str_trim(padded));
    ASSERT_STR_EQ("a b", padded);
    ASSERT_INT_EQ(CSF_OK, csf_str_trim(blank));
    ASSERT_STR_EQ("", blank);
}

CSF_TEST(to_int_accepts_whole_numbers_only)
{
    int out = 42;
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_str_to_int("", &out));
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_str_to_int("12x", &out));
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_str_to_int("99999999999", &out));
    ASSERT_INT_EQ(42, out);
    ASSERT_INT_EQ(CSF_OK, csf_str_to_int("-123", &out));
    ASSERT_INT_EQ(-123, out);
}

int main(void)
{
    CSF_RUN(copy_fits_or_truncates);
    CSF_RUN(reverse_odd_even_empty);
    CSF_RUN(trim_both_ends);
    CSF_RUN(to_int_accepts_whole_numbers_only);
    return csf_test_summary();
}
