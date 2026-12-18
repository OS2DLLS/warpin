# Build WarpIN's archive backend as a native Linux wic tool.
# The OS/2 PM front end is not used; WIArchiveRW is the real WarpIN backend.
CXX ?= g++
ROOT := $(abspath ..)
COMPAT := $(ROOT)/linux/compat
INCLUDES := -I$(COMPAT) -I$(ROOT)/include
FLAGS := -O2 -Wall -Wno-pragmas -D__LINUX__ -fpermissive -idirafter /usr/include
LIBS := -lbz2

SOURCES := \
	$(ROOT)/src/wiarchive/wiarchive.cpp \
	$(ROOT)/src/wiarchive/wiarchiverw.cpp \
	$(ROOT)/src/wiarchive/wicomp.cpp \
	$(ROOT)/src/wiarchive/widecomp.cpp \
	$(ROOT)/linux/wic_linux.cpp

HEADERS := \
	$(wildcard $(ROOT)/include/wiarchive/*.h) \
	$(wildcard $(ROOT)/linux/compat/cppbase/*.h) \
	$(wildcard $(ROOT)/linux/compat/libbz2/*.h) \
	$(ROOT)/linux/compat/io.h \
	$(ROOT)/linux/compat/direct.h

.PHONY: all clean test install

all: wic-linux

install: wic-linux
	mkdir -p $(ROOT)/bin
	cp wic-linux $(ROOT)/bin/wic
	chmod +x $(ROOT)/bin/wic

wic-linux: $(SOURCES) $(HEADERS)
	$(CXX) $(FLAGS) $(INCLUDES) $(SOURCES) -o $@ $(LIBS)

test: wic-linux
	./wic-linux --help

clean:
	rm -f wic-linux
