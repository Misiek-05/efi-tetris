CC       = x86_64-w64-mingw32-gcc
OVMF     = /usr/share/ovmf/OVMF.fd
ESP      = esp
TARGET   = BOOTX64.efi
CONFIG   = config.txt
USB_DEV  ?= /dev/sda
USB_PART ?= $(USB_DEV)1
USB_MNT  ?= /mnt/efi-tetris-usb

CFLAGS   = -ffreestanding -nostdlib -mno-red-zone -Wall -Wextra
LDFLAGS  = -Wl,--subsystem,10 -e efi_main

.PHONY: all run clean usb usb-copy

all: $(TARGET)

$(TARGET): efi.c efi.h letter.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET) efi.c

$(ESP)/EFI/BOOT/$(TARGET): $(TARGET)
	mkdir -p $(ESP)/EFI/BOOT
	cp $(TARGET) $(ESP)/EFI/BOOT/$(TARGET)

$(ESP)/$(CONFIG): $(CONFIG)
	mkdir -p $(ESP)
	cp $(CONFIG) $(ESP)/$(CONFIG)

run: $(ESP)/EFI/BOOT/$(TARGET) $(ESP)/$(CONFIG)
	qemu-system-x86_64 -bios $(OVMF) -nic none -drive file=fat:rw:$(ESP),format=raw

usb: $(TARGET)
	@test "$$(lsblk -dno TRAN $(USB_DEV) 2>/dev/null)" = "usb" || { echo "Blad: $(USB_DEV) nie jest urzadzeniem USB!"; exit 1; }
	@printf "Sformatowac %s (wszystkie dane zostana usuniete)? [y/N] " "$(USB_DEV)"; \
	read ans; [ "$$ans" = "y" ] || [ "$$ans" = "Y" ] || { echo "Anulowano."; exit 1; }
	sudo sh -c 'umount $(USB_DEV)* 2>/dev/null || true'
	sudo parted -s $(USB_DEV) mklabel gpt
	sudo parted -s $(USB_DEV) mkpart ESP fat32 1MiB 100%
	sudo parted -s $(USB_DEV) set 1 esp on
	sudo partprobe $(USB_DEV)
	sudo udevadm settle
	sudo mkfs.vfat -F 32 -n EFITETRIS $(USB_PART)
	$(MAKE) usb-copy USB_DEV=$(USB_DEV) USB_PART=$(USB_PART) USB_MNT=$(USB_MNT)

usb-copy: $(TARGET) $(CONFIG)
	@test "$$(lsblk -dno TRAN $(USB_DEV) 2>/dev/null)" = "usb" || { echo "Blad: $(USB_DEV) nie jest urzadzeniem USB!"; exit 1; }
	sudo sh -c 'umount $(USB_PART) 2>/dev/null || true'
	sudo mkdir -p $(USB_MNT)
	sudo mount $(USB_PART) $(USB_MNT)
	sudo mkdir -p $(USB_MNT)/EFI/BOOT
	sudo cp $(TARGET) $(USB_MNT)/EFI/BOOT/BOOTX64.EFI
	sudo cp $(CONFIG) $(USB_MNT)/$(CONFIG)
	sync
	sudo umount $(USB_MNT)
	sudo rmdir $(USB_MNT) 2>/dev/null || true
	@echo "Gotowe! $(TARGET) skopiowany na $(USB_PART) (/EFI/BOOT/BOOTX64.EFI)."

clean:
	rm -rf $(TARGET) $(ESP)