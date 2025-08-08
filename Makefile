# GCC Plugin Implmentation

MAJOR := 1
MINOR := 0
PATCHLEVEL := 0

ifeq ($(ARCH), native)					# Native, x86_64, 64-bit
	CC := gcc-$(VERSION)				  
	GP := g++-$(VERSION)
else ifeq ($(ARCH), armhf)		       # ARM, hard-floating, 32-bit
	CC := arm-linux-gnueabihf-gcc-$(VERSION)
	GP := arm-linux-gnueabihf-g++-$(VERSION)
else ifeq ($(ARCH), aarch64)			# ARM 64-bit (newer)
	CC := aarch64-linux-gnu-gcc-$(VERSION)
	GP := aarch64-linux-gnu-g++-$(VERSION)
else ifeq ($(ARCH), riscv64)			# RISCV 64-bit
	CC := riscv64-linux-gnu-gcc-$(VERSION)
	GP := riscv64-linux-gnu-g++-$(VERSION)
endif
 
SOURCES 		:= ./src/plugin.c 
PLUGIN_INC 	:= /usr/lib/gcc/x86_64-linux-gnu/$(VERSION)/plugin
# PLUGIN_INC 	:= $(shell $(CC) -print-file-name=plugin)
INCLUDES 	:= -I$(PLUGIN_INC)/include
GFLAGS 		:= -shared -fPIC -o 
LIBRARY 		:= plugin.so
TEST 			:= ./test/test.c
BINARY 		:= ./test/test
RM 			:= rm -rf
 
# Run the all command at once. if on success, remove the 
# output automatically, if on failure, remove it manually.
all:
	$(GP) $(INCLUDES) $(GFLAGS) $(LIBRARY) $(SOURCES)
	$(CC) $(TEST) -o $(BINARY) -fplugin=./$(LIBRARY)
	$(RM) $(LIBRARY)

.PHONY: clean

clean:
	$(RM) $(LIBRARY)
 