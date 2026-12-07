#include <tau/tau.h>

TEST(SharedA, passes) {
    CHECK_EQ(1 + 1, 2);
}

TEST(SharedA, string) {
    CHECK_STREQ("abc", "abc");
}
