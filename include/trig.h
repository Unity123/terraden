#ifndef TRIG_H
#define TRIG_H

#include "fixed.h"

#define SIN(x) _SIN[x & 255]
#define COS(x) _SIN[(x + 64) & 255]
#define TAN(x) _TAN[x & 255]
#define ARCTAN(x) _ARCTAN[x & 255]

extern const fixed _SIN[];
extern const fixed _TAN[];
extern const fixed _ARCTAN[];

#endif
