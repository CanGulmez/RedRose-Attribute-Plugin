/**
 * Test Porgram
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define __airformat__   __attribute__((airformat(3, 4)))

int __airformat__ DataGet(unsigned int ctlType, void *pvArg, 
                          const char *pcFormat, ...)
{
   return 0;
}

void *func1(void **a, void *b)
{
   
}

int *func2(void *a)
{
   return 0;
}

typedef struct {
   int a;
   int b;
} x_t;

typedef enum {
   A,
   B,
   C
} y_t;

void main(int argc, char *argv[])
{
   int ret;
   unsigned int ctlType;
   void *pvArg;

   // int a;
   // char b;
   // short c;
   // long d;
   // double e;
   // long double f;
   // unsigned char g;
   // unsigned short h;
   unsigned int i;
   // unsigned long j;
   char *k;
   // int *l;
   // double *m;
   // long double *n;
   void *o;
   // void **p;
   // unsigned char *r;
   // unsigned int *s;
   // char t[50];
   // int u[50];
   // double v[50];
   // long double y[50];
   // unsigned char z[50];
   // unsigned int aa[50];
   // x_t ab;
   // y_t ac;

   ret = DataGet(ctlType, pvArg, "Riwbt",
      i, i, k, o, k
      // , b, c, d, e, f, g,
      // h, i, j, k, l, m, n, o, p, 
      // r, s, &t, &u, &v, &y, &z,
      // &aa, &func1, &func2, ab, ac
   );

   exit(EXIT_SUCCESS);
}
 