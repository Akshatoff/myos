#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <limine.h>

void putchar(uint16_t c, int cx, int cy, uint32_t fg, uint32_t bg);   
void term_putchar(uint16_t c1);
void init(void);

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6) ;//This is basiclly just base revision, nothing else, specification



__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
  .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
  .revision = 0
}; // Limine requests they should stay uncahgned by hardware so static and volatile

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_request_start_marker[] = LIMINE_REQUESTS_START_MARKER; // THse are start and end markers,

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_request_end_marker[] = LIMINE_REQUESTS_END_MARKER; 

// The four function are below because gcc and clang compiler need them other wise it crasehs out

void *memcpy(void *restrict dest,const void *restrict src, size_t n) {
  uint8_t *pdest = dest;
  const uint8_t *psrc = src;

  for (size_t i = 0;i < n;i++) {
    pdest[i] = psrc[i];
  }

  return dest;
}


void *memset(void*s, int c, size_t n){
  uint8_t *p = s;

  for(size_t i = 0; i < n;i++) {
    p[i] = (uint8_t)c;
  }

  return s;
}

void *memmove(void *dest, const void *src, size_t n) {
  uint8_t *pdest = dest;
  const uint8_t *psrc = src;

  if((uintptr_t)src > (uintptr_t)dest) {
    for(size_t i = 0;i < n;i++) {
      pdest[i] = psrc[i];
    }
  } else if ((uintptr_t)src < (uintptr_t)dest) {
    for(size_t i = n;i > 0;i--) {
    pdest[i-1] = psrc[i-1];
  }
}


  return dest;
}


int memcmp(const void *s1, const void *s2, size_t n) {
  const uint8_t *p1 = s1;
  const uint8_t *p2 = s2;
  
  for(size_t i = 0; i < n;i++) {
      if(p1[i] != p2[i]) {
        return p1[i] < p2[i] ? -1 : 1;
      }
  }

  return 0;
}


static void hcf(void) {
  for(;;) {
    asm ("hlt");
  }
} // This is a halt and catch fire function but I have no idea what that is EDIT : Now I understand why its just a halt function

static uint32_t fb_channel(uint8_t value, uint8_t mask_size, uint8_t mask_shift) {
  uint64_t max = ((uint64_t)1 << mask_size) - 1;
  return (uint32_t)((value * max / 255) << mask_shift);
} // Take a 8 bitcolor channel scale it to the size of the framebuffer, and then move s it inot somehwere in a pixel

static uint32_t fb_pixel(struct limine_framebuffer *fb, uint8_t red, uint8_t green, uint8_t blue) {
  return fb_channel(red, fb->red_mask_size, fb->red_mask_shift)
      |  fb_channel(green, fb->green_mask_size, fb->green_mask_shift)
      |  fb_channel(blue, fb->blue_mask_size, fb->blue_mask_shift);
} // Bulid the pixel using hte layout of frambuffer

static void fb_pattern(struct limine_framebuffer *fb) {
  volatile uint32_t *fb_ptr = fb->address;
  for(size_t y = 0;y < fb->height;y++) {
    for(size_t x = 0;x < fb->width;x++){
      uint8_t nX = x * 255 / fb->width;
      uint8_t nY = y * 255 / fb->height;
      fb_ptr[y * (fb->pitch / 4) + x] = fb_pixel(fb, 0, nY, nX);
    }
  }
} // Just creates a functoin for pattern, seems like a no red only greenand blue pattern, 

uint32_t *fb;
uint32_t fb_pitch;
uint32_t fb_width;
uint32_t fb_height;
uint32_t scanline; 

void kmain(void) { // The kernel entrypoint function 
  if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
    hcf();
  } // Mandatory check for ensuring to check if the bootloader is understand our base reivsion

  
  if(framebuffer_request.response == NULL || framebuffer_request.response->framebuffer_count < 1) {
    hcf();
  } // Basically its a try check, 

  struct limine_framebuffer *framebuffer = framebuffer_request.response->framebuffers[0];

    fb = framebuffer->address;
    scanline = framebuffer->pitch / 4;
    fb_width = framebuffer->width;
    fb_height = framebuffer->height;

    init();


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);
term_putchar(0x000A);

term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);

term_putchar(0x000A);

term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);

term_putchar(0x000A);

term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);

term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);

term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);



term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);



term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);



term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);



term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);



term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);

term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);

term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);

term_putchar(0x000A);


term_putchar(0x004D);
term_putchar(0x0059);
term_putchar(0x004F);
term_putchar(0x0053);
term_putchar(0x000A);
term_putchar(0x0054);
term_putchar(0x0045);
term_putchar(0x0052);
term_putchar(0x004D);
term_putchar(0x0049);
term_putchar(0x004E);
term_putchar(0x0041);
term_putchar(0x004C);







  hcf(); // EOF 

}







