#ifndef RAYCAST_H
#define RAYCAST_H

#include "player.h"

#define RAYCAST_WIDTH 160
#define RAYCAST_HEIGHT 100
#define RAYCAST_XOFFSET 80
#define RAYCAST_YOFFSET 18

void renderscene(struct player p, unsigned char* map, int mapsl, unsigned char** txrs, unsigned char floorcolor, unsigned char ceilcolor);

#endif
