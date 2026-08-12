#include "video.h"
#include <i86.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

unsigned char* screen = (void*)0xA0000;
unsigned int frontpage = 0;
unsigned int backpage = 320 * 200 / 4;

void vidinit() {
	union REGS regs;
	regs.h.ah = 0;
	regs.h.al = 0x13;
	int386(0x10, &regs, &regs);
	outp(0x3C4, 0x04);
	outp(0x3C5, 0x06);
	outp(0x3C4, 0x02);
	outp(0x3C5, 0xFF);
	memset(screen, 0, 0x10000);
	outp(0x3D4, 0x14);
	outp(0x3D5, 0x00);
	outp(0x3D4, 0x17);
	outp(0x3D5, 0xE3);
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

void plot(int x, int y, unsigned char color) {
	setplane(x & 3);
	screen[backpage + (y << 6) + (y << 4) + (x >> 2)] = color;
};

void cls() {
	outp(0x3C4, 0x02);
	outp(0x3C5, 0xFF);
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
