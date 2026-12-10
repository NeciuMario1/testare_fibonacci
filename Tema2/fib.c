/* fib.c - versiunea CORECTATA (testabila), pe care se obtine 100% decision coverage.
 *
 * Defecte corectate fata de original (vezi fib_original.c):
 *  D1  n < 0 returna 0 (verificarea "n < 0" era cod mort, dupa "n <= 0")  -> acum -1   (R6)
 *  D2  n > 20 returna 0 (rezultat gresit pentru 21..100)                   -> acum valori corecte (R5)
 *  D3  "n = n / 0" - cod inaccesibil + impartire la zero                   -> eliminat
 *  D4  int arr[5] - depasire de vector pentru n > 5                        -> arr[FIB_MAX_N] + limitare n (R12, R13)
 *  D5  recursivitate exponentiala                                          -> recursivitate cu memoizare (R14)
 *  D6  int depaseste dupa F(46); log_fib(int) nu poate primi valori mai mari
 *      -> pentru n > 46 se returneaza FIB_ERROR (tratare "adecvata", R13).
 *      NOTA: R5 cere valori corecte pana la 100, dar F(100) ~ 3.5e20 nu incape nici
 *      in int, nici in 64 de biti, iar log_fib primeste int -> conflict in cerinte,
 *      trebuie raportat (nu poate fi rezolvat fara schimbarea interfetei).
 */
#include "fib.h"

/* memo[n] == 0 inseamna "necalculat" (F(n) > 0 pentru orice n >= 1) */
static int memo[FIB_MAX_INT_N + 1];

int fib_rec(int n)
{
    if (n < 0)                    /* D1 */
        return FIB_ERROR;
    if (n == 0)                   /* D2 */
        return 0;
    if (n == 1)                   /* D3 */
        return 1;
    if (n > FIB_MAX_INT_N)        /* D4 */
        return FIB_ERROR;
    if (memo[n] == 0)             /* D5 */
        memo[n] = fib_rec(n - 1) + fib_rec(n - 2);   /* R4: F(n) = F(n-1) + F(n-2) */
    return memo[n];
}

/* ---------- puncte de observare / injectie, active doar in build-ul de test ---------- */
#ifdef UNIT_TEST
static int (*g_calc)(int) = fib_rec;
static int g_arr_copy[FIB_MAX_N];
static int g_arr_len = 0;

const int* fib_test_get_arr(int* len) { *len = g_arr_len; return g_arr_copy; }
void fib_test_set_calc(int (*calc)(int)) { g_calc = calc; }
void fib_test_reset_calc(void) { g_calc = fib_rec; }

#define FIB_CALC(i)           g_calc(i)
#define FIB_TRACE_BEGIN()     (g_arr_len = 0)
#define FIB_TRACE(i, value)   (g_arr_copy[(i)] = (value), g_arr_len = (i) + 1)
#else
#define FIB_CALC(i)           fib_rec(i)
#define FIB_TRACE_BEGIN()     ((void)0)
#define FIB_TRACE(i, value)   ((void)0)
#endif

void fib_print(int n)
{
    int arr[FIB_MAX_N];           /* R8: vector local */
    int i;

    FIB_TRACE_BEGIN();
    if (n > FIB_MAX_N)            /* D6: R12/R13 - nu se iese niciodata din arr */
        n = FIB_MAX_N;
    for (i = 0; i < n; i++) {     /* D7 */
        int f = FIB_CALC(i);
        arr[i] = f;
        FIB_TRACE(i, arr[i]);
        if (f > 0)                /* D8: R9 - doar valori strict pozitive */
            log_fib(f);           /* R10: exact valoarea calculata */
    }
}
