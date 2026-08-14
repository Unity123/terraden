#include "video.h"
#include "mouse.h"
#include "player.h"
#include "raycast.h"
#include "trig.h"
#include "debug.h"
#include "txr.h"
#include <stdlib.h>
#include <conio.h>

unsigned char map[8 * 8] = {
	1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 0, 0, 0, 1, 0, 1,
	1, 0, 0, 2, 0, 0, 0, 1,
	1, 0, 0, 2, 0, 0, 1, 1,
	1, 0, 0, 0, 0, 0, 0, 1,
	1, 0, 2, 0, 0, 1, 0, 1,
	1, 2, 2, 0, 0, 0, 0, 1,
	1, 1, 1, 1, 1, 1, 1, 1
};

int main(int argc, char* argv[]) {
	struct player p;
	int texcount;
	int sprcount;
	struct txrlist txrs;
	struct txrlist sprs;
	int i;
	p.x = INT2FIXED(4);
	p.y = INT2FIXED(5);
	p.angle = 20;
	if (mouseinit()) {
		return 1;
	};
	vidinit();
	// debugreset();

	txrs = loadtxrs("TEX1.TXR", 1);
	sprs = loadtxrs("SPR1.TXR", 0);
	
	while (1) {
		pollmouse();
		if (mousebuttons() & 1) {
			if (abs(50 - mousey()) > abs(160 - mousex())) {
				if (mousey() > 50) {
					p.x -= SIN(p.angle) >> 4;
					p.y -= COS(p.angle) >> 4;
					if (map[8 * FIXED2INT(p.y) + FIXED2INT(p.x)] > 0) {
						p.x += SIN(p.angle) >> 4;
						p.y += COS(p.angle) >> 4;
					};
				}
				else {
					p.x += SIN(p.angle) >> 4;
					p.y += COS(p.angle) >> 4;
					if (map[8 * FIXED2INT(p.y) + FIXED2INT(p.x)] > 0) {
						p.x -= SIN(p.angle) >> 4;
						p.y -= COS(p.angle) >> 4;
					};
				};
			} else {
				if (mousex() > 160) {
					p.angle += 4;
				} else {
					p.angle -= 4;
				};
			};
		};
		cls();
		renderscene(p, map, 8, txrs, 222, 136);
		// drawimagerletransparent(0, 0, sprs.list[0].size, sprs.list[0].data);
		plot(mousex(), mousey(), 15);
		flip();
	};

	for (i = 0; i < txrs.count; i++) {
		free(txrs.list[i].data);
	};
	free(txrs.list);

	vidend();
	mouseend();

	return 0;
};
