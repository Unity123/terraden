#ifndef SPRITE_H
#define SPRITE_H

#include "fixed.h"

struct sprite {
	fixed x;
	fixed y;
	fixed playerdist;
	unsigned char angle;
	unsigned char txr;
	int rotate;
};

#endif
