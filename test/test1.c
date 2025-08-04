/**
 * Test Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <stdarg.h>
#include <stdbool.h>

#define __custom__      __attribute__((custom_format(3, 4)))

void __custom__ printf_formatted_string(int x, int y, 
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
   int x = 1;
   int y = 2;

   int a = 5.14;
   int b = 1;
   unsigned int c = 5;
   void *d;

   printf_formatted_string(x, y, "Rlllllwii", c, d, a, b);

   exit(EXIT_SUCCESS);
}
 