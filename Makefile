# GCC Plugin Implmentation

CC := gcc 
GP := g++
RM := rm -rf

SOURCES := ./src/plugin.h ./src/plugin.c 
INCLUDES := -I$(shell $(CC) -print-file-name=plugin)/include
GFLAGS := -shared -fPIC -o 
LIBRARY := plugin.so
TEST := ./test/test.c
BINARY := ./test/test

$(LIBRARY) : $(SOURCES)
	$(GP) $(INCLUDES) $(GFLAGS) $(LIBRARY) $(SOURCES)
	$(CC) $(TEST) -o $(BINARY) -fplugin=./$(LIBRARY)

.PHONY: clean

clean:
	$(RM) $(LIBRARY)
