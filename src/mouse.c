#include "mouse.h"
#include <i86.h>
#include <stdio.h>

int _mousex = 0;
int _mousey = 0;
int _mousebuttons = 0;

int mouseinit() {
	union REGS regs;
	regs.x.eax = 0;
	int386(0x33, &regs, &regs);
	
	if (regs.x.eax == 0) {
		puts("ERROR: No mouse detected");
		return 1;
	};
	if (regs.x.ebx < 2) {
		puts("ERROR: Incompatible mouse");
		return 2;
	};

	regs.x.eax = 4;
	regs.x.ecx = 320;
	regs.x.edx = 100;
	int386(0x33, &regs, &regs);

	regs.x.eax = 7;
	regs.x.ecx = 0;
	regs.x.edx = 639;
	int386(0x33, &regs, &regs);

	regs.x.eax = 8;
	regs.x.ecx = 0;
	regs.x.edx = 199;
	int386(0x33, &regs, &regs);

	return 0;
};

void mouseend() {
	union REGS regs;
	regs.x.eax = 0;
	int386(0x33, &regs, &regs);
};

void pollmouse() {
	union REGS regs;
	regs.x.eax = 3;
	int386(0x33, &regs, &regs);
	_mousex = (regs.x.ecx & 0xFFFF) >> 1;
	_mousey = (regs.x.edx & 0xFFFF);
	_mousebuttons = (regs.x.ebx & 0xFFFF);
};

int mousex() {
	return _mousex;
};

int mousey() {
	return _mousey;
};

int mousebuttons() {
	return _mousebuttons;
};
