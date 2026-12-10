# Testarea aplicațiilor software: Problema 6 (Fibonacci)

Repository cu temele de laborator pentru testarea funcțiilor `fib_rec()` și `fib_print()` (codul primit: `Tema2/Cod 6 - fibonacci.cpp`).

## Structura

| Folder / fișier | Conținut |
|---|---|
| `Tema1/tema1.docx` | **Tema 1**: review de cod. Analiza cerințelor, problemele din cod, conflictele cu MISRA și codul rescris. |
| `Tema2/` | **Tema 2**: 26 de teste automate GoogleTest (`fib_tests.cpp`) cu stub-uri, drivere, clase de echivalență și valori de frontieră. Codul corectat (`fib.c`) are 100% decision coverage. Detalii în `Tema2/README.md`. |
| `Tema3_Issues/` | **Tema 3**: raportarea defectelor. Textul issue-urilor, rapoartele testelor picate și testele suplimentare. |

## Defecte raportate

Fiecare defect găsit la temele 1 și 2 este raportat ca Issue separat, în fila **Issues** a acestui repository:

| # | Defect | Cerință | Severitate |
|---|---|---|---|
| 1 | `fib_rec` returnează 0 pentru 21 ≤ n ≤ 46 | R5 | Critică |
| 2 | `fib_print` scrie în afara vectorului `arr[5]` pentru n > 5 | R12 | Critică |
| 3 | `fib_rec` returnează 0 pentru n negativ în loc de -1 | R6 | Majoră |
| 4 | `fib_rec` nu semnalează eroare pentru n ≥ 47 și n > 100 | R13 | Majoră |
| 5 | Conflict de cerințe: F(100) nu încape în `int` | R5 vs R10 | Majoră |
| 6 | Recursivitate exponențială (`fib_rec(40)` ≈ 0,8 s) | R14 | Majoră |
| 7 | Cod inaccesibil cu împărțire la zero | - | Minoră |
| 8 | Recursivitatea cerută contrazice MISRA C | R1, R4, R14 | Minoră |

## Rularea testelor pe codul original

Mediu folosit pentru rapoarte: Windows 11 25H2 (OS Build 26200.9974), Visual Studio Community 18.10.3, Debug x64, GoogleTest 1.8.1 (pachetul NuGet din șablonul „Google Test”).

Proiectul se creează din șablonul **Google Test**, cu *Precompiled Headers → Not Using Precompiled Headers*. Pentru fiecare raport, în proiect sunt active doar fișierele din tabel; celelalte se exclud (*Exclude From Project*).

| Raport | Fișiere active | Setări / rulare | Rezultat |
|---|---|---|---|
| `raport_teste_cod_original` | `fib.h`, `fib_original.c`, `fib_tests.cpp` | `TEST_ORIGINAL` în *Preprocessor Definitions*; în `x64\Debug`: `.\Temaa2.exe --gtest_output=xml:raport_teste_cod_original.xml > raport_teste_cod_original.txt` | 14 teste picate, 4 sărite |
| `raport_D4_debug.png` | `fib.h`, `fib_original.c`, `d4_asan_test.cpp` | rulare în debugger (F5), Debug x64 | „Run-Time Check Failure #2 - Stack around the variable 'arr' was corrupted” |
| `raport_D5_performanta` | `fib.h`, `fib_orig_nolimit.c`, `d5_perf_test.cpp` | `.\Temaa2.exe --gtest_output=xml:raport_D5_performanta.xml > raport_D5_performanta.txt` | `fib_rec(40)`: 810 ms (limită 50 ms) |
| `raport_D3_compilare.png` | `fib.h`, `fib_original_div0.c` | *Rebuild Solution* | avertisment C4723 „potential divide by 0” |

`d4_asan_test.cpp` poate fi rulat și cu AddressSanitizer (pe Linux: `-fsanitize=address`), care raportează `stack-buffer-overflow`.
