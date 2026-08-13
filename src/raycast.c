#include "raycast.h"
#include "video.h"
#include "trig.h"
#include "debug.h"
#include <stdlib.h>
#include <string.h>

unsigned char strip[10] = {
	1,
	2,
	3,
	4,
	5,
	6,
	7,
	8,
	9,
	10
};

unsigned char strip2[10] = {
	11,
	12,
	13,
	14,
	15,
	16,
	17,
	18,
	19,
	20
};

void renderscene(struct player p, unsigned char* map, int mapsl, unsigned char** txrs, unsigned char floorcolor, unsigned char ceilcolor) {
	int i;
	unsigned char angle = p.angle - (RAYCAST_WIDTH / 8);
	fixed x = p.x;
	fixed y = p.y;
	fixed ix;
	fixed iy;
	fixed vx;
	fixed vy;
	fixed dx;
	fixed dy;
	fixed sx;
	fixed sy;
	fixed stx;
	fixed sty;
	int hit;
	int side;
	fixed dist;
	int lh;
	int tex;
	fixed wx;
	int tx;
	rect(RAYCAST_XOFFSET, RAYCAST_YOFFSET, RAYCAST_XOFFSET + RAYCAST_WIDTH, RAYCAST_YOFFSET + (RAYCAST_HEIGHT / 2), ceilcolor);
	rect(RAYCAST_XOFFSET, RAYCAST_YOFFSET + (RAYCAST_HEIGHT / 2), RAYCAST_XOFFSET + RAYCAST_WIDTH, RAYCAST_YOFFSET + RAYCAST_HEIGHT, floorcolor);
	for (i = RAYCAST_XOFFSET; i < RAYCAST_XOFFSET + RAYCAST_WIDTH; i += 4) {
		hit = 0;
		ix = INT2FIXED(FIXED2INT(x));
		iy = INT2FIXED(FIXED2INT(y));
		vx = SIN(angle);
		vy = COS(angle);
		if (vx == 0) {
			dx = FIXED_MAX;
		} else {
			dx = FIXEDDIV(INT2FIXED(1), abs(vx));
		};
		if (vy == 0) {
			dy = FIXED_MAX;
		} else {
			dy = FIXEDDIV(INT2FIXED(1), abs(vy));
		};
		if (vx < 0) {
			stx = -INT2FIXED(1);
			sx = FIXEDMULT((x - ix), dx);
		} else {
			stx = INT2FIXED(1);
			sx = FIXEDMULT((ix + INT2FIXED(1) - x), dx);
		};
		if (vy < 0) {
			sty = -INT2FIXED(1);
			sy = FIXEDMULT((y - iy), dy);
		} else {
			sty = INT2FIXED(1);
			sy = FIXEDMULT((iy + INT2FIXED(1) - y), dy);
		};
		while (!hit) {
			if (sx < sy) {
				sx += dx;
				ix += stx;
				side = 0;
			} else {
				sy += dy;
				iy += sty;
				side = 1;
			};
			if (FIXED2INT(ix) >= mapsl || FIXED2INT(ix) < 0 || FIXED2INT(iy) >= mapsl || FIXED2INT(iy) < 0) {
				break;
			};
			if (map[FIXED2INT(iy) * mapsl + FIXED2INT(ix)] > 0) {
				hit = map[FIXED2INT(iy) * mapsl + FIXED2INT(ix)];
			};
		};
		if (hit) {
			if (side == 0) {
				dist = FIXEDMULT(abs(sx - dx), COS(angle - p.angle));
			} else {
				dist = FIXEDMULT(abs(sy - dy), COS(angle - p.angle));
			};
			if (dist == 0) {
				lh = 200;
			} else {
				lh = FIXED2INT(FIXEDDIV(INT2FIXED(RAYCAST_HEIGHT), dist));
			};
			tex = hit - 1;
			if (side == 0) {
				wx = y + FIXEDMULT(dist, vy);
			} else {
				wx = x + FIXEDMULT(dist, vx);
			};
			wx -= INT2FIXED(FIXED2INT(wx));
			tx = FIXED2INT(FIXEDMULT(wx, INT2FIXED(32)));
			if (side == 0 && vx > 0) {
				tx = 32 - tx - 1;
			};
			if (side == 1 && vy < 0) {
				tx = 32 - tx - 1;
			};
			drawscaledstripnoplane(i, (RAYCAST_HEIGHT / 2) - (lh / 2) + RAYCAST_YOFFSET, (RAYCAST_HEIGHT / 2) + (lh / 2) + RAYCAST_YOFFSET, RAYCAST_YOFFSET, RAYCAST_YOFFSET + RAYCAST_HEIGHT, 32, txrs[tex] + (tx << 5), 0);
		}
		angle++;
	};
};
