#include <tau/tau.h>

struct FixtureB { int value; };
TEST_F_SETUP(FixtureB) { tau->value = 3; }
TEST_F_TEARDOWN(FixtureB) {}

TEST_F(FixtureB, fixture) {
    CHECK_EQ(tau->value, 3);
}

TEST(SharedB, passes) {
    CHECK_TRUE(true);
}

#ifdef TAU_SHARED_TEST_FAIL
TEST(SharedB, fails) {
    CHECK_EQ(1, 2);
}
#endif
