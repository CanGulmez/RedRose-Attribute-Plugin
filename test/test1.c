/**
 * Test Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <stdarg.h>

__attribute__((custom_format(1, 2)))
void printf_values(const char *fmt, ...)
{
   
}

void main(int argc, char *argv[])
{
   printf_values("bij", "hello", 42, ".json");

   exit(EXIT_SUCCESS);
}
 