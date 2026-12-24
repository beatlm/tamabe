#include <Arduino_GFX_Library.h>
#include "pixel_art.h"
#include "display.h"

uint16_t artColor(char c) {
  switch (c) {
    case 'R': return RGB565(233, 50, 67);
    case 'G': return RGB565(29, 143, 79);
    case 'L': return RGB565(140, 200, 70);
    case 'O': return RGB565(248, 174, 36);
    case 'S': return RGB565(120, 120, 130);
    case 'T': return RGB565(190, 190, 200);
    case 'W': return RGB565(255, 255, 255);
    case 'N': return RGB565(150, 90, 45);
    case 'D': return RGB565(98, 56, 30);
    case 'M': return RGB565(214, 160, 100);
    case 'P': return RGB565(250, 176, 200);
    case 'B': return RGB565(74, 134, 196);
    case 'C': return RGB565(170, 212, 240);
    default: return RGB565(25, 18, 33);
  }
}

void drawArt(const char* const art[8], int x, int y) {
  for (int row = 0; row < 8; row++)
    for (int col = 0; col < 8; col++)
      if (art[row][col] != '.')
        overlay()->fillRect(x + col * 2, y + row * 2, 2, 2, artColor(art[row][col]));
}
