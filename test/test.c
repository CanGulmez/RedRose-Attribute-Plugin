/**
 * Test Porgram
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define __airformat__   __attribute__((airformat(3, 4)))

int __airformat__ DataGet(unsigned int ctlType, void *pvArg, 
                          const char *pcFormat, ...)
{
   return 0;
}

void *func(void *)
{

}

void main(int argc, char *argv[])
{
   int ret;
   unsigned int ctlType;
   void *pvArg;

   // unsigned int a;
   // char *b;
   int c;
   void *d;

   ret = DataGet(ctlType, pvArg, "Ribf", c, d, &func);

   exit(EXIT_SUCCESS);
}
 