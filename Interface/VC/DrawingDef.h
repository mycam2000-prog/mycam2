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

#ifndef DRAWINGDEF_H
#define DRAWINGDEF_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "string.h"
#include "dxfdef.h"
#include <stdio.h>
#include <math.h>
// Handle to DRAWING
DECLARE_HANDLE(HDRAWING);

// Definitions
typedef DWORD OBJHANDLE;
#define	MAX_STRLEN 512
//#define PI	3.1415926535
#define PI_2 6.2831853072
#define PI   3.1415926535897932384626433832795
#define PI_HARF  1.5707963267948966192313216916398
#define PI_RAD 0.01745329251994329576923690768489
#define PI_DEG 57.295779513082320876798154814105

#define EMTIO_MODULE_VERSION_NUM        0x101

// Entities and Objects Definitions
#define	ENT_NONE		0
#define	ENT_LINE		1
#define	ENT_POINT		2
#define	ENT_CIRCLE		3
#define	ENT_SHAPE		4
#define	ENT_ELLIPSE		5
#define ENT_SPLINE		6
#define ENT_TEXT		7
#define ENT_ARC			8
#define ENT_TRACE		9
#define ENT_REGION		10
#define ENT_SOLID		11
#define ENT_BLOCK		12
#define ENT_ENDBLK		13
#define ENT_INSERT		14
#define ENT_ATTDEF		15
#define ENT_ATTRIB		16
#define ENT_SEQEND		17
#define ENT_POLYLINE	19
#define ENT_LWPOLYLINE	18
#define ENT_VERTEX		20
#define ENT_LINE3D		21
#define ENT_FACE3D		22
#define ENT_DIMENSION	23
#define ENT_VIEWPORT	24
#define ENT_SOLID3D		25
#define ENT_RAY			26
#define ENT_XLINE		27
#define ENT_MTEXT		28
#define ENT_LEADER		29
#define ENT_TOLERANCE	30
#define ENT_MLINE		31
#define OBJ_DICTIONARY	32
#define OBJ_MLINESTYLE	33
#define OBJ_CLASS		34
#define ENT_BODY		35
#define OBJ_GROUP		36
#define ENT_TEXTSIMPLE		37

#define ENT_CL_LINE 92
#define ENT_CL_POINT 93
#define ENT_CL_ARC 94
#define ENT_PATTERN_JANG_TAN 95
#define ENT_PATTERN_JANG_INT 96
#define ENT_PATTERN_JANG_LIFT 97
#define ENT_RECT 98
#define OBJ_PROXY		100
#define OBJ_XRECORD		101
#define OBJ_IDBUFFER	102

// Flag Definitions
#define	POLYLINE_CLOSED			1
#define	POLYLINE_CURVEFIT		2
#define	POLYLINE_SPLINEFIT		4
#define	POLYLINE_3DPLINE		8
#define	POLYLINE_3DMESH			16
#define	POLYLINE_CLOSEDN		32
#define	POLYLINE_POLYFACEMESH	64
#define	POLYLINE_CONTINUELT		128

// FindType Definitions
#define FIND_FIRST				0x0001
#define FIND_LAST				0x0002
#define FIND_NEXT				0x0004
#define FIND_PREVIOUS			0x0008
#define FIND_BYTYPE				0x0010
#define FIND_BYLAYEROBJHANDLE	0x0020
#define FIND_BYLTYPEOBJHANDLE	0x0040
#define FIND_BYCOLOR			0x0080
#define FIND_BYTHICKNESS		0x0100
#define FIND_BYNAME				0x0200
#define FIND_BYHANDLE			0x0400

// Color Definitions
#define	COLOR_BYLAYER	256
#define	COLOR_BYBLOCK	0
#define	COLOR_RED		1
#define	COLOR_YELLOW	2
#define	COLOR_GREEN		3
#define	COLOR_CYAN		4
#define	COLOR_BLUE		5
#define	COLOR_MAGENTA	6
#define	COLOR_WHITE		7
#define	COLOR_GRAY		9

#define COLOR_REMOVE 0
#define COLOR_HIDDEN 0
#define COLOR_SELECTED 25
#define COLOR_SELECTED_CL 59
#define COLOR_INFO 257
#define COLOR_NORMAL 258
#define	COLOR_MYSELF	258
#define COLOR_SEL 259
#define COLOR_SEL_CL 260
#define COLOR_SEL_CL_INDI 225


#define NO_MAX_RATE 16
#define NO_EDIT_DLG 6

#define UNIT_LNG 0
#define UNIT_TAPER 10
#define UNIT_THREAD 11
#define UNIT_SHORT 12
#define UNIT_SUPER 13
#define UNIT_SET 14
#define UNIT_ETC 15


// Tables Structures *******************************************

typedef struct tag_DIMSTYLE {
	OBJHANDLE Objhandle;			// Handle
	TCHAR	Name[MAX_STRLEN];		// name of dimension style
	char	StandardFlags;			// Standard flag values
	double	dimasz;					// Arrow size
//	OBJHANDLE dimblk1Objhandle;		// 1st Arrow head
//	OBJHANDLE dimblk2Objhandle;		// 2nd Arrow head
	TCHAR	dimblk1[16];			// 1st Arrow head
	TCHAR	dimblk2[16];			// 2nd Arrow head
	short	dimclrd;				// Dimension line & Arrow heads color
	short	dimclre;				// Extension line color
	short	dimclrt;				// Text color
	double	dimdle;					// Dimension line size after Extensionline
	double	dimexe;					// Extension line size after Dimline
	double	dimexo;					// Offset from origin
	double	dimgap;					// Offset from dimension line
	double	dimtxt;					// Text height
	char	dimtad;					// Vertical Text Placement
	OBJHANDLE dimtxstyObjhandle;	// Text style handle
} DIMSTYLE, *PDIMSTYLE;

typedef struct tag_LAYER {
	OBJHANDLE Objhandle;			// Handle
	TCHAR	Name[MAX_STRLEN];		// Layer Name
	char	StandardFlags;			// Standard flags
	short	Color; 					// Layer Color (if negative, layer is Off)
	OBJHANDLE LineTypeObjhandle;	// Handle of linetype for this layer
	short	LineWeight;				// Layer's Line Weight                      (*2000*)
	BOOL	PlotFlag;				// TRUE=Plot this layer                     (*2000*)
	OBJHANDLE PlotStyleObjhandle;	// handle of PlotStyleName object           (*2000*)
} LAYER, *PLAYER;

typedef struct tag_LTYPE {
	OBJHANDLE Objhandle;			// Handle
	TCHAR	Name[MAX_STRLEN];		// Line Type Name
	char	StandardFlags;			// Standard flags
	TCHAR	DescriptiveText[512];	// Descriptive Text
	short	ElementsNumber;			// Line Elements Number
	double	Elements[30];			// Line Elements (Max=30)
	double	PatternLength;          // Length of linetype pattern
} LTYPE, *PLTYPE;

typedef struct tag_STYLE {
	OBJHANDLE Objhandle;			// Handle
	TCHAR	Name[MAX_STRLEN];		// Style Name
	char	StandardFlags;			// Standard flag values -> 4=Vertical text
	char	TextGenerationFlags;	// Text generation flags -> 2=Text is backward  4=Text is upside down
	TCHAR	PrimaryFontFilename[256];// Primary Font Filename
	TCHAR	BigFontFilename[256];	// Big font filename
	double	ObliqueAngle;			// Oblique angle
	double	FixedTextHeight;		// Fixed text height
	double	WidthFactor;			// Width Factor
	double	LastHeightUsed;			// Height
} STYLE, *PSTYLE;


// Entity Structures *******************************************
typedef struct tag_ENTLINE {
	REALPOINT	Point0;
	REALPOINT	Point1;
} ENTLINE, *PENTLINE;

typedef struct tag_ENTARC {
	REALPOINT	Point0;
	double		Radius;
	double		StartAngle;
	double		EndAngle;
} ENTARC, *PENTARC;

typedef struct tag_ENTCIRCLE {
	REALPOINT	Point0;
	double		Radius;
} ENTCIRCLE, *PENTCIRCLE;

typedef struct tag_ENTDIMENSION {
	REALPOINT	DefPoint3;
	REALPOINT	DefPoint4;
	double		DimRotationAngle;
	double		DimRealLength;
	unsigned short int DimType70;
	unsigned short DimAttach71;
	REALPOINT DimInsertDefPoint;
	REALPOINT	DimLineDefPoint;
	REALPOINT	DimArcDefPoint;
	REALPOINT	DimAngleDefPoint;
	REALPOINT	DimTextDefPoint;
	OBJHANDLE	BlockheaderObjhandle;
	OBJHANDLE	DimStyleObjhandle;
	TCHAR		DimText[1024];
} ENTDIMENSION, *PENTDIMENSION;

typedef struct tag_ENTINSERT {
	REALPOINT	Point0;
	double		XScale;
	double		YScale;
	double		ZScale;
	double		RotationAngle;
	TCHAR		BlockName[1024];
	OBJHANDLE	BlockHeaderObjhandle;
} ENTINSERT, *PENTINSERT;

typedef struct tag_ENTPOINT {
	REALPOINT	Point0;
} ENTPOINT, *PENTPOINT;

typedef struct tag_ENTSOLID {
	REALPOINT	Point0;
	REALPOINT	Point1;
	REALPOINT	Point2;
	REALPOINT	Point3;
} ENTSOLID, *PENTSOLID;

typedef struct tag_TEXTDATA {
	double		Height;
	double		RotationAngle;
	double		WidthFactor;
	double		Oblique;
	char		GenerationFlag;
	short		Justification;
	REALPOINT	SecondAlignmentPoint;
	OBJHANDLE	TextStyleObjhandle;
} _TEXTDATA,*_PTEXTDATA;

typedef struct tag_ENTTEXT {
	REALPOINT	Point0;
	_TEXTDATA	TextData;
	TCHAR		strText[2048];
} ENTTEXT, *PENTTEXT;

typedef struct tag_MTEXTDATA {
	double		Height;
	double		RotationAngle;
	double		WidthFactor;
	double		Oblique;
	char		GenerationFlag;
	short		Justification;
	REALPOINT	SecondAlignmentPoint;
	OBJHANDLE	TextStyleObjhandle;
} _MTEXTDATA,*_PMTEXTDATA;

typedef struct tag_ENTMTEXT {
	REALPOINT	Point0;
	REALPOINT		PtDirFont;
	_TEXTDATA	TextData;
	TCHAR		strText[2048];
} ENTMTEXT, *PENTMTEXT;


typedef struct tag_ENTLEADERDATA {
  REALPOINT			Point;
} ENTLEADERDATA, *PENTLEADERDATA;

typedef struct tag_ENTLEADER {
	PENTLEADERDATA	pNode;
	int				nNode;     //   // 76지시선 내의 정점 개수(OPEN에서는 무시됨)
	TCHAR			strDimStyleName[2048];  // 3치수 스타일 이름
	unsigned short	FlagArrow;  // 71 화살촉 플래그 0=작동불능 1=작동가능
	unsigned short	FlagLineStyle;  // 72 지시선 경로 유형 0=직선 1=스프라인
	unsigned short	FlagCreateStyle;  // 73 지시선 작성 플래그(기본값 = 3):
																		//1 = 공차 주석과 함께 작성
																		//2 = 블록 참조 주석과 함께 작성
																		//3 = 주석 없이 작성
	unsigned short	FlagHookDir;   // 74 갈고리선 방향 플래그:
																//0 = 갈고리선 또는 접선 끝(스플라인 지시선의 경우)이 수평 벡터와 반대 방향임
																//1 = 갈고리선 또는 접선 끝(스플라인 지시선의 경우)이 수평 벡터와 동일한 방향임(코드 75 참고)
	unsigned short	FlagHook;   // 75 갈고리선 플래그: 0 = 갈고리선 없음, 1 = 갈고리선 있음
	float textHeight; // 40 문자 주석 높이
	float textWidth; 
} ENTLEADER, *PENTLEADER;


typedef struct tag_ENT_LW_VERTEX {
  REALPOINT			Point;
  unsigned short	Flag;
//  double			StartWidth;
//  double			EndWidth;
  double			Bulge;
} ENT_LW_VERTEX, *PENT_LW_VERTEX;

typedef struct tag_ENTVERTEX {
  REALPOINT			Point;
  unsigned short	Flag;
  double			StartWidth;
  double			EndWidth;
  double			Bulge;
	double TangentDir;
} ENTVERTEX, *PENTVERTEX;

//--------------this code is implemented by Tran duy Dung 2003/10/20
typedef struct tag_ENTPOLYLINE {
	PENTVERTEX		pVertex;
	int				nVertex;
	unsigned short	Flag;
} ENTPOLYLINE, *PENTPOLYLINE;

//--------------this code is implemented by Tran duy Dung 2003/10/20
typedef struct tag_ENTLWPOLYLINE {
	PENT_LW_VERTEX		pVertex;
	int				nVertex;
	double Elevation;
	unsigned short	Flag;
} ENTLWPOLYLINE, *PENTLWPOLYLINE;

//--------------this code is implemented by Tran duy Dung 2013/10/12
typedef struct tag_ENTSPLINE {
	PREALPOINT pCtrPt;
	PREALPOINT pFitPt;
	double * pKnotValue;
  double*    pWeight;      // ← 추가 (코드 41)
  int        nWeight;      // ← 추가
	unsigned short	Flag;
	       /* 70
				 Spline flag (bit coded):
					1 = Closed spline
					2 = Periodic spline
					4 = Rational spline
					8 = Planar
					16 = Linear (planar bit is also set)
				 */
	int Degree; // 71 Degree of the spline curve
	int nKnot; /* 72Number of knots*/
	int nControlPt; /* 73 Number of control points*/
	int nFitPt; /* 74 Number of fit points (if any)*/
	double TolKnot; /* 42 Knot tolerance (default = 0.0000001)*/
	double TolContolPt; /* 43 Control-point tolerance (default = 0.0000001)*/
	double TolFitPt; /* 44 Fit tolerance (default = 0.0000000001)*/
//	double Weight; /*Weight (if not 1); with multiple group pairs, they are present if all are not 1 */
	REALPOINT StartTanget;
	REALPOINT EndTanget;
} ENTSPLINE, *PENTSPLINE;


typedef struct tag_ENTELLIPSE {
  REALPOINT		CenterPoint;
  REALPOINT		MajorAxisEndPoint;
  double		MinorToMajorRatio;
  double		StartParam;
  double		EndParam;
} ENTELLIPSE, *PENTELLIPSE;

//**************************************************************
typedef struct tag_ENTITYHEADER
{
	unsigned short	EntityType;			// Entity type
	DWORD	Objhandle;				// Handle 
	DWORD	LayerObjhandle;			// Used Layer's Handle
	DWORD	LTypeObjhandle;			// Used LineType's Handle
	unsigned int		ColorOrigin;				// 0 = Not Deleted
	short		Layer;					// Color (0=BYBLOCK, 256=BYLAYER, negative=layer is turned off)
	short		Color;					// Color (0=BYBLOCK, 256=BYLAYER, negative=layer is turned off)
	unsigned short	Visible;					//Group Code = 60 (0=visible, 1=Invisible
	double		Thickness;				// Thickness (default=0)
	double		LineTypeScale;			// Linetype scale (default=1.0)
	double		ExtrusionDirection[3];	// Extrusion direction. (default = 0, 0, 1)
	short		LineWeight;				// Lineweight enum value (*2000*)
} ENTITYHEADER, *PENTITYHEADER;

typedef struct tag_ENTITIES
{
	HGLOBAL		hEntities;
	DWORD		TotalSize;
	DWORD		FreePos;
	DWORD		LastEntityPos;
	DWORD		CurrentEntityPos;
	DWORD		EntitiesNumber;
} ENTITIES, *PENTITIES;

// header UCS Origin Structures *******************************************
typedef struct tag_HEADER_UCS
{
	TCHAR		Name[MAX_STRLEN];		// Block name
	REALPOINT	BasePoint;				// Base point
} HEADER_UCS, *PHEADER_UCS;

// Blocks Structures *******************************************
typedef struct tag_BLOCKHEADER
{
	OBJHANDLE	Objhandle;				// Handle
	TCHAR		Name[MAX_STRLEN];		// Block name
	char		Flags;					// Block-type flags
	REALPOINT	BasePoint;				// Base point
	OBJHANDLE	LayerObjhandle;			// Layer's Handle
	ENTITIES	Entities;
} BLOCKHEADER, *PBLOCKHEADER;

// View Structure **********************************************
typedef struct tag_VIEW
{
	BOOL	Viewable;		// TRUE = Drawing can be viewed
	int		WindowCen_X;		// Drawing Window Boundary Properties (In Pixels)
	int		WindowCen_Y;		// Drawing Window Boundary Properties (In Pixels)
	int		WindowRight;	// Drawing Window Boundary Properties (In Pixels)
	int		WindowTop;	// Drawing Window Boundary Properties (In Pixels)
	int		WindowLeft;	// Drawing Window Boundary Properties (In Pixels)
	int		WindowBottom;	// Drawing Window Boundary Properties (In Pixels)
	double	ViewLeft;		// Drawing View Properties (In Units)
	double	ViewBottom;		// Drawing View Properties (In Units)
	double	ViewRight;		// Drawing View Properties (In Units)
	double	ViewTop;		// Drawing View Properties (In Units)
	double	PPU;			// Pixels Per Unit
	double	ZoomLevel,ArrowSize;		// Zoom Level
	double LineTypeScale;
	double Origin_X;
	double Origin_Y;
	double CenterX,PickX;
	double CenterY,PickY;
	double Pi;
	double Theta;
	int color;
	int layer;
	UINT snap;
	UINT itemmask,SelectMode;
	int linetype;
	double linewidth;
	double dRenderCenterX;
	double dRenderCenterY;
	bool bDrawCallList;
} VIEW, *PVIEW;

// View Structure **********************************************
typedef struct tag_VIEWEYECOORDINATE
{
	double phi;
	double theta;
	double CenterX;
	double CenterY;
	double scale;
} VIEWEYECOORDINATE, *PVIEWEYECOORDINATE;

typedef struct tag_NO_TAX
{
	unsigned short  noTax;
	unsigned short  noTax_2;
	unsigned int  noTax_5;
}NO_TAX;

typedef struct tag_BUSINESS_TABLE
{
	NO_TAX	notax;			// Entity type
	unsigned int Year;
	unsigned short Month,Day;
	TCHAR item[64]; // 품목e
	TCHAR remark[64];  // 비고
	TCHAR szunit[8];  // 단위
	unsigned int size_pdt;  // 수량
	double mny_unit;
	double mny_total;
	double mny_tax;
	struct tag_BUSINESS_TABLE * pNext;

}BUSINESS_TABLE,*PBUSINESS_TABLE;

typedef struct tag_HEADER_UNIT
{
	double lngsmall;
	double addRate[NO_MAX_RATE]; // 0->unit
	// 10->taper 11->hloe pi 12->unit pi 13->spuer
} HEADER_UNIT, *PHEADER_UNIT;

typedef struct tag_COMPANYHEADER
{
	unsigned int	ID;			// Entity type
	NO_TAX notax;
	HEADER_UNIT unit; // 0->unit
	// 10->taper 11->hloe pi 12->unit pi 13->spuer

	TCHAR tel_pst[16];   // 회사 전화번호
	TCHAR tel_mobile[16];   // 대표자 모바일번호
	TCHAR tel_pst_reg[16];   // 담당자 전화번호
	TCHAR tel_mobile_reg[16];   // 담당자 모바일번호

	TCHAR name_cpm[64];   // 회사명
	TCHAR name_pst[64];  // 대표자명
	TCHAR name_reg[64];  // 담당자명
	TCHAR address[256];  // 주소
	TCHAR email[64];  // 이메일 주소
	TCHAR busiStatus[64];  // 업태
	TCHAR szevent[64];   // 종목
} COMPANYHEADER, *PCOMPANYHEADER;



// Tables ***************************
typedef struct tag_TABLES
{
	LAYER		Layer[MAX_LAYERS];
	LTYPE		LType[MAX_LTYPES];
	STYLE		Style[MAX_STYLES];
	DIMSTYLE	DimStyle[MAX_DIMSTYLES];

	UINT		NumLayers;
	UINT		NumLTypes;
	UINT		NumStyles;
	UINT		NumDimStyles;
	
	UINT		CurrentLayer;
	UINT		CurrentLType;
	UINT		CurrentStyle;
	UINT		CurrentDimStyle;

//	OBJHANDLE	CurrentLayerHandle;		// Current Layer for drawing
//	OBJHANDLE	CurrentTextStyleHandle;	// Current TextStyle for drawing
//	OBJHANDLE	CurrentDimStyleHandle;	// Current DimStyle for drawing
//	OBJHANDLE	CurrentLineTypeHandle;	// Current LineType for drawing
//	short		CurrentColor;			// Current Color for drawing
//	short		CurrentLineWeight;		// Current LineWeight for drawing
} TABLES, *PTABLES;


#endif // DRAWINGDEF_H
