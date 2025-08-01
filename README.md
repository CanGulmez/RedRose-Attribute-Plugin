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

We have a GCC plugin that adds a custom attribute `custom_format`
to functions. The attribute takes two integer arguments: the
index of the format string and the index of the first variadic
argument in the function's parameter list. The plugin then 
checks calls to functions with this attribute to ensure that
the variadic arguments match the format string.

## Plugin Initialization (`plugin_init`)

+ Checks the plugin version compatibility.
+ Creates a hash table (`custom_attr_map`) to store information
  about functions with the `custom_format` attribute. The key
  is the function declaration, and the value is a 
  `struct custom_attr_info` containing the two indices.
+ Registers the `custom_format` attribute with GCC.
+ Registers a callback (`AST_callback`) to be called at the 
  `PLUGIN_PRE_GENERICIZE` stage.

## Attribute Handling (`custom_format_attribute`)

+ This function is called by GCC when the `custom_format` 
  attribute is encountered. It checks that the attribute is 
  applied to a function and that it has exactly two integer
  constant arguments. If not, it issues a warning and rejects
  the attribute.

## AST Callback (`AST_callback`)

+ This callback is invoked for every function declaration in the
  AST. If the function has the `custom_format` attribute, it
  extracts the two integer arguments and stores them in the hash
  table (mapped to the function node).
+ Then, it walks the function's body (AST) using `walk_tree` and
  the function `catch_desired_data` to check function calls.

## Checking Function Calls (`catch_desired_data`)

+ During the walk of the AST, this function is called for every
  node. It looks for call expressions (`CALL_EXPR`).
+ For each call, it gets the called function and checks if it
  is in the hash table (i.e., has the `custom_format`).
+ If found, it retrieves the stored indices.