// d5_perf_test.cpp - test de performanta pentru D5 (R14), pe codul original
// din care s-a scos DOAR limita gresita "if (n > 20) return 0;" (D2), ca sa se vada
// costul real al recursivitatii fara memoizare.
#include <gtest/gtest.h>
#include <chrono>
#include "fib.h"
extern "C" void log_fib(int) {}
TEST(FibRecOriginalNoLimit, TC13b_N40_AlmostInstant)
{
    auto t0 = std::chrono::steady_clock::now();
    volatile int r = fib_rec(40);
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    EXPECT_EQ(102334155, r);
    EXPECT_LT(ms, 50.0) << "durata fib_rec(40): " << ms << " ms";
}
