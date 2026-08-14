#ifndef TXR_H
#define TXR_H

struct txr {
	unsigned char* data;
	int width;
	int height;
	int size;
};

struct txrlist {
	int count;
	struct txr* list;
};

struct txrlist loadtxrs(unsigned char* file, int decoderle);

#endif
