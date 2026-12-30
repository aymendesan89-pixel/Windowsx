.SUFFIXES:
ifeq ($(strip $(PSL1GHT)),)
$(error "Please set PSL1GHT in your environment. export PSL1GHT=<path>")
endif
include $(PSL1GHT)/ppu_rules
TARGET := WINDOWSX
BUILD := build
SOURCES := .
INCLUDES := .
TITLE := WINDOWS X Desktop
APPID := WX0000001
CONTENTID := UP0001-$(APPID)_00-0000000000000000
CFLAGS = -O2 -Wall -Wextra -mcpu=cell $(MACHDEP) $(INCLUDE)
LDFLAGS = $(MACHDEP) -Wl,-Map,$(notdir $@).map
LIBS := -lnet -lsysmodule -lrsx -lgcm_sys -lio -lsysutil -lrt -llv2 -lm
LIBDIRS :=
ifneq ($(BUILD),$(notdir $(CURDIR)))
export OUTPUT := $(CURDIR)/$(TARGET)
export VPATH := $(CURDIR)
export DEPSDIR := $(CURDIR)/$(BUILD)
export BUILDDIR := $(CURDIR)/$(BUILD)
CFILES := $(notdir $(wildcard *.c))
export OFILES := $(CFILES:.c=.o)
export LD := $(CC)
export INCLUDE := -I$(CURDIR) $(LIBPSL1GHT_INC) -I$(CURDIR)/$(BUILD)
export LIBPATHS := $(LIBPSL1GHT_LIB)
.PHONY: $(BUILD) clean
$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile
clean:
	rm -rf $(BUILD) $(OUTPUT).elf $(OUTPUT).self $(OUTPUT).map
else
DEPENDS := $(OFILES:.o=.d)
$(OUTPUT).self: $(OUTPUT).elf
$(OUTPUT).elf: $(OFILES)
-include $(DEPENDS)
endif
