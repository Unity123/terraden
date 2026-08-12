#ifndef VIDEO_H
#define VIDEO_H

void vidinit();
void vidend();
void setplane(int plane);
void plot(int x, int y, unsigned char color);
void drawscaledstrip(int x, int ystart, int yend, int striplength, unsigned char* strip);
void cls();
void flip();

#endif
