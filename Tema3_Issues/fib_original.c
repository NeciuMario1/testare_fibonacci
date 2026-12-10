/* fib_original.c - codul primit (Cod 6 - fibonacci.cpp), neschimbat;
   doar "n = n / 0;" este comentat ca sa compileze. */
#include "fib.h"

int fib_rec(int n) {
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    if (n < 0)
        return -1;
    if (n > 20)
        return 0;
    else
        return fib_rec(n - 1) + fib_rec(n - 2);

    /* n = n / 0; */
}

void fib_print(int n) {
    int i;
    int arr[5];
    for (i = 0; i < n; i++) {
        int f = 0;
        f = fib_rec(i);
        arr[i] = f;
        if (f > 0)
            log_fib(f);
    }
}
