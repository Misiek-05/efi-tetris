# efi-tetris

A bare-metal Tetris clone written in freestanding C that boots and runs directly on **x86_64 UEFI firmware** — no operating system, no standard library (`-ffreestanding -nostdlib`), and no external UEFI SDKs (`gnu-efi` / EDK2).

The entire UEFI interface (`EFI_SYSTEM_TABLE`, console text I/O, keyboard input, `BootServices->Stall`, and `RuntimeServices->GetTime`) is defined from scratch in a single header file (`efi.h`), compiling down to a ~14 KB `BOOTX64.efi` executable.

## Features

- **Zero External Dependencies** — Custom UEFI Specification 2.8 protocol bindings using the Microsoft x64 ABI (`__attribute__((ms_abi))`).
- **All 7 Classic Tetrominoes** — *Smashboy* (`O`), *Teewee* (`T`), *Hero* (`I`), *Orange Ricky* (`L`), *Blue Ricky* (`J`), *Rhode Island* (`S`), and *Cleveland* (`Z`), randomized via an LCG seeded with the UEFI real-time clock (`GetTime`).
- **Full Gameplay Loop** — 10×21 playfield dynamically centered in the UEFI text console, piece rotation, collision detection, soft drop, and hard drop.
- **Scoring & Level Progression** — Combo multipliers for simultaneous multi-row clears, drop bonuses, and automatic speed increases across levels `1`–`9` (advancing every `5,000 × level` points).
- **Instant Replay** — Restart immediately after Game Over without rebooting the machine.

## Controls

| Key | Action |
| :--- | :--- |
| `Left Arrow` / `A` | Move piece left |
| `Right Arrow` / `D` | Move piece right |
| `Down Arrow` / `S` | Soft drop (`+1 × level` pts) |
| `R` | Rotate piece |
| `Space` | Hard drop (`+5 × level` pts per cell) |
| `N` | Start a new game *(on Game Over)* |
| `ESC` | Exit game |

## Building & Running

### Prerequisites (Linux)

- MinGW-w64 cross-compiler (`x86_64-w64-mingw32-gcc`)
- `make`
- `qemu-system-x86_64` and `OVMF` UEFI firmware (`/usr/share/ovmf/OVMF.fd`) for emulation

On Debian/Ubuntu:
```bash
sudo apt install gcc-mingw-w64-x86-64 make qemu-system-x86 ovmf
```

### Compile & Launch in QEMU

Build `BOOTX64.efi` and boot it inside QEMU using an emulated FAT EFI System Partition (`esp/`):

```bash
make run
```

If your OVMF firmware image is in a different path, override `OVMF`:

```bash
make run OVMF=/usr/share/edk2/x64/OVMF.fd
```

To build only the EFI binary or clean build artifacts:

```bash
make        # Produces BOOTX64.efi
make clean  # Removes BOOTX64.efi and esp/
```

### Running on Real Hardware

1. Format a USB flash drive as **FAT32**.
2. Copy `BOOTX64.efi` to `/EFI/BOOT/BOOTX64.EFI` on the USB drive.
3. Disable Secure Boot (if enabled) and boot from the USB drive via your motherboard's boot menu.

## Project Structure

```text
efi-tetris/
├── efi.h         # Minimal UEFI data types, scan codes, and protocol tables
├── efi.c         # Game state, tetromino logic, rendering, and efi_main entry point
├── Makefile      # Cross-compilation and QEMU + OVMF launch targets
└── BOOTX64.efi   # Compiled x86_64 UEFI application
```
