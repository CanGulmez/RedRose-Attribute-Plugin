# The `airformat` Attribute Plugin Implementation

This project covers the writing new attribute plugin to change
the behaviour of compiler for function declarations that defined
with this attribute.

Shortly, this attribute gives extra functionalities to compiler
by making, inspecting format specifiers, compare it with heading
arguments, check argument status or simalar things.

To use this attribute plugin, you have to build the source code
as dynamic library and then compile the target program with this
library as specifiying `--fplugin` option. The all details is
in `Makefile`.  
