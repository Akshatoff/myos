#include <stdint.h>
#include "terminal.h"


void putchar(uint16_t c, int cx, int cy, uint32_t fg, uint32_t bg);

static KERNEL kernel = {.cx = 0, .cy = 0, .cols = 0, .rows = 0, .fg = 0xFFFFFFFF, .bg = 0xFF000000};

void term_putchar(uint16_t c1) {
  
  putchar(c1, kernel.cx, kernel.cy, kernel.fg, kernel.bg);
  kernel.cx += 2;
}


