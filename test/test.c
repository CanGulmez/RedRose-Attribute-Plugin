/**
 * The `airformat` Attribute Test Porgram
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

/**
 * Correct attribute declaration
 */
#define __airformat__     __attribute__((airformat(3, 4)))

int __airformat__ DataGet(unsigned int ctlType, void *pvArg, 
                          const char *pcFormat, ...) { }

/**
 * Test Case 1
 * 
 * Apply the attribute to non-function object.
 */
#define __airformat1__   __attribute__((airformat(3, 4)))

__airformat1__ int x;

/**
 * Test Case 2

 * Define the one argument of attribute declaration as string.
 */
#define __airformat2__   __attribute__((airformat("3", 4)))

int __airformat2__ DataGet2(unsigned int ctlType, void *pvArg, 
                            const char *pcFormat, ...) { }

/**
 * Test Case 3
 * 
 * Use missing arguments for attribute declaration.
 */
#define __airformat3__     __attribute__((airformat(3)))

int __airformat3__ DataGet3(unsigned int ctlType, void *pvArg, 
                            const char *pcFormat, ...) { }

/**
 * Test Case 4
 * 
 * Use extra arguments for attribute declaration.
 */
#define __airformat4__     __attribute__((airformat(3, 4, 5)))

int __airformat4__ DataGet4(unsigned int ctlType, void *pvArg, 
                            const char *pcFormat, ...) { }

int *func1(void **a, void *b) { }
int *func2(void *a) { }

void main(int argc, char *argv[])
{
   int ret;
   unsigned int ctlType;
   void *pvArg;
   int a;
   unsigned int b;
   char *c;
   void *d;
   char *e;

   /** 
    * Test Case 5
    * 
    * Use all format speficiers correctly with the corrospending arguments.
    */
   ret = DataGet(ctlType, pvArg, "RiwbthH", a, b, c, d, e, &func1, &func2);

   /**
    * Test Case 6
    * 
    * Use all format specifiers correctly but give wrong arguments.
    */
   ret = DataGet(ctlType, pvArg, "RiwbtHH", a, b, c, d, e, &func1, &func2);
 
   /**
    * Test Case 7
    * 
    * Use some unrecognized format specifiers with no arguments.
    */
   ret = DataGet(ctlType, pvArg, "I");
 
   /**
    * Test Case 8
    * 
    * Use some unrecognized format specifiers with arguments.
    */
   ret = DataGet(ctlType, pvArg, "I", a);


   exit(EXIT_SUCCESS);
}
 