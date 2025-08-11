#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct ColorEntry {
  int bright;
  int bgr;
};

const struct ColorEntry kColorEntry[16] = {
    {0, 0} /* 0 = black */,
    {0, 4} /* 1 = blue */,
    {0, 1} /* 2 = red */,
    {0, 5} /* 3 = magenta */,
    {0, 2} /* 4 = green */,
    {0, 6} /* 5 = cyan */,
    {0, 3} /* 6 = yellow */,
    {0, 7} /* 7 = white */,
    {0, 0} /* 8 = black */,
    {1, 4} /* 9 = bright blue */,
    {1, 1} /* 10 = bright red */,
    {1, 5} /* 11 = bright magenta */,
    {1, 2} /* 12 = bright green */,
    {1, 6} /* 13 = bright cyan */,
    {1, 3} /* 14 = bright yellow */,
    {1, 7} /* 15 = bright white */,
};

static void print_pixel(int color) {
  assert(color >= 0);
  assert(color <= 15);
  printf("\033[%d;3%dm\u2588\u2588", kColorEntry[color].bright, kColorEntry[color].bgr);
}

static void print_no_color() {
  printf("\033[0m");
}

static void print_byte(unsigned char pixels, unsigned char attrs) {
  const int bright = /* either 0 or 8 */ ((attrs >> 6) & 1) * 8;
  const int ink = (attrs & 0b00000111) + bright;
  const int paper = ((attrs & 0b00111000) >> 3) + bright;
  for (int i = 0; i < 8; ++i) {
    const int bit = (pixels & (1 << (7 - i))) != 0;
    print_pixel(bit ? ink : paper);
  }
}

static void print_line(const unsigned char* pixels, const unsigned char* attrs) {
  for (int col = 0; col < 32; ++col) {
    print_byte(pixels[col], attrs[col]);
  }
  printf("\n");
}

static void print_third(const unsigned char* scr, int third) {
  assert(third >= 0);
  assert(third <= 2);
  const unsigned char* pixels = scr + 2048 * third;
  const unsigned char* attrs = scr + 6144 + 256 * third;
  
  for (int line = 0; line < 64; ++line) {
      const int line_in_scr = ((line >> 3) & 7) + ((line & 7) << 3);
      print_line(&pixels[32 * line_in_scr], &attrs[32 * (line / 8)]);
  }
}

static void print_scr(const unsigned char* scr) {
  for (int third = 0; third < 3; ++third) {
    print_third(scr, third);
  }
    
#if 0    
  // TODO: STUB
  printf("0x%02X\n", scr[0]);
  for (int color = 0; color < 16; ++color) {
    print_pixel(color);
  }
  printf("\n");

  print_byte(0b00110011, 0b00110001);
  //                       FBPPPIII
  printf("\n");
  print_byte(0b11001100, 0b01101010);
  //                       FBPPPIII
  
  print_no_color();
  printf("\n");
#endif // 0  
}

int main(int argc, const char* argv[]) {
  if (argc != 2) {
    printf("Prints a ZX Spectrum image of 6912 bytes using text mode block pseudo-graphics.\n");
    printf("Usage: %s <zx.scr>\n", argv[0]);
    exit(1);
  }

  FILE* f = fopen(argv[1], "r");
  if (f == NULL) {
    perror("Unable to open the screen file");
    exit(1);
  }
  
  unsigned char scr[6912];
  int r = fread(scr, sizeof(scr), /*count*/ 1, f);
  if (r != 1) {
    if (ferror(f)) {
      perror("Unable to read the screen file");
    }
    fprintf(stderr, "The screen file is too short.\n");
    exit(1);
  }
  
  print_scr(scr);
  
  fclose(f);
    
  return 0;
}