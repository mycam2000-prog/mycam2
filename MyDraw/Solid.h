#pragma once
#include "draw.h"

class DRAW_EXPORT CSolid : public CDraw
{
public:
	CSolid(void);
	~CSolid(void);
	virtual void Serialize(CArchive& ar);
private:
	CDPoint m_Point0;
	CDPoint m_Point1;
	CDPoint m_Point2;
	CDPoint m_Point3;
public:

	CDPoint GetPoint_1st(){return m_Point0;}
	CDPoint GetPoint_2nd(){return m_Point1;}
	CDPoint GetPoint_3rd(){return m_Point2;}
	CDPoint GetPoint_4th(){return m_Point3;}
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	void Move(double x,double y,double z=0);
	void Rotate(CDPoint ptCen,double ang);
	void Scale(CDPoint ptbase,double sx,double sy);
	void Mirror(CDPoint pt1,CDPoint pt2);
	UINT GetShapeTypeBits(){return MY_SOLID;}
	void Duplicate(CDraw * pDraw);
	BOOL Extrusion(double * pExt);
	CDraw * CreateEle();
	void SetRect();
	void SetData(LPVOID pEntityData);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	DECLARE_SERIAL(CSolid)
};


/////////////////////////////////////////////////////////////
///// CLeader
///////////////////////////////////////////////////////////
class DRAW_EXPORT CLeader :	public CDraw
{
public:
	CLeader(void);
	CLeader(ENTLEADER * pHead);
	CLeader(UINT n);
	virtual ~CLeader(void);

private:
	ENTLEADER m_HeadData;
public:
//	CVertex * m_pvertex;
	void Serialize(CArchive& ar);
	CString GetMessageInfo(CDPoint ptOrg,CDPoint ptPick,int mode);

	CDraw * GetAt(UINT no);
	int FindAt(CDraw * pDraw);

	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	BOOL Extrusion(double * pExt);
	BOOL isEachElementyViewable(CDraw * pDraw,VIEW * pView,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void SetRect();
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	CDraw * FindItemPoint(int snap,VIEW * pView,int gap,CDPoint pt,CDPoint & ptPick,int nMaxGap);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	void Move(CDPoint pt);
	void Move(double x,double y,double z=0);
	void Rotate(CDPoint ptCen,double ang);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Scale(CDPoint ptbase,double sx,double sy);
	double GetLength();
	CString GetMessageInfo(CDPoint ptOrg,int mode);

	BOOL GetPerpendicular(CDPoint v,CDPoint & ip,double & lng);

	int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	CDraw * CreateEle();
	void Duplicate(CDraw * pHead);
	UINT GetSize(){return m_HeadData.nNode;}
	void SetSize(UINT no){m_HeadData.nNode = no;}
	UINT GetShapeTypeBits(){return MY_LEADER;}
	void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo);
	DECLARE_SERIAL(CLeader)
};
