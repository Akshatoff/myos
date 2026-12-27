# My OS

A hobby operating system built from scratch as a learning project.

The goal is to understand how an operating system works from the ground up — booting, kernels, memory management, interrupts, processes, filesystems, and eventually user-space programs.

This README describes the project **as it exists right now**. There is no kernel yet — what currently works is a bootable ISO that loads the [Limine](https://github.com/limine-bootloader/limine) bootloader, which then looks for a kernel to hand off to (and doesn't find one, since none has been written yet).

---

## Current Status — Milestone 0: Boot Environment

- [x] MSYS2 configured
- [x] GCC / G++ installed
- [x] Make installed
- [x] GDB installed
- [x] QEMU installed
- [x] Limine installed
- [x] Basic Limine ISO structure created
- [x] ISO successfully boots in QEMU
- [ ] Kernel development (not started)

So: the bootloader works, the kernel does not exist yet. See [Current Goal](#current-goal) below.

---

## Project Structure

```text
myos/
├── iso_root/              # The contents that get packed into os.iso
│   ├── boot/
│   │   ├── limine-bios.sys
│   │   └── limine.conf
│   └── EFI/
│       └── BOOT/
│           └── BOOTX64.EFI
├── limine-binary/         # Vendored copy of the Limine bootloader (binaries + host tool)
└── os.iso                 # Pre-built bootable ISO, committed to the repo
```

### What the important files do

| File | Purpose |
|---|---|
| `iso_root/boot/limine-bios.sys` | Limine's BIOS boot component. Lets Limine boot through the legacy BIOS path. |
| `iso_root/boot/limine.conf` | Limine's configuration file. Tells Limine which kernel to load and how (currently points at a kernel that doesn't exist yet — see below). |
| `iso_root/EFI/BOOT/BOOTX64.EFI` | Limine's UEFI bootloader executable. Lets the ISO boot on UEFI systems. |
| `limine-binary/` | The Limine release used to build/install the bootloader onto an ISO. Includes the `limine`/`limine.exe` host tool and the raw boot images (`limine-bios-cd.bin`, `limine-uefi-cd.bin`, etc.). |
| `os.iso` | A ready-to-boot ISO already built from the current `iso_root/`. You don't need to rebuild it just to try booting. |

**Note on `limine.conf`:** it currently points to `boot:///boot/kernel.elf`, a file that does not exist in this repo yet. This is expected — it's set up in advance for Milestone 1, when a real kernel binary will be added. Until then, Limine will boot, but will fail to find a kernel to hand off to.

---

## Requirements

All of this was set up and tested on Windows using **MSYS2 (UCRT64 environment)**. You'll need:

- [MSYS2](https://www.msys2.org/)
- GCC / G++ (`mingw-w64-ucrt-x86_64-gcc`)
- Make (`make`)
- GDB (`mingw-w64-ucrt-x86_64-gdb`)
- QEMU (`mingw-w64-ucrt-x86_64-qemu`)
- Limine (already vendored in `limine-binary/`, so no separate install is required to boot the existing `os.iso`)

You can confirm your tools are installed with the [Useful Commands](#useful-commands) section below.

---

## Running the OS

### 1. Open MSYS2 UCRT64

Launch the **MSYS2 UCRT64** terminal (not the plain MSYS2 terminal — you specifically want UCRT64), then move into the project folder:

```bash
cd /c/akshat/os
```

Confirm you're in the right place:

```bash
pwd
```

Expected output (path will match wherever you cloned the repo):

```text
/c/akshat/os
```

### 2. Boot the existing ISO in QEMU

The repo already includes a built `os.iso`, so you can boot it immediately without building anything:

```bash
qemu-system-x86_64 -cdrom os.iso
```

**What you should expect to see:** a QEMU window opens, and within a couple of seconds Limine's boot menu/splash appears (it will auto-boot after the `timeout: 3` set in `limine.conf`, i.e. after 3 seconds). After that, since no kernel exists yet, Limine will report that it can't find/load `boot:///boot/kernel.elf` and boot will stop there. **That failure is expected** at this stage of the project — reaching the "kernel not found" message means the bootloader itself is working correctly.

### 3. (Optional) Rebuild the ISO yourself

There is currently **no Makefile or script in this repo that automates ISO creation** — `os.iso` was built by hand from `iso_root/` and committed directly. If you want to rebuild it yourself after modifying something in `iso_root/`, you'll need an ISO-creation tool such as `xorriso`, plus Limine's install step, e.g.:

```bash
xorriso -as mkisofs -b boot/limine-bios-cd.bin \
    -no-emul-boot -boot-load-size 4 -boot-info-table \
    --efi-boot boot/limine-uefi-cd.bin \
    -efi-boot-part --efi-boot-image --protective-msdos-label \
    iso_root -o os.iso

./limine-binary/limine bios-install os.iso
```

This is not an official or tested workflow yet — treat it as a starting point, not a guarantee. (This will become a proper documented/scripted step once Milestone 1 adds an actual build system for the kernel.)

---

## Boot Flow

```text
Your computer
     │
     ▼
   QEMU
     │
     ▼
  os.iso
     │
     ▼
  Limine
     │
     ▼
  Kernel   ← this step does not exist yet
```

The next goal is to write a minimal kernel that Limine can actually load, so that the chain completes end-to-end.

---

## Current Goal

Get a minimal kernel running under Limine and QEMU. The kernel does not need to do anything impressive — the first real milestone is simply:

```text
Power on → QEMU → Limine → Kernel → Kernel executes
```

Reaching "kernel executes" (even if all it does is print one character or halt) counts as the win for Milestone 1.

---

## Development Philosophy

This project is intentionally built as a learning experience rather than by following a complete end-to-end OS tutorial. Before writing code for any milestone, it should be possible to answer:

- What am I trying to achieve?
- Why is it necessary?
- What does the hardware expect?
- What does the bootloader provide?
- What does the compiler/linker produce?
- How can I verify that it actually works?

Code is written only after understanding what it needs to accomplish — not copied in from a guide first and understood later.

---

## Useful Commands

Check that your toolchain is installed correctly:

```bash
gcc --version
g++ --version
make --version
gdb --version
qemu-system-x86_64 --version
./limine-binary/limine --version
```

Each should print a version string with no errors.

---

## Roadmap

- **Milestone 0 — Toolchain & Boot Environment** ✅ *(current)*
  Development environment, Limine, QEMU, bootable ISO.

- **Milestone 1 — First Kernel**
  Kernel vs. bootloader, kernel entry point, freestanding C/C++, kernel binary, ELF, linker script, configuring Limine to load the kernel, booting the kernel in QEMU.

- **Milestone 2 — Kernel Output**
  Framebuffer access, drawing pixels, basic text rendering, a simple kernel console.

- **Milestone 3 — CPU & Interrupts**
  CPU privilege levels, interrupts, GDT, IDT, exception handling, hardware interrupts.

- **Milestone 4 — Memory**
  Physical memory, virtual memory, page tables, a physical memory allocator, kernel heap.

- **Milestone 5 — Hardware**
  Keyboard, timer, PCI, storage.

- **Milestone 6 — Processes**
  Context switching, threads, scheduling, user/kernel separation.

- **Milestone 7 — Filesystem**
  Filesystem design, read/write files, virtual filesystem layer, a basic filesystem implementation.

- **Milestone 8 — User Space**
  System calls, user programs, a basic shell, program loading.






- ** Developer notes - Just me thinking and doing random stuff, really nothing useful here to read ** 

Starting logo can be like the name which can be a acronym, Highy Advanced And Powerful Techincally Elaborate Terminal

HAPTET

For logo we can have HAPTET visible but now how do we do that







