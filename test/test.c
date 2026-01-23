/**
 * The 'redrose' Attribute Test Porgram
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

unsigned char func(void) __attribute__((redrose(3, 4)));

/**
 * Correct attribute declaration
 */

#define __redrose__     __attribute__((redrose(3, 4)))

int __redrose__ DataGet(unsigned int ctlType, void *pvArg, const char *pcFormat, ...) { }

/**
 * Test Case 1: Apply the attribute to non-function object.
 */
#define __redrose1__   __attribute__((redrose(3, 4)))

int __redrose1__ x;
 
/**
 * Test Case 2: Define the one argument of attribute declaration as string.
 */
#define __redrose2__   __attribute__((redrose("3", 4)))

int __redrose2__ DataGet2(unsigned int ctlType, void *pvArg, const char *pcFormat, ...) { }

/**
 * Test Case 3: Use missing arguments for attribute declaration.
 */
#define __redrose3__     __attribute__((redrose(3)))

int __redrose3__ DataGet3(unsigned int ctlType, void *pvArg, const char *pcFormat, ...) { }
 
/**
 * Test Case 4: Use extra arguments for attribute declaration.
 */
#define __redrose4__     __attribute__((redrose(3, 4, 5)))

int __redrose4__ DataGet4(unsigned int ctlType, void *pvArg, const char *pcFormat, ...) { }
 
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
	 * Test Case 5: Use all format speficiers correctly with the corrospending arguments.
	 */
	ret = DataGet(ctlType, pvArg, "RiwbthH", a, b, c, d, e, &func1, &func2);

	/**
	 * Test Case 6: Use all format specifiers correctly but give wrong arguments.
	 */
	ret = DataGet(ctlType, pvArg, "RiwbtHH", a, b, c, d, e, &func1, &func2);

	/**
	 * Test Case 7: Don't use some any argument but give some format specifiers.
	 */
	ret = DataGet(ctlType, pvArg, "i");
 
	/**
	 * Test Case 8: Use some unrecognized format specifiers with arguments.
	 */
	ret = DataGet(ctlType, pvArg, "I", a);

	/**
	 * Test Case 9: Use more arguments more then required format speficiers.
	 */
	ret = DataGet(ctlType, pvArg, "i", a, b);

	/**
	 * Test Case 10: Don't use any format specifiers but give some arguments.
	 */
	ret = DataGet(ctlType, pvArg, "", a);

	exit(EXIT_SUCCESS);
}
 