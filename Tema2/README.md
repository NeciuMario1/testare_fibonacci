# Testare fib_rec() / fib_print() cu GoogleTest

## Fisiere

| Fisier | Rol |
|---|---|
| `fib.h` | interfata comuna (cod + teste) |
| `fib_original.c` | codul primit (doar `n = n / 0;` comentat, ca sa compileze in MSVC) |
| `fib.c` | codul corectat si testabil, pe care se obtine 100% decision coverage |
| `fib_tests.cpp` | 26 de cazuri de test (34 de rulari, din cauza testelor parametrizate), stub-uri, drivere, oracol |

## Rezultate (verificate cu GoogleTest 1.8.1 si 1.17, gcc + gcov)

| Build | Rezultat | Decision coverage |
|---|---|---|
| `fib.c` + `UNIT_TEST` | 34/34 trec | **16/16 ramuri = 100%** (8 decizii x 2) |
| `fib_original.c` + `TEST_ORIGINAL` | 14 pica, 4 sarite (D4) | 11/12 = 94%. Ramura `n < 0` = adevarat nu poate fi atinsa (cod mort) |

## Defecte gasite in codul original

| ID | Defect | Cerinta | Dovada |
|---|---|---|---|
| D1 | `n < 0` returneaza 0. Testul `if (n < 0)` vine dupa `n <= 0`, deci e cod mort | R6 | TC10, TC11 pica; coverage maxim 91% |
| D2 | `n > 20` returneaza 0 | R5 | TC04 (21, 30, 45), TC05, TC06, TC07, TC14 pica |
| D3 | `n = n / 0;` impartire la zero, cod inaccesibil | - | review; MSVC refuza de obicei compilarea (C2124) |
| D4 | `int arr[5]`: scriere in afara vectorului pentru n > 5 | R12 | TC20-TC23; "Run-Time Check Failure #2" in Debug / AddressSanitizer: stack-buffer-overflow |
| D5 | recursivitate exponentiala (ascunsa de limita gresita de la 20) | R14 | review |
| D6 | `int` depaseste dupa F(46); `log_fib(int)` nu poate primi valori mai mari | R5 vs R10 | **conflict de cerinte**: F(100) ~ 3.5e20 nu incape nici pe 64 de biti |

## Stub-uri si drivere

| Element | Tip | Rol |
|---|---|---|
| `log_fib()` in `fib_tests.cpp` | **stub** | inlocuieste modulul extern, inregistreaza fiecare apel si valoarea primita |
| `fib_rec_stub()` | **stub** | inlocuieste `fib_rec` in `fib_print` (prin `fib_test_set_calc`), da valori controlate: -1, 0, 7, -5, 9 |
| `drive_fib_print()` | **driver** | pregateste mediul (goleste stub-ul), apeleaza `fib_print`, intoarce apelurile captate |
| fiecare `TEST()` / `TEST_F()` / `TEST_P()` | **driver** | apeleaza unitatea testata si verifica rezultatul |
| `fib_oracle()` | oracol | implementare independenta (iterativa, pe 64 de biti) pentru testarea back-to-back |

## Metode de testare folosite

- Black-box: clase de echivalenta (EC), valori de frontiera (BVA), testare pe baza cerintelor
- White-box: decision coverage, observarea starii interne (`arr`), ambele ramuri ale memoizarii
- Teste parametrizate (data-driven): `TC04`, `TC11`
- Testare pe proprietati: `TC05` (relatia F(n) = F(n-1) + F(n-2) pe tot domeniul)
- Testare back-to-back cu oracol: `TC06`, `TC20`
- Error guessing / robustete: `INT_MIN`, `INT_MAX`
- Teste nefunctionale (performanta): `TC13`, `TC23`
- Testare izolata cu stub pentru dependente: `TC26`
- Review de cod: R1 (recursivitate), defectele D3 si D5

## Clase de echivalenta si frontiere

**fib_rec(n)**

| EC | Domeniu | Asteptat | Valori de frontiera testate |
|---|---|---|---|
| EC1 (invalid) | n < 0 | -1 | INT_MIN, -50, -2, **-1** |
| EC2 | n = 0 | 0 | **0** |
| EC3 | n = 1 | 1 | **1** |
| EC4 (valid) | 2 <= n <= 46 | F(n) | **2**, 3, 5, 10, 20, 21, 30, 45, **46** |
| EC5 | 47 <= n <= 100 | -1 (nu incape in int) | **47**, **100** |
| EC6 (invalid) | n > 100 | -1 | **101**, INT_MAX |

**fib_print(n)**: n < 0, n = 0, n = 1, n = 2, n = 5, n = 30, n = 47, n = 100, n = 101, INT_MAX.

## Matricea de trasabilitate (100% cerinte)

| Cerinta | Teste |
|---|---|
| R1 calcul recursiv | TC04, TC14 + review de cod |
| R2 n = 0 -> 0 | TC01 |
| R3 n = 1 -> 1 | TC02 |
| R4 F(n) = F(n-1) + F(n-2) | TC03, TC04, TC05 |
| R5 corect pe [0,100] | TC04, TC06, TC07, TC09 (vezi conflictul de mai jos) |
| R6 n < 0 -> -1 | TC10, TC11 |
| R7 fib_print calculeaza 0..n-1 | TC15, TC16, TC17, TC20 |
| R8 rezultat stocat in arr | TC24, TC25, TC26 |
| R9 log_fib exact o data pentru f > 0 | TC15, TC18, TC19, TC20, TC26 |
| R10 valoare logata = valoare calculata | TC19, TC20, TC25, TC26 |
| R11 n = 5 -> primele 5 valori | TC15, TC24 |
| R12 pana la 100 de valori, fara depasire | TC21, TC22 |
| R13 valori mari tratate adecvat | TC07, TC08, TC09, TC12, TC17, TC21, TC22 |
| R14 performanta | TC13, TC23 |

## Acoperirea deciziilor in fib.c (100% decision coverage)

| Decizie | Adevarat | Fals |
|---|---|---|
| D1 `n < 0` | TC10 | TC01 |
| D2 `n == 0` | TC01 | TC02 |
| D3 `n == 1` | TC02 | TC03 |
| D4 `n > FIB_MAX_INT_N` | TC08 | TC03 |
| D5 `memo[n] == 0` | TC05/TC06 (primul calcul) | TC14 (al doilea apel) |
| D6 `n > FIB_MAX_N` | TC22 | TC15 |
| D7 `i < n` | TC15 | TC16 |
| D8 `f > 0` | TC19 | TC18 |
