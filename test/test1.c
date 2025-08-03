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
   void *b;
   char c[] = {55.4, 66};

   printf_formatted_string(x, y, "iSs", a, b, &c);

   exit(EXIT_SUCCESS);
}
 