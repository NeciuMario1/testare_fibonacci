/* fib_original.c - codul primit (Cod 6 - fibonacci.cpp), neschimbat;
   doar "n = n / 0;" este comentat ca sa compileze. */

//calcul sir fibonaci pentru n intre 0 si 100

/*
1. Funcția fib_rec(int n) trebuie să calculeze recursiv al n-lea termen din șirul Fibonacci.
2. Pentru valoarea n = 0, funcția fib_rec() trebuie să returneze valoarea 0
3. Pentru valoarea n = 1, funcția fib_rec() trebuie să returneze valoarea 1
4. Pentru valori pozitive mai mari decât 1, funcția trebuie să calculeze termenul Fibonacci folosind relația: F(n) = F(n-1) + F(n-2)
5. Funcția trebuie să calculeze corect termenii Fibonacci pentru toate valorile din intervalul [0,100]
6. Pentru valori negative ale parametrului n, funcția trebuie să returneze valoarea -1.
7. Funcția fib_print(int n) trebuie să calculeze valorile Fibonacci pentru toate pozițiile de la 0 până la n-1
8. Rezultatul calculat pentru fiecare poziție trebuie stocat în vectorul local arr.
9. Pentru fiecare valoare Fibonacci strict pozitivă calculată, funcția externă log_fib(int x) trebuie apelată exact o dată
10. Valoarea transmisa către log_fib() trebuie să fie identica cu valoarea calculata
11. Funcția trebuie să genereze corect primele 5 valori Fibonacci atunci când n = 5.
12. Funcția trebuie să poată genera până la 100 de valori Fibonacci fără a accesa memorie în afara limitelor vectorului
13. Funcția trebuie să trateze valorile mari ale parametrului n într-un mod adecvat.
14. Implementarea trebuie să fie suficient de performantă pentru a furniza rezultatele aproape instantaneu utilizatorului.
*/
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

    n = n / 0;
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
