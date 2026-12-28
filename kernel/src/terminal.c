#include <stdint.h>
#include <stddef.h>
#include "terminal.h"
#include "console.h"



void memmove(void *dest, const void *src, size_t n);
void putchar(uint16_t c, int cx, int cy, uint32_t fg, uint32_t bg);
void full_rect(int x, int y, int w, int h, uint32_t color);

extern uint32_t *fb;
extern uint32_t fb_width;
extern uint32_t fb_height;
extern uint32_t scanline;
extern PSF_FONT *font;
int columns;
int rows;


static KERNEL kernel = {.cx = 0, .cy = 0, .cols = 0, .rows = 0, .fg = 0xFFFFFFFF, .bg = 0xFF000000};

void init(void) {
  columns = fb_width / (font->width + 1);
  rows = fb_height / font-> height;
  kernel.cols = columns;
  kernel.rows = rows;
}

size_t strlen(const char *s) {
  size_t i = 0;
  while(s[i] != '\0') {
    i++;
  }
  return i;
}

void term_putchar(uint16_t c1) {
  
  if(c1 == 0x000A) {
  kernel.cx = 0;
  kernel.cy += 1;
  }
  else {
  putchar(c1, kernel.cx, kernel.cy, kernel.fg, kernel.bg);
  kernel.cx += 1;
    
  }
  if(kernel.cx >= kernel.cols) {
    kernel.cx = 0;
    kernel.cy += 1;
  }
  if(kernel.cy >= kernel.rows) {
    uint32_t row_px = fb_width * 4;
    uint32_t shift = font->height * scanline * 4;
    uint32_t size = (kernel.rows - 1) * shift;
    memmove((void*)fb, (void*)fb+shift,size);
    full_rect(0, fb_height - font->height, fb_width, font->height, kernel.bg);
    kernel.cy = kernel.rows - 1;
  }
  
}


void term_puts(const char *s) {
  for(int i = 0;i < strlen(s);i++) {
    term_putchar(s[i]);
  }
}

