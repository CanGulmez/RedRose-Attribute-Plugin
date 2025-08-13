/**
 * The 'airformat' Attribute Plugin Implementation
 */

#include "plugin.h"

/**
 * Compare the literal strings with each other.
 */
static unsigned char S(const char* __restrict__ fliteral, 
   const char* __restrict__ sliteral)
{
   int fnum = 0, snum = 0;

   /* Iterate over both literals until one reaches at end */
   while (*fliteral != 0 || *sliteral != 0) {
      if (*fliteral != *sliteral)
         return false;

      *fliteral ++, *sliteral ++; /* Next characters */
      if (*fliteral != 0) fnum ++;
      if (*sliteral != 0) snum ++;
   }
   if (fnum != snum)             /* Maybe length mismatch? */
      return false;

   return true;
}

/**
 * Get the current time and date to inform registration.
 */
static const char* get_current_time(const char* __restrict__ format)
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
 * Get the target binary architecture to customize plugin logic.
 */
static void get_target_architecture(struct plugin_name_args *info)
{
   const char *key, *value;

   key = info->argv[0].key;          /* plugin arg key */
   value = info->argv[0].value;      /* plugin arg value */
   if (S(key, "target-arch")) {
      target_arch = S(value, TA_x86_64)  ? TA_x86_64  :
                    S(value, TA_ARMHF)   ? TA_ARMHF   : 
                    S(value, TA_AARCH64) ? TA_AARCH64 :
                    S(value, TA_RISCV64) ? TA_RISCV64 :
                    "unknown";
   } else {
      custom_error(PLUGIN_ERROR_KEY, key);
   }
}

/**
 * Hash function which uses the function-unique UIDs.
 */
static hashval_t airformat_attr_hash(const void *p)
{
   const int *uid = (const int *)p;
   return *uid;
}

/**
 * Compare the UIDs for lookup.
 */
static int airformat_attr_eq(const void *p1, const void *p2)
{
   const int *uid = (const int *) p1;
   const struct custom_attr_info *info;

   info = (const struct custom_attr_info *) p2;
   return *uid == info->func_uid;
}

/**
 * Control the 'airformat' attribute usage. 
 */
static tree airformat_attribute(tree *node, tree name, 
   tree args, int flags, bool *no_add_attrs)
{ 
   if (TREE_CODE(*node) != FUNCTION_DECL) {
      *no_add_attrs = true;
      custom_error(PLUGIN_ERROR_SCOPE);
      return NULL_TREE;
   }
   if (list_length(args) != 2) {
      *no_add_attrs = true; 
      custom_error(PLUGIN_ERROR_ARG_NUM);
      return NULL_TREE;
   }
   tree arg1 = TREE_VALUE(args);
   tree arg2 = TREE_VALUE(TREE_CHAIN(args));

   if (TREE_CODE(arg1) != INTEGER_CST || TREE_CODE(arg2) != INTEGER_CST) {
      *no_add_attrs = true;
      custom_error(PLUGIN_ERROR_ARG_TYPE);
      return NULL_TREE;
   }
   *no_add_attrs = false;

   return NULL_TREE;
} 
 
/**
 * Get the code line from source that is used with 'airformat' attribute.
 */
static const char *get_code_line(const char* __restrict__ filename, 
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
      curr ++;
      if (curr == line) {
         if (fclose(file))                   /* close the file */
            syscall_error();

         buffer[strlen(buffer) - 1] = '\0';  /* null-terminating */
         p = buffer;
         while (*p == ' ') 
            p ++;                            /* remove leading ' ' */
         memmove(buffer, p, strlen(buffer));

         return buffer; 
      }
   }
   return NULL;
}

/**
 * Converts GCC's internal type representation to strings.
 */
static const char *get_exact_type_name(tree type)
{
   switch (TREE_CODE(type)) {
      case INTEGER_TYPE:
         /** 
          * char --> INTEGER_TYPE, 8, !TYPE_UNSIGNED
          * unsigned char --> INTEGER_TYPE, 8, TYPE_UNSGINED
          * short --> INTEGER_TYPE, 16, !TYPE_UNSIGNED
          * unsigned short --> INTEGER_TYPE, 16, TYPE_UNSIGNED
          * int --> INTEGER_TYPE, 32, !TYPE_UNSIGNED
          * unsigned int --> INTEGER_TYPE, 32, TYPE_SIGNED
          * long --> INTEGER_TYPE, 64, !TYPE_UNSIGNED
          * unsigned long --> INTEGER_TYPE, 64, TYPE_SIGNED
          */
         if (TYPE_PRECISION(type) == 8) {
            return TYPE_UNSIGNED(type) ? UNSIGNED_CHAR : CHAR;
         } else if (TYPE_PRECISION(type) == 16) {
            return TYPE_UNSIGNED(type) ? UNSIGNED_SHORT : SHORT;
         } else if (TYPE_PRECISION(type) == 32) {
            return TYPE_UNSIGNED(type) ? UNSIGNED_INT : INT;
         } else if (TYPE_PRECISION(type) == 64) {
            return TYPE_UNSIGNED(type) ? UNSIGNED_LONG : LONG; 
         } else {
            return GENERIC_INT; 
         }
      case REAL_TYPE:
         /** 
          * float, double --> REAL_TYPE, 64
          * long double --> REAL_TYPE, 80
          */
         if (TYPE_PRECISION(type) == 64) {
            return FLOAT;
         } else if (TYPE_PRECISION(type) == 80) {
            return LONG_FLOAT;
         } else {
            return GENERIC_FLOAT;
         }
      case POINTER_TYPE: {
         tree el_type = TREE_TYPE(type);
         enum tree_code el_code = TREE_CODE(el_type);
         /**
          * char[] --> ARRAY_TYPE + INTEGER_TYPE, 8, !TYPE_UNSGINED
          * unsigned char[] --> ARRAY_TYPE + INTEGER_TYPE, 8, TYPE_UNSIGNED
          * int[] --> ARRAY_TYPE + INTEGER_TYPE, 32, !TYPE_UNSIGNED
          * unsigned int[] --> ARRAY_TYPE + INTEGER_TYPE, 32, TYPE_UNSIGNED
          */
         if (el_code == ARRAY_TYPE) {
            tree ar_type = TREE_TYPE(el_type);
            if (TREE_CODE(ar_type) == INTEGER_TYPE) {
               if (TYPE_PRECISION(ar_type) == 8)
                  return TYPE_UNSIGNED(ar_type) ? ARRAY_UNSIGNED_CHAR : ARRAY_CHAR;
               else if (TYPE_PRECISION(ar_type) == 32)
                  return TYPE_UNSIGNED(ar_type) ? ARRAY_UNSIGNED_INT : ARRAY_INT;
            } else if (TREE_CODE(ar_type) == REAL_TYPE) {
               if (TYPE_PRECISION(ar_type) == 64) 
                  return TYPE_UNSIGNED(ar_type) ? ARRAY_UNSIGNED_FLOAT : ARRAY_FLOAT;
               else if (TYPE_PRECISION(ar_type) == 80)
                  return TYPE_UNSIGNED(ar_type) ? ARRAY_UNSIGNED_LONG_FLOAT :
                     ARRAY_LONG_FLOAT;
            } else 
               return GENERIC_ARRAY;
         }
         /** 
          * char* --> POINTER_TYPE + INTEGER_TYPE, 8
          * const char* --> POINTER_TYPE + INTEGER_TYPE, 8
          * int* --> POINTER_TYPE + INTEGER_TYPE, 32
          * double* --> POINTER_TYPE + REAL_TYPE, 64
          * func* --> POINTER_TYPE + FUNCTION_TYPE
          */
         else if (el_code == INTEGER_TYPE) {
            if (TYPE_PRECISION(el_type) == 8)
               return TYPE_UNSIGNED(el_type) ? POINTER_UNSIGNED_CHAR : POINTER_CHAR;
            else if (TYPE_PRECISION(el_type) == 32)
               return TYPE_UNSIGNED(el_type) ? POINTER_UNSIGNED_INT : POINTER_INT;
         } else if (el_code == VOID_TYPE) {
            return POINTER_VOID;
         } else if (el_code == POINTER_TYPE && 
               TREE_CODE(TREE_TYPE(el_type)) == VOID_TYPE) {
            return POINTER_DOUBLE_VOID;
         } else if (el_code == REAL_TYPE) {
            return (TYPE_PRECISION(el_type) == 64) ? POINTER_FLOAT : POINTER_LONG_FLOAT;
         } else if (el_code == FUNCTION_TYPE) {
            char first = 1;
            static char buffer[BUFFER_SIZE];

            sprintf(buffer, "%s (", get_exact_type_name(TREE_TYPE(el_type)));
            for (tree arg = TYPE_ARG_TYPES(el_type); arg; arg = TREE_CHAIN(arg)) {
               if (TREE_VALUE(arg) == void_type_node)
                  break;
               if (!first)
                  strcat(buffer, ", ");
               strcat(buffer, get_exact_type_name(TREE_VALUE(arg)));
               first = 0;
            }
            strcat(buffer, ")");
            return buffer;
         } else {
            return GENERIC_PTR;
         }
      }
      case RECORD_TYPE:
         /** 
          * struct name { ... } --> RECORD_TYPE 
          * union name { ... } --> RECORD_TYPE
          */
         return STRUCTURE;
      case ENUMERAL_TYPE:
         /**
          * enum name { ... } --> ENUMERAL_TYPE
          */
         return ENUMERAL;
      case BOOLEAN_TYPE:
         /**
          * bool, _Bool --> BOOLEAN_TYPE (C99)
          */
         return BOOLEAN;
      default:
         return UNKNOWN_TYPE;
   }
}

/**
 * Core logic that 'airformat' attribute will be inspected with the
 * applied function to check its arguments.
 */
static tree catch_airformat_attr(tree *t, int *walk_subtrees, void *data)
{
   tree fndecl, arg, arg_type, format_tree;
   enum tree_code code;
   const char *type_name, *format, *fndecl_name, *code_line; 
   const char *prefix, *decl;
   char errmsg[BUFFER_SIZE], fmt_char;
   struct custom_attr_info *info;
   location_t arg_loc;
   expanded_location xloc;
   void **slot;
   int num_args, i, format_idx, first_idx, uid, prelen, index;
   
   code = TREE_CODE(*t);               /* Get the node code */
   if (code == CALL_EXPR) {
 
      fndecl = get_callee_fndecl(*t);  
      if (fndecl && DECL_NAME(fndecl)) {
         /* Checks if the called function has the ATTR_NAME attribute */
         fndecl_name = IDENTIFIER_POINTER(DECL_NAME(fndecl));
         uid = DECL_UID(fndecl);
 
         slot = htab_find_slot(custom_attr_map, &uid, NO_INSERT);
         if (slot && *slot) {
            info = (struct custom_attr_info *) *slot;
            format_idx = info->format_idx;
            first_idx = info->first_idx;
            num_args = call_expr_nargs(*t);
            if (num_args == format_idx)
               custom_error(PLUGIN_ERROR_ATTR_NUM);

            /* Retrieves the format string argument */
            format_tree = CALL_EXPR_ARG(*t, format_idx - 1);
            format = c_getstr(format_tree);
            if (!format) 
               custom_error(PLUGIN_ERROR_FMT);
 
            index = 0;
            for (i = 0; i < strlen(format); i++) {
               /* Do nothing if the any argument is not supplied. */
               if (num_args == format_idx)
                  break;

               arg = CALL_EXPR_ARG(*t, format_idx + index);
               arg_loc = EXPR_LOCATION(*t);
               xloc = expand_location(arg_loc);
               code_line = get_code_line(xloc.file, xloc.line);
               prefix = strstr(code_line, "\"");
               prelen = strlen(code_line) - strlen(prefix) + i + 1;
               arg_type = TREE_TYPE(arg);
               fmt_char = format[i];
               /* According to target binary architecture, make some changes to
                  provide consistancy between different compilers and versions. */
               type_name = get_exact_type_name(arg_type);
               switch (fmt_char) {
                  case FMT_R:    /* MUST be at beginning, doesn't expect any argument */
                     if (i != 0) {
                        sprintf(errmsg, "Format specifier '%c' must be at the begining",
                           FMT_R);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line, prelen);
                     }                  
                     /* Don't proceed to next argument */
                     break;
                  
                  case FMT_b:    /* unsigned char[], bool, char*, int, unsigned
                                    int, void* */
                     if (!S(type_name, ARRAY_UNSIGNED_CHAR) && !S(type_name, INT) &&
                         !S(type_name, POINTER_CHAR) && !S(type_name, BOOLEAN) &&
                         !S(type_name, UNSIGNED_INT) && !S(type_name, POINTER_VOID)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s', '%s', "
                           "'%s', '%s', '%s' or '%s' but given '%s'", FMT_b, 
                           ARRAY_UNSIGNED_CHAR, INT, POINTER_CHAR, BOOLEAN, 
                           UNSIGNED_INT, POINTER_VOID, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line,
                           prelen);
                     }   
                     index ++;   /* Next argument */
                     break; 

                  case FMT_i:    /* int, unsigned int */
                     if (!S(type_name, INT) && !S(type_name, UNSIGNED_INT)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' or "
                           "'%s' but given '%s'", FMT_i, INT, UNSIGNED_INT, 
                           type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line,
                           prelen);
                     }
                     index ++;   /* Next argument */
                     break;
 
                  case FMT_w:    /* expects two arguments: unsigned int, char* */ 
                     if (!S(type_name, UNSIGNED_INT)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' as "
                           "its first argument but given '%s'", FMT_w, UNSIGNED_INT, 
                           type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line,
                           prelen);
                     }
                     index ++;   /* Next argument */

                     /* Proceed the second argument of format specifier 'w' */
                     arg = CALL_EXPR_ARG(*t, format_idx + index);
                     arg_type = TREE_TYPE(arg);
                     type_name = get_exact_type_name(arg_type);
                     
                     if (!S(target_arch, TA_x86_64) && S(type_name, POINTER_UNSIGNED_CHAR))
                        type_name = POINTER_CHAR;  /* NOT SAFE! CHANGE IT */

                     /* Check the type of second parameter of format specifier 'w' */
                     if (!S(type_name, POINTER_CHAR)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' as "
                           "its second argument but given '%s'", FMT_w, POINTER_CHAR, 
                           type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line,
                           prelen);  
                     }
                     index ++;   /* Next argument */
                     break;

                  case FMT_P:    /* char* */ 
                     if (!S(type_name, POINTER_CHAR)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' but"
                           " given '%s'", FMT_P, POINTER_CHAR, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line, 
                           prelen);
                     }
                     index ++;   /* Next argument */
                     break;

                  case FMT_s:    /* char[], char*, unsigned char[] */  
                     if (!S(target_arch, TA_x86_64) && S(type_name, POINTER_UNSIGNED_CHAR))
                           type_name = POINTER_CHAR;  /* NOT SAFE! CHANGE IT */

                     if (!S(type_name, ARRAY_CHAR) && !S(type_name, POINTER_CHAR) &&
                         !S(type_name, ARRAY_UNSIGNED_CHAR)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s', '%s' or "
                           "'%s' but given '%s'", FMT_s, ARRAY_CHAR, POINTER_CHAR, 
                           ARRAY_UNSIGNED_CHAR, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line,
                           prelen);
                     }
                     index ++;   /* Next argument */
                     break; 

                  case FMT_j:    /* doesn't expect any argument */

                     /* Don't proceed to next argument */
                     break;
               
                  case FMT_d:    /* doesn't expect any argument */

                     /* Don't proceed to next argument */
                     break;

                  case FMT_c:    /* doesn't expect any argument */

                     /* Don't proceed to next argument */
                     break;

                  case FMT_x:    /* doesn't expect any argument */
                 
                     /* Don't proceed to next argument */
                     break;

                  case FMT_D:    /* doesn't expect any argument */
                   
                     /* Don't proceed to next argument */
                     break;

                  case FMT_A:    /* doesn't expect any argument */
                   
                     /* Don't proceed to next argument */
                     break;

                  case FMT_t:    /* char* */
                     if (!S(target_arch, TA_x86_64) && S(type_name, POINTER_UNSIGNED_CHAR))
                           type_name = POINTER_CHAR;  /* NOT SAFE! CHANGE IT */

                     if (!S(type_name, POINTER_CHAR)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' but"
                           " given '%s'", FMT_P, POINTER_CHAR, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line, 
                           prelen);
                     }
                     index ++;   /* Next argument */
                     break;

                  case FMT_h:    /* int* (void**, void*) */
                     decl = "int* (void**, void*)";
                     if (!S(type_name, decl)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' but "
                           "given '%s'", FMT_h, decl, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line, 
                           prelen);
                     }
                     index ++;   /* Next argument */
                     break;
 
                  case FMT_H:    /* int* (void*) */
                     decl = "int* (void*)";
                     if (!S(type_name, decl)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' but "
                           "given '%s'", FMT_H, decl, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line, 
                           prelen);
                     }
                     index ++;   /* Next argument */
                     break;

                  case FMT_f:    /* doesn't expect any argument */
                
                     /* Don't proceed to next argument */
                     break;

                  case FMT_l:    /* doesn't expect any argument */
                   
                     /* Don't proceed to next argument */
                     break;

                  case FMT_r:    /* doesn't expect any argument */

                     /* Don't proceed to next argument */
                     break;

                  default:
                     sprintf(errmsg, "Found unrecognized format specifier");
                     specifier_error(errmsg, code_line, xloc.file, xloc.line, 
                        prelen);
                     break;

                  /* Free allocated memory for argument types */
                  free((void *) &type_name);
               }
            }
         } 
      }
   }
   *walk_subtrees = 1;           /* Keep walking */
   return NULL_TREE;
}

/**
 * `airformat` callback that is called for each function that 
 * is defined with this attribute.
 */
static void airformat_callback(void *event_data, void *user_data)
{
   tree node, attr, args, arg1, arg2, body;
   struct custom_attr_info *info;
   void **slot;
   
   node = (tree) event_data;
   if (TREE_CODE(node) == FUNCTION_DECL) {
      const char *name = IDENTIFIER_POINTER(DECL_NAME(node));

      /* Checks if the function has the ATTR_NAME attribute */
      attr = lookup_attribute(ATTR_NAME, DECL_ATTRIBUTES(node));
      if (attr) {
         args = TREE_VALUE(attr);
         if (list_length(args) != 2)
            custom_error(PLUGIN_ERROR_ARG_NUM);

         arg1 = TREE_VALUE(args);
         arg2 = TREE_VALUE(TREE_CHAIN(args));
         if (TREE_CODE(arg1) != INTEGER_CST || TREE_CODE(arg2) != INTEGER_CST)
            custom_error(PLUGIN_ERROR_ARG_TYPE);

         /* Stores the format string index and first variadic argument index */
         info = XNEW(struct custom_attr_info);
         info->func_uid = DECL_UID(node);
         info->format_idx = TREE_INT_CST_LOW(arg1);
         info->first_idx = TREE_INT_CST_LOW(arg2);
         /* Adds the function to the hash table with its attribute info */
         slot = htab_find_slot(custom_attr_map, &info->func_uid, INSERT);
         *slot = info;
      }
      body = DECL_SAVED_TREE(node);
      if (!body)
         return;
      /* Traverses the function body to check function calls */
      walk_tree(&body, catch_airformat_attr, NULL, NULL);
   }
}
 
/**
 * Register the `airformat` attribute into plugin.
 */
static void register_airformat(void *event_data, void *user_data)
{
   register_attribute(&airformat_attr);
}

/**
 * Initialize the plugin with registered `airformat` attribute.
 */
int plugin_init(struct plugin_name_args *plugin_info,
                struct plugin_gcc_version *plugin_version)
{
   const char *base_name = plugin_info->base_name;
   const char *full_name = plugin_info->full_name;
   const char *curr_time = get_current_time("%X");
   const char *base_version = gcc_version.basever;

   /* Set the 'target_arch' to customize the attribute 
      behaviour according to target architecture */
   get_target_architecture(plugin_info);
 
   /* Initialze the hash table with 'HTAB_SIZE'. */
   custom_attr_map = htab_create(HTAB_SIZE, airformat_attr_hash, 
      airformat_attr_eq, NULL); 
 
   register_callback(
      base_name,                    /* Base name of plugin */
      PLUGIN_ATTRIBUTES,            /* Registration event */
      register_airformat,           /* Attribute handler callback */
      NULL                          /* No need external data */
   );
   register_callback(
      base_name,                    /* Base name of plugin */
      PLUGIN_PRE_GENERICIZE,        /* Registration event */
      airformat_callback,           /* Attribute handler callback */
      NULL                          /* No need external data */
   ); 
   
   fprintf(stdout, "\n[%s] '%s' attribute applied (%s)\n\n", 
      curr_time, ATTR_NAME, base_version);

   // printf("%d\n", S1("hello", "hello"));
      
   return EXIT_SUCCESS;
}
 