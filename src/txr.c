#include "txr.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct txrlist loadtxrs(unsigned char* file, int decoderle) {
	FILE* fptr;
	unsigned short tc;
	struct txr* o;
	unsigned char* c;
	unsigned char* tmp;
	int i;
	int j;
	int l;
	unsigned short w;
	unsigned short h;
	unsigned short sz;
	unsigned char ln;
	unsigned char val;
	struct txrlist list;
	struct txr txr;
	fptr = fopen(file, "rb");
	fread(&tc, 2, 1, fptr);
	o = calloc(tc, sizeof(struct txr*));
	for (i = 0; i < tc; i++) {
		fread(&sz, 2, 1, fptr);
		fread(&w, 2, 1, fptr);
		fread(&h, 2, 1, fptr);
		if (decoderle) {
			c = malloc(w * h);
			tmp = malloc(sz);
			l = 0;
			fread(tmp, 1, sz, fptr);
			for (j = 0; j < sz; j += 2) {
				ln = tmp[j];
				val = tmp[j + 1];
				memset(c + l, val, ln);
				l += ln;
			};
			free(tmp);
			sz = w * h;
		} else {
			c = malloc(sz);
			fread(c, 1, sz, fptr);
		};
		txr.data = c;
		txr.width = w;
		txr.height = h;
		txr.size = sz;
		o[i] = txr;
	};
	fclose(fptr);
	list.count = tc;
	list.list = o;
	return list;
};
