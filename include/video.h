#ifndef VIDEO_H
#define VIDEO_H

void vidinit();
void vidend();
void setplane(int plane);
void setallplanes();
void plot(int x, int y, unsigned char color);
void rect(int x0, int y0, int x1, int y1, unsigned char color);
void drawimage(int x, int y, int w, int h, unsigned char* image);
void drawimagerletransparent(int x, int y, int sz, unsigned char* image);
void drawstrip(int x, int ystart, int yend, unsigned char* strip);
void drawstripnoplane(int x, int ystart, int yend, unsigned char* strip);
void drawscaledstrip(int x, int ystart, int yend, int yupbound, int ylowbound, int striplength, unsigned char* strip);
void drawscaledstriph(int y, int xstart, int xend, int xupbound, int xlowbound, int striplength, unsigned char* strip);
void drawscaledstripnoplane(int x, int ystart, int yend, int yupbound, int ylowbound, int striplength, unsigned char* strip);
void cls();
void flip();

#endif
