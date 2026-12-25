OUTPUT_FORMAT(elf64-x86-64) /* Tells the file format for outfut file */

ENTRY(kmain) /* This is referncing the name of the function in our main.c which is thekernel entry point file */


PHDRS
{
  limine_requests PT_LOAD;
  text PT_LOAD;
  rodata PT_LOAD;
  data PT_LOAD;
} /* Defining programming header giving us the right permission */

SECTIONS 
{
  . = 0xffffffff80000000; /* this is standard beginning of the 2gb regigionwe need to be in */

  .limine_requests : {
    KEEP(*(.limine_requests_start))
    KEEP(*(.limine_requests))
    KEEP(*(.limine_requests_end))
  } :limine_requests /* This contains the limine requests */

  . = ALIGN(CONSTANT(MAXPAGESIZE)); /* Move to teh next memory page for .text */

  .text : {
    *(.text .text.*)
  } :text

  . = ALIGN(CONSTANT(MAXPAGESIZE)); /* MOve to the next page for .rodata */

  .rodata : {
    *(.rodata .rodata.*)
  } :rodata

  .note.gnu.build-id : {
    *(.note.gnu.build-id)
  } :rodata 

  . = ALIGN(CONSTANT(MAXPAGESIZE)); /* move to te next age for .data */

  .data : {
    *(.data .data.*)
  } :data

  .bss : {
    *(.bss .bss.*)
    *(COMMON)
  } :data /* this should be the last block before discard otehrwise binary will have useless 0 to fill hte buffer */


  /DISCARD/ : {
    *(.eh_frame*)
    *(.note .note.*)
  } /* Discarding them is good becaus they can cause errors */

  
}


