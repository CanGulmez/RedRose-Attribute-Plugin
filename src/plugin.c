/**
 * The GNU Plugin Implementation
 */

#include "plugin.h"

/**
 * Hash function for the custom attribute map
 */
static hashval_t custom_attr_hash(const void *p)
{
   const int *uid = (const int *)p;
   return *uid;
}
 
/**
 * Equality function for the custom attribute map
 */
static int custom_attr_eq(const void *p1, const void *p2)
{
   const int *uid = (const int *) p1;
   const struct custom_attr_info *info;

   info = (const struct custom_attr_info *) p2;
   return *uid == info->func_uid;
}
 
/**
 * Attribute handler
 */
static tree custom_format_attribute(tree *node, tree name, 
   tree args, int flags, bool *no_add_attrs)
{ 
   if (TREE_CODE(*node) != FUNCTION_DECL) {
      custom_error("The attribute can be applied to only functions");
      *no_add_attrs = true;
   }
   if (list_length(args) != 2) {
      custom_error("The attribute requires two arguments");
      *no_add_attrs = true; 
   }
   tree arg1 = TREE_VALUE(args);
   tree arg2 = TREE_VALUE(TREE_CHAIN(args));

   if (TREE_CODE(arg1) != INTEGER_CST || TREE_CODE(arg2) != INTEGER_CST) {
      custom_error("The attribute expects constant integer arguments");
      *no_add_attrs = true;
   }
   *no_add_attrs = false;

   return NULL_TREE;
}

/**
 * Return the desired code line placed at 'index'.
 */
static const char *get_code_line(const char *filename, unsigned int line)
{
   FILE *file;
   int curr = 0;
   char *p;
   static char buffer[BUFFER_SIZE];

   file = fopen(filename, "r");     /* open the source file */
   if (file == NULL)
      syscall_error();
   
   /* Iterate the all lines until deisred one is catch */
   while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
      curr ++;
      if (curr == line) {
         buffer[strlen(buffer) - 1] = '\0';  /* null-terminating */
         p = buffer;
         while (*p == ' ') 
            p ++;                           /* remove leading ' ' */
         strncpy(buffer, p, strlen(buffer));

         return buffer; 
      }
   }
   fclose(file);
   return NULL;
}

/**
 * Read the 'path' file and then parse it. Return 1 
 * if the  data is in json format and 0 if it is not.
 */
static unsigned char is_json_file(const char *filename)
{
   return 0;
}

/**
 * Get the exact type of the tree node.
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
            return (TYPE_PRECISION(el_type) == 64) ? POINTER_DOUBLE : POINTER_LONG_DOUBLE;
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
 * Find the required function and then inspect its arguments. 
 */
static tree catch_desired_data(tree *t, int *walk_subtrees, void *data)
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
   int num_args, i, format_idx, first_idx, variadic_count; 
   int uid, prelen;
   
   code = TREE_CODE(*t);   /* Get the node code */

   if (code == CALL_EXPR) {
      fndecl = get_callee_fndecl(*t);  /* Get called function */
      if (fndecl && DECL_NAME(fndecl)) {
         /* Checks if the called function has the ATTR_NAME attribute */
         fndecl_name = IDENTIFIER_POINTER(DECL_NAME(fndecl));
         uid = DECL_UID(fndecl);

         slot = htab_find_slot(custom_attr_map, &uid, NO_INSERT);
         if (slot && *slot) {
            info = (struct custom_attr_info *) *slot;
            /* Converts 1-based indices 0-based */
            format_idx = info->format_idx;
            first_idx = info->first_idx;
            num_args = call_expr_nargs(*t);
            if (format_idx >= num_args) 
               custom_error("Found mismatch between format and arguments");

            /* Retrieves the format string argument */
            format_tree = CALL_EXPR_ARG(*t, format_idx - 1);
            format = c_getstr(format_tree);
            if (!format) 
               custom_error("Cannot get format specifier properly");

            /* Validates argument count matches format string length */
            variadic_count = num_args - format_idx;
            if (strlen(format) != variadic_count) 
               custom_error("Inded %ld format specifiers but got %d arguments",
                  strlen(format), variadic_count);
               
            for (i = 0; i < variadic_count; i++) {
               arg = CALL_EXPR_ARG(*t, format_idx + i);
               arg_type = TREE_TYPE(arg);
               type_name = get_exact_type_name(arg_type);
               printf("Arg #%d: %s\n", first_idx + i, type_name);
               fmt_char = format[i];
               arg_loc = EXPR_LOCATION(*t);
               xloc = expand_location(arg_loc);
               code_line = get_code_line(xloc.file, xloc.line);
               prefix = strstr(code_line, "\"");
               prelen = strlen(code_line) - strlen(prefix) + i + 1;
               
               switch (fmt_char) {
                  case FMT_R:
                        /* 'R' logic is here... */

                        break;

                  case FMT_b:    /* unsigned char[], boolean */
                     if (!S(type_name, ARRAY_UNSIGNED_CHAR)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' but "
                        "given '%s'", FMT_b, ARRAY_UNSIGNED_CHAR, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line,
                           prelen);
                     }   
                     break; 

                  case FMT_i:    /* int, unsigned int, long, unsigned long */
                     if (!S(type_name, INT) && !S(type_name, UNSIGNED_INT) &&
                         !S(type_name, LONG) && !S(type_name, UNSIGNED_LONG)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s', '%s' "
                           "'%s' or '%s' but given '%s'", FMT_i, INT, UNSIGNED_INT,
                           LONG, UNSIGNED_LONG, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line,
                           prelen);
                     }
                     break;

                  case FMT_w:
                     /* 'w' logic is here... */

                     break;

                  case FMT_P:
                     /* 'P' logic is here... */

                     break;

                  case FMT_s:    /* char[], unsigned char[], char*, unsigned char* */         
                     if (!S(type_name, ARRAY_CHAR) && !S(type_name, ARRAY_UNSIGNED_CHAR) &&
                         !S(type_name, POINTER_CHAR) && !S(type_name, POINTER_UNSIGNED_CHAR)){
                        sprintf(errmsg, "Format specifier '%c' accepts '%s', '%s', '%s' or "
                           "'%s' but given '%s'", FMT_s, ARRAY_CHAR, ARRAY_UNSIGNED_CHAR, 
                           POINTER_CHAR, POINTER_UNSIGNED_CHAR, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line,
                           prelen);
                     }
                     break; 

                  case FMT_j:
                     /* 'j' logic is here... */

                     break;
               
                  case FMT_d:
                     /* 'd' logic is here... */

                     break;

                  case FMT_c:
                     /* 'c' logic is here... */

                     break;

                  case FMT_x:
                     /* 'x' logic is here... */

                     break;

                  case FMT_D:
                     /* 'D' logic is here... */

                     break;

                  case FMT_A:
                     /* 'A' logic is here... */

                     break;

                  case FMT_t:
                     /* 't' logic is here... */

                     break;

                  case FMT_h:    /* int* (void**, void*) */
                     decl = "int* (void**, void*)";
                     if (!S(type_name, decl)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' but "
                           "given '%s'", FMT_h, decl, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line, 
                           prelen);
                     }
                     break;

                  case FMT_H:    /* int* (void*) */
                     decl = "int* (void*)";
                     if (!S(type_name, decl)) {
                        sprintf(errmsg, "Format specifier '%c' accepts '%s' but "
                           "given '%s'", FMT_H, decl, type_name);
                        specifier_error(errmsg, code_line, xloc.file, xloc.line, 
                           prelen);
                     }
                     break;

                  case FMT_f:
                     /* 'f' logic is here... */

                     break;

                  case FMT_l:
                     /* 'l' logic is here... */

                     break;

                  case FMT_r:
                     /* 'r' logic is here... */
                     
                     break;

                  default:
                     sprintf(errmsg, "Found unrecognized format specifier");
                     specifier_error(errmsg, code_line, xloc.file, xloc.line, 
                        prelen);
                     break;
               }
            }
         } 
      }
   }
   *walk_subtrees = 1;  /* Keep walking */
   return NULL_TREE;
}

/**
 * AST (Abstract Syntax Tree) Callback
 */
static void AST_callback(void *event_data, void *user_data)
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
            custom_error("The attribute requires two arguments");
         arg1 = TREE_VALUE(args);
         arg2 = TREE_VALUE(TREE_CHAIN(args));
         if (TREE_CODE(arg1) != INTEGER_CST || TREE_CODE(arg2) != INTEGER_CST)
            custom_error("The attribute expects constant integer arguments");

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
      walk_tree(&body, catch_desired_data, NULL, NULL);
   }
}

/**
 * Custom attribute registration 
 */
static void register_attributes(void *event_data, void *user_data)
{
   register_attribute(&custom_format_attr);
}

/**
 * Plugin initialization
 */
int plugin_init(struct plugin_name_args *plugin_info,
                struct plugin_gcc_version *version)
{
   const char *base_name = plugin_info->base_name;
   
   if (!plugin_default_version_check(version, &gcc_version))
      custom_error("Found plugin version mismatch");
   
   /* Initialze the hash table with 'HTAB_SIZE'. */
   custom_attr_map = htab_create(HTAB_SIZE, custom_attr_hash, 
      custom_attr_eq, NULL); 

   register_callback(
      base_name,                    /* Base name of plugin */
      PLUGIN_ATTRIBUTES,            /* Registration event */
      register_attributes,          /* Attribute handler callback */
      NULL                          /* No need external data */
   );
   register_callback(
      base_name,                    /* Base name of plugin */
      PLUGIN_PRE_GENERICIZE,        /* Registration event */
      AST_callback,                 /* Attribute handler callback */
      NULL                          /* No need external data */
   ); 

   fprintf(stdout, "GCC plugin loaded successfully (%s)\n", 
      gcc_version.basever);
   fprintf(stdout, "---------------------------------------\n");

   return EXIT_SUCCESS;
}
 