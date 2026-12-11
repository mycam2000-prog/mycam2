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
|  DXFDef.h                                                           |
-------------------------------------------------------------------*/

#ifndef DXFDEF_H
#define DXFDEF_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//---------------------------------------------------------------------------
// Function declarations
//---------------------------------------------------------------------------

// Handle to DXF
DECLARE_HANDLE(HDXF);

// Section Definitions
#define	SEC_NOTSET		0x0000
#define	SEC_HEADER		0x0001
#define	SEC_CLASSES		0x0002
#define	SEC_TABLES		0x0004
#define	SEC_BLOCKS		0x0008
#define	SEC_ENTITIES	0x0010
#define	SEC_OBJECTS		0x0020
#define	SEC_UNKNOWN		0x0040

// Table Type Definitions
#define	TAB_NOTSET		0x0000
#define	TAB_APPID		0x0001
#define	TAB_BLOCKRECORD	0x0002
#define	TAB_DIMSTYLE	0x0004
#define	TAB_LAYER		0x0008
#define	TAB_LTYPE		0x0010
#define	TAB_STYLE		0x0020
#define	TAB_UCS			0x0040
#define	TAB_VIEW		0x0080
#define	TAB_VPORT		0x0100
#define	TAB_UNKNOWN		0x0200

// Text Justification Types
#define	TJ_LEFT			0x0000
#define	TJ_CENTER		0x0001
#define	TJ_RIGHT		0x0002
#define	TJ_ALIGNED		0x0003
#define	TJ_MIDDLE		0x0004
#define	TJ_FIT			0x0005
#define	TJ_BOTTOMLEFT	0x0100
#define	TJ_BOTTOMCENTER	0x0101
#define	TJ_BOTTOMRIGHT	0x0102
#define	TJ_MIDDLELEFT	0x0200
#define	TJ_MIDDLECENTER	0x0201
#define	TJ_MIDDLERIGHT	0x0202
#define	TJ_TOPLEFT		0x0300
#define	TJ_TOPCENTER	0x0301
#define	TJ_TOPRIGHT		0x0302

// mText Justification Types
#define	MTJ_TOPLEFT			1
#define	MTJ_TOPCENTER		2
#define	MTJ_TOPRIGHT		3
#define	MTJ_MIDDLELEFT		4
#define	MTJ_MIDDLECENTER		5
#define	MTJ_MIDDLERIGHT			6
#define	MTJ_BOTTOMLEFT	7
#define	MTJ_BOTTOMCENTER	8
#define	MTJ_BOTTOMRIGHT	9


#define		MAX_DIMSTYLES	64
#define		MAX_LAYERS		128
#define		MAX_LTYPES		128
#define		MAX_STYLES		128

#include "myDrawDef.h"
//---------------------------------------------------------------------------
// Structures
//---------------------------------------------------------------------------

// Definitions
#define	READBUFFERSIZE	32768

typedef struct tag_DXFREAD
{
	long	FileSize;
	long	StoredStreamPos;
	DWORD	CurrentSection;
	DWORD	CurrentTableType;
	BOOL	isBlockOpen;

//	char * pHead;
	char	ReadBuffer[READBUFFERSIZE];
	long	BufferDataSize;
	long	BufferPos;
	long	CurrentPos;
} DXFREAD, *PDXFREAD;

typedef struct tag_DXFWRITE
{
	char	CurrentLayer[32];
	char	CurrentLine[32];
	char	CurrentTextStyle[32];
	char	CurrentDimStyle[32];
	int		CurrentColor;
	DWORD	DoneSections;
	DWORD	CurrentSection;
	DWORD	DoneTableTypes;
	DWORD	CurrentTableType;
	UINT	DimStylesNumber;
} DXFWRITE, *PDXFWRITE;

typedef struct tag_DXF
{
	DWORD		Size;
	FILE*		pStream;
	DXFWRITE	Write;
	DXFREAD		Read;
	BOOL		isWriteMode;
} DXF, *PDXF;


// Structures
//  Base ----------
typedef struct tag_REALPOINT
{
	double	x;
	double	y;
	double	z;
} REALPOINT, *PREALPOINT;

//  TABLES --------
typedef struct tag_DXFLAYER
{
	TCHAR	Name[512];					// Layer Name
	int		StandardFlags;				// Standard flags
	int		Color;						// Layer Color
	TCHAR	LineType[512];				// Line Type
} DXFLAYER, *PDXFLAYER;

typedef struct tag_DXFLTYPE
{
	TCHAR	Name[512];					// Line Type Name
	int		StandardFlags;				// Standard flags
	TCHAR	DescriptiveText[512];		// Descriptive Text
	int		ElementsNumber;				// Line Elements Number
	double	TotalPatternLength;			// Total Pattern Length
	double	Elements[30];				// Line Elements
} DXFLTYPE, *PDXFLTYPE;

typedef struct tag_DXFSTYLE
{
	TCHAR	Name[512];					// Style Name
	TCHAR	PrimaryFontFilename[512];	// Primary Font Filename
	int		StandardFlags;				// Standard flag values -> 4=Vertical text
	int		TextGenerationFlags;		// Text generation flags -> 2=Text is backward  4=Text is upside down
	double	FixedTextHeight;			// Fixed text height
	double	WidthFactor;				// Width Factor
	double	Height;						// Height
	double	ObliqueAngle;				// Oblique angle
} DXFSTYLE, *PDXFSTYLE;

typedef struct tag_DXFDIMSTYLE
{
	TCHAR	Name[512];					// DimStyle Name
	int		StandardFlags;				// Standard flag values
	int		DIMCLRD;					// Dimension line & Arrow heads color
	double	DIMDLE;						// Dimension line size after Extensionline
	int		DIMCLRE;					// Extension line color
	double	DIMEXE;						// Extension line size after Dimline
	double	DIMEXO;						// Offset from origin
	TCHAR	DIMBLK1[512];				// 1st Arrow head
	TCHAR	DIMBLK2[512];				// 2nd Arrow head
	double	DIMASZ;						// Arrow size
	TCHAR	DIMTXSTY[512];				// Text style
	DWORD	DIMTXSTYObjhandle;			// Text style Object Handle
	int		DIMCLRT;					// Text color
	double	DIMTXT;						// Text height
	int		DIMTAD;						// Vertical Text Placement
	double	DIMGAP;						// Offset from dimension line
} DXFDIMSTYLE, *PDXFDIMSTYLE;

//  BLOCKS --------
typedef struct tag_DXFBLOCKHEADER
{
	TCHAR		Name[512];				// Block name
	char		Flags;					// Block-type flags
	REALPOINT	BasePoint;				// Base point
	TCHAR		LayerName[512];			// Layer Name
} DXFBLOCKHEADER, *PDXFBLOCKHEADER;

//  ENTITIES ------
typedef struct tag_DXFENTITYHEADER
{
	unsigned short	EntityType;			// Entity type
	TCHAR		LayerName[512];			// Group Code = 8 Used Layer's Name
	TCHAR		LTypeName[512];			// Used LineType's Name
	short		Color;					// Group Code = 62 Color (0=BYBLOCK, 256=BYLAYER, negative=layer is turned off)
	unsigned short	Visible;					//Group Code = 60 (0=visible, 1=Invisible
	double		Thickness;				// Thickness (default=0)
	double		LineTypeScale;			// Linetype scale (default=1.0)
	double		ExtrusionDirection[3];	// Extrusion direction. (default = 0, 0, 1)
	short		LineWeight;				// Lineweight enum value (*2000*)
} DXFENTITYHEADER, *PDXFENTITYHEADER;

typedef struct tag_DXFENTLINE {
	REALPOINT	Point0;
	REALPOINT	Point1;
} DXFENTLINE, *PDXFENTLINE;

typedef struct tag_DXFENTARC {
	REALPOINT	Point0;
	double		Radius;
	double		StartAngle;
	double		EndAngle;
} DXFENTARC, *PDXFENTARC;

typedef struct tag_DXFENTCIRCLE {
	REALPOINT	Point0;
	double		Radius;
} DXFENTCIRCLE, *PDXFENTCIRCLE;

typedef struct tag_DXFENTDIMENSION {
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
	TCHAR		BlockName[16];
	TCHAR		DimStyleName[512];
	TCHAR		DimText[1024];
} DXFENTDIMENSION, *PDXFENTDIMENSION;

typedef struct tag_DXFENTINSERT {
	REALPOINT	Point0;
	double		XScale;
	double		YScale;
	double		ZScale;
	double		RotationAngle;
	TCHAR		BlockHeaderName[512];
} DXFENTINSERT, *PDXFENTINSERT;

typedef struct tag_DXFENTPOINT {
	REALPOINT	Point0;
} DXFENTPOINT, *PDXFENTPOINT;

typedef struct tag_DXFENTSOLID {
	REALPOINT	Point0;
	REALPOINT	Point1;
	REALPOINT	Point2;
	REALPOINT	Point3;
} DXFENTSOLID, *PDXFENTSOLID;

typedef struct tag_DXFTEXTDATA {
	double		Height;
	double		RotationAngle;
	double		WidthFactor;
	double		Oblique;
	char		GenerationFlag;
	short		Justification;
	REALPOINT	SecondAlignmentPoint;
	TCHAR		TextStyleName[512];
} _DXFTEXTDATA,*_PDXFTEXTDATA;

typedef struct tag_DXFENTTEXT {
	REALPOINT		Point0;
	_DXFTEXTDATA	TextData;
	TCHAR			strText[2048];
} DXFENTTEXT, *PDXFENTTEXT;

typedef struct tag_DXFMTEXTDATA {
	double		Height;
	double		RotationAngle;
	double		WidthFactor;
	double		Oblique;
	char		GenerationFlag;
	short		Justification;
	REALPOINT	SecondAlignmentPoint;
	TCHAR		TextStyleName[512];
} _DXFMTEXTDATA,*_PDXFMTEXTDATA;

typedef struct tag_DXFENTMTEXT {
	REALPOINT		Point0;
	REALPOINT		PtDirFont;
	_DXFTEXTDATA	TextData;
	TCHAR			strText[2048];
} DXFENTMTEXT, *PDXFENTMTEXT;

typedef struct tag_DXFENTVERTEX {
  REALPOINT			Point;
  unsigned short	Flag;
  double			StartWidth;
  double			EndWidth;
  double			Bulge;
  double			TangentDir;
} DXFENTVERTEX, *PDXFENTVERTEX;

typedef struct tag_DXFENT_LW_VERTEX {
  REALPOINT			Point;
  unsigned short	Flag;
//  double			StartWidth;
//  double			EndWidth;
  double			Bulge;
} DXFENT_LW_VERTEX, *PDXFENT_LW_VERTEX;

// this code is implemented by tran duy dung 20.10.2003
typedef struct tag_DXFENTPOLYLINE {
	PDXFENTVERTEX	pVertex;
	int				nVertex;
	unsigned short	Flag;
} DXFENTPOLYLINE, *PDXFENTPOLYLINE;

typedef struct tag_DXFENTLWPOLYLINE {
	PDXFENT_LW_VERTEX	pVertex;
	int				nVertex;
	double Elevation;
	unsigned short	Flag;
} DXFENTLWPOLYLINE, *PDXFENTLWPOLYLINE;

typedef struct tag_DXFENTLEADERDATA {
  REALPOINT			Point;
} DXFENTLEADERDATA, *PDXFENTLEADERDATA;

typedef struct tag_DXFENTLEADER {
	PDXFENTLEADERDATA	pNode;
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
	double textHeight; // 40 문자 주석 높이
	double textWidth; // 41 문자 주석 높이
} DXFENTLEADER, *PDXFENTLEADER;

typedef struct tag_DXFENTSPLINE {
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
	REALPOINT StartTanget;
	REALPOINT EndTanget;
} DXFENTSPLINE, *PDXFENTSPLINE;

typedef struct tag_DXFENTELLIPSE {
  REALPOINT		CenterPoint;
  REALPOINT		MajorAxisEndPoint;
  double		MinorToMajorRatio;
  double		StartParam;
  double		EndParam;
} DXFENTELLIPSE, *PDXFENTELLIPSE;

// Arrow Heads --------
struct ARROWHEAD
{
	LPSTR	ArrowHeadName;
	int		BLKNum;
	LPSTR	Command;
	double	Param1;
	double	Param2;
	double	Param3;
	double	Param4;
	double	Param5;
	double	Param6;
	double	Param7;
	double	Param8;
};

// Arrow Heads Data
static ARROWHEAD ArrowHeads[] =
{
	{"ClosedFilled", 1, "SOLID", 0, 0, -1, -0.1667, -1, 0.1667, -1, 0.1667},
	{"ClosedFilled", 2, "SOLID", 0, 0, -1, -0.1667, -1, 0.1667, -1, 0.1667},
	{"Oblique", 1, "LINE", -0.5, -0.5, 0.5, 0.5, 0, 0, 0, 0},
	{"Oblique", 2, "LINE", -0.5, -0.5, 0.5, 0.5, 0, 0, 0, 0},
};

static int ArrowHeadsNum = sizeof(ArrowHeads) / sizeof(ARROWHEAD);


#endif // DXFDEF_H
