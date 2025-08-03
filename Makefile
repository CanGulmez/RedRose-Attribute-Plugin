# GCC Plugin Implmentation

CC := gcc 
GP := g++
RM := rm -rf

SOURCES := ./src/plugin.h ./src/plugin.c 
INCLUDES := -I$(shell $(CC) -print-file-name=plugin)/include
GFLAGS := -shared -fPIC -o 
LIBRARY := plugin.so

$(LIBRARY) : $(SOURCES)
	$(GP) $(INCLUDES) $(GFLAGS) $(LIBRARY) $(SOURCES)

.PHONY: clean

clean:
	$(RM) $(LIBRARY)
