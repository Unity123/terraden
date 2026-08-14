#include "raycast.h"
#include "video.h"
#include "trig.h"
#include "debug.h"
#include <stdlib.h>
#include <string.h>

fixed zbuffer[RAYCAST_WIDTH];

void renderscene(struct player p, unsigned char* map, int mapsl, struct txrlist txrs, unsigned char floorcolor, unsigned char ceilcolor) {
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
			zbuffer[i - RAYCAST_XOFFSET] = dist;
			zbuffer[i + 1 - RAYCAST_XOFFSET] = dist;
			zbuffer[i + 2 - RAYCAST_XOFFSET] = dist;
			zbuffer[i + 3 - RAYCAST_XOFFSET] = dist;
			if (dist == 0) {
				lh = 200;
			} else {
				lh = FIXED2INT(FIXEDDIV(INT2FIXED(RAYCAST_HEIGHT), dist));
			};
			tex = ((hit - 1) * 2) + side;
			if (side == 0) {
				wx = y + FIXEDMULT(dist, vy);
			} else {
				wx = x + FIXEDMULT(dist, vx);
			};
			wx -= INT2FIXED(FIXED2INT(wx));
			tx = FIXED2INT(FIXEDMULT(wx, INT2FIXED(txrs.list[tex].width)));
			if (side == 0 && vx > 0) {
				tx = txrs.list[tex].width - tx - 1;
			};
			if (side == 1 && vy < 0) {
				tx = txrs.list[tex].width - tx - 1;
			};
			drawscaledstripnoplane(i, (RAYCAST_HEIGHT / 2) - (lh / 2) + RAYCAST_YOFFSET, (RAYCAST_HEIGHT / 2) + (lh / 2) + RAYCAST_YOFFSET, RAYCAST_YOFFSET, RAYCAST_YOFFSET + RAYCAST_HEIGHT, txrs.list[tex].height, txrs.list[tex].data + (tx << 5));
		}
		angle++;
	};
};

int scomp(const void* elem1, const void* elem2) {
	struct sprite e1 = *((struct sprite*)elem1);
	struct sprite e2 = *((struct sprite*)elem2);
	if (e1.playerdist > e2.playerdist) {
		return 1;
	};
	if (e1.playerdist < e2.playerdist) {
		return -1;
	};
	return 0;
};

void rendersprites(struct player p, struct sprite* s, int nums, unsigned char** txrs) {
	int i;
	fixed sx;
	fixed sy;
	int scx;
	for (i = 0; i < nums; i++) {
		s[i].playerdist = FIXEDMULT((p.x - s[i].x), (p.x - s[i].x)) + FIXEDMULT((p.x - s[i].x), (p.y - s[i].y));
	};
	qsort(s, nums, sizeof(struct sprite), scomp);
	for (i = 0; i < nums; i++) {
		sx = s[i].x - p.x;
		sy = s[i].y - p.y;
		
		sx = FIXEDMULT(sx, COS(p.angle));
		sy = FIXEDMULT(sy, SIN(p.angle));

		scx = FIXED2INT(FIXEDMULT(INT2FIXED(RAYCAST_WIDTH / 2), FIXEDDIV(sx, sy) + INT2FIXED(1)));
	};
};
