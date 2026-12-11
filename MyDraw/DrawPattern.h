#pragma once
#include "arc.h"
#include "circle.h"
#include "line.h"
#include "drawlink.h"
#include "draw.h"
class CEllipse;
class CMyRect;
class CMyJangTan;
class CMyJangInt;
class CMyJangLift;
class CPolyLine;
class CSuperGear;
class DRAW_EXPORT CDrawPattern :	public CDraw
{
public:
	CDrawPattern(void);
	virtual ~CDrawPattern(void);
	friend CEllipse;
	friend CMyRect;
	friend CMyJangTan;
	friend CMyJangInt;
	friend CMyJangLift;
	friend CSuperGear;

protected:
	double m_width,m_height,m_ang,m_lngMax;
	CPolyLine * m_pEnt;

	void PrePatternSerialize(CArchive& ar);

public:
	CPolyLine * GetData(){return m_pEnt;}
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	void SetData(CPolyLine * pEle){m_pEnt = pEle;}
	UINT GetShapeTypeBits(){return MY_PATTERN;}
	int GetAt(CDPoint pt);
	CDraw * GetAt(int i);
	BOOL IsPtOn(CDPoint v);
	int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	BOOL DetectRectIn(CDPoint min,CDPoint max);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
	void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo);
	double GetAngle(){return m_ang;}
	void SetAngle(double ang){m_ang = ang;}
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	CDraw * FindItemEnt(int snap,VIEW * pView,int gap,CDPoint pt,CDPoint & ptPick,int nMaxGap);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	BOOL Chain(CCl_Group * pGrp,VIEW * pView,CDPoint ptStart,CDPoint ptSelect);
	BOOL GetPerpendicular(CDPoint v,CDPoint & ip,double & lng);
	double GetLength();
	void MoveRect(double x,double y,double z);
//	CDPoint GetPoint(BOOL start = TRUE);
//	void ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2);
//	virtual CString GetMessageInfo(){return _T("");}


	virtual CDraw * Offset(CDPoint ptBase,double OffDist){return NULL;}
	void Move(double x,double y,double z=0);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Rotate(CDPoint ptCen,double ang);
	void Scale(CDPoint ptbase,double sx,double sy);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	virtual CDraw * CreateEle(){return NULL;}
	virtual UINT GetSize();
	virtual void Serialize(CArchive& ar){};
	virtual void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	virtual void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	virtual void SetRect();
};


//////////////////////////////////////////////////////////////////
//      MyRect
//////////////////////////////////////////////////////////////////
class DRAW_EXPORT CMyRect :	public CDrawPattern
{
public:
	CMyRect(void);
	CMyRect(int col,int layer,int ltype, float wdt, CDPoint ptCen,double width,double height,double ang);
	CMyRect(VIEW * pView, CDPoint ptCen,double width,double height,double ang);
	~CMyRect(void);
protected:
	double m_rad;
public:
	void Serialize(CArchive& ar);
	void SetData();
	void SetDataParam(CDraw * pDraw);
//	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color,CDPoint pt);
//	void OnPrint(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,CDPoint ptLL,CDPoint ptUR,double scale,BOOL bcolorBlack,int penwidth);
//	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	CDraw * Offset(CDPoint ptBase,double OffDist);
	double GetLengthLarge(){return m_width;}
	double GetLengthShort(){return m_height;}
	double GetAngleRotate(){return m_ang;}
	CDraw * CreateEle();
	void Duplicate(CDraw * pDraw);
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	CString GetShapeTypeStr(){return _T("Rectangle");}
	void Move(double x,double y,double z=0);

	DECLARE_SERIAL(CMyRect)
};


//////////////////////////////////////////////////////////////////
//      CMyJangTan
//////////////////////////////////////////////////////////////////
class DRAW_EXPORT CMyJangTan :	public CDrawPattern
{
public:
	CMyJangTan(void);
	CMyJangTan(int col,int layer,int ltype,float wdt,  CDPoint ptCen,double width,double height,double ang);
	CMyJangTan(VIEW * pView,CDPoint ptCen,double width,double height,double ang);
	~CMyJangTan(void);

public:
	void Serialize(CArchive& ar);
	void SetData();
	void SetDataParam(CDraw * pDraw);
	double GetLengthLarge(){return m_width;}
	double GetLengthShort(){return m_height;}
	double GetAngleRotate(){return m_ang;}
	CDraw * CreateEle();
	void Duplicate(CDraw * pDraw);
//	void SetRect();
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	CDraw * Offset(CDPoint ptBase,double OffDist);

	DECLARE_SERIAL(CMyJangTan)
};

//////////////////////////////////////////////////////////////////
//      CMyJangInt
//////////////////////////////////////////////////////////////////
class DRAW_EXPORT CMyJangInt :	public CDrawPattern
{
public:
	CMyJangInt(void);
	CMyJangInt(int col,int layer,int ltype, float wdt, CDPoint ptCen,double width,double height,double ang,double rad=0);
	CMyJangInt(VIEW * pView,CDPoint ptCen,double width,double height,double ang,double rad=0);
	~CMyJangInt(void);
protected:
	double m_rad;

public:
	void Serialize(CArchive& ar);
	CDraw * Offset(CDPoint ptBase,double OffDist);
	void SetData();
	void SetDataParam(CDraw * pDraw);
	double GetLengthLarge(){return m_width;}
	double GetLengthShort(){return m_height;}
	double GetAngleRotate(){return m_ang;}
	CDraw * CreateEle();
	void Duplicate(CDraw * pDraw);
//	void SetRect();
	CString GetMessageInfo(CDPoint ptOrg,int mode);

	DECLARE_SERIAL(CMyJangInt)
};

//////////////////////////////////////////////////////////////////
//      CMyJangLift
//////////////////////////////////////////////////////////////////
class DRAW_EXPORT CMyJangLift :	public CDrawPattern
{
public:
	CMyJangLift(void);
	CMyJangLift(int col,int layer,int ltype, float wdt, CDPoint ptCen,double width,double height,double ang,double rad=0);
	CMyJangLift(VIEW * pView,CDPoint ptCen,double width,double height,double ang,double rad=0);
	~CMyJangLift(void);

protected:
	double m_rad;

public:
	CDraw * Offset(CDPoint ptBase,double OffDist);
	void Serialize(CArchive& ar);
	void SetData();
	void SetDataParam(CDraw * pDraw);
	double GetLengthLarge(){return m_width;}
	double GetLengthShort(){return m_height;}
	double GetAngleRotate(){return m_ang;}
	CDraw * CreateEle();
	void Duplicate(CDraw * pDraw);
//	void SetRect();
	CString GetMessageInfo(CDPoint ptOrg,int mode);

	DECLARE_SERIAL(CMyJangLift)
};

