#ifndef VIDEO_H
#define VIDEO_H

void vidinit();
void vidend();
void setplane(int plane);
void setallplanes();
void plot(int x, int y, unsigned char color);
void rect(int x0, int y0, int x1, int y1, unsigned char color);
void drawscaledstrip(int x, int ystart, int yend, int yupbound, int ylowbound, int striplength, unsigned char* strip, int shadow);
void drawscaledstriph(int y, int xstart, int xend, int xupbound, int xlowbound, int striplength, unsigned char* strip, int shadow);
void drawscaledstripnoplane(int x, int ystart, int yend, int yupbound, int ylowbound, int striplength, unsigned char* strip, int shadow);
void cls();
void flip();

#endif
