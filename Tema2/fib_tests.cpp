// fib_tests.cpp - teste automate GoogleTest pentru fib_rec() si fib_print()
//
// In Visual Studio (proiect creat cu sablonul "Google Test"), daca proiectul
// foloseste precompiled headers, prima linie trebuie sa fie:  #include "pch.h"
//
// Build-uri:
//   - cod corectat : fib.c          + UNIT_TEST    -> toate testele trec, 100% decision coverage
//   - cod original : fib_original.c + TEST_ORIGINAL -> testele care pica = defectele gasite
//
// Legenda comentarii:  R = cerinta acoperita | M = metoda de testare | +/- = pozitiv/negativ
//   EC = clasa de echivalenta, BVA = analiza valorilor de frontiera
#include "pch.h"
#include <gtest/gtest.h>
#include <chrono>
#include <climits>
#include <iostream>
#include <vector>

#include "fib.h"

// =====================================================================================
//  STUB pentru dependenta externa log_fib(int)
//  Inlocuieste modulul real: inregistreaza fiecare apel si valoarea primita.
// =====================================================================================
static std::vector<int> g_log_calls;

extern "C" void log_fib(int x)
{
    g_log_calls.push_back(x);
}

// =====================================================================================
//  ORACOL de test: implementare independenta (iterativa, pe 64 de biti)
//  folosita pentru testarea "back-to-back" a valorilor calculate.
// =====================================================================================
static long long fib_oracle(int n)
{
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) { long long t = a + b; a = b; b = t; }
    return a;
}

// =====================================================================================
//  DRIVER pentru fib_print(): pregateste mediul, apeleaza unitatea, intoarce
//  apelurile captate de stub. (Si fiecare TEST() este, la randul lui, un driver.)
// =====================================================================================
static std::vector<int> drive_fib_print(int n)
{
    g_log_calls.clear();
    fib_print(n);
    return g_log_calls;
}

template <class F>
static double elapsed_ms(F f)
{
    auto t0 = std::chrono::steady_clock::now();
    f();
    auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

// Compatibilitate: sablonul "Google Test" din Visual Studio aduce GoogleTest 1.8.1 (NuGet),
// care nu are GTEST_SKIP si INSTANTIATE_TEST_SUITE_P. Codul compileaza cu ambele versiuni.
#ifndef INSTANTIATE_TEST_SUITE_P
#define INSTANTIATE_TEST_SUITE_P INSTANTIATE_TEST_CASE_P
#endif
#ifdef GTEST_SKIP
#define SKIP_TEST(msg) GTEST_SKIP() << msg
#else
#define SKIP_TEST(msg) do { std::cout << "[  SKIPPED ] " << msg << std::endl; return; } while (0)
#endif

// Pe codul original, fib_print(n) cu n > 5 scrie in afara lui arr[5] (comportament
// nedefinit, poate corupe stiva si opri toata rularea). Acele teste se sar si se
// raporteaza ca defect D4. Confirmarea se face separat cu AddressSanitizer.
#ifdef TEST_ORIGINAL
#define SKIP_ON_ORIGINAL(msg) SKIP_TEST("DEFECT D4 (original): " << msg)
#else
#define SKIP_ON_ORIGINAL(msg) (void)0
#endif

// #####################################################################################
//  fib_rec()
// #####################################################################################

// TC01 | R2 | M: black-box, BVA (frontiera inferioara a domeniului valid) | + | EC2: n = 0
TEST(FibRec, TC01_N0_Returns0)
{
    EXPECT_EQ(0, fib_rec(0));
}

// TC02 | R3 | M: black-box, EC | + | EC3: n = 1
TEST(FibRec, TC02_N1_Returns1)
{
    EXPECT_EQ(1, fib_rec(1));
}

// TC03 | R4 | M: BVA (primul n care foloseste recurenta) | + | EC4: 2 <= n <= 46
TEST(FibRec, TC03_N2_FirstRecurrenceValue)
{
    EXPECT_EQ(1, fib_rec(2));
}

// TC04 | R1, R4, R5 | M: test parametrizat (data-driven), valori nominale din EC4 | +
//        n = 21 este ales intentionat: imediat dupa limita gresita "n > 20" din original.
class FibRecKnownValues : public ::testing::TestWithParam<std::pair<int, int>> {};

TEST_P(FibRecKnownValues, TC04_ReturnsExpectedTerm)
{
    const int n = GetParam().first;
    const int expected = GetParam().second;
    EXPECT_EQ(expected, fib_rec(n)) << "n = " << n;
}

INSTANTIATE_TEST_SUITE_P(NominalValues, FibRecKnownValues,
    ::testing::Values(std::make_pair(3, 2),
                      std::make_pair(5, 5),
                      std::make_pair(10, 55),
                      std::make_pair(20, 6765),
                      std::make_pair(21, 10946),
                      std::make_pair(30, 832040),
                      std::make_pair(45, 1134903170)));

// TC05 | R4 | M: testare pe proprietati (relatia trebuie sa fie adevarata pe tot EC4) | +
TEST(FibRec, TC05_RecurrenceHoldsOnWholeValidRange)
{
    for (int n = 2; n <= FIB_MAX_INT_N; ++n)
        EXPECT_EQ(fib_rec(n), fib_rec(n - 1) + fib_rec(n - 2)) << "n = " << n;
}

// TC06 | R5 | M: back-to-back cu oracol independent, pe tot domeniul reprezentabil | +
TEST(FibRec, TC06_MatchesReferenceOracle_0_to_46)
{
    for (int n = 0; n <= FIB_MAX_INT_N; ++n)
        EXPECT_EQ(fib_oracle(n), static_cast<long long>(fib_rec(n))) << "n = " << n;
}

// TC07 | R5, R13 | M: BVA (ultima valoare care incape in int) | +
TEST(FibRec, TC07_N46_MaxRepresentableValue)
{
    EXPECT_EQ(1836311903, fib_rec(46));
}

// TC08 | R13 | M: BVA (prima valoare care ar depasi int) | - | EC5: 47 <= n <= 100
TEST(FibRec, TC08_N47_OverflowIsReportedAsError)
{
    EXPECT_EQ(FIB_ERROR, fib_rec(47));
}

// TC09 | R5, R13 | M: BVA (frontiera superioara a domeniului cerut) | -
//        F(100) nu incape in int -> se cere semnalarea erorii, nu o valoare gresita (0 / gunoi).
TEST(FibRec, TC09_N100_UpperDomainBoundary_NoWrongValue)
{
    EXPECT_EQ(FIB_ERROR, fib_rec(100));
}

// TC10 | R6 | M: BVA (cea mai apropiata valoare negativa) | - | EC1: n < 0
TEST(FibRec, TC10_NMinus1_ReturnsMinus1)
{
    EXPECT_EQ(-1, fib_rec(-1));
}

// TC11 | R6 | M: test parametrizat pe clasa de echivalenta EC1 (reprezentant + extrem) | -
class FibRecNegative : public ::testing::TestWithParam<int> {};

TEST_P(FibRecNegative, TC11_NegativeInputReturnsMinus1)
{
    EXPECT_EQ(-1, fib_rec(GetParam())) << "n = " << GetParam();
}

INSTANTIATE_TEST_SUITE_P(NegativeClass, FibRecNegative,
    ::testing::Values(-2, -50, INT_MIN));

// TC12 | R13 | M: BVA (extrema tipului int), error guessing | - | EC6: n > 100
TEST(FibRec, TC12_IntMax_HandledWithoutCrash)
{
    EXPECT_EQ(FIB_ERROR, fib_rec(INT_MAX));
    EXPECT_EQ(FIB_ERROR, fib_rec(101));
}

// TC13 | R14 | M: test nefunctional (performanta) | +
TEST(FibRec, TC13_Performance_AllValuesAlmostInstant)
{
    volatile long long sink = 0;
    const double ms = elapsed_ms([&] {
        for (int n = 0; n <= FIB_MAX_N; ++n) sink = sink + fib_rec(n);
    });
    EXPECT_LT(ms, 50.0) << "durata: " << ms << " ms";
}

// TC14 | R1, R14 | M: white-box (ambele ramuri ale memoizarii), idempotenta | +
TEST(FibRec, TC14_RepeatedCallsGiveSameResult)
{
    const int first = fib_rec(25);   // calcul (sau din cache)
    const int second = fib_rec(25);  // sigur din cache
    EXPECT_EQ(75025, first);
    EXPECT_EQ(first, second);
}

// #####################################################################################
//  fib_print()  - testata cu STUB pentru log_fib si DRIVER drive_fib_print()
// #####################################################################################
class FibPrint : public ::testing::Test {
protected:
    void SetUp() override    { g_log_calls.clear(); }
#ifndef TEST_ORIGINAL
    void TearDown() override { fib_test_reset_calc(); }
#endif
};

// TC15 | R7, R9, R10, R11 | M: black-box, cerinta explicita n = 5 | +
TEST_F(FibPrint, TC15_N5_LogsFirstFivePositiveValues)
{
    const std::vector<int> expected = {1, 1, 2, 3};   // F(0)=0 nu se logheaza
    EXPECT_EQ(expected, drive_fib_print(5));
}

// TC16 | R7 | M: BVA (n = 0 -> nicio pozitie) | -
TEST_F(FibPrint, TC16_N0_NoLogCalls)
{
    EXPECT_TRUE(drive_fib_print(0).empty());
}

// TC17 | R7, R13 | M: EC (n negativ) | -
TEST_F(FibPrint, TC17_NegativeN_NoLogCalls)
{
    EXPECT_TRUE(drive_fib_print(-3).empty());
    EXPECT_TRUE(drive_fib_print(INT_MIN).empty());
}

// TC18 | R9 | M: BVA (n = 1 -> doar F(0) = 0, care NU trebuie logat) | -
TEST_F(FibPrint, TC18_N1_ZeroIsNotLogged)
{
    EXPECT_TRUE(drive_fib_print(1).empty());
}

// TC19 | R9, R10 | M: BVA (n = 2 -> primul apel log_fib) | +
TEST_F(FibPrint, TC19_N2_ExactlyOneLogCall)
{
    const std::vector<int> expected = {1};
    EXPECT_EQ(expected, drive_fib_print(2));
}

// TC20 | R7, R9, R10 | M: back-to-back cu oracolul, BVA (n = 47 -> ultimul termen valid F(46)) | +
TEST_F(FibPrint, TC20_N47_LogsEveryPositiveValueExactlyOnce)
{
    SKIP_ON_ORIGINAL("arr[5] este depasit pentru n = 47");
    const std::vector<int> calls = drive_fib_print(47);
    ASSERT_EQ(46u, calls.size());                     // F(1)..F(46)
    for (int i = 1; i <= 46; ++i)
        EXPECT_EQ(fib_oracle(i), calls[i - 1]) << "pozitia " << i;
}

// TC21 | R12, R13 | M: BVA (n = 100, frontiera superioara) | +
TEST_F(FibPrint, TC21_N100_NoOutOfBoundsAccess)
{
    SKIP_ON_ORIGINAL("arr[5] este depasit pentru n = 100");
    const std::vector<int> calls = drive_fib_print(100);
    EXPECT_EQ(46u, calls.size());                     // pozitiile 47..99 -> eroare, nelogate
}

// TC22 | R12, R13 | M: BVA (101) + valoare extrema (INT_MAX), robustete | -
TEST_F(FibPrint, TC22_NAbove100_IsLimitedSafely)
{
    SKIP_ON_ORIGINAL("arr[5] este depasit pentru n > 5");
    EXPECT_EQ(46u, drive_fib_print(101).size());
    EXPECT_EQ(46u, drive_fib_print(INT_MAX).size());
}

// TC23 | R14 | M: test nefunctional (performanta) pe cazul maxim | +
TEST_F(FibPrint, TC23_Performance_N100)
{
    SKIP_ON_ORIGINAL("arr[5] este depasit pentru n = 100");
    const double ms = elapsed_ms([] { fib_print(FIB_MAX_N); });
    EXPECT_LT(ms, 50.0) << "durata: " << ms << " ms";
}

#ifndef TEST_ORIGINAL   // testele de mai jos folosesc "test seams" care nu exista in original

// TC24 | R8, R11 | M: white-box / observare stare interna (vectorul local arr) | +
TEST_F(FibPrint, TC24_N5_ArrHoldsFirstFiveValues)
{
    drive_fib_print(5);
    int len = 0;
    const int* arr = fib_test_get_arr(&len);
    ASSERT_EQ(5, len);
    const int expected[5] = {0, 1, 1, 2, 3};
    for (int i = 0; i < 5; ++i)
        EXPECT_EQ(expected[i], arr[i]) << "arr[" << i << "]";
}

// TC25 | R8, R10 | M: valoarea logata == valoarea stocata, pentru fiecare pozitie | +
TEST_F(FibPrint, TC25_LoggedValueIsIdenticalToStoredValue)
{
    const std::vector<int> calls = drive_fib_print(30);
    int len = 0;
    const int* arr = fib_test_get_arr(&len);
    ASSERT_EQ(30, len);
    std::vector<int> positives;
    for (int i = 0; i < len; ++i)
        if (arr[i] > 0) positives.push_back(arr[i]);
    EXPECT_EQ(positives, calls);
}

// STUB pentru fib_rec: izoleaza fib_print de calculul real si ii da valori controlate,
// inclusiv valori pe care fib_rec real nu le produce in aceasta ordine (negativ, 0, pozitiv).
static int fib_rec_stub(int i)
{
    static const int scripted[] = {-1, 0, 7, -5, 9};
    return scripted[i];
}

// TC26 | R8, R9, R10 | M: testare izolata cu STUB pentru fib_rec, EC pe valoarea f (<0, =0, >0) | +/-
TEST_F(FibPrint, TC26_WithFibRecStub_OnlyStrictlyPositiveValuesAreLogged)
{
    fib_test_set_calc(fib_rec_stub);
    const std::vector<int> expected_calls = {7, 9};
    EXPECT_EQ(expected_calls, drive_fib_print(5));

    int len = 0;
    const int* arr = fib_test_get_arr(&len);
    ASSERT_EQ(5, len);
    const int expected_arr[5] = {-1, 0, 7, -5, 9};
    for (int i = 0; i < 5; ++i)
        EXPECT_EQ(expected_arr[i], arr[i]) << "arr[" << i << "]";
}

#endif // TEST_ORIGINAL
