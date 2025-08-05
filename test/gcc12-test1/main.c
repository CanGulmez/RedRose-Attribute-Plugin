/**
 * Test Program
 */

#include <stdio.h> 
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <stdarg.h>
#include <stdbool.h>

#define __airformat__   __attribute__((airformat(3, 4)))

void __airformat__ print_formatted_string(int x, int y, 
   const char *fmt, ...) 
{

}

int* func1(void** x, void* y)
{

}

int* func2(void* y)
{  

}

void main(int argc, char *argv[])
{
   int x;
   int y;

   int a;
   int b;
   unsigned int c;
   char *d;
   void **e;

   print_formatted_string(x, y, "Rwib", c, d, a, e);

   exit(EXIT_SUCCESS);
}
 