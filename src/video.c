#include "video.h"
#include <i86.h>

unsigned char* screen = (void*)0xA0000;

void vidinit() {
	union REGS regs;
	regs.h.ah = 0;
	regs.h.al = 0x13;
	int386(0x10, &regs, &regs);
};

void vidend() {
	union REGS regs;
	regs.h.ah = 0;
	regs.h.al = 0x03;
	int386(0x10, &regs, &regs);
};

void plot(int x, int y, unsigned char color) {
	screen[(320 * y) + x] = color;
};