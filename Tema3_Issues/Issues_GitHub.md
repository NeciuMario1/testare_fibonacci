# Issue-uri de raportat în GitHub, pentru temele 1 și 2 (Problema 6, Fibonacci)

Fiecare secțiune de mai jos este **un Issue separat**. Copiezi titlul în câmpul *Title* și restul în *Description*, apoi atașezi fișierul de la „Dovezi” (drag & drop în câmpul de descriere).

Ce e comun tuturor issue-urilor (poți copia acest bloc în fiecare, la „Versiune / mediu”):

> **Versiune SW:** codul primit „Cod 6 - fibonacci.cpp” (număr de versiune: necunoscut), rulat ca `fib_original.c` (singura modificare: linia `n = n / 0;` comentată)
> **Mediu:** Windows 11 25H2 (OS Build 26200.9974), Visual Studio Community 18.10.3 (MSVC), configurație Debug x64, GoogleTest 1.8.1 (pachetul NuGet din șablonul „Google Test”)
> **Teste:** `fib_tests.cpp` din tema 2, compilat cu `TEST_ORIGINAL` definit

Pașii comuni de build în Visual Studio:

1. Proiect creat din șablonul **Google Test**, cu *Precompiled Headers → Not Using Precompiled Headers*.
2. Fișiere în proiect: `fib.h`, `fib_original.c`, `fib_tests.cpp` (fără `fib.c`).
3. *Properties → C/C++ → Preprocessor → Preprocessor Definitions*: se adaugă `TEST_ORIGINAL` (fără `UNIT_TEST`).
4. *Build → Rebuild Solution*, apoi din Developer PowerShell, în `x64\Debug`:
   `.\Temaa2.exe --gtest_output=xml:raport_teste_cod_original.xml > raport_teste_cod_original.txt`

Rezultat: 31 de rulări, **14 picate**, 13 trecute și 4 sărite. GoogleTest 1.8.1 nu are skip real, așa că cele 4 teste sărite (TC20-TC23, mesaj `[  SKIPPED ] DEFECT D4 (original)`) apar în totalul „PASSED 17 tests”.

Rezumat:

| # | Titlu | Requirement | Severitate | Dovadă |
|---|---|---|---|---|
| 1 | fib_rec returnează 0 pentru 21 ≤ n ≤ 46 | R5, R4, R1 | Critică | raport_teste_cod_original |
| 2 | fib_print scrie în afara vectorului arr[5] pentru n > 5 | R12, R13 | Critică | raport_D4_debug.png |
| 3 | fib_rec returnează 0 pentru n negativ în loc de -1 | R6 | Majoră | raport_teste_cod_original |
| 4 | fib_rec nu semnalează eroare pentru n ≥ 47 și n > 100 | R13 | Majoră | raport_teste_cod_original |
| 5 | Conflict de cerințe: F(100) nu încape în int / log_fib(int) | R5 vs R10 | Majoră (cerințe) | analiză tema 1 |
| 6 | Recursivitate exponențială, timp de calcul inacceptabil | R14 | Majoră | raport_D5_performanta |
| 7 | Cod inaccesibil cu împărțire la zero (`n = n / 0;`) | - | Minoră | raport_D3_compilare.png |
| 8 | Conflict de cerințe cu MISRA (recursivitate) | R1, R4, R14 | Minoră (cerințe) | analiză tema 1 |

---

## Issue 1

**Titlu:** `[fib_rec][R5] Returnează 0 în loc de F(n) pentru 21 ≤ n ≤ 46`

**Labels:** `bug`, `severity: critical`

### Descriere
`fib_rec(n)` returnează 0 pentru orice n > 20. Pentru 21 ≤ n ≤ 46, unde termenul Fibonacci încape în `int`, rezultatul corect ar trebui calculat. Funcția nu dă nicio eroare, doar o valoare greșită.

**Requirement afectat:** R5 („Funcția trebuie să calculeze corect termenii Fibonacci pentru toate valorile din intervalul [0,100]”), indirect și R1, R4.

### Precondiții
- Proiectul de test configurat ca în pașii comuni (`fib_original.c` + `fib_tests.cpp`, `TEST_ORIGINAL`).
- Stub-ul `log_fib` din `fib_tests.cpp`.

### Pași de reproducere
1. Se face *Rebuild Solution* și se rulează `Temaa2.exe`.
2. Se apelează `fib_rec(21)` (testul `TC04_ReturnsExpectedTerm/4`).
3. Se apelează `fib_rec(30)` și `fib_rec(45)` (`TC04/5`, `TC04/6`).
4. Se compară `fib_rec(n)` cu oracolul iterativ pentru n = 0..46 (`TC06`).

### Comportament observat
- `fib_rec(21)` = 0, `fib_rec(30)` = 0, `fib_rec(45)` = 0, `fib_rec(46)` = 0.
- TC06: pentru fiecare n din 21..46, oracolul dă F(n), funcția dă 0.

### Comportament așteptat
- `fib_rec(21)` = 10946, `fib_rec(30)` = 832040, `fib_rec(45)` = 1134903170, `fib_rec(46)` = 1836311903.

### Frecvență
Permanent (comportament determinist, apare la fiecare rulare).

### Impact la nivel de aplicație
**Severitate: critică.** Pentru 26 din cele 101 valori ale domeniului cerut (21..46) aplicația dă un rezultat greșit fără nicio semnalare. Utilizatorul nu are cum să-și dea seama că valoarea e greșită. Efectul se propagă și în `fib_print`: pentru pozițiile ≥ 21 valoarea 0 nu e strict pozitivă, deci `log_fib` nu mai este apelat deloc (R9 nerespectat pentru aceste poziții).

**Prioritate:** ridicată.

### Dovezi
- Atașat: `raport_teste_cod_original.txt`
- Teste picate: `TC04/4`, `TC04/5`, `TC04/6`, `TC05`, `TC06`, `TC07`, `TC14`
- Linia de cod implicată (observată la review, tema 1): liniile 10-11, `if (n > 20) return 0;`

---

## Issue 2

**Titlu:** `[fib_print][R12] Scriere în afara vectorului arr[5] pentru n > 5 (stack corruption)`

**Labels:** `bug`, `severity: critical`, `memory-safety`

### Descriere
`fib_print(n)` declară `int arr[5]`, dar bucla scrie `arr[i]` pentru i = 0..n-1 fără verificare de limită. Pentru orice n > 5 se scrie în afara vectorului, pe stivă.

**Requirement afectat:** R12 („Funcția trebuie să poată genera până la 100 de valori Fibonacci fără a accesa memorie în afara limitelor vectorului”), R13.

### Precondiții
- Proiect Visual Studio în configurația **Debug x64**, cu verificările implicite la rulare (*Basic Runtime Checks*: `/RTC1`).
- Fișiere în proiect: `fib.h`, `fib_original.c`, `d4_asan_test.cpp` (`fib_tests.cpp` exclus, ca să nu existe două definiții `log_fib`).

### Pași de reproducere
1. *Build → Rebuild Solution*.
2. Se pornește programul în debugger (**F5**). Testul `FibPrintOriginal.TC21b_N6_NoOutOfBoundsAccess` apelează `fib_print(6)`; n = 6 este prima valoare peste dimensiunea lui `arr`.

### Comportament observat
Execuția se oprește la ieșirea din `fib_print` (linia 30) cu excepția:
`Run-Time Check Failure #2 - Stack around the variable 'arr' was corrupted.`
Call stack: `Temaa2.exe!fib_print(int n) Line 30` ← `FibPrintOriginal_TC21b_N6_NoOutOfBoundsAccess_Test::TestBody() Line 14`.
Din același motiv, testele `TC20`-`TC23` din suita principală au fost marcate SKIPPED pe codul original.

### Comportament așteptat
`fib_print(6)` calculează și loghează valorile 1, 1, 2, 3, 5, fără niciun acces în afara memoriei. Același lucru pentru orice n până la 100; pentru n > 100, tratare adecvată (R13), fără acces în afara memoriei.

### Frecvență
Permanent în Debug (comportament determinist). În Release verificarea nu există, iar efectul este nedefinit.

### Impact la nivel de aplicație
**Severitate: critică.** Coruperea stivei poate duce la crash, la valori greșite în alte variabile sau la o vulnerabilitate de securitate. Funcția este utilizabilă în siguranță doar pentru n ≤ 5, adică pentru 5 din cele 100 de valori cerute.

**Prioritate:** ridicată.

### Dovezi
- Atașat: `raport_D4_debug.png` (captura cu excepția și call stack-ul), `d4_asan_test.cpp`
- Testele `TC20`, `TC21`, `TC22`, `TC23` apar ca SKIPPED în `raport_teste_cod_original.txt`
- Linii de cod: 19 (`int arr[5];`) și 23 (`arr[i] = f;`)

---

## Issue 3

**Titlu:** `[fib_rec][R6] Returnează 0 pentru n negativ în loc de -1`

**Labels:** `bug`, `severity: major`

### Descriere
Pentru orice valoare negativă a lui n, `fib_rec(n)` returnează 0, nu -1 cum cere specificația. Verificarea `if (n < 0) return -1;` există în cod, dar vine după `if (n <= 0) return 0;`, deci nu poate fi atinsă niciodată (cod mort). Analiza de coverage din tema 2 confirmă: ramura „adevărat” a deciziei `n < 0` nu este atinsă de niciun test.

**Requirement afectat:** R6 („Pentru valori negative ale parametrului n, funcția trebuie să returneze valoarea -1”).

### Precondiții
Proiectul de test configurat ca în pașii comuni.

### Pași de reproducere
1. Se rulează `Temaa2.exe`.
2. Se apelează `fib_rec(-1)` (`TC10`).
3. Se apelează `fib_rec(-2)`, `fib_rec(-50)`, `fib_rec(INT_MIN)` (`TC11/0..2`).

### Comportament observat
Toate apelurile returnează 0.

### Comportament așteptat
Toate apelurile returnează -1.

### Frecvență
Permanent (determinist).

### Impact la nivel de aplicație
**Severitate: majoră.** Apelantul nu poate deosebi o intrare invalidă (n negativ) de cazul valid n = 0, fiindcă ambele dau 0. O eroare a apelantului trece neobservată și se propagă mai departe ca rezultat corect.

**Prioritate:** medie-ridicată (corecția este mică: inversarea ordinii verificărilor).

### Dovezi
- Atașat: `raport_teste_cod_original.txt`
- Teste picate: `TC10`, `TC11/0`, `TC11/1`, `TC11/2`
- Linii de cod: 4-5 și 8-9

---

## Issue 4

**Titlu:** `[fib_rec][R13] Nu semnalează eroare pentru n ≥ 47 (depășire int) și n > 100`

**Labels:** `bug`, `severity: major`

### Descriere
Pentru valori la care rezultatul nu poate fi reprezentat în `int` (n ≥ 47) sau care sunt în afara domeniului [0,100], `fib_rec` returnează 0, o valoare care arată ca un rezultat valid. Nu există nicio semnalare a erorii.

**Requirement afectat:** R13 („Funcția trebuie să trateze valorile mari ale parametrului n într-un mod adecvat”). Ce înseamnă „adecvat” pentru 47 ≤ n ≤ 100 depinde de decizia din Issue 5.

### Precondiții
Proiectul de test configurat ca în pașii comuni.

### Pași de reproducere
1. Se rulează `Temaa2.exe`.
2. `fib_rec(47)` (`TC08`), `fib_rec(100)` (`TC09`).
3. `fib_rec(101)` și `fib_rec(INT_MAX)` (`TC12`).

### Comportament observat
Toate apelurile returnează 0.

### Comportament așteptat
În testele din tema 2 s-a considerat ca tratare adecvată returnarea codului de eroare `FIB_ERROR` (-1), același cod ca în R6. Valoarea exactă de așteptat trebuie confirmată de echipă (vezi Issue 5).

### Frecvență
Permanent (determinist).

### Impact la nivel de aplicație
**Severitate: majoră.** Apelantul primește 0 și nu știe că rezultatul este invalid. Pentru n mare, valoarea greșită ajunge mai departe fără niciun avertisment.

**Prioritate:** medie (depinde de clarificarea cerințelor din Issue 5).

### Dovezi
- Atașat: `raport_teste_cod_original.txt`
- Teste picate: `TC08`, `TC09`, `TC12`
- Linii de cod: 10-11 (singura limită este `n > 20`; lipsește validarea lui n)

---

## Issue 5

**Titlu:** `[Cerințe][R5 vs R10] F(n) pentru n ≥ 47 nu încape în int, iar log_fib primește int`

**Labels:** `requirements`, `question`, `severity: major`

### Descriere
Cerințele se contrazic cu interfața impusă:
- R5 cere valori corecte pentru tot intervalul [0,100].
- `fib_rec` returnează `int`, iar funcția externă are semnătura `log_fib(int x)` (R9, R10).
- F(46) = 1 836 311 903 este ultimul termen care încape într-un `int` pe 32 de biți. F(47) = 2 971 215 073 depășește INT_MAX, iar F(100) ≈ 3,54·10²⁰ nu încape nici într-un întreg pe 64 de biți.

Prin urmare, nicio implementare care păstrează interfața actuală nu poate respecta R5 pentru 47 ≤ n ≤ 100, iar R10 („valoarea transmisă către log_fib() trebuie să fie identică cu valoarea calculată”) nu poate fi respectată fără trunchiere.

### Pași de reproducere (analiză)
1. Se calculează F(47) cu o implementare de referință pe 64 de biți: 2 971 215 073.
2. Se compară cu INT_MAX = 2 147 483 647 → valoarea nu încape.
3. Se verifică semnătura `extern void log_fib(int x);` din cod.

### Comportament observat
Specificația cere o valoare pe care tipul impus nu o poate reprezenta.

### Comportament așteptat
Cerințe consistente. Opțiuni de propus echipei:
- (a) se lărgește tipul (de ex. `__int128` sau o bibliotecă bignum) atât pentru `fib_rec`, cât și pentru `log_fib`. Soluție propusă în tema 1;
- (b) se restrânge domeniul din R5 la [0,46] și se definește explicit codul de eroare pentru n > 46 (abordarea folosită în tema 2, `FIB_ERROR`).

### Frecvență
Nu se aplică (problemă de specificație).

### Impact la nivel de aplicație
**Severitate: majoră.** Fără o decizie, orice implementare va fi neconformă pe o parte din domeniu, iar testele pentru 47 ≤ n ≤ 100 (`TC08`, `TC09`) nu au un rezultat așteptat agreat.

**Prioritate:** ridicată (blochează rezolvarea Issue 4).

### Dovezi
- Analiza din tema 1, tabelul „Probleme care nu corespund cerințelor” (cerințele 5 și 10)
- README tema 2, defectul D6

---

## Issue 6

**Titlu:** `[fib_rec][R14] Recursivitate exponențială: fib_rec(40) durează ~0,8 s`

**Labels:** `bug`, `performance`, `severity: major`

### Descriere
`fib_rec` apelează recursiv `fib_rec(n-1) + fib_rec(n-2)` fără memoizare, deci numărul de apeluri crește exponențial cu n. În codul original, problema este **mascată** de Issue 1: pentru n > 20 se returnează direct 0, deci timpul mare nu apare. După corectarea Issue 1, aplicația devine practic inutilizabilă pentru n mare.

**Requirement afectat:** R14 („Implementarea trebuie să fie suficient de performantă pentru a furniza rezultatele aproape instantaneu utilizatorului”).

### Precondiții
- Codul original din care s-a eliminat **doar** limita greșită de la Issue 1 (`if (n > 20)` înlocuit cu `if (0)`): fișierul `fib_orig_nolimit.c`.
- Fișiere în proiect: `fib.h`, `fib_orig_nolimit.c`, `d5_perf_test.cpp`. Configurație Debug x64.
- Pragul pentru „aproape instantaneu” este 50 ms, același ca în `TC13` (valoare aleasă de tester; cerința nu dă un prag numeric).

### Pași de reproducere
1. *Build → Rebuild Solution*.
2. În `x64\Debug`: `.\Temaa2.exe --gtest_output=xml:raport_D5_performanta.xml > raport_D5_performanta.txt`. Testul `TC13b_N40_AlmostInstant` măsoară durata lui `fib_rec(40)`.

### Comportament observat
Testul pică: `Expected: (ms) < (50.0), actual: 810.732 vs 50` (`durata fib_rec(40): 810.73 ms`).

### Comportament așteptat
`fib_rec(40)` = 102 334 155, calculat în sub 50 ms; la fel pentru orice n din domeniu.

### Frecvență
Permanent. Durata exactă variază în funcție de calculator (pe Linux, gcc -O0: 714 ms).

### Impact la nivel de aplicație
**Severitate: majoră.** Timpul se dublează aproximativ la fiecare +1 pentru n. Pentru valorile apropiate de 100 calculul nu s-ar termina într-un timp practic. `fib_print` agravează problema, fiindcă recalculează de la zero fiecare termen.

**Prioritate:** medie (devine ridicată după corectarea Issue 1).

### Dovezi
- Atașat: `raport_D5_performanta.txt`, `d5_perf_test.cpp`
- Linia de cod: 13

---

## Issue 7

**Titlu:** `[fib_rec] Cod inaccesibil cu împărțire la zero: "n = n / 0;"`

**Labels:** `bug`, `code-quality`, `severity: minor`

### Descriere
După instrucțiunea `if ... else return ...;`, linia `n = n / 0;` nu poate fi executată niciodată, dar conține o împărțire la zero (comportament nedefinit în C/C++). În plus, funcția `int fib_rec(int)` ar ajunge la final fără `return`.

**Requirement afectat:** niciunul direct (problemă de calitate a codului, identificată la review).

### Pași de reproducere
1. Se pune în proiect doar `fib.h` și `fib_original_div0.c` (codul original cu linia `n = n / 0;` activă).
2. *Build → Rebuild Solution*.

### Comportament observat
Compilatorul MSVC semnalează avertismentul **C4723: potential divide by 0** în `fib_original_div0.c`, linia 17 (`n = n / 0;`). Compilarea fișierului reușește. Erorile de link care apar în același build (LNK2019 / LNK1120, `log_fib` nerezolvat) nu țin de acest defect: în acest build nu e inclus niciun fișier de test care să definească stub-ul `log_fib`.

### Comportament așteptat
Codul compilează fără avertismente și nu conține cod inaccesibil.

### Frecvență
Permanent, la fiecare compilare.

### Impact la nivel de aplicație
**Severitate: minoră.** Linia nu se execută, deci nu afectează rezultatele. Codul mort cu comportament nedefinit ascunde însă intenția autorului și poate deveni periculos la o modificare viitoare a fluxului de control.

**Prioritate:** scăzută (corecție: ștergerea liniei).

### Dovezi
- Atașat: `raport_D3_compilare.png` (Error List cu avertismentul C4723)
- Linia de cod: 14 în codul primit

---

## Issue 8

**Titlu:** `[Cerințe][R1, R4, R14] Cerința de recursivitate contrazice regula MISRA C 16.2`

**Labels:** `requirements`, `question`, `severity: minor`

### Descriere
R1 cere explicit calcul **recursiv**, iar R4 descrie recurența F(n) = F(n-1) + F(n-2), care duce în mod natural la o implementare recursivă. Regula MISRA C:2004 16.2 (Rule 17.2 în MISRA C:2012) interzice ca o funcție să se apeleze pe ea însăși, direct sau indirect. Corectura de performanță pentru R14 (memoizarea) păstrează recursivitatea, deci rămâne neconformă.

### Pași de reproducere (analiză)
1. Se citește R1: „Funcția fib_rec(int n) trebuie să calculeze recursiv...”.
2. Se compară cu regula MISRA C:2004 16.2 / C:2012 17.2.

### Comportament observat
Codul nu poate respecta simultan R1 și MISRA.

### Comportament așteptat
Echipa decide: fie R1 se reformulează (implementare iterativă, conformă MISRA), fie se documentează o deviație MISRA aprobată.

### Frecvență
Nu se aplică (problemă de specificație).

### Impact la nivel de aplicație
**Severitate: minoră** pentru funcționare, dar relevantă dacă proiectul trebuie să fie conform MISRA (de ex. software embedded/automotive): codul nu poate trece verificarea statică fără deviație.

**Prioritate:** scăzută-medie, în funcție de standardele proiectului.

### Dovezi
- Analiza din tema 1, tabelul „Cerințe în conflict cu MISRA”
