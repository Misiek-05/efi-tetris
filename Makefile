CC      = x86_64-w64-mingw32-gcc
OVMF    = /usr/share/ovmf/OVMF.fd
ESP     = esp
TARGET  = BOOTX64.efi

CFLAGS  = -ffreestanding -nostdlib -mno-red-zone -Wall -Wextra
LDFLAGS = -Wl,--subsystem,10 -e efi_main

.PHONY: all run clean

all: $(TARGET)

$(TARGET): efi.c efi.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET) efi.c

$(ESP)/EFI/BOOT/$(TARGET): $(TARGET)
	mkdir -p $(ESP)/EFI/BOOT
	cp $(TARGET) $(ESP)/EFI/BOOT/$(TARGET)

run: $(ESP)/EFI/BOOT/$(TARGET)
	qemu-system-x86_64 -bios $(OVMF) -nic none -drive file=fat:rw:$(ESP),format=raw

clean:
	rm -rf $(TARGET) $(ESP)