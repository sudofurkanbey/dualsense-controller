CC ?= gcc
CXX ?= g++
CFLAGS ?= -Wall -Wextra -O2 -std=gnu11
override CFLAGS += -Iinclude $(shell pkg-config --cflags hidapi-hidraw 2>/dev/null || echo "-I/usr/include/hidapi")
LIBS ?= $(shell pkg-config --libs hidapi-hidraw 2>/dev/null || echo "-lhidapi-hidraw") -ludev

SRCDIR = src
INCDIR = include
BUILDDIR = build

OBJS = $(BUILDDIR)/crc32.o $(BUILDDIR)/dualsense.o $(BUILDDIR)/virtual_controller.o $(BUILDDIR)/virtual_controller_linux.o
MAIN_OBJ = $(BUILDDIR)/main.o

STATIC_LIB = $(BUILDDIR)/libdualsense.a
CLI_TARGET = $(BUILDDIR)/dualsense-ctl
GUI_TARGET = $(BUILDDIR)/dualsense-controller

.PHONY: all cli gui appimage clean directories

all: directories $(CLI_TARGET) gui

directories:
	@mkdir -p $(BUILDDIR)

$(BUILDDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(STATIC_LIB): $(OBJS)
	ar rcs $@ $(OBJS)

$(CLI_TARGET): $(MAIN_OBJ) $(STATIC_LIB)
	$(CC) $(CFLAGS) $(MAIN_OBJ) $(STATIC_LIB) $(LIBS) -o $@

cli: directories $(CLI_TARGET)

gui: $(STATIC_LIB)
	@mkdir -p $(BUILDDIR)
	cd $(BUILDDIR) && qmake6 ../dualsense-controller.pro && $(MAKE)

appimage: all
	@./scripts/build-appimage.sh

clean:
	rm -rf $(BUILDDIR)
