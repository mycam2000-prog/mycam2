/*-------------------------------------------------------------------
|  CadLib Version 2.1                                                 |
|  Written by Omid Shahabi <omid_shahabi@hotmail.com>                 |
|  Copyright ?2002-2004                                              |
|  Pars Technology Development Co.                                    |
|                                                                     |
|  This software is distributed on an "AS IS" basis, WITHOUT WARRANTY |
|  OF ANY KIND, either express or implied.                            |
|                                                                     |
|                                                                     |
|  DrawingDef.h                                                       |
-------------------------------------------------------------------*/

#ifndef MYDRAWINGDEF_H
#define MYDRAWINGDEF_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <stdio.h>

//**************************************************************
typedef struct tag_MYENTITYHEADER
{
	unsigned short	EntityType;			// Entity type
	unsigned short	LineType;			// continuos  hidden center ...
	unsigned int Layer;
	unsigned int noLayertype,noLinetype;  // m_pLayer,m_pLtype �ڵ鰪

	short		Color;					// Color (0=BYBLOCK, 256=BYLAYER, negative=layer is turned off)
	double		Thickness;				// Thickness (default=0)
	double		LineTypeScale;			// Linetype scale (default=1.0)
	double		ExtrusionDirection[3];	// Extrusion direction. (default = 0, 0, 1)
	short		LineWeight;				// Lineweight enum value (*2000*)
	int Selected;
//	REALPOINT ptOrigin;

//	REALRECT Rect;


} MYENTITYHEADER, *PMYENTITYHEADER;

typedef struct tag_POINT {
	double x;
	double y;
	double z;
}MyPoint, *PMyPoint;

typedef struct tag_ELEMENT {
	MyPoint ptStart;
	MyPoint ptEnd;
}MyELEMENT, *PMyELEMENT;

typedef struct tag_REALNEWS
{
	short detect;
	double	top;
	double	left;
	double	bottom;
	double	right;
} REALNEWS, *PREALNEWS;

typedef struct tag_DOUBLELNG
{
	double	length[4];
	int type;
} DOUBLELNG4, *PDOUBLELNG4;

typedef struct tag_REALRECT
{
	double	top;
	double	left;
	double	bottom;
	double	right;
} REALRECT, *PREALRECT;


#define ZERO_TOL 1e-3

#define POLY_TO_ARRAY 0
#define ARRAY_TO_POLY 1

#define NEARPOINT_START 0
#define NEARPOINT_END 1
#define NEARPOINT_CENTER 2

#endif // DRAWINGDEF_H
