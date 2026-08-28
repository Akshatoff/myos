# My OS

A hobby operating system built from scratch as a learning project.

The goal of this project is to understand how an operating system works from the ground up — booting, kernels, memory management, interrupts, processes, filesystems, and eventually user-space programs.

## Current Status

### Milestone 0 — Boot Environment

* [x] MSYS2 configured
* [x] GCC / G++ installed
* [x] Make installed
* [x] GDB installed
* [x] QEMU installed
* [x] Limine installed
* [x] Basic Limine ISO structure created
* [x] ISO successfully boots in QEMU
* [ ] Kernel development

---

## Project Structure

Current ISO root:

```text
iso_root/
├── boot/
│   ├── limine-bios.sys
│   └── limine.conf
└── EFI/
    └── BOOT/
        └── BOOTX64.EFI
```

### What these files do

What these files do

limine-bios.sys

Limine's BIOS boot component. It allows Limine to boot through the traditional BIOS boot path.

limine.conf

Limine's configuration file. Eventually this will tell Limine which kernel to load and how it should be loaded.

EFI/BOOT/BOOTX64.EFI

Limine's UEFI bootloader executable. This allows the ISO to boot on UEFI systems.

Running the OS
1. Open MSYS2 UCRT64

Open the MSYS2 UCRT64 terminal.

Navigate to the project:

cd /c/akshat/os

Verify that you are in the project directory:

pwd

It should show something similar to:

/c/akshat/os
2. Build the ISO

The ISO is created from the contents of iso_root/.

The resulting image should be named:

os.iso

The exact ISO creation command depends on the tools/configuration used by the project.

3. Boot with QEMU

Once os.iso has been created, start QEMU with:

qemu-system-x86_64 -cdrom os.iso

QEMU emulates an x86-64 computer and boots the ISO as if it were a physical CD/DVD.

Boot Flow

At the moment, the important thing to understand is:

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
  Kernel

Currently, the final step doesn't exist yet.

The next goal is to create a kernel that Limine can load.

Development Philosophy

This project is intentionally being built as a learning experience.

Instead of copying a complete OS tutorial, each milestone should answer:

What am I trying to achieve?
Why is it necessary?
What does the hardware expect?
What does the bootloader provide?
What does the compiler/linker produce?
How can I verify that it actually works?

Code should be written only after understanding what the code needs to accomplish.

Useful Commands

Check GCC:

gcc --version

Check G++:

g++ --version

Check Make:

make --version

Check GDB:

gdb --version

Check QEMU:

qemu-system-x86_64 --version

Check Limine:

limine --version
Roadmap
Milestone 0 — Toolchain & Boot Environment

Development environment

Limine

QEMU

Bootable ISO

Milestone 1 — First Kernel

Understand kernel vs bootloader

Create kernel entry point

Understand freestanding C/C++

Create kernel binary

Understand ELF

Create linker script

Configure Limine to load kernel

Boot kernel in QEMU

Milestone 2 — Kernel Output

Understand framebuffer

Access framebuffer

Draw pixels

Create basic text rendering

Implement a basic kernel console

Milestone 3 — CPU & Interrupts

Understand CPU privilege levels

Understand interrupts

Set up GDT

Set up IDT

Handle exceptions

Handle hardware interrupts

Milestone 4 — Memory

Understand physical memory

Understand virtual memory

Page tables

Physical memory allocator

Kernel heap

Milestone 5 — Hardware

Keyboard

Timer

PCI

Storage
Milestone 6 — Processes

Context switching

Threads

Scheduling

User/kernel separation

Milestone 7 — Filesystem

Filesystem design

Read/write files

Virtual filesystem layer

Basic filesystem implementation

Milestone 8 — User Space


**`limine-bios.sys`**


System calls
Limine's BIOS boot component. It allows Limine to boot through the traditional BIOS boot path.

User programs

Basic shell


Program loading

Current Goal

Get a minimal kernel running under Limine and QEMU.

The kernel does not need to be impressive.

The first victory is simply:
**`limine.conf`**


Power on
   ↓
QEMU
   ↓
# My OS
Limine

   ↓
A hobby operating system built from scratch as a learning project.
Kernel
   ↓
Kernel executes

Everything
The goal of this project is to understand how an operating system works from the ground up — booting, kernels, memory management, interrupts, processes, filesystems, and eventually user-space programs.

## Current Status

### Milestone 0 — Boot Environment

* [x] MSYS2 configured
* [x] GCC / G++ installed
* [x] Make installed
* [x] GDB installed
* [x] QEMU installed
* [x] Limine installed
* [x] Basic Limine ISO structure created
* [x] ISO successfully boots in QEMU
* [ ] Kernel development

---

## Project Structure

Current ISO root:

```text
iso_root/
├── boot/
│   ├── limine-bios.sys
│   └── limine.conf
└── EFI/
    └── BOOT/
   ```
What these files do

limine-bios.sys

Limine's BIOS boot component. It allows Limine to boot through the traditional BIOS boot path.

limine.conf

Limine's configuration file. Eventually this will tell Limine which kernel to load and how it should be loaded.

EFI/BOOT/BOOTX64.EFI

Limine's UEFI bootloader executable. This allows the ISO to boot on UEFI systems.

Running the OS
1. Open MSYS2 UCRT64

Open the MSYS2 UCRT64 terminal.

Navigate to the project:

cd /c/akshat/os

Verify that you are in the project directory:

pwd

It should show something similar to:

/c/akshat/os
2. Build the ISO

The ISO is created from the contents of iso_root/.

The resulting image should be named:

os.iso

The exact ISO creation command depends on the tools/configuration used by the project.

3. Boot with QEMU

Once os.iso has been created, start QEMU with:

qemu-system-x86_64 -cdrom os.iso

QEMU emulates an x86-64 computer and boots the ISO as if it were a physical CD/DVD.

Boot Flow

At the moment, the important thing to understand is:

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
  Kernel

Currently, the final step doesn't exist yet.

The next goal is to create a kernel that Limine can load.

Development Philosophy

This project is intentionally being built as a learning experience.

Instead of copying a complete OS tutorial, each milestone should answer:

What am I trying to achieve?
Why is it necessary?
What does the hardware expect?
What does the bootloader provide?
What does the compiler/linker produce?
How can I verify that it actually works?

Code should be written only after understanding what the code needs to accomplish.

Useful Commands

Check GCC:

gcc --version

Check G++:

g++ --version

Check Make:

make --version

Check GDB:

gdb --version

Check QEMU:

qemu-system-x86_64 --version

Check Limine:

limine --version
Roadmap
Milestone 0 — Toolchain & Boot Environment

Development environment

Limine

QEMU

Bootable ISO

Milestone 1 — First Kernel

Understand kernel vs bootloader

Create kernel entry point

Understand freestanding C/C++

Create kernel binary

Understand ELF

Create linker script

Configure Limine to load kernel

Boot kernel in QEMU

Milestone 2 — Kernel Output

Understand framebuffer

Access framebuffer

Draw pixels

Create basic text rendering

Implement a basic kernel console

Milestone 3 — CPU & Interrupts

Understand CPU privilege levels

Understand interrupts

Set up GDT

Set up IDT

Handle exceptions

Handle hardware interrupts

Milestone 4 — Memory

Understand physical memory

Understand virtual memory

Page tables

Physical memory allocator

Kernel heap

Milestone 5 — Hardware

Keyboard

Timer

PCI

Storage

Milestone 6 — Processes

Context switching

Threads

Scheduling

User/kernel separation

Milestone 7 — Filesystem

Filesystem design


Read/write files


Virtual filesystem layer


Basic filesystem implementation


Milestone 8 — User Space

System calls


User programs


Basic shell


Program loading

Current Goal


Get a minimal kernel running under Limine and QEMU.


The kernel does not need to be impressive.


The first victory is simply:


Power on
   ↓
QEMU

   ↓

Limine

   ↓

Kernel
   ↓
Kernel executes


Everything
