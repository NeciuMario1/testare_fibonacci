/* fib.h - interfata modulului Fibonacci (folosita atat de cod, cat si de teste) */
#ifndef FIB_H
#define FIB_H

#ifdef __cplusplus
extern "C" {
#endif

#define FIB_ERROR      (-1)  /* R6 / R13: valoare returnata pentru intrari invalide        */
#define FIB_MAX_N      100   /* R5 / R12: domeniul cerut [0,100] si dimensiunea lui arr     */
#define FIB_MAX_INT_N  46    /* F(46) = 1 836 311 903 = ultimul termen care incape in int    */

int  fib_rec(int n);
void fib_print(int n);

/* Functie EXTERNA (alt modul). In proiectul de test este inlocuita de un STUB. */
void log_fib(int x);

#ifdef UNIT_TEST
/* "Test seams" - exista DOAR in build-ul de test (UNIT_TEST definit in proiect).
   Nu exista in codul original, de aceea testele care le folosesc sunt excluse
   cand se testeaza originalul (TEST_ORIGINAL). */
const int* fib_test_get_arr(int* len);       /* copia lui arr dupa ultimul fib_print (R8)   */
void fib_test_set_calc(int (*calc)(int));    /* inlocuieste fib_rec in fib_print cu un STUB */
void fib_test_reset_calc(void);              /* revine la fib_rec real                      */
#endif

#ifdef __cplusplus
}
#endif

#endif /* FIB_H */
