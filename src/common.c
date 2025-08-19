/**
 * The 'airformat' Attribute Plugin Implementation
 */

#include "plugin.h"
 
/**
 * Compare the literal strings with each other.
 */
unsigned char S(const char* __restrict__ fliteral, 
	const char* __restrict__ sliteral)
{
	int fnum = 0, snum = 0;

	/* Iterate over both literals until one reaches at end */
	while (*fliteral != 0 || *sliteral != 0) {
		if (*fliteral != *sliteral)
			return false;
 
		*fliteral ++, *sliteral ++; /* Next character */
		if (*fliteral != 0) fnum ++;
		if (*sliteral != 0) snum ++;
	}
	if (fnum != snum)              /* Maybe length mismatch? */
		return false;
 
	return true;
}
  
/**
 * Get the current time and date to inform registration.
 */
const char* get_current_time(const char* __restrict__ format)
{
	time_t t;
	size_t s;
	struct tm *local;
	static char buffer[BUFFER_SIZE];
 
	t = time(NULL);            /* No need to check error cond. */
	local = localtime(&t);     
	if (local == NULL)
		syscall_error();
 
	s = strftime(buffer, BUFFER_SIZE, (format != NULL) ? 
		format : "%c", local);  /* Default format '%c' */
	if (s == 0)
		syscall_error();

	return buffer;
}
  
/**
 * Get the code line from source that is used with 'airformat' 
 * attribute.
 */
const char *get_code_line(const char* __restrict__ filename, 
		unsigned int line)
{
	FILE *file;
	int curr = 0;
	char *p;
	static char buffer[BUFFER_SIZE];

	file = fopen(filename, "r");              /* open the source file */
	if (file == NULL)
		syscall_error();
	
	/* Iterate the all lines until deisred one is catched */
	while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
		curr++;
		if (curr == line) {
			if (fclose(file) == -1)              /* close the file */
				syscall_error();
				
			buffer[strlen(buffer) - 1] = '\0';  /* null-terminating */
			p = buffer;
			while (*p == '\t') 
				p++;                            /* remove leading ' ' */
			memmove(buffer, p, strlen(buffer));

			return buffer; 
		}
	}
	return NULL;
}
