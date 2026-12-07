# MATRIX PS3 RECORDER - PSL1GHT CEX package build
.SUFFIXES:
.NOTPARALLEL:

ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))

ifeq ($(strip $(PSL1GHT)),)
$(error "Please set PSL1GHT in your environment. export PSL1GHT=<path>")
endif

TITLE := MATRIX PS3 RECORDER
APPID := MXRC00001
CONTENTID := UP0001-$(APPID)_00-0000000000000000
ICON0 := $(ROOT)/pkgfiles/ICON0.PNG
SFOXML := $(ROOT)/sfo.xml

include $(PSL1GHT)/ppu_rules

TARGET := matrix-recorder
BUILD := $(ROOT)/build
SOURCES := $(ROOT)/src/ps3
DATA :=
INCLUDES := $(ROOT)/src/ps3 $(ROOT)/src/common
PKGFILES := $(ROOT)/pkgfiles

CFLAGS += -O2 -Wall -std=gnu99 -mcpu=cell $(MACHDEP) $(INCLUDE)
CXXFLAGS += -O2 -Wall -mcpu=cell $(MACHDEP) $(INCLUDE)
LIBS := -lio -lsysutil -lm

ifneq ($(BUILD),$(notdir $(CURDIR)))
export OUTPUT := $(ROOT)/$(TARGET)
export VPATH := $(SOURCES) $(DATA)
export DEPSDIR := $(BUILD)
export BUILDDIR := $(BUILD)
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
export OFILES := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o)
ifeq ($(strip $(CPPFILES)),)
export LD := $(CC)
else
export LD := $(CXX)
endif
export INCLUDE := $(foreach dir,$(INCLUDES),-I$(dir)) $(LIBPSL1GHT_INC) -I$(BUILD) -I$(PORTLIBS)/include
export LIBPATHS := $(LIBPSL1GHT_LIB) -L$(PORTLIBS)/lib
.PHONY: all clean pkg
all: $(BUILD) $(OUTPUT).self
$(BUILD):
	@mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(ROOT)/Makefile
clean:
	rm -rf $(BUILD) $(OUTPUT).elf $(OUTPUT).self $(OUTPUT).fake.self $(OUTPUT).pkg $(OUTPUT).gnpdrm.pkg
pkg: $(BUILD) $(OUTPUT).pkg
else
.PHONY: all
all: $(OUTPUT).elf
DEPENDS := $(OFILES:.o=.d)
-include $(DEPENDS)
endif
