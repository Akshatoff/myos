#include <stdint.h>
#include <stddef.h>
#include <limine.h>
#include "console.h"

extern uint32_t *fb;
extern uint32_t fb_pitch;   
extern uint32_t fb_width;
extern uint32_t scanline;

extern char _binary_font_Solarize_12x29_psfu_start[];

#define PIXEL uint32_t // Pixel pointer

PSF_FONT *font = (PSF_FONT*)&_binary_font_Solarize_12x29_psfu_start;


void putchar(unsigned short int c, int cx, int cy, uint32_t fg, uint32_t bg) {
 

  unsigned char *glyph = (unsigned char*)&_binary_font_Solarize_12x29_psfu_start + font->headersize + (c>0&&c<font->numglyph?c:0)*font->bytesperglyph;

  int offs = (cy * font->height * scanline) + (cx * (font->width+1)*sizeof(PIXEL));

  uint32_t bytesPerGlyphLine = (font->width + 7) / 8;

  uint32_t x, y, line;

  for(y = 0; y < font->height;y++) {
    line = offs;

    unsigned char* currentByte = glyph + (bytesPerGlyphLine * y);

    uint8_t mask = 1 << 7;

    for(x = 0; x < font->width;x++) {
      *((PIXEL*)(fb + line)) = (*currentByte & mask) ? fg : bg;
      mask >>= 1;

      if (mask == 0) {
        mask = 1 << 7;
        currentByte += 1;
      }

      line += sizeof(PIXEL);
      
    }


    offs += scanline;
  }

  
}  


void full_rect(int x, int y, int w, int h, uint32_t color) {
  for(int row = 0;row < h;row++) {
    uint32_t *line = (uint32_t *)(fb + (y + row) * scanline);
    for(int col = 0; col < w;col++) {
      line[col+x] = color;
    }
  }
}
