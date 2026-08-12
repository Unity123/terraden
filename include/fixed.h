#ifndef FIXED_H
#define FIXED_H

typedef int fixed;

#define FIXED_SHIFT 7
#define FIXED_MAX (1 << 15)

#define FIXED2INT(f) (f >> FIXED_SHIFT)
#define INT2FIXED(f) (f << FIXED_SHIFT)
#define FIXEDMULT(a, b) ((a * b) >> FIXED_SHIFT)
#define FIXEDDIV(a, b) (((a << FIXED_SHIFT) / b))

#endif
