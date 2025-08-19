/** 
 * The 'airformat' Attribute Plugin Implementation
 */

#ifndef __ATTR_PLUGIN
#define __ATTR_PLUGIN

/* Standard GLIBC libraries */
 
#define _GCC_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdarg.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <sys/time.h>
 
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
#include <tm.h>
#include <config.h>
#include <system.h>
#include <target.h>
#include <opts.h>

/* Constant definations */
 
#define ATTR_NAME                            "airformat" 
#define BUFFER_SIZE                          1024
#define HTAB_SIZE                            256   

#define TA_x86_64                            "x86_64"
#define TA_ARMHF                             "armhf"
#define TA_AARCH64                           "aarch64"
#define TA_RISCV64                           "riscv64"
 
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
#define POINTER_FLOAT                        "double*"
#define POINTER_LONG_FLOAT                   "long double*"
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
#define SPECIAL_INT_VOID                     "int* (void*)"
#define SPECIAL_INT_VOID_VOID                "int* (void**, void*)"
#define GENERIC_INT                          "integer"
#define GENERIC_FLOAT                        "floating-point"
#define GENERIC_PTR                          "pointer"
#define GENERIC_ARRAY                        "array"
#define UNKNOWN_TYPE                         "unknown-type"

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
 
#define PLUGIN_ERROR_KEY                     "Unexpected plugin argument key: '%s'"
#define PLUGIN_ERROR_SCOPE                   "'airformat' attribute only can be applied to functions"
#define PLUGIN_ERROR_ARG_NUM                 "'airformat' attribute expects just two arguments"
#define PLUGIN_ERROR_ARG_TYPE                "'airformat' attribute expects constant integer arguments"
#define PLUGIN_ERROR_ATTR_NUM                "Not found any argument to inspect with format specifier"
#define PLUGIN_ERROR_FMT                     "Cannot get the format specifiers properly"

/* Plugin-specific declarations */

enum type_name {
	TN_CHAR,                                  /* char */
	TN_SHORT,                                 /* short */
	TN_INT,                                   /* int */
	TN_LONG,                                  /* long */
	TN_FLOAT,                                 /* double */
	TN_LONG_FLOAT,                            /* long double */
	TN_UNSIGNED_CHAR,                         /* unsigned char */
	TN_UNSIGNED_SHORT,                        /* unsigned short */
	TN_UNSIGNED_INT,                          /* unsigned int */
	TN_UNSIGNED_LONG,                         /* unsigned long */
	TN_BOOLEAN,                               /* bool */
	TN_STRUCTURE,                             /* struct */
	TN_ENUMERAL,                              /* enum */
	TN_POINTER_CHAR,                          /* char* */
	TN_POINTER_INT,                           /* int* */
	TN_POINTER_FLOAT,                         /* double* */
	TN_POINTER_LONG_FLOAT,                    /* long double* */
	TN_POINTER_VOID,                          /* void* */
	TN_POINTER_DOUBLE_VOID,                   /* void** */
	TN_POINTER_UNSIGNED_CHAR,                 /* unsigned char* */
	TN_POINTER_UNSIGNED_INT,                  /* unsigned int* */
	TN_ARRAY_CHAR,                            /* char[] */
	TN_ARRAY_INT,                             /* int[] */
	TN_ARRAY_FLOAT,                           /* double[] */
	TN_ARRAY_LONG_FLOAT,                      /* long double[] */
	TN_ARRAY_UNSIGNED_CHAR,                   /* unsigned char[] */
	TN_ARRAY_UNSIGNED_INT,                    /* unsigned int[] */
	TN_ARRAY_UNSIGNED_FLOAT,                  /* unsigned double[] */
	TN_ARRAY_UNSIGNED_LONG_FLOAT,             /* unsigned long double[] */
	TN_GENERIC_INT,                           /* integer */
	TN_GENERIC_FLOAT,                         /* floating-point */
	TN_GENERIC_PTR,                           /* pointer */
	TN_GENERIC_ARRAY,                         /* array */
	TN_UNKNOWN_TYPE,                          /* unknown */
	TN_SPECIAL_INT_VOID,                      /* int* (void*) */
	TN_SPECIAL_INT_VOID_VOID                  /* int* (void**, void*) */
};

struct custom_attr_info {                    /* Hash table info */
	int func_uid;
	int format_idx;
	int first_idx;
};

/* Function prototypes */

unsigned char S(const char* __restrict__, const char* __restrict__);
const char* get_current_time(const char* __restrict__);
void get_target_architecture(struct plugin_name_args*);
hashval_t airformat_attr_hash(const void*);
int airformat_attr_eq(const void*, const void*);
tree airformat_attribute(tree *, tree, tree, int, bool *);
const char *get_code_line(const char* __restrict__, unsigned int);
enum type_name get_exact_type_name(tree);
tree catch_airformat_attr(tree*, int*, void*);
void airformat_callback(void*, void*);
void register_airformat(void *, void *);
int plugin_init(struct plugin_name_args*, struct plugin_gcc_version*);
 
static struct attribute_spec airformat_attr = {
	.name = ATTR_NAME,                     /* attribute name */
	.min_length = 0,                       /* min number of arguments */
	.max_length = -1,                      /* max number of arguments */
	.decl_required = true,                 /* only for declarations */
	.type_required = false,                /* only for data types */
	.function_type_required = false,       /* only for function pointer type */
	.affects_type_identity = false,        /* requires type alising? */
	.handler = airformat_attribute,        /* attribute handler */
	.exclude = NULL                        /* bitmask for other attributes */
}; 
 
/* General-purpose and error macro function */
 
#define syscall_error() do {                                                                    \
	fprintf(stderr, "\n*** ERROR: %s (%s::%d) ***\n", xstrerror(errno), __FILE__, __LINE__);     \
} while (0)

#define custom_error(errmsg, ...) do {                                                          \
	fprintf(stderr, "\n*** ERROR: " errmsg " (%s::%d) ***\n", ##__VA_ARGS__, __FILE__, __LINE__);\
} while (0)

#define specifier_error(errmsg, code, file, line, space) do {                                   \
	fprintf(stderr, "\nIn source file '%s'\n", file);                                            \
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
} while (0)

#define CONVERT_TYPE_TO_STR(type_name)                                                          \
	((type_name == TN_CHAR)                      ? CHAR                      :                   \
	 (type_name == TN_SHORT)                     ? SHORT                     :                   \
	 (type_name == TN_INT)                       ? INT                       :                   \
	 (type_name == TN_LONG)                      ? LONG                      :                   \
	 (type_name == TN_FLOAT)                     ? FLOAT                     :                   \
	 (type_name == TN_LONG_FLOAT)                ? LONG_FLOAT                :                   \
	 (type_name == TN_UNSIGNED_CHAR)             ? UNSIGNED_CHAR             :                   \
	 (type_name == TN_UNSIGNED_SHORT)            ? UNSIGNED_SHORT            :                   \
	 (type_name == TN_UNSIGNED_INT)              ? UNSIGNED_INT              :                   \
	 (type_name == TN_UNSIGNED_LONG)             ? UNSIGNED_LONG             :                   \
	 (type_name == TN_BOOLEAN)                   ? BOOLEAN                   :                   \
	 (type_name == TN_STRUCTURE)                 ? STRUCTURE                 :                   \
	 (type_name == TN_ENUMERAL)                  ? ENUMERAL                  :                   \
	 (type_name == TN_POINTER_CHAR)              ? POINTER_CHAR              :                   \
	 (type_name == TN_POINTER_INT)               ? POINTER_INT               :                   \
	 (type_name == TN_POINTER_FLOAT)             ? POINTER_FLOAT             :                   \
	 (type_name == TN_POINTER_LONG_FLOAT)        ? POINTER_LONG_FLOAT        :                   \
	 (type_name == TN_POINTER_VOID)              ? POINTER_VOID              :                   \
	 (type_name == TN_POINTER_DOUBLE_VOID)       ? POINTER_DOUBLE_VOID       :                   \
	 (type_name == TN_POINTER_UNSIGNED_CHAR)     ? POINTER_UNSIGNED_CHAR     :                   \
	 (type_name == TN_POINTER_UNSIGNED_INT)      ? POINTER_UNSIGNED_INT      :                   \
	 (type_name == TN_ARRAY_CHAR)                ? ARRAY_CHAR                :                   \
	 (type_name == TN_ARRAY_INT)                 ? ARRAY_INT                 :                   \
	 (type_name == TN_ARRAY_FLOAT)               ? ARRAY_FLOAT               :                   \
	 (type_name == TN_ARRAY_LONG_FLOAT)          ? ARRAY_LONG_FLOAT          :                   \
	 (type_name == TN_ARRAY_UNSIGNED_CHAR)       ? ARRAY_UNSIGNED_CHAR       :                   \
	 (type_name == TN_ARRAY_UNSIGNED_INT)        ? ARRAY_UNSIGNED_INT        :                   \
	 (type_name == TN_ARRAY_UNSIGNED_FLOAT)      ? ARRAY_UNSIGNED_FLOAT      :                   \
	 (type_name == TN_ARRAY_UNSIGNED_LONG_FLOAT) ? ARRAY_UNSIGNED_LONG_FLOAT :                   \
	 (type_name == TN_GENERIC_INT)               ? GENERIC_INT               :                   \
	 (type_name == TN_GENERIC_FLOAT)             ? GENERIC_FLOAT             :                   \
	 (type_name == TN_GENERIC_PTR)               ? GENERIC_PTR               :                   \
	 (type_name == TN_GENERIC_ARRAY)             ? GENERIC_ARRAY             :                   \
	 (type_name == TN_SPECIAL_INT_VOID_VOID)     ? SPECIAL_INT_VOID_VOID     :                   \
	 (type_name == TN_SPECIAL_INT_VOID)          ? SPECIAL_INT_VOID          :                   \
	 UNKNOWN_TYPE)
 
#endif /* __ATTR_PLUGIN */ 
