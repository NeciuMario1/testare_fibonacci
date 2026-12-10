// d4_asan_test.cpp - test automat pentru defectul D4 (fib_print scrie in afara lui arr[5])
// Se ruleaza pe codul ORIGINAL, compilat cu AddressSanitizer (-fsanitize=address).
#include <gtest/gtest.h>
#include <vector>
#include "fib.h"
static std::vector<int> g_calls;
extern "C" void log_fib(int x) { g_calls.push_back(x); }

// R12: fib_print trebuie sa genereze pana la 100 de valori fara acces in afara vectorului.
// BVA: n = 6 este prima valoare peste dimensiunea lui arr[5].
TEST(FibPrintOriginal, TC21b_N6_NoOutOfBoundsAccess)
{
    g_calls.clear();
    fib_print(6);
    const std::vector<int> expected = {1, 1, 2, 3, 5};
    EXPECT_EQ(expected, g_calls);
}
