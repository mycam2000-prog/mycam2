#include "StdAfx.h"

#include <math.h>
#include "line.h"
#include "insert.h"
#include "Dimension.h"
#include "mymtext.h"
#include "global_draw.h"


///////////////////////////////////////////////////////////////////////////
//Class CDimension
/////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CDimension,CObject,1)
CDimension::CDimension(void)
{
	SetShapeType(ENT_DIMENSION);
	ZeroMemory(&m_DimStyle,sizeof(DIMSTYLE));
	_tcscpy(m_DimStyle.Name, _T("ISO-25"));
	m_DimStyle.StandardFlags = 0;
	_tcscpy(m_DimStyle.dimblk1, _T("2"));
	_tcscpy(m_DimStyle.dimblk2, _T("2"));
	m_DimStyle.dimclrd = 0;// Dimension line & Arrow heads color
	m_DimStyle.dimclre = 0;// Extension line color
	m_DimStyle.dimclrt = 0;// Text color
	m_DimStyle.dimasz = 2.5;	// Arrow size
	m_DimStyle.dimdle = 0.;// Dimension line size after Extensionline
	m_DimStyle.dimexe = 3.25;// Extension line size after Dimline
	m_DimStyle.dimexo = 1.625;// Offset from origin
	m_DimStyle.dimgap = 3.625;// Offset from dimension line
	m_DimStyle.dimtxt = 2.5;// Text height
	m_DimStyle.dimtad = 1;	// Vertical Text Placement
	m_MyText = NULL;	
	m_pEnt = NULL;
	ZeroMemory(&m_DimBase,sizeof(ENTDIMENSION));
	ZeroMemory(&m_BlockHeader,sizeof(BLOCKHEADER));
//	m_pExtEntity = new CPolyLine();
}


CDimension::~CDimension(void)
{
//	delete m_pExtEntity;
	DWORD hdl = GetBlockHandle();
	g_pDArray->RemoveHandleBlock(hdl);
}


void CDimension::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{	// storing code
		ar.Write(&m_BlockHeader,sizeof(BLOCKHEADER));
		ar.Write(&m_DimBase,sizeof(ENTDIMENSION));
	}
	else
	{	// loading code
		ar.Read(&m_BlockHeader,sizeof(BLOCKHEADER));
		ar.Read(&m_DimBase,sizeof(ENTDIMENSION));
	}
}

void CDimension::SetBlockHeader(BLOCKHEADER * pBlock)
{
	memcpy(&m_BlockHeader,pBlock,sizeof(BLOCKHEADER));
}

BOOL CDimension::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	BOOL rt = FALSE;
	CDPoint ip;
	if(DetectRectIn(min,max) == TRUE)
		return TRUE;
	CPtrList pArr;
//	CDPoint pt1,pt2,ptint;
//	pt1 = min - GetMovePoint();
//	pt2 = max - GetMovePoint();
	GetData()->GetHead()->FindItemRect(MY_MASK_ALL,NULL,min,max,1,MK_CONTROL,&pArr);
	POSITION pos;
	pos = pArr.GetHeadPosition();
	CDraw * pDraw;
 	int cnt = 1;
	while (pos != NULL)
	{
		pDraw = (CDraw*)pArr.GetNext(pos);
		pDraw->ClearSelect(TRUE);
	}
//	CDraw
	if(pArr.GetSize() > 0)
		rt = TRUE;
	return rt;
}


int CDimension::GetTextLength()
{
	if(m_MyText == NULL)
		return -1;
	return _tcslen(((CMyMText*)m_MyText)->m_TextStruct.strText);
}

void CDimension::SetNoDimEntity(UINT no)
{
//	((CPolyLine*)m_pExtEntity)->SetSize(no);
}

void CDimension::GetRect(REALRECT* pRect)
{
	pRect->top = __max(m_DimBase.DefPoint3.y, m_DimBase.DefPoint4.y);
	pRect->top = __max(pRect->top, m_DimBase.DimLineDefPoint.y);
	pRect->left = __min(m_DimBase.DefPoint3.x, m_DimBase.DefPoint4.x);
	pRect->left = __min(pRect->left, m_DimBase.DimLineDefPoint.x);
	pRect->bottom = __min(m_DimBase.DefPoint3.y, m_DimBase.DefPoint4.y);
	pRect->bottom = __min(pRect->bottom, m_DimBase.DimLineDefPoint.y);
	pRect->right = __max(m_DimBase.DefPoint3.x, m_DimBase.DefPoint4.x);
	pRect->right = __max(pRect->right, m_DimBase.DimLineDefPoint.x);

//style
	pRect->top += m_DimStyle.dimtxt + m_DimStyle.dimgap;
	pRect->left -= m_DimStyle.dimtxt +m_DimStyle.dimgap;
	pRect->bottom -= m_DimStyle.dimtxt + m_DimStyle.dimgap;
	pRect->right += m_DimStyle.dimtxt + m_DimStyle.dimgap;
}


/********************************************************************
 * Functions for plot the Dimension                                 *
 ********************************************************************/

/*-------------------------------------------------------------------*
 |  dimDrawArrowHead                                                 |
 |  Inputs:                                                          |
 |      PDRAWING pDrawing = pointer to the current DRAWING structure |
 |      OBJHANDLE BlockObjhandle = handle of block that entity must  |
 |                        be added in it. (NULL = Entity Section)    |
 |      PENTITYHEADER pHeader = pointer to entity data header        |
 |      double cx = x position of center point of arrowhead          |
 |      double cy = y position of center point of arrowhead          |
 |      double Angle = angle of arrowhead                            |
 |      double ArrowSize = arrow size                                |
 |      LPCTSTR ArrowHeadName = name of arrow head to draw           |
 |      int BLKNum = number of arrow head (can be 1 or 2)            |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CDimension::dimDrawArrowHead(double cx, double cy, double Angle, double ArrowSize, LPCTSTR ArrowHeadName, int BLKNum )
{
	ENTLINE		Line;
	ENTSOLID	Solid;

	// Write arrow head data to the Block-refrence

	for(int i=0; i<ArrowHeadsNum; i++)
	{
//		if((strcmp(ArrowHeadName, ArrowHeads[i].ArrowHeadName)==0)	&& (BLKNum==ArrowHeads[i].BLKNum))
//		{
			if(strcmp(ArrowHeads[i].Command, "LINE")==0)
			{
//				pHeader->EntityType = ENT_LINE;
				Line.Point0.x = cx + ((cos(Angle)*ArrowHeads[i].Param1-sin(Angle)*ArrowHeads[i].Param2)*ArrowSize);
				Line.Point0.y = cy + ((sin(Angle)*ArrowHeads[i].Param1+cos(Angle)*ArrowHeads[i].Param2)*ArrowSize);
				Line.Point1.x = cx + ((cos(Angle)*ArrowHeads[i].Param3-sin(Angle)*ArrowHeads[i].Param4)*ArrowSize);
				Line.Point1.y = cy + ((sin(Angle)*ArrowHeads[i].Param3+cos(Angle)*ArrowHeads[i].Param4)*ArrowSize);
//				drwAddEntity_Direct(pDrawing, BlockObjhandle, pHeader, &Line);
			}
			else if(strcmp(ArrowHeads[i].Command, "SOLID")==0)
			{
//				pHeader->EntityType = ENT_SOLID;
				Solid.Point0.x = cx + ((cos(Angle)*ArrowHeads[i].Param1-sin(Angle)*ArrowHeads[i].Param2)*ArrowSize);
				Solid.Point0.y = cy + ((sin(Angle)*ArrowHeads[i].Param1+cos(Angle)*ArrowHeads[i].Param2)*ArrowSize);
				Solid.Point1.x = cx + ((cos(Angle)*ArrowHeads[i].Param3-sin(Angle)*ArrowHeads[i].Param4)*ArrowSize);
				Solid.Point1.y = cy + ((sin(Angle)*ArrowHeads[i].Param3+cos(Angle)*ArrowHeads[i].Param4)*ArrowSize);
				Solid.Point2.x = cx + ((cos(Angle)*ArrowHeads[i].Param5-sin(Angle)*ArrowHeads[i].Param6)*ArrowSize);
				Solid.Point2.y = cy + ((sin(Angle)*ArrowHeads[i].Param5+cos(Angle)*ArrowHeads[i].Param6)*ArrowSize);
				Solid.Point3.x = cx + ((cos(Angle)*ArrowHeads[i].Param7-sin(Angle)*ArrowHeads[i].Param8)*ArrowSize);
				Solid.Point3.y = cy + ((sin(Angle)*ArrowHeads[i].Param7+cos(Angle)*ArrowHeads[i].Param8)*ArrowSize);
//				drwAddEntity_Direct(pDrawing, BlockObjhandle, pHeader, &Solid);
			}
//		}
	}

	return TRUE;
}


/*-------------------------------------------------------------------*
 |  DimLinear                                                        |
 |  Inputs:                                                          |
 |      PDRAWING pDrawing = pointer to the current DRAWING structure |
 |      OBJHANDLE BlockObjhandle = handle of block that entity must  |
 |                        be added in it. (NULL = Entity Section)    |
 |      PENTITYHEADER pDimHeader = pointer to dim data header        |
 |      PENTDIMENSION pDimension = pointer to dim data structure     |
 |      PDIMSTYLE pDimStyle = pointer of dim-style structure         |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CDimension::DimLinear(HDC hdc,VIEW View, double x, double y, double xScale, double yScale, double Rotation,COLORREF	rgbcolor )
{
	BOOL			result;
	double			TextWidth;
	double			a, a1, a2, a3;
	double			sina1, cosa1;
	double			sina2, cosa2;
	REALPOINT		A1, A2, A3;
	REALPOINT		B1, B2, B3;
	REALPOINT		C1, C2, C3;

	double			x1 = m_DimBase.DefPoint3.x;			// x position of start point
	double			y1 = m_DimBase.DefPoint3.y;			// y position of start point
	double			x2 = m_DimBase.DefPoint4.x;			// x position of end point
	double			y2 = m_DimBase.DefPoint4.y;			// y position of end point
	double			x3 = m_DimBase.DimLineDefPoint.x;		// x position of dimension line
	double			y3 = m_DimBase.DimLineDefPoint.y;		// y position of dimension line
	double			angle = m_DimBase.DimRotationAngle;	// dim-line's rotation angle
	CString			text = LPCTSTR(m_DimBase.DimText);				// dim-line's text (dafault is NULL)

	ENTITYHEADER	EntityHeader;
	ENTPOINT		Point;
	ENTTEXT		Text;
	CMyText MyText;

//	memcpy(&EntityHeader, pDimHeader, sizeof(ENTITYHEADER));
	// Writting dimension data to the drawing  ---------------------
	result = TRUE;

	a = tan( angle*PI/180 );
	if(a!=0)
	{
		A1.x = (y1 - y3 + x1/a + a*x3) / (a + 1/a);
		A1.y = a * (A1.x - x3) + y3;
		B1.x = (y2 - y3 + x2/a + a*x3) / (a + 1/a);
		B1.y = a * (B1.x - x3) + y3;

		a1 = (A1.y - y1) / (A1.x - x1);
		sina1 = (A1.x>x1 ? 1 : -1) * sin( atan(a1) );
		cosa1 = (A1.x>x1 ? 1 : -1) * cos( atan(a1) );
		A2.x = A1.x + cosa1*m_DimStyle.dimexe;
		A2.y = A1.y + sina1*m_DimStyle.dimexe;
		A3.x = x1 + cosa1*m_DimStyle.dimexo;
		A3.y = y1 + sina1*m_DimStyle.dimexo;

		a2 = (B1.y - y2) / (B1.x - x2);
		sina2 = (B1.x>x2 ? 1 : -1) * sin( atan(a2) );
		cosa2 = (B1.x>x2 ? 1 : -1) * cos( atan(a2) );
		B2.x = B1.x + cosa2*m_DimStyle.dimexe;
		B2.y = B1.y + sina2*m_DimStyle.dimexe;
		B3.x = x2 + cosa2*m_DimStyle.dimexo;
		B3.y = y2 + sina2*m_DimStyle.dimexo;
	}
	else
	{
		A1.x = x1;
		A1.y = y3;
		B1.x = x2;
		B1.y = y3;

		A2.x = A1.x;
		A2.y = A1.y + _copysign(m_DimStyle.dimexe, A1.y-y1);
		A3.x = x1;
		A3.y = y1 + _copysign(m_DimStyle.dimexo, A1.y-y1);

		B2.x = B1.x;
		B2.y = B1.y + _copysign(m_DimStyle.dimexe, B1.y-y2);
		B3.x = x2;
		B3.y = y2 + _copysign(m_DimStyle.dimexo, B1.y-y2);
	}

	C1.x = (A1.x + B1.x) / 2;
	C1.y = (A1.y + B1.y) / 2;

	// Begin & End Points ----
	CLine Line;
	EntityHeader.EntityType = ENT_POINT;
	Point.Point0.x = x1; Point.Point0.y = y1;
//	drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Point);
	Point.Point0.x = x2; Point.Point0.y = y2;
//	drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Point);

	// Dimension Line ----
	EntityHeader.Color =m_DimStyle.dimclrd;

	switch(m_DimStyle.dimtad)
	{
	case 0: // Centered
		// At this time the program cannot calculate the exact width of the text
		TextWidth = (text.GetLength() * m_DimStyle.dimtxt * 0.3) + m_DimStyle.dimgap*2;
		C2.x = C1.x + _copysign( cos(angle*PI/180), A1.x-B1.x)*TextWidth;
		C2.y = C1.y + _copysign( sin(angle*PI/180), A1.x-B1.x)*TextWidth;
		C3.x = C1.x + _copysign( cos(angle*PI/180), B1.x-A1.x)*TextWidth;
		C3.y = C1.y + _copysign( sin(angle*PI/180), B1.x-A1.x)*TextWidth;

		Line.SetOriginPoint(A1.x,A1.y,0);
		Line.SetEndPoint(C2.x,C2.y,0);
		Line.PlotEntity(&View,hdc,rgbcolor,1,x,y, xScale, yScale, Rotation);
//		Line.Point0.x = C3.x; Line.Point0.y = C3.y;
//		Line.Point1.x = B1.x; Line.Point1.y = B1.y;
		Line.SetOriginPoint(C3.x,C3.y,0);
		Line.SetEndPoint(B1.x,B1.y,0);
		Line.PlotEntity(&View,hdc,rgbcolor,1,x,y, xScale, yScale, Rotation);
//		drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Line);

		// Text
		EntityHeader.Color = m_DimStyle.dimclrt;

		EntityHeader.EntityType = ENT_TEXT;
		Text.Point0.x = C1.x; Text.Point0.y = C1.y;
		Text.TextData.SecondAlignmentPoint.x = C1.x; Text.TextData.SecondAlignmentPoint.y = C1.y;
		Text.TextData.Height = m_DimStyle.dimtxt;
		Text.TextData.RotationAngle = angle;
		Text.TextData.Justification = TJ_MIDDLE;
		Text.TextData.WidthFactor = 0;
		Text.TextData.TextStyleObjhandle = m_DimStyle.dimtxstyObjhandle;
		_tcscpy(Text.strText, m_DimBase.DimText);
//		drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Text);
		break;
	case 1: // Above
		Line.SetOriginPoint(A1.x,A1.y,0);
		Line.SetEndPoint(B1.x,B1.y,0);
		Line.SetColor(m_DimStyle.dimclrt);
		Line.PlotEntity(&View,hdc,rgbcolor,1,x,y, xScale, yScale, Rotation);
//		EntityHeader.EntityType = ENT_LINE;
//		Line.Point0.x = A1.x; Line.Point0.y = A1.y;
//		Line.Point1.x = B1.x; Line.Point1.y = B1.y;
//		drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Line);
		// Text
		EntityHeader.Color = m_DimStyle.dimclrt;

		EntityHeader.EntityType = ENT_TEXT;
		Text.Point0.x = C1.x + cos((angle+90)*PI/180)*(m_DimStyle.dimgap+m_DimStyle.dimtxt/2);
		Text.Point0.y = C1.y + sin((angle+90)*PI/180)*(m_DimStyle.dimgap+m_DimStyle.dimtxt/2);
		Text.TextData.SecondAlignmentPoint.x = Text.Point0.x;
		Text.TextData.SecondAlignmentPoint.y = Text.Point0.y;
		Text.TextData.Height = m_DimStyle.dimtxt;
		Text.TextData.RotationAngle = angle;
		Text.TextData.Justification = TJ_MIDDLE;
		Text.TextData.WidthFactor = 0;
		Text.TextData.TextStyleObjhandle = m_DimStyle.dimtxstyObjhandle;
		_tcscpy(Text.strText, m_DimBase.DimText);
		MyText.ConvertDxf2MyStyle(&Text,NULL);
		MyText.PlotEntity(&View,hdc,rgbcolor,1,x,y,xScale,yScale,Rotation);
//		drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Text);
		break;
	}

	// Arrow Heads ----
	EntityHeader.Color = m_DimStyle.dimclrd;

	a3 = (B1.y - A1.y) / (B1.x - A1.x);

	if(B1.x>A1.x)
	{
		// 1st Arrow Head
		result &= dimDrawArrowHead(A1.x, A1.y, PI+atan(a3), m_DimStyle.dimasz, (LPCTSTR)m_DimStyle.dimblk1, 1 );
		// 2nd Arrow Head
		result &= dimDrawArrowHead( B1.x, B1.y, atan(a3), m_DimStyle.dimasz, (LPCTSTR)m_DimStyle.dimblk2, 2 );
	}
	else if(B1.x<A1.x)
	{
		// 1st Arrow Head
		result &= dimDrawArrowHead(A1.x, A1.y, atan(a3), m_DimStyle.dimasz, (LPCTSTR)m_DimStyle.dimblk1, 1 );
		// 2nd Arrow Head
		result &= dimDrawArrowHead(B1.x, B1.y, PI+atan(a3), m_DimStyle.dimasz,(LPCTSTR) m_DimStyle.dimblk2, 2 );
	}
	else // (B1.x==A1.x)
	{
		// 1st Arrow Head
		result &= dimDrawArrowHead(A1.x, A1.y, (B1.y>A1.y?0:1)*PI+atan(a3), m_DimStyle.dimasz, (LPCTSTR)m_DimStyle.dimblk1, 1 );
		// 2nd Arrow Head
		result &= dimDrawArrowHead( B1.x, B1.y, (B1.y>A1.y?1:0)*PI+atan(a3), m_DimStyle.dimasz, (LPCTSTR)m_DimStyle.dimblk2, 2 );
	}

	// Extension Lines ----
	EntityHeader.Color =m_DimStyle.dimclre;
	// 1st Extension Line
//	EntityHeader.EntityType = ENT_LINE;
//	Line.Point0.x = A2.x; Line.Point0.y = A2.y;
//	Line.Point1.x = A3.x; Line.Point1.y = A3.y;
	Line.SetOriginPoint(A2.x,A2.y,0);
	Line.SetEndPoint(A2.x,A3.y,0);
	Line.PlotEntity(&View,hdc,rgbcolor,1,Line.GetOriginPoint().x,Line.GetOriginPoint().y, xScale, yScale, Rotation);
//	drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Line);

	// 2nd Extension Line
	Line.SetOriginPoint(B2.x,B2.y,0);
	Line.SetEndPoint(B2.x,B3.y,0);
	Line.PlotEntity(&View,hdc,rgbcolor,1,Line.GetOriginPoint().x,Line.GetOriginPoint().y, xScale, yScale, Rotation);

//	EntityHeader.EntityType = ENT_LINE;
//	Line.Point0.x = B2.x; Line.Point0.y = B2.y;
//	Line.Point1.x = B3.x; Line.Point1.y = B3.y;
//	drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Line);

	return result;
}


// Units to pixel conversions
/*
#define	U2PX(units)	View.WindowLeft + (int)((-View.ViewLeft + x+units*xScale) * View.PPU * View.ZoomLevel)
#define	U2PY(units)	View.WindowBottom - (int)((-View.ViewBottom + y+units*yScale) * View.PPU * View.ZoomLevel)
#define	U2PXROT(xUnits,yUnits)	View.WindowLeft + (int)((-View.ViewLeft + x+(xUnits*xScale*cos(Rotation*PI/180)-yUnits*yScale*sin(Rotation*PI/180))*1) * View.PPU View.ZoomLevel)
#define	U2PYROT(xUnits,yUnits)	View.WindowBottom - (int)((-View.ViewBottom + y+(xUnits*xScale*sin(Rotation*PI/180)+yUnits*yScale*cos(Rotation*PI/180))*1) * View.PPU View.ZoomLevel)
#define PI	3.1415926535
*/

/*-------------------------------------------------------------------*
 |  isDimInViewableArea                                              |
 |  Inputs:                                                          |
 |      PVIEW pView = pointer to the current Drawing View structure  |
 |      RECT *pDimRect = pointer to dimension boundary rectangle     |
 |  Output:                                                          |
 |      TRUE if text can be shown in viewable area                   |
 *-------------------------------------------------------------------*/
//BOOL CDimension::isInViewableArea(VIEW * pView)
//{
//	return TRUE;
//}

void CDimension::AddEntity(CDraw * pDraw)
{
//	((CPolyLine*)m_pExtEntity)->AddVertex(pDraw);
}

CDraw * CDimension::FindText()
{
	CDraw * pDraw = NULL;
/*	pDraw = ((CPolyLine*)m_pExtEntity)->GetAt(0);
	while(pDraw)
	{
		if((pDraw->GetShapeType() == ENT_TEXT) || (pDraw->GetShapeType() == ENT_MTEXT))
		{
			m_MyText = (CMyMText*)pDraw;
			return pDraw;
		}
		pDraw = pDraw->m_pNext;
	}
*/	return pDraw;
}

void CDimension::AddText()
{
	return;

	double			TextWidth;
	double			a, a1, a2;
	double			sina1, cosa1;
	double			sina2, cosa2;
	REALPOINT		A1, A2, A3;
	REALPOINT		B1, B2, B3;
	REALPOINT		C1, C2, C3;

	double			x1 = m_DimBase.DefPoint3.x;			// x position of start point
	double			y1 = m_DimBase.DefPoint3.y;			// y position of start point
	double			x2 = m_DimBase.DefPoint4.x;			// x position of end point
	double			y2 = m_DimBase.DefPoint4.y;			// y position of end point
	double			x3 = m_DimBase.DimLineDefPoint.x;		// x position of dimension line
	double			y3 = m_DimBase.DimLineDefPoint.y;		// y position of dimension line
//	double			angle = m_DimBase.DimRotationAngle;	// dim-line's rotation angle
	double			angle = m_MyText->m_TextStruct.TextData.RotationAngle;
//	memcpy(text,m_DimBase.DimText,sizeof(m_DimBase.DimText));				// dim-line's text (dafault is NULL)
//	strcpy_s(m_MyText->m_TextStruct.strText, m_DimBase.DimText);

//	ENTITYHEADER	EntityHeader;

//	memcpy(&EntityHeader, pDimHeader, sizeof(ENTITYHEADER));
	// Writting dimension data to the drawing  ---------------------

	a = tan( angle*PI/180 );
	if(a!=0)
	{
		A1.x = (y1 - y3 + x1/a + a*x3) / (a + 1/a);
		A1.y = a * (A1.x - x3) + y3;
		B1.x = (y2 - y3 + x2/a + a*x3) / (a + 1/a);
		B1.y = a * (B1.x - x3) + y3;

		a1 = (A1.y - y1) / (A1.x - x1);
		sina1 = (A1.x>x1 ? 1 : -1) * sin( atan(a1) );
		cosa1 = (A1.x>x1 ? 1 : -1) * cos( atan(a1) );
		A2.x = A1.x + cosa1*m_DimStyle.dimexe;
		A2.y = A1.y + sina1*m_DimStyle.dimexe;
		A3.x = x1 + cosa1*m_DimStyle.dimexo;
		A3.y = y1 + sina1*m_DimStyle.dimexo;

		a2 = (B1.y - y2) / (B1.x - x2);
		sina2 = (B1.x>x2 ? 1 : -1) * sin( atan(a2) );
		cosa2 = (B1.x>x2 ? 1 : -1) * cos( atan(a2) );
		B2.x = B1.x + cosa2*m_DimStyle.dimexe;
		B2.y = B1.y + sina2*m_DimStyle.dimexe;
		B3.x = x2 + cosa2*m_DimStyle.dimexo;
		B3.y = y2 + sina2*m_DimStyle.dimexo;
	}
	else
	{
		A1.x = x1;
		A1.y = y3;
		B1.x = x2;
		B1.y = y3;

		A2.x = A1.x;
		A2.y = A1.y + _copysign(m_DimStyle.dimexe, A1.y-y1);
		A3.x = x1;
		A3.y = y1 + _copysign(m_DimStyle.dimexo, A1.y-y1);

		B2.x = B1.x;
		B2.y = B1.y + _copysign(m_DimStyle.dimexe, B1.y-y2);
		B3.x = x2;
		B3.y = y2 + _copysign(m_DimStyle.dimexo, B1.y-y2);
	}

	C1.x = (A1.x + B1.x) / 2;
	C1.y = (A1.y + B1.y) / 2;



	switch(m_DimStyle.dimtad)
	{
	case 0: // Centered
		// At this time the program cannot calculate the exact width of the text
		TextWidth = (_tcslen(m_MyText->m_TextStruct.strText) * m_DimStyle.dimtxt * 0.3) + m_DimStyle.dimgap*2;
		C2.x = C1.x + _copysign( cos(angle*PI/180), A1.x-B1.x)*TextWidth;
		C2.y = C1.y + _copysign( sin(angle*PI/180), A1.x-B1.x)*TextWidth;
		C3.x = C1.x + _copysign( cos(angle*PI/180), B1.x-A1.x)*TextWidth;
		C3.y = C1.y + _copysign( sin(angle*PI/180), B1.x-A1.x)*TextWidth;

//		Line.SetOriginPoint(A1.x,A1.y,0);
//		Line.SetEndPoint(C2.x,C2.y,0);
//		Line.Show(hdc,View,x,y, xScale, yScale, Rotation,	rgbcolor );
//		Line.Point0.x = C3.x; Line.Point0.y = C3.y;
//		Line.Point1.x = B1.x; Line.Point1.y = B1.y;
//		Line.SetOriginPoint(C3.x,C3.y,0);
//		Line.SetEndPoint(B1.x,B1.y,0);
//		Line.Show(hdc,View,x,y, xScale, yScale, Rotation,	rgbcolor );
//		drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Line);

		// Text
//		EntityHeader.Color = m_DimStyle.dimclrt;

		m_MyText->m_TextStruct.Point0.x = C1.x; 
		m_MyText->m_TextStruct.Point0.y = C1.y;
		m_MyText->m_TextStruct.TextData.SecondAlignmentPoint.x = C1.x;
		m_MyText->m_TextStruct.TextData.SecondAlignmentPoint.y = C1.y;
		m_MyText->m_TextStruct.TextData.Height = m_DimStyle.dimtxt;
		m_MyText->m_TextStruct.TextData.RotationAngle = angle;
		m_MyText->m_TextStruct.TextData.Justification = TJ_MIDDLE;
		m_MyText->m_TextStruct.TextData.WidthFactor = 0;
		m_MyText->m_TextStruct.TextData.TextStyleObjhandle = m_DimStyle.dimtxstyObjhandle;
//		strcpy_s(Text.strText, m_DimBase.DimText);
//		drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Text);
		break;
	case 1: // Above
//		Line.SetOriginPoint(A1.x,A1.y,0);
//		Line.SetEndPoint(B1.x,B1.y,0);
//		Line.SetColor(m_DimStyle.dimclrt);
//		Line.Show(hdc,View,x,y, xScale, yScale, Rotation,	rgbcolor );
//		EntityHeader.EntityType = ENT_LINE;
//		Line.Point0.x = A1.x; Line.Point0.y = A1.y;
//		Line.Point1.x = B1.x; Line.Point1.y = B1.y;
//		drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Line);
		// Text
//		EntityHeader.Color = m_DimStyle.dimclrt;

		m_MyText->m_TextStruct.Point0.x = C1.x + cos((angle+90)*PI/180)*(m_DimStyle.dimgap+m_DimStyle.dimtxt/2);
		m_MyText->m_TextStruct.Point0.y = C1.y + sin((angle+90)*PI/180)*(m_DimStyle.dimgap+m_DimStyle.dimtxt/2);
		m_MyText->m_TextStruct.TextData.SecondAlignmentPoint.x = m_MyText->m_TextStruct.Point0.x;
		m_MyText->m_TextStruct.TextData.SecondAlignmentPoint.y = m_MyText->m_TextStruct.Point0.y;
		m_MyText->m_TextStruct.TextData.Height = m_DimStyle.dimtxt;
//		m_MyText->m_TextStruct.TextData.RotationAngle = angle;
		m_MyText->m_TextStruct.TextData.Justification = TJ_MIDDLE;
		m_MyText->m_TextStruct.TextData.WidthFactor = 0;
		m_MyText->m_TextStruct.TextData.TextStyleObjhandle = m_DimStyle.dimtxstyObjhandle;
//		MyText.ConvertDxf2MyStyle(&Text,NULL);
//		MyText.Show(hdc,View,x,y,xScale,yScale,Rotation,rgbcolor);
//		drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Text);
		break;
	}
}

void CDimension::SetText(LPCTSTR txt)
{
	if(txt != NULL)
		m_MyText->SetText(NULL,NULL);
}


/*
void CDimension::Show(HDC hdc,VIEW View, double x, double y, double xScale, double yScale, double Rotation,COLORREF	rgbcolor)
{
	int size = m_ArrExtLine.GetSize();
	CDraw * pDraw;
	rgbcolor = CadColor[GetColor()];
	for(int i = 0; i < size; i++)
	{
		pDraw = (CDraw*)m_ArrExtLine.GetAt(i);
		rgbcolor = CadColor[pDraw->GetColor()];
		switch(pDraw->GetShapeType())
		{
			case MY_LINE:
				((CLine*)pDraw)->Show(hdc,View,x,y,xScale,yScale,Rotation,rgbcolor);break;
		}
	}
	if(strlen(m_MyText->m_TextStruct.strText) > 0)
	{
		m_MyText->Show(hdc,View,x,y,xScale,yScale,Rotation,rgbcolor);
	}
}
*/

void CDimension::SetRect()
{
/*
	ASSERT(m_pEnt);
	m_pEnt->SetRect();
	memcpy(m_pRect,m_pEnt->GetRect(),sizeof(REALRECT));
*/
	m_pRect->bottom = m_pRect->left = DBL_MAX;
	m_pRect->right = m_pRect->top = -DBL_MAX;
	CDraw * pDraw;
	pDraw = m_pEnt->GetHead()->GetAt(0);
	while(pDraw)
	{
		if(pDraw->GetShapeType() != ENT_POINT)
		{
			pDraw->SetRect();
			m_pRect->top = __max(m_pRect->top, pDraw->GetRect()->top);
			m_pRect->left = __min(m_pRect->left, pDraw->GetRect()->left);
			m_pRect->bottom = __min(m_pRect->bottom, pDraw->GetRect()->bottom);
			m_pRect->right = __max(m_pRect->right, pDraw->GetRect()->right);
		}
		pDraw = pDraw->m_pNext;
	}
/*
	m_pRect->left = __min(m_DimBase.DefPoint3.x,m_DimBase.DefPoint4.x);
	m_pRect->left = __min(m_pRect->left,m_DimBase.DimLineDefPoint.x);

	m_pRect->right = __max(m_DimBase.DefPoint3.x,m_DimBase.DefPoint4.x);
	m_pRect->right = __max(m_pRect->right,m_DimBase.DimLineDefPoint.x);

	m_pRect->bottom = __min(m_DimBase.DefPoint3.y,m_DimBase.DefPoint4.y);
	m_pRect->bottom = __min(m_pRect->bottom,m_DimBase.DimLineDefPoint.y);

	m_pRect->top = __max(m_DimBase.DefPoint3.y,m_DimBase.DefPoint4.y);
	m_pRect->top = __max(m_pRect->top,m_DimBase.DimLineDefPoint.y);
*/
}

void CDimension::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	pEle = m_pEnt->GetHead()->GetAt(0);
	while(pEle)
	{
		pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth);
		pEle = pEle->m_pNext;
	}

}

void CDimension::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);
  glDrawBuffer(GL_FRONT);

  glPushAttrib(GL_ALL_ATTRIB_BITS);
	glDisable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_LOGIC_OP);

	if((GetNoGenList() == 0) || (m_bDirty == true))
	{
		if(s_bInListCompile) return;
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else
		DefineDisplay();


	glFlush();

	// restore all the drawing modes
	glPopAttrib();
	glDrawBuffer(GL_BACK);
	glDisable(GL_COLOR_LOGIC_OP);

	wglMakeCurrent(oldhDC, oldhglRC);

}

CDPoint CDimension::GetTextPoint()
{
	return m_MyText->GetOriginPoint();
}

double CDimension::GetTextHeight()
{
	return m_DimStyle.dimtxt;
//	return m_MyText->GetHeight();
}

void CDimension::Displaytext(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	int nn = -1;
	CDPoint pt1,pt2;
	int size = GetTextLength();
	char cWrite;
	CString str = m_MyText->m_TextStruct.strText;
	CDPoint ptBase = GetTextPoint();
	double ang = GetTextAngle();
	double ht = GetTextHeight();
	const int width = 4;

	glPushMatrix();
		glTranslated(cx+x,cy+y,0);
		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		glScaled(xScale,yScale,1.0f);
		glTranslated(-cx,-cy,0);

	for(int j = 0; j < size; j++)
	{
		cWrite = (char)str[j];
		for (int n=0; n<g_nFont; n++)
		{
			if (g_pFont[n].m_cCode == cWrite)
				nn = n;
		}

		// Draw Font
		if (nn > -1)
		{
			for (int i=0; i<g_pFont[nn].m_nLine; i++)
			{
				pt1 = CDPoint(g_pFont[nn].m_arrX[i*2+0]*width/12,g_pFont[nn].m_arrY[i*2+0]*ht/10);
				pt1.x = pt1.x + (width * j);
				pt1 += ptBase;
				pt1 = ptBase.Rotate(pt1,ang);

				pt2 = CDPoint(g_pFont[nn].m_arrX[i*2+1]*width/12,g_pFont[nn].m_arrY[i*2+1]*ht/10);
				pt2.x = pt2.x + (width * j);
				pt2 += ptBase;
				pt2 = ptBase.Rotate(pt2,ang);

				glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
					glVertex3d(pt1.x,pt1.y,pt1.z);
					glVertex3d(pt2.x,pt2.y,pt2.z);
				glEnd();

			}
			nn = -1;
		}
	}
	glPopMatrix();
	glDisable(GL_LINE_STIPPLE);
}

BOOL CDimension::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	// m_DimBase coordinates are not populated in MyCAM2; visual geometry lives in m_pEnt.
	// Export sub-entities directly so dimensions appear immediately in AutoCAD.
	if(m_pEnt == NULL) return TRUE;
	CDraw * pEle = m_pEnt->GetHead()->GetAt(0);
	while(pEle)
	{
		int st = pEle->GetShapeType();
		if(st != ENT_POINT && st != ENT_INSERT)
			pEle->dxfSaveLine(pFile, NULL);
		pEle = pEle->m_pNext;
	}
	if(m_MyText != NULL)
		m_MyText->dxfSaveLine(pFile, NULL);
	return TRUE;
}

BOOL CDimension::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
	if(m_pEnt == NULL) return TRUE;
	CDraw* pEle = m_pEnt->GetHead()->GetAt(0);
	while(pEle)
	{
		int st = pEle->GetShapeType();
		if(st != ENT_POINT && st != ENT_INSERT)
			pEle->dxfSaveLineAC1014(pFile, NULL);
		pEle = pEle->m_pNext;
	}
	if(m_MyText != NULL)
		m_MyText->dxfSaveLineAC1014(pFile, NULL);
	return TRUE;
}

void CDimension::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
		if(GetNoGenList() == 0)
		{
			if(s_bInListCompile) return;
			SetNoGenList(glGenLists(2));
	    m_bDirty = true;
		}
		if(m_bDirty == true)
		{
			CDraw * pEle;
			BeginList(GetNoGenList(),GL_COMPILE);
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
			pEle = m_pEnt->GetHead()->GetAt(0);
			while(pEle)
			{
				if(pEle->GetShapeType() != ENT_POINT)
				{
					if(pEle->GetShapeType() == ENT_INSERT)
					{
						if(((CInsert*)pEle)->GetBlock() == NULL)
						{
							((CInsert*)pEle)->SetBlockPost();
						}
						CDPoint ptMove = ((CInsert*)pEle)->GetMovePoint();
						CDPoint ptScale = ((CInsert*)pEle)->GetScaleXYZ();
						CDPoint ptBase =  ((CInsert*)pEle)->GetBasePoint();
						double ang = ((CInsert*)pEle)->GetRotateAngle();

						SGLMatrix44 * pMat;
						pMat = new SGLMatrix44();
						pMat->identity();
						pMat->accumTranslate(ptMove.x,ptMove.y,0);
						pMat->accumRotateZ(ang);
						pMat->accumScale(ptScale.x,ptScale.y,1.0f);
						pMat->accumTranslate(-ptBase.x,-ptBase.y,0);
						g_Matrix_arr->Add(pMat);

						pEle->DisplaySub(pView,pEle->GetColorRGB(),0,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(ang+Rotation),(ptBase.x+cx),(ptBase.y+cy));

						RemoveMatrix(1);
					}
					else
						pEle->DisplaySub(pView,pEle->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
				}
				pEle = pEle->m_pNext;
			}
		EndList();

		BeginList(GetNoGenList()+1,GL_COMPILE);
			rgbcolor = CadColor[g_Color_Select()];
			pEle = m_pEnt->GetHead()->GetAt(0);
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
			while(pEle)
			{
				if(pEle->GetShapeTypeBits() != MY_POINT)
					pEle->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
				pEle = pEle->m_pNext;
			}
		EndList();
		m_bDirty = false;
	}
	if(GetSelected() == FALSE)
		glCallList(GetNoGenList());
	else
		glCallList(GetNoGenList()+1);
}

void CDimension::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	CDraw * pEle;
	pEle = m_pEnt->GetHead()->GetAt(0);
	while(pEle)
	{
		if(pEle->GetShapeType() != ENT_POINT)
		{
			if(pEle->GetShapeType() == ENT_INSERT)
			{
				CDPoint ptMove = ((CInsert*)pEle)->GetMovePoint();
				CDPoint ptScale = ((CInsert*)pEle)->GetScaleXYZ();
				CDPoint ptBase =  ((CInsert*)pEle)->GetBasePoint();
				double ang = ((CInsert*)pEle)->GetRotateAngle();

				SGLMatrix44 * pMat;
				pMat = new SGLMatrix44();
				pMat->identity();
				pMat->accumTranslate(ptMove.x,ptMove.y,0);
				pMat->accumRotateZ(ang);
				pMat->accumScale(ptScale.x,ptScale.y,1.0f);
				pMat->accumTranslate(-ptBase.x,-ptBase.y,0);
				g_Matrix_arr->Add(pMat);

				pEle->DisplaySub(pView,pEle->GetColorRGB(),0,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(ang+Rotation),(ptBase.x+cx),(ptBase.y+cy));

				RemoveMatrix(1);
			}
			else
				pEle->DisplaySub(pView,rgbcolor,0,x,y,xScale,yScale,Rotation,cx,cy);
		}
		pEle = pEle->m_pNext;
	}
}

void CDimension::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	memcpy(&m_BlockHeader,&((CDimension*)pDraw)->m_BlockHeader,sizeof(BLOCKHEADER));
	memcpy(&m_DimBase,&((CDimension*)pDraw)->m_DimBase,sizeof(ENTDIMENSION));
	memcpy(&m_DimStyle,&((CDimension*)pDraw)->m_DimStyle,sizeof(DIMSTYLE));
	SetOriginPoint(pDraw->GetOriginPoint());
//	m_pEnt = ((CDimension*)pDraw)->m_pEnt;

	DWORD hdl;
	hdl = g_pDArray->GetBlockLastHandle();
	hdl++;
	m_BlockHeader.Objhandle = hdl;
	SetBaseProperty(hdl,GetTextAngle());

	m_pEnt = new CDrawLinkProperty(&m_BlockHeader);
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = g_pDArray->GetLayerHandle(1);
	pLt = g_pDArray->GetLineTypeHandle(1);
	m_pEnt->SetProperty(pLt,pLa,NULL);
	CDraw * pNew;
	CDraw * pEle = ((CDimension*)pDraw)->m_pEnt->GetHead()->GetAt(0);
	while(pEle)
	{
		pNew = pEle->CreateEle();
		m_pEnt->GetHead()->Add(pNew);
		pEle = pEle->m_pNext;
	}
	g_pDArray->AddBlock(m_pEnt);
	memcpy(m_pRect,pDraw->GetRect(),sizeof(REALRECT));
}
void CDimension::Rotate(CDPoint ptCen,double ang)
{
	CDPoint pt;
	pt.x = m_DimBase.DefPoint3.x;
	pt.y = m_DimBase.DefPoint3.y;
	pt.z = m_DimBase.DefPoint3.z;
	pt = pt.Rotate(ptCen,ang);
	m_DimBase.DefPoint3.x = pt.x;
	m_DimBase.DefPoint3.y = pt.y;
	m_DimBase.DefPoint3.z = pt.z;

	pt.x = m_DimBase.DefPoint4.x;
	pt.y = m_DimBase.DefPoint4.y;
	pt.z = m_DimBase.DefPoint4.z;
	pt = pt.Rotate(ptCen,ang);
	m_DimBase.DefPoint4.x = pt.x;
	m_DimBase.DefPoint4.y = pt.y;
	m_DimBase.DefPoint4.z = pt.z;

	pt.x = m_DimBase.DimLineDefPoint.x;
	pt.y = m_DimBase.DimLineDefPoint.y;
	pt.z = m_DimBase.DimLineDefPoint.z;
	pt = pt.Rotate(ptCen,ang);
	m_DimBase.DimLineDefPoint.x = pt.x;
	m_DimBase.DimLineDefPoint.y = pt.y;
	m_DimBase.DimLineDefPoint.z = pt.z;
	GetData()->Rotate(ptCen,ang);
}

void CDimension::Move(double x,double y,double z)
{
	m_DimBase.DefPoint3.x += x;
	m_DimBase.DefPoint3.y += y;
	m_DimBase.DefPoint3.z += z;

	m_DimBase.DefPoint4.x += x;
	m_DimBase.DefPoint4.y += y;
	m_DimBase.DefPoint4.z += z;

	m_DimBase.DimLineDefPoint.x += x;
	m_DimBase.DimLineDefPoint.y += y;
	m_DimBase.DimLineDefPoint.z += z;

	GetData()->Move(x,y,z);
//	m_pRect->top += y;
//	m_pRect->bottom += y;
//	m_pRect->left += x;
//	m_pRect->right += x;
//	SetRect();
}

CDraw * CDimension::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CDimension();
	pDraw->Duplicate(this);
	return pDraw;
}

BOOL CDimension::isEachElementyViewable(CDraw * pDraw,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint ptdTL, ptdBR;
	CPoint ptTL, ptBR;
	ptdTL = pDraw->GetPointRectTopLeft();
	ptdTL = ptdTL.Rotate(CDPoint(0,0),Rotation);
	ptdTL = ptdTL.Scale(CDPoint(0,0),xScale,yScale,1);
	ptdTL.x += x;
	ptdTL.y += y;
	ptdBR = pDraw->GetPointRectButtomRight();
	ptdBR = ptdBR.Rotate(CDPoint(0,0),Rotation);
	ptdBR = ptdBR.Scale(CDPoint(0,0),xScale,yScale,1);
	ptdBR.x += x;
	ptdBR.y += y;

	ptTL = ptdTL.Real2Screen(pView);
	ptBR = ptdBR.Real2Screen(pView);

	if((ptBR.y <= pView->WindowTop) || 
		(ptTL.y >= pView->WindowBottom) ||
		(ptBR.x <= pView->WindowLeft) ||
		(ptTL.x >= pView->WindowRight))
		return FALSE;

	return TRUE;
}

void CDimension::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	m_pExtEntity->PlotEntity(pView,hdc,rgbcolor,x,y,xScale,yScale,Rotation,cx,cy);
	CDraw * pEle;
	pEle = m_pEnt->GetHead()->GetAt(0);
	if(pEle == NULL)
		return;
	COLORREF col;
	if(rgbcolor == 0)
		col = 0;
	else
		col = pEle->GetColorRGB();
	while(pEle)
	{
		pEle->PlotEntity(pView,hdc,col,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		pEle = pEle->m_pNext;
	}
}

CDPoint CDimension::GetDefPoint()
{
	CDPoint pt;
	pt.x = m_DimBase.DefPoint3.x;
	pt.y = m_DimBase.DefPoint3.y;
	pt.z = m_DimBase.DefPoint3.z;
	return pt;
}
void CDimension::SetDefPoint(CDPoint & pt3,CDPoint & pt4,CDPoint & ptLine)
{
	m_DimBase.DefPoint3.x		= (float)pt3.x;
	m_DimBase.DefPoint3.y		= (float)pt3.y;
	m_DimBase.DefPoint3.z		= (float)pt3.z;

	m_DimBase.DefPoint4.x		= (float)pt4.x;
	m_DimBase.DefPoint4.y		= (float)pt4.y;
	m_DimBase.DefPoint4.z		= (float)pt4.z;

	m_DimBase.DimLineDefPoint.x		= (float)ptLine.x;
	m_DimBase.DimLineDefPoint.y		= (float)ptLine.y;
	m_DimBase.DimLineDefPoint.z		= (float)ptLine.z;
}

void CDimension::SetBaseProperty(DWORD Obhandle,double ang,bool bRad)
{
	m_DimBase.BlockheaderObjhandle = Obhandle;
	m_BlockHeader.Objhandle = Obhandle;
	if(bRad == true)
		m_DimBase.DimRotationAngle = ang * PI_DEG;
	else
		m_DimBase.DimRotationAngle = ang;
	wsprintf(m_BlockHeader.Name, _T("_D%d"),Obhandle);
}
/*
void CDimension::SetDXFData(CDrawing * pDrawing,LPVOID pEntityData)
{
	DIMSTYLE DimStyle;
	m_DimBase.DefPoint3		= ((PENTDIMENSION)pEntityData)->DefPoint3;
	m_DimBase.DefPoint4		= ((PENTDIMENSION)pEntityData)->DefPoint4;
	m_DimBase.DimRotationAngle = ((PENTDIMENSION)pEntityData)->DimRotationAngle;
	m_DimBase.DimLineDefPoint		= ((PENTDIMENSION)pEntityData)->DimLineDefPoint;
	memcpy(m_DimBase.DimText, ((PENTDIMENSION)pEntityData)->DimText,sizeof(((PENTDIMENSION)pEntityData)->DimText));
//			strcpy_s(((CDimension*)pDraw)->m_DimBase.DimText, ((PENTDIMENSION)pEntityData)->DimText);
	m_DimBase.BlockheaderObjhandle = ((PENTDIMENSION)pEntityData)->BlockheaderObjhandle;
	m_DimStyle.Objhandle =  ((PENTDIMENSION)pEntityData)->DimStyleObjhandle;
	if(m_DimStyle.Objhandle>0)
	{
		DimStyle = m_DimStyle;
		if(pDrawing->FindTableType(TAB_DIMSTYLE, FIND_BYHANDLE, &DimStyle)>0)
			m_DimStyle = DimStyle;
		else
		{
			// DimStyle is unavailable
			// Set to default dim style
		}
	}
	else
	{
		// Set to default dim style
	}
}
*/
BOOL CDimension::DetectRectIn(CDPoint min,CDPoint max)
{
	int rt;
	rt = g_DetectRectIn(min.x,min.y,max.x,max.y,m_pRect->left,m_pRect->bottom);
	if(rt == 0)
		return rt;
	rt = g_DetectRectIn(min.x,min.y,max.x,max.y,m_pRect->right,m_pRect->top);
	return (BOOL)rt;
}

CDraw * CDimension::FindItemPoint(int snap,VIEW * pView,int gap,CDPoint pt,CDPoint & ptPick,int nMaxGap)
{
	CDraw * pSel = NULL;
	return pSel;
}

double CDimension::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double dDist;
	double lng = -1.;
	CDraw * pEle,* pSel;
	pSel = NULL;
	pEle = m_pEnt->GetHead()->GetAt(0);
	UINT cnt = 0;
	while(pEle)
	{
		dDist = pEle->FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
		if(dDist == 1)
		{
			lng = 1;
			break;
		}
		else if((dDist <= nMaxGap) && (dDist > 0))
		{
			if((dDist > 0) && (dDist < lng))
			{
				lng = dDist;
				pSel = pEle;
			}
		}
		pEle = pEle->m_pNext;
	}
	return lng;
}

CString CDimension::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadString(g_hInstance,IDS_MESSAGE_DIMENSION);
	strinfo.Format(str,GetColorNo(),GetLayer(),GetDefPoint().x,GetDefPoint().y);
	return strinfo;
}

void CDimension::Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo)
{
/*
	CDraw * pEle,*pNew;
	pEle = m_pExtEntity->GetVertex();
	while(pEle)
	{
		pNew = pEle->CreateEle();
		ASSERT(pNew);
		pNew->GetColorNo() = GetColorNo();
		pNew->SetLayer(m_layer;
		pAdd->Add(pNew);
		pUndo->AddUndo(pNew);

		pEle = pEle->m_pNext;
	}
*/
}

void CDimension::UpdateHeight(double ht)
{
	CDraw * pEle;
	double oldht = GetTextHeight();
	oldht = ht / oldht;
	pEle = m_pEnt->GetHead()->GetAt(0);
	while(pEle)
	{
		if(pEle->GetShapeTypeBits() == MY_TEXT)
		{
			pEle->Scale(pEle->GetOriginPoint(),oldht,oldht);
			pEle->SetRect();
		}
		pEle = pEle->m_pNext;
	}
//	pGroup = m_pDArray->FindBlockHandle(hdl);
//	((CMyText*)m_MyText)->SetHeight(ht);
}
