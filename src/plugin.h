/** 
 * The GCC Plugin Implementation
 */

/* Standard GLIBC libraries */

#define _GCC_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdarg.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
 
/* GCC-Plugin libraries */
 
#include <gcc-plugin.h>
#include <plugin-version.h>
#include <tree.h>
#include <tree-pass.h>
#include <function.h>
#include <cp/cp-tree.h>
#include <c-family/c-common.h>
#include <coretypes.h>
#include <toplev.h>
#include <tree-pretty-print.h>
#include <context.h>
#include <diagnostic.h>

/* Global definations */
 
#define DATA_FUNC1                           "DataGet"
#define DATA_FUNC2                           "DataSet"
#define SOURCE_FILE                          "../test/test1.c"
#define BUFFER_SIZE                          1024

/* Defined data types */
 
#define CHAR                                 "char"
#define SHORT                                "short"
#define INT                                  "int"
#define LONG                                 "long"
#define UNSIGNED_CHAR                        "unsigned char"
#define UNSIGNED_SHORT                       "unsigned short"
#define UNSIGNED_INT                         "unsigned int"
#define UNSIGNED_LONG                        "unsigned long"
#define FLOAT                                "double"   
#define LONG_FLOAT                           "long double"
#define BOOLEAN                              "bool"
#define STRUCTURE                            "struct"
#define ENUMERAL                             "enum"
#define POINTER_CHAR                         "char*"
#define POINTER_INT                          "int*"
#define POINTER_DOUBLE                       "double*"
#define POINTER_LONG_DOUBLE                  "long double*"
#define POINTER_VOID                         "void*"
#define POINTER_DOUBLE_VOID                  "void**"
#define POINTER_UNSIGNED_CHAR                "unsigned char*"
#define POINTER_UNSIGNED_INT                 "unsigned int*"
#define ARRAY_UNSIGNED_CHAR                  "unsigned char[]"
#define ARRAY_CHAR                           "char[]"
#define ARRAY_UNSIGNED_INT                   "unsigned int[]"
#define ARRAY_INT                            "int[]"
#define GENERIC_INT                          "integer"
#define GENERIC_FLOAT                        "floating-point"
#define GENERIC_PTR                          "pointer"
#define GENERIC_ARRAY                        "array"
#define UNKNOWN_TYPE                         "unknown-type"

/* Defined format specifiers */

#define FMT_R                                'R'
#define FMT_b                                'b'
#define FMT_i                                'i'
#define FMT_w                                'w'
#define FMT_P                                'P'
#define FMT_s                                's'
#define FMT_j                                'j'
#define FMT_d                                'd'
#define FMT_c                                'c'
#define FMT_x                                'x'
#define FMT_D                                'D'
#define FMT_A                                'A'
#define FMT_t                                't'
#define FMT_h                                'h'
#define FMT_H                                'H'
#define FMT_f                                'f'
#define FMT_l                                'l'
#define FMT_r                                'r'
 
/* Custom error definations */
 
#define syscall_error() do {                                                                    \
   fprintf(stderr, "*** ERROR: %s (%s::%d) ***\n", xstrerror(errno), __FILE__, __LINE__);       \
   exit(EXIT_FAILURE);                                                                          \
} while (0)

#define custom_error(errmsg, ...) do {                                                          \
   fprintf(stderr, "*** ERROR: " errmsg " (%s::%d) ***\n", ##__VA_ARGS__, __FILE__, __LINE__);  \
   exit(EXIT_FAILURE);                                                                          \
} while (0)

#define specifier_error(errmsg, code, file, line, space) do {                                   \
   fprintf(stderr, "In source file '%s'\n", file);                                              \
   fprintf(stderr, "%s\n", errmsg);                                                             \
   fprintf(stderr, "   %d | %s\n", line, code_line);                                            \
   if (space != -1) {                                                                           \
      fprintf(stderr, "      | ");                                                              \
      for (int i = 0; i < space; i++)                                                           \
         fprintf(stderr, " ");                                                                  \
      fprintf(stderr, "^\n");                                                                   \
      fprintf(stderr, "      | ");                                                              \
      for (int i = 0; i < space; i++)                                                           \
         fprintf(stderr, " ");                                                                  \
      fprintf(stderr, "|\n");                                                                   \
   }                                                                                            \
   fprintf(stderr, "Exited with status %d\n", EXIT_FAILURE);                                    \
   exit(EXIT_FAILURE);                                                                          \
} while (0)

#define S(fstr, sstr)               (strcmp(fstr, sstr) == 0)
 
/* Function prototypes */

int DataGet(unsigned int ctlType, void *pvArg, const char *pcFormat, ...);
typedef int (*AppPreHook_f)(void **, void *);
typedef int (*AppPostHook_f)(void *);
