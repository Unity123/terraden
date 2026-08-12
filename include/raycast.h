#ifndef RAYCAST_H
#define RAYCAST_H

#include "player.h"

#define RAYCAST_WIDTH 284
#define RAYCAST_HEIGHT 64
#define RAYCAST_XOFFSET 18
#define RAYCAST_YOFFSET 18

void renderscene(struct player p, unsigned char* map, int mapsl);

#endif
