#ifndef VIDEO_H
#define VIDEO_H

void vidinit();
void vidend();
void setplane(int plane);
void plot(int x, int y, unsigned char color);
void cls();
void flip();

#endif
