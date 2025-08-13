# The `airformat` Attribute Implementation

MAJOR := 1
MINOR := 0
PATCHLEVEL := 0

ifeq ($(ARCH), native)					# Native, x86_64, 64-bit
	CC 		:= x86_64-linux-gnu-gcc-$(VERSION)				  
	PLUGARGS	:=	-fplugin-arg-plugin-target-arch=x86_64
else ifeq ($(ARCH), armhf)		       # ARM, hard-floating, 32-bit
	CC 		:= arm-linux-gnueabihf-gcc-$(VERSION)
	PLUGARGS := -fplugin-arg-plugin-target-arch=armhf
else ifeq ($(ARCH), aarch64)			# ARM 64-bit (newer)
	CC 		:= aarch64-linux-gnu-gcc-$(VERSION)
	PLUGARGS := -fplugin-arg-plugin-target-arch=aarch64
else ifeq ($(ARCH), riscv64)			# RISCV 64-bit
	CC 		:= riscv64-linux-gnu-gcc-$(VERSION)
	PLUGARGS := -fplugin-arg-plugin-target-arch=riscv64
endif
 
GP				:= x86_64-linux-gnu-g++-$(VERSION)
SOURCES 		:= ./src/plugin.c 
PLUGIN_INC  := /usr/lib/gcc/x86_64-linux-gnu/$(VERSION)/plugin
INCLUDES 	:= -I$(PLUGIN_INC)/include 
GFLAGS 		:= -g -shared -fPIC -o 
LIBRARY 		:= plugin.so
TEST 			:= ./test/test.c
BINARY 		:= ./test/test
RM 			:= rm -rf
VALLOG      := valgrind.log
VALBIN      := valgrind
VALFLAGS    := --leak-check=full --show-leak-kinds=all \
					--track-origins=yes --track-fds=yes \
					--suppressions=./gcc.supp \
					--log-file=$(VALLOG)
VALGRIND    := $(VALBIN) $(VALFLAGS)
 
# Run the all command at once. if on success, remove the 
# output automatically, if on failure, remove it manually.
all:
	$(GP) $(INCLUDES) $(GFLAGS) $(LIBRARY) $(SOURCES)
	$(CC) $(TEST) -o $(BINARY) -fplugin=./$(LIBRARY) $(PLUGARGS)
	$(RM) $(LIBRARY)

.PHONY: clean

clean:
	$(RM) $(LIBRARY)
 