#include "txr.h"
#include <stdio.h>
#include <stdlib.h>

unsigned char** loadtxrs(unsigned char* file, int* texcount) {
	FILE* fptr;
	unsigned char tc;
	unsigned char** o;
	unsigned char* c;
	unsigned char* tmp;
	int i;
	int j;
	int k;
	int l;
	unsigned short w;
	unsigned short h;
	unsigned short sz;
	unsigned char ln;
	unsigned char val;
	fptr = fopen(file, "rb");
	fread(&tc, 1, 1, fptr);
	o = calloc(tc, sizeof(unsigned char*));
	for (i = 0; i < tc; i++) {
		fread(&sz, 2, 1, fptr);
		fread(&w, 2, 1, fptr);
		fread(&h, 2, 1, fptr);
		c = malloc(w * h);
		tmp = malloc(sz);
		l = 0;
		fread(tmp, 1, sz, fptr);
		for (j = 0; j < sz; j += 2) {
			ln = tmp[j];
			val = tmp[j + 1];
			for (k = 0; k < ln; k++) {
				c[l] = val;
				l++;
			};
		};
		free(tmp);
		o[i] = c;
	};
	fclose(fptr);
	*texcount = tc;
	return o;
};
