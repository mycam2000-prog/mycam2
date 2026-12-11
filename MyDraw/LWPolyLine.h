#pragma once
#include "draw.h"
class CCl_Group;
class CArc;
class CLine;
class DRAW_EXPORT CLWPolyLine :	public CDraw
{
public:
	CLWPolyLine(void);
//	CLWPolyLine(UINT n);
	CLWPolyLine(CDraw * pHead);
	CLWPolyLine(ENTLWPOLYLINE * plwPoly);
	virtual ~CLWPolyLine(void);
private:
	ENTLWPOLYLINE * m_plwPline;
	CPtrList * m_pListVertex;
public:
	ENTLWPOLYLINE * GetPolyLine(){return m_plwPline;}
	CPtrList * GetList(){return m_pListVertex;}
	void dxf2MyFormat(ENTLWPOLYLINE * plwPoly);
	UINT GetShapeTypeBits();
	UINT GetSize();
	void SetSize();
	double GetLength();
	void Split2Point(double dtol,CDraw * pUV,CPtrList * plistxy,CPtrList * plistuv);
	double Tolerance2Length(double dtol,CLWPolyLine * pDraw);
	void ConvertVertex2Point(double tlng,double div,CLWPolyLine * pPline,CPtrList * pList);
	void ConvertVertex2Line(CLWPolyLine * pPline,CPtrList * pList);
	void GetVertexPoint(CPtrList * plst);
	void InsertVertex(CPtrList * plst);
	POSITION NearPointPosition(CDPoint * pPoint,CDPoint & ip,double & lngpre,double & lngnext);
	POSITION NearPointPosition(REALPOINT * pPoint,CDPoint & ip,double & lngpre,double & lngnext);
	CDPoint GetPointLength(double lng,BOOL bstart = TRUE);
	CDPoint GetPointExtend(double lng,BOOL bstart = TRUE);
	CDPoint GetPointLengthBackward(double lng);
	CDPoint GetPointLengthForward(double lng);
	void RemovePoint(CDPoint *ptDel,BOOL bStart);
	void Extend(CDPoint *pt);
	void SetVertexSize(int no = -1);
	void MakeVertexArray();
	void DrawCurvePoint();
	void SetColor(short col,bool bChild = false);
	ENT_LW_VERTEX * GetAt(int no);
	void SetRect();
	void Serialize(CArchive& ar);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	CDPoint GetPoint(BOOL start = TRUE);
	CDPoint FarPoint(CDPoint *pt, int &mode);
	CDPoint NearPoint(CDPoint *pt, int &mode);
	double GetElevation(){return GetPolyLine()->Elevation;}
	void SetVertex(LPVOID pEntityData);
	void AddVertex(ENT_LW_VERTEX * pVertex);
	void AddVertexDraw(CDraw * pDraw);
	CDPoint AddVertexOld(CDraw * pDraw,CDPoint * ptPre);
	void AddVertexPoint(CDPoint * pPoint);
	void RepleaceBulge(CArc * pArc,CDPoint * pt,int mode);

	void SetPoint(CDPoint pt,BOOL start = TRUE);
	BOOL IntersectBoth(CDraw * pDraw,CDraw * pEle,ELEMENT * ele,CDPoint & ptInt);
	int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	CDPoint Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	POSITION IntersectionPos(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	CDraw * Offset(CDPoint ptBase,double OffDist);
	void Offset(CDPoint ptBase,double OffDist,CLWPolyLine & pline);
	CDraw * Offset(double OffDist);
	int FindElement(CDPoint pt,CDPoint & ptPick,double & lng,CLine & line,CArc & arc);
	POSITION FindVertex(CDPoint pt,CDPoint & ptPick,double & lng);
	BOOL TrimElement(CDraw * pTrim,CDPoint pt,CDPoint & ptPick,double & lng,int & intMode);
	BOOL IntersectTrim(CDraw * pTrim,CDPoint pt,CDPoint & ptPick,double & lng,int & intMode);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	BOOL FindItemLine(REALPOINT pt1,REALPOINT pt2,CDPoint v,CDPoint & ip,double & lng);
	BOOL FindItemArc(CDPoint ptCen,double rad,double sa,double ea,CDPoint v,CDPoint & ip,double & lng);
	void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo);
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);

	void SetClosed(BOOL rt);
	BOOL IsClosed();
	BOOL IsClosedFlag();
	BOOL IsSkipSplit();
	void SetSkipSplit(BOOL rt);

	double GetAngle(BOOL bForward = TRUE);
	BOOL GetDirectionTool(POSITION pos,int dir,CDPoint ptStart,CDPoint ptOn,CDPoint & ptEnd);
	BOOL Arc2Vertex(CArc * pArc,ENT_LW_VERTEX * pVertex);
	BOOL Vertex2Arc(ENT_LW_VERTEX * pVertex, REALPOINT * pte, REALPOINT * ptins,CArc * pArc);
	BOOL Vertex2Arc(ENT_LW_VERTEX * pVertex, CDPoint * pte, CDPoint * ptins,CArc * pArc);
	void ConvertVertex2Arc(ENT_LW_VERTEX * pVertex, REALPOINT pte,CArc * pArc);
	BOOL IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng);
	int FindPerpendicular(CDPoint v,CDPoint & ip,double & lng);
	BOOL Chain(CCl_Group * pGrp,CDPoint ptStart,CDPoint ptSelect);
	CDraw * Create_ClEle();
	CDraw * CreateEle();
	CDraw * Create_ClEle(CDPoint pt,bool bstart=true);
	void MultiTrnasfer(CDPoint ptCen,double mx,double my,double sx,double sy,double rot);
	void Move(CDPoint ptMove);
	void Move(double x,double y,double z=0.);
	void Rotate(CDPoint ptCen,double ang);
	void Scale(CDPoint ptCen,double sx,double sy);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Divide(CDPoint * pt,CDPoint & ptint,CLWPolyLine * pl1,CLWPolyLine * pl2,double tol = 0.);
	void DivideCount(int cnt,CLWPolyLine * pl1,CLWPolyLine * pl2);
	void DividePosition(POSITION posorg,CLWPolyLine * pl1,CLWPolyLine * pl2);
	BOOL IsPtOnLine(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPtOn(CDPoint v);
	void Duplicate(CDraw * pDraw);
	void SwapData();

///////////cl
	BOOL CL_Add(int color,CCl_Group * pGrp,CDPoint & ptOld);
	CDraw * GetAtDraw(int no);
	void GetTailDraw(CLine & line,CArc & arc,int & type);
	void GetHeadDraw(CLine & line,CArc & arc,int & type);
	CDraw * FindItemPoint(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,double & lng);
	BOOL Reverse();
	BOOL ReorderStart(int no);
	CString GetMessageInfo(CDPoint ptOrg,int mode);
///////////////
	DECLARE_SERIAL(CLWPolyLine)
};

