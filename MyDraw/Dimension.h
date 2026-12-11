#pragma once

#include "draw.h"
#include "polyline.h"
#include "mymtext.h"
/* 70
0 = Rotated, horizontal, or vertical; 1 = Aligned;
2 = Angular; 3 = Diameter; 4 = Radius; 
5 = Angular 3 point; 6 = Ordinate;
32 = Indicates that the block reference (group code 2) is referenced by this dimension only.
64 = Ordinate type. This is a bit value (bit 7) used only with integer value 6. 
If set, ordinate is X-type; if not set, ordinate is Y-type. 
128 = This is a bit value (bit 8) added to the other group 70 values 
if the dimension text has been positioned at a user-defined location 
rather than at the default location.
*/
#define DIM_STL_RHV 0
#define DIM_STL_ALG 1
#define DIM_STL_ANG 2
#define DIM_STL_DIA 3
#define DIM_STL_RAD 4
#define DIM_STL_ANG3 5
#define DIM_STL_ORD 6
#define DIM_STL_BLK 32

/*  71
1 = Top left; 2 = Top center; 3 = Top right; 
4 = Middle left; 5 = Middle center; 6 = Middle right;
7 = Bottom left; 8 = Bottom center; 9 = Bottom right
*/
#define DIM_ATT_TL 1
#define DIM_ATT_TC 2
#define DIM_ATT_TR 3
#define DIM_ATT_ML 4
#define DIM_ATT_MC 5
#define DIM_ATT_MR 6
#define DIM_ATT_BL 7
#define DIM_ATT_BC 8
#define DIM_ATT_BR 9
class CMyMText;
class CPolyLine;
class DRAW_EXPORT CDimension : public CDraw
{
public:
	CDimension(void);
	~CDimension(void);

	virtual void Serialize(CArchive& ar);

public:
	DIMSTYLE m_DimStyle;
	ENTDIMENSION m_DimBase;
	BLOCKHEADER m_BlockHeader;
	CMyMText * m_MyText;
	CDrawLinkProperty * m_pEnt;

//	BOOL isInViewableArea(VIEW * pView);
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);
	void Duplicate(CDraw * pDraw);
	CDraw * CreateEle();
	DWORD GetBlockHandle(){return m_BlockHeader.Objhandle;}
	BOOL dimDrawArrowHead(double cx, double cy, double Angle, double ArrowSize, LPCTSTR ArrowHeadName, int BLKNum );
	BOOL DimLinear(HDC hdc,VIEW View, double x, double y, double xScale, double yScale, double Rotation,COLORREF	rgbcolor );
	BLOCKHEADER * GetBlockHeader(){return &m_BlockHeader;}
	void SetDimStyle(unsigned short int DimType70){m_DimBase.DimType70 = DimType70;}
	unsigned short int GetDimStyle(){return m_DimBase.DimType70;}
	unsigned short GetDimAttach(){return m_DimBase.DimAttach71;}
	void SetDimAttach(unsigned short DimAttach71){m_DimBase.DimAttach71 = DimAttach71;}
	void GetRect(REALRECT* pRect);
	void AddText();
	void AddEntity(CDraw * pDraw);
	void SetNoDimEntity(UINT no);
	void SetBlockHeader(BLOCKHEADER * pBlock);
	CDPoint GetDefPoint();
	void SetDefPoint(CDPoint & pt3,CDPoint & pt4,CDPoint & ptLine);
	void SetBaseProperty(DWORD Obhandle,double ang,bool bRad = false);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Displaytext(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	BOOL isEachElementyViewable(CDraw * pDraw,VIEW * pView,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
//	CDPoint GetTextOriginPoint(){return CDPoint(m_DimBase.DimLineDefPoint.x,m_DimBase.DimLineDefPoint.y,0);}
	CDPoint GetTextPoint();//{return m_MyText->GetOriginPoint();}
	double GetSizeArrow(){return m_DimStyle.dimasz;}
	void SetSizeArrow(double size){m_DimStyle.dimasz = size;}
	double GetLengthOffset(){return m_DimStyle.dimexo;}
	void SetLengthOffset(double exo){m_DimStyle.dimexo = exo;}
	double GetTextHeight();//{return m_MyText->GetOriginPoint();}
	double GetTextAngle(){return m_DimBase.DimRotationAngle;}
	double GetLengthExtension(){return m_DimStyle.dimexe;}
	void Move(double x,double y,double z=0);
	void Rotate(CDPoint ptCen,double ang);
//	void SetTextBasePoint(REALPOINT pt){m_MyText->SetBasePoint(pt);}
	CDrawLinkProperty * GetData(){return m_pEnt;}
	void SetBlockData(CDrawLinkProperty * pData){m_pEnt = pData;}
	CDraw * FindText();
	int GetTextLength();
	void SetRect();
	void SetText(LPCTSTR txt);
	BOOL DetectRectIn(CDPoint min,CDPoint max);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	CDraw * FindItemPoint(int snap,VIEW * pView,int gap,CDPoint pt,CDPoint & ptPick,int nMaxGap);
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo);
	UINT GetShapeTypeBits(){return MY_DIM;}
	void UpdateHeight(double ht);
	DECLARE_SERIAL(CDimension)
};

