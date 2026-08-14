#include "video.h"
#include "fixed.h"
#include "palette.h"
#include <i86.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

unsigned char* screen = (void*)0xA0000;
unsigned int frontpage = 0;
unsigned int backpage = 320 * 200 / 4;

void vidinit() {
	union REGS regs;
	int i;
	regs.h.ah = 0;
	regs.h.al = 0x13;
	int386(0x10, &regs, &regs);
	outp(0x3C4, 0x04);
	outp(0x3C5, 0x06);
	setallplanes();
	memset(screen, 0, 0x10000);
	outp(0x3D4, 0x14);
	outp(0x3D5, 0x00);
	outp(0x3D4, 0x17);
	outp(0x3D5, 0xE3);
	outp(0x3C8, 0);
	for (i = 0; i < 256; i++) {
		outp(0x3C9, palette[(3 * i)] >> 2);
		outp(0x3C9, palette[(3 * i) + 1] >> 2);
		outp(0x3C9, palette[(3 * i) + 2] >> 2);
	};
};

void vidend() {
	union REGS regs;
	regs.h.ah = 0;
	regs.h.al = 0x03;
	int386(0x10, &regs, &regs);
};

void setplane(int plane) {
	outp(0x3C4, 0x02);
	outp(0x3C5, 1 << plane);
};

void setallplanes() {
	outp(0x3C4, 0x02);
	outp(0x3C5, 0xFF);
};

void plot(int x, int y, unsigned char color) {
	setplane(x & 3);
	screen[backpage + (y << 6) + (y << 4) + (x >> 2)] = color;
};

void rect(int x0, int y0, int x1, int y1, unsigned char color) {
	int i;
	setallplanes();
	for (i = y0; i < y1; i++) {
		memset(screen + (backpage + (i << 6) + (i << 4) + (x0 >> 2)), color, ((x1 - x0) >> 2));
	};
};

void drawimage(int x, int y, int w, int h, unsigned char* image) {
	int i;
	for (i = x; i < w + x; i++) {
		drawstrip(i, y, y + h, image + (i * h));
	};
};

void drawimagerletransparent(int x, int y, int sz, unsigned char* image) {
	int i;
	int j;
	int _x = x;
	int rk = ((y << 6) + (y << 4) + (x >> 2)) % 200;
	int ln;
	int val;
	setplane(_x & 3);
	for (i = 0; i < sz; i += 2) {
		ln = image[i];
		val = image[i + 1];
		if (val == 0) {
			rk += ln;
			if (rk >= 200) {
				rk -= 200;
				_x++;
				setplane(_x & 3);
			};
			continue;
		};
		for (j = 0; j < ln; j++) {
			screen[backpage + (rk << 6) + (rk << 4) + (_x >> 2)] = val;
			rk++;
			if (rk == 200) {
				rk = 0;
				_x++;
				setplane(_x & 3);
			};
		};
	};
};

void drawstrip(int x, int ystart, int yend, unsigned char* strip) {
	setplane(x & 3);
	drawstripnoplane(x, ystart, yend, strip);
};

void drawscaledstrip(int x, int ystart, int yend, int yupbound, int ylowbound, int striplength, unsigned char* strip) {
	setplane(x & 3);
	drawscaledstripnoplane(x, ystart, yend, yupbound, ylowbound, striplength, strip);
};

void drawscaledstriph(int y, int xstart, int xend, int xupbound, int xlowbound, int striplength, unsigned char* strip) {
	int length = xend - xstart;
	fixed scale;
	int x;
	int i;
	if (length <= 0) {
		return;
	};
	// scale = (float)striplength / (float)length;
	scale = FIXEDDIV(INT2FIXED(striplength), INT2FIXED(length));
	for (i = 0; i < length; i++) {
		x = i + xstart;
		if (x < xupbound || x >= xlowbound) {
			continue;
		};
		setplane(x & 3);
		screen[backpage + (y << 6) + (y << 4) + (x >> 2)] = strip[FIXED2INT(FIXEDMULT(scale, INT2FIXED(i)))]; // FIXED2INT(FIXEDMULT(scale, INT2FIXED(i)))
	};
};

void drawstripnoplane(int x, int ystart, int yend, unsigned char* strip) {
	int length = yend - ystart;
	int y;
	int i;
	if (length <= 0) {
		return;
	};
	// scale = (float)striplength / (float)length;
	// setplane(x & 3);
	for (i = 0; i < length; i++) {
		y = i + ystart;
		screen[backpage + (y << 6) + (y << 4) + (x >> 2)] = strip[i]; // FIXED2INT(FIXEDMULT(scale, INT2FIXED(i)))
	};
};

void drawscaledstripnoplane(int x, int ystart, int yend, int yupbound, int ylowbound, int striplength, unsigned char* strip) {
	int length = yend - ystart;
	int l2 = ylowbound - yupbound;
	fixed scale;
	int y;
	int i;
	int whichuse;
	int l3;
	int start;
	int diff;
	if (length <= 0) {
		return;
	};
	whichuse = length > l2;
	if (whichuse) {
		l3 = l2;
		start = yupbound;
		diff = yupbound - ystart;
	} else {
		l3 = length;
		start = ystart;
		diff = 0;
	};
	// scale = (float)striplength / (float)length;
	scale = FIXEDDIV(INT2FIXED(striplength), INT2FIXED(length));
	// setplane(x & 3);
	for (i = 0; i < l3; i++) {
		y = i + start;
		screen[backpage + (y << 6) + (y << 4) + (x >> 2)] = strip[FIXED2INT(FIXEDMULT(scale, INT2FIXED(i + diff)))]; // FIXED2INT(FIXEDMULT(scale, INT2FIXED(i)))
	};
};

void cls() {
	setallplanes();
	memset(screen + backpage, 0, (320 * 200) / 4);
};

void flip() {
	unsigned int temp = frontpage;
	frontpage = backpage;
	backpage = temp;
	while (inp(0x3DA) & 8);
	outp(0x3D4, 0x0C);
	outp(0x3D5, frontpage >> 8);
	outp(0x3D4, 0x0D);
	outp(0x3D5, frontpage);
	while (!(inp(0x3DA) & 8));
};
