#ifndef __CDrawMAIN__
#define __CDrawMAIN__


#include <stdio.h>
#include <math.h>
typedef struct tag_POINT {
	double x;
	double y;
	double z;
}MyPoint, *PMyPoint;

typedef struct tag_ELEMENT {
	MyPoint ptStart;
	MyPoint ptEnd;
}MyELEMENT, *PMyELEMENT;

#endif __CDrawMAIN__