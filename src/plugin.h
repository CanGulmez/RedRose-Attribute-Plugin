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
#include <stringpool.h>    
#include <tree-iterator.h> 
#include <tree-pass.h>
#include <function.h>
#include <cp/cp-tree.h>
#include <c-family/c-common.h>
#include <coretypes.h>
#include <toplev.h>
#include <tree-pretty-print.h>
#include <context.h>
#include <diagnostic.h>
#include <hashtab.h>
#include <attribs.h>
#include <tree-iterator.h>
#include <tree-inline.h>
#include <vec.h>

/* Global definations */
 
#define ATTR_NAME                            "custom_format" 
#define BUFFER_SIZE                          1024
#define HTAB_SIZE                            256         

/* Defined data types */
 
#define CHAR                                 "char"
#define SHORT                                "short"
#define INT                                  "int"
#define LONG                                 "long"
#define FLOAT                                "double"   
#define LONG_FLOAT                           "long double"

#define UNSIGNED_CHAR                        "unsigned char"
#define UNSIGNED_SHORT                       "unsigned short"
#define UNSIGNED_INT                         "unsigned int"
#define UNSIGNED_LONG                        "unsigned long"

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

#define ARRAY_CHAR                           "char[]"
#define ARRAY_INT                            "int[]"
#define ARRAY_FLOAT                          "double[]"
#define ARRAY_LONG_FLOAT                     "long double[]"
#define ARRAY_UNSIGNED_CHAR                  "unsigned char[]"
#define ARRAY_UNSIGNED_INT                   "unsigned int[]"
#define ARRAY_UNSIGNED_FLOAT                 "unsigned double[]"
#define ARRAY_UNSIGNED_LONG_FLOAT            "unsigned long double[]"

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

#define S(fstring, sstring)               (strcmp(fstring, sstring) == 0)

/* Global constants */

int plugin_is_GPL_compatible;          /* MUST be defined */

htab_t custom_attr_map = NULL;         /* Global hash table */

struct custom_attr_info {              /* Hash table info */
   int func_uid;
   int format_idx;
   int first_idx;
};

/* Function prototypes */

static hashval_t custom_attr_hash(const void *);
static int custom_attr_eq(const void *, const void *);
static tree custom_format_attribute(tree *, tree, tree, 
                                    int, bool *); 
static const char *get_code_line(const char *, unsigned);
static const char *get_exact_type_name(tree);
static tree catch_desired_data(tree *, int *, void *);
static void register_attributes(void *, void *);
static void AST_callback(void *, void *);
int plugin_init(struct plugin_name_args *,
                struct plugin_gcc_version *);

/* Attribute specification structure */

#if (__GNUC__ == 10)       /* GCC 10.x.x */

   static struct attribute_spec custom_format_attr; 

#elif (__GNUC__ == 11)     /* GCC 11.x.x */

   static struct attribute_spec custom_format_attr; 

#elif (__GNUC__ == 12)     /* GCC 12.x.x */

   static struct attribute_spec custom_format_attr; 

#elif (__GNUC__ == 13)     /* GCC 13.x.x */

   static struct attribute_spec custom_format_attr = {
   .name = ATTR_NAME,
   .min_length = 2,
   .max_length = 2, 
   .decl_required = true,
   .type_required = false,                   
   .function_type_required = false,  
   .affects_type_identity = false,  
   .handler = custom_format_attribute, 
   .exclude = NULL
}; 

#endif
