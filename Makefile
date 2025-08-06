# GCC Plugin Implmentation

MAJOR := 1
MINOR := 0
PATCHLEVEL := 0

ifeq ($(COMPILER), gcc)
	CC := gcc 
	GP := g++
else ifeq ($(COMPILER), gcc-arm)
	CC := arm-linux-gnueabihf-gcc 
	GP := arm-linux-gnueabihf-g++
endif

SOURCES := ./src/plugin.h ./src/plugin.c 
INCLUDES := -I$(shell $(CC) -print-file-name=plugin)/include
GFLAGS := -shared -fPIC -o 
LIBRARY := plugin.so
TEST := ./test/test.c
BINARY := ./test/test
RM := rm -rf

$(LIBRARY) : $(SOURCES)
	$(GP) $(INCLUDES) $(GFLAGS) $(LIBRARY) $(SOURCES)
	$(CC) $(TEST) -o $(BINARY) -fplugin=./$(LIBRARY)

.PHONY: clean

clean:
	$(RM) $(LIBRARY)
 