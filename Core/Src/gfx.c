#include "gfx.h"
#include "ssd1306.h"
#include "string.h"
#include "math.h"

FontDef_t *curr_font = &Font_7x10;

extern uint16_t _width;
extern uint16_t _height;

int16_t cursor_x = 0;     ///< x location to start print()ing text
int16_t cursor_y = 0;     ///< y location to start print()ing text
uint16_t textcolor = WHITE;   ///< 16-bit background color for print()
uint16_t textbgcolor = BLACK; ///< 16-bit text color for print()
uint16_t textsize_x = 1;
uint16_t textsize_y = 1;

char ukr_с(uint16_t ukr_let){
	switch(ukr_let){
		case 'А': return 1+32;
		case 'Б': return 2+32;
		case 'В': return 3+32;
		case 'Г': return 4+32;
		case 'Д': return 5+32;
		case 'Е': return 6+32;
		case 'Є': return 7+32;
		case 'Ж': return 8+32;
		case 'З': return 9+32;
		case 'И': return 10+32;
		case 'І': return 11+32;
		case 'Ї': return 12+32;
		case 'Й': return 13+32;
		case 'К': return 14+32;
		case 'Л': return 15+32;
		case 'М': return 16+32;
		case 'Н': return 17+32;
		case 'О': return 18+32;
		case 'П': return 19+32;
		case 'Р': return 20+32;
		case 'С': return 21+32;
		case 'Т': return 22+32;
		case 'У': return 23+32;
		case 'Ф': return 24+32;
		case 'Х': return 25+32;
		case 'Ц': return 26+32;
		case 'Ч': return 27+32;
		case 'Ш': return 28+32;
		case 'Щ': return 29+32;
		case 'Ь': return 30+32;
		case 'Ю': return 31+32;
		case 'Я': return 32+32;
		case 'а': return 1+64;
		case 'б': return 2+64;
		case 'в': return 3+64;
		case 'г': return 4+64;
		case 'д': return 5+64;
		case 'е': return 6+64;
		case 'є': return 7+64;
		case 'ж': return 8+64;
		case 'з': return 9+64;
		case 'и': return 10+64;
		case 'і': return 11+64;
		case 'ї': return 12+64;
		case 'й': return 13+64;
		case 'к': return 14+64;
		case 'л': return 15+64;
		case 'м': return 16+64;
		case 'н': return 17+64;
		case 'о': return 18+64;
		case 'п': return 19+64;
		case 'р': return 20+64;
		case 'с': return 21+64;
		case 'т': return 22+64;
		case 'у': return 23+64;
		case 'ф': return 24+64;
		case 'х': return 25+64;
		case 'ц': return 26+64;
		case 'ч': return 27+64;
		case 'ш': return 28+64;
		case 'щ': return 29+64;
		case 'ь': return 30+64;
		case 'ю': return 31+64;
		case 'я': return 32+64;
	}
	return 0;
}

void ukr_s(char input[], char output[], size_t n){
	for(size_t i = 0; i < n; i++){
		output[i] = ukr_с((uint16_t)input[2 * i] * 256 + (uint16_t)input[2 * i + 1]);
	}
}

void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color) {
	x0 += 3;

	int16_t f = 1 - r;
	int16_t ddF_x = 1;
	int16_t ddF_y = -2 * r;
	int16_t x = 0;
	int16_t y = r;

	drawPixel(x0, y0 + r, color);
	drawPixel(x0, y0 - r, color);
	drawPixel(x0 + r, y0, color);
	drawPixel(x0 - r, y0, color);

	while (x < y) {
		if (f >= 0) {
			y--;
			ddF_y += 2;
			f += ddF_y;
		}
		x++;
		ddF_x += 2;
		f += ddF_x;

		drawPixel(x0 + x, y0 + y, color);
		drawPixel(x0 - x, y0 + y, color);
		drawPixel(x0 + x, y0 - y, color);
		drawPixel(x0 - x, y0 - y, color);
		drawPixel(x0 + y, y0 + x, color);
		drawPixel(x0 - y, y0 + x, color);
		drawPixel(x0 + y, y0 - x, color);
		drawPixel(x0 - y, y0 - x, color);
	}

}

void setFont(FontDef_t* font){
	curr_font = font;
}

void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color){
	// x += 3;
	drawFastHLine(x, y, w, color);
	drawFastHLine(x, y + h - 1, w, color);
	drawFastVLine(x, y, h, color);
	drawFastVLine(x + w - 1, y, h, color);
}

void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
	// x += 3;
	for (int16_t i = x; i < x + w; i++)
		drawFastVLine(i, y, h, color);
}

char SSD1306_Putc(char ch) {
	uint32_t i, b, j;

	/* Go through font */
	for (i = 0; i < curr_font->FontHeight; i++) {
		b = curr_font->data[(ch - 32) * curr_font->FontHeight + i];
		for (j = 0; j < curr_font->FontWidth; j++) {
			if ((b << j) & 0x8000) {
				SSD1306_DrawPixel(cursor_x + j, (cursor_y + i), 1);
			} else {
				SSD1306_DrawPixel(cursor_x+ j, (cursor_y + i), 0);
			}
		}
	}

	/* Increase pointer */
	cursor_x += curr_font->FontWidth;

	/* Return character written */
	return ch;
}


void setCursor(int16_t x, int16_t y) {
	// x += 3;
	cursor_x = x;
	cursor_y = y;
}

void setTextColor(uint16_t c, uint16_t bg) {
	textcolor = c;
	textbgcolor = bg;
}

void setTextSize(uint16_t s) {
	textsize_x = s;
	textsize_y = s;
}

void writeChar(char c) {
	if (c == '\n') {              // Newline?
		cursor_x = 0;               // Reset x to zero,
		cursor_y += textsize_y * curr_font->FontHeight; // advance y one line
	} else if (c != '\r') {       // Ignore carriage returns
		if ((cursor_x + textsize_x * curr_font->FontWidth) > _width) { // Off right?
			cursor_x = 0;                                    // Reset x to zero,
			cursor_y += textsize_y * curr_font->FontHeight; // advance y one line
		}
		drawChar(cursor_x, cursor_y, c, textcolor, textbgcolor, textsize_x,
				textsize_y);
		cursor_x += textsize_x * curr_font->FontWidth; // Advance x one char
	}
}

void printString(int16_t x, int16_t y, char s[]) {
	// x += 3;
	setCursor(x, y);
	uint8_t n = strlen(s);
	for (int i = 0; i < n; i++)
		SSD1306_Putc(s[i]);
}

void printString_ukr(int16_t x, int16_t y, char s[]) {
	// x += 3;
	setCursor(x, y);
	uint8_t n = strlen(s)/2;
	char* c = (char *)calloc(n, sizeof(char));
	ukr_s(s, c, n);
	for (int i = 0; i < n; i++)
		SSD1306_Putc(c[i]);
	free(c);
}

#ifndef _swap_int16_t
#define _swap_int16_t(a, b)                                                    \
  {                                                                            \
    int16_t t = a;                                                             \
    a = b;                                                                     \
    b = t;                                                                     \
  }
#endif


void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                             uint16_t color) {

	x0 += 3;
	x1 += 3;
  int16_t steep = abs(y1 - y0) > abs(x1 - x0);
  if (steep) {
    _swap_int16_t(x0, y0);
    _swap_int16_t(x1, y1);
  }

  if (x0 > x1) {
    _swap_int16_t(x0, x1);
    _swap_int16_t(y0, y1);
  }

  int16_t dx, dy;
  dx = x1 - x0;
  dy = abs(y1 - y0);

  int16_t err = dx / 2;
  int16_t ystep;

  if (y0 < y1) {
    ystep = 1;
  } else {
    ystep = -1;
  }

  for (; x0 <= x1; x0++) {
    if (steep) {
      drawPixel(y0, x0, color);
    } else {
      drawPixel(x0, y0, color);
    }
    err -= dy;
    if (err < 0) {
      y0 += ystep;
      err += dx;
    }
  }
}
