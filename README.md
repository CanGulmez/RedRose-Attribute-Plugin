# GCC Plugin Implementation

## Overview

The plugin implements a custom attribute 'custom_format' that
can be applied to function declarations. The attribute takes
two integer arguments: `format_idx` and `first_id`. The plugin
then uses these indices to check the arguments of calls to the
attributed function against a format string.

## Key Components

+ Defines constants for type names (`CHAR`, `INT`) and format
  specifiers (`FMT_b`, `FMT_i`).
+ Defines error macros.
+ Declares function prototypes and the `custom_attr_info`
  structure to store the two indices for each function.
+ Defines the attribute specification (`custom_format_attr`).
+ Implements the hash and equality functions for the hash
  table (`custom_attr_hash`, `custom_attr_eq`).
+ Implements the attribute handler (`custom_format_attribute`)
  that validates the attribute usage (must be on a function
  with two constant integer arguments).
+ Implements helper functions:
  + `get_code_line`
  + `is_json_file`
  + `get_exact_type_name`
+ The core function `catch_desired_data` is a tree walker
  callback that checks function calls. It looks for calls to 
  functions that have the `custom_format` attribute and then
  checks the variadic arguments against the format string.
+ `AST_callback`: Registered to run at `PLUGIN_PRE_GENERICIZE`
  (after AST is built). It processes function declarations: if
  the function has the `custom_format` attribute, it stores
  the two indices in a hash table. Then it walks the function
  body to check calls.
+ `plugin_init`: Initializes the plugin, registers the attribute
  and the callback.

## Attribute Handling

+ The attribute `custom_format` is registered with GCC. It must
  have exactly two arguments (both integers). The handler
  `custom_format_attribute` checks:
  + It is applied to a function declaration.
  + There are exactly two arguments.
  + Both arguments are constant integers.

## Storing Attribute Information

+ In `AST_callback`, when a function declaration with the 
  `custom_format` attribute is found, the two integer arguments
  are stored in a `custom_attr_info` struct and put into a hash
  table (`custom_attr_map`), keyed by the function declaration.

## Checking Calls

+ The function `catch_desired_data` is called during the tree 
  walk of the function body. It looks for `CALL_EXPR` nodes.
+ For each call, it checks if the callee is in the hash table
  (has the `custom_format` attribute). It retrieves the format
  string from the call arguments at the stored `format_idx`.
+ It then checks the variadic arguments (starting at `first_idx`
  ,also zero-indexed) against the format string.
+ For each character in the format string, it checks the type of
  the corresponding argument and reports an error if there is
  a mismatch.

