# This Makefile is originally sourced from 
# https://www.rodsbooks.com/efi-programming/hello.html 
# and adapted with information from 
# https://wiki.osdev.org/GNU-EFI

ARCH            = x86_64 # change accordingly
GNUEFIDIR       = ./deps/gnu-efi
OBJS            = main.o
TARGET          = BOOTX64.efi # change accordingly
SO_TARGET = $(TARGET:.efi=.so)

EFIINC          = /usr/include/efi
EFIINCS         = -I$(EFIINC) -I$(EFIINC)/$(ARCH) -I$(EFIINC)/protocol

CFLAGS          = $(EFIINCS) -ffreestanding -fno-stack-protector -fpic \
		  -fshort-wchar -fno-stack-check -mno-red-zone -maccumulate-outgoing-args -Wall 
ifeq ($(ARCH),x86_64)
  CFLAGS += -DEFI_FUNCTION_WRAPPER
endif

LDFLAGS         = -shared -Bsymbolic -L$(GNUEFIDIR)/$(ARCH)/lib -L$(GNUEFIDIR)/$(ARCH)/gnuefi \
			-T$(GNUEFIDIR)/gnuefi/elf_$(ARCH)_efi.lds $(GNUEFIDIR)/$(ARCH)/gnuefi/crt0-efi-$(ARCH).o


.PHONY: all clean

all: $(TARGET)

$(SO_TARGET): $(OBJS)
	ld $(LDFLAGS) $(OBJS) -o $@ -lefi -lgnuefi

%.efi: %.so
	objcopy -j .text -j .sdata -j .data -j .rodata -j .dynamic \
		-j .dynsym  -j .rel -j .rela -j .rel.* -j .rela.* -j .reloc \
		--output-target efi-app-$(ARCH) --subsystem=10 $^ $@

clean: 
	rm -f *.o *.so *.efi
