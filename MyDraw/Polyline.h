#pragma once
#include "stdafx.h"
#include "draw.h"

//#include <vector>

class CDrawLinkProperty;
class CCl_Group;
class CLWPolyLine;
class CWireData;

class DRAW_EXPORT CPolyLine :	public CDraw
{
public:
	CPolyLine(void);
	CPolyLine(UINT n);
	CPolyLine(VIEW * pView);
	CPolyLine(int col,int layer);
	virtual ~CPolyLine(void);

private:
	CDraw * m_pHead,* m_pTail;
	unsigned int m_nFlag; // closed
	UINT m_nVertex;
public:
//	CVertex * m_pvertex;
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	void Serialize(CArchive& ar);
	void Adjust(CDPoint ptStart);
	bool Join();
	void Convert_LWPLine(CLWPolyLine * pline);
	void SetFlag(unsigned int flag){m_nFlag = flag;}
	unsigned int GetFlag(){return m_nFlag;}
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	CDraw * GetHead(){return m_pHead;}
	CDraw * GetTail();
	void SetTail(CDraw * pDraw);
	void SetHeadMerge();
	void SetHead(CDraw * pDraw);
	CDraw * GetAt(UINT no);
	int FindAt(CDraw * pDraw);
	void SetParentType(int type);
	BOOL Extrusion(double * pExt);
	BOOL isEachElementyViewable(CDraw * pDraw,VIEW * pView,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	double GetArea(CDPoint & ptCen);
	void AddVertex(CDraw * pDraw,BOOL bSplit = TRUE);
	void AddData(CDraw * pDraw,BOOL bSplit = TRUE);
	void AddGroup(CDrawLinkGroup * pGrp);
	void SetVertex(LPVOID pEntityData);
	CDPoint GetMiddlePoint();
	CDraw * Offset(CDPoint ptBase,double OffDist);
	CDraw * Offset(double OffDist);
	void OffsetSelf(double OffDist);
	bool Fillet(CDraw * pEle,CDPoint pt,double rad);
	void ResetLink(CDraw * pStart,CDraw * pEnd);
	int GetParentType();
	void SetRectAll();
	void SetRect();
	void MoveRect(double x,double y,double z);
	void Extract(CDraw * pExt);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayRuler(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
//	void DisplayArray(std::vector<double> &v,VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	CDraw * FindItemPoint(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,double & lng);
	CDraw * Break(CDraw * pDraw);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	CDraw * FindElement(CDPoint pt,CDPoint & ptPick,double & lng);
	CPolyLine * SplitTextPoly(VIEW * pView,CDPoint pt,CPtrList * pList);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
	void Translate(double x, double y, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0,int Xmirror = 0,int Ymirror = 0);
	BOOL IsPtOnLine(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPtOn(CDPoint v);
	BOOL IsIn(CDPoint v);
	BOOL Reverse();
	BOOL ReorderStart(int no);
	BOOL ReorderStart(CDPoint pt);
	BOOL IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng);
	void Move(CDPoint pt);
	void Move(double x,double y,double z=0);
	void MoveMatrix(SGLMatrix44 * pMat);
	void Rotate(CDPoint ptCen,double ang);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Adjust_Mirror();
	void Scale(CDPoint ptbase,double sx,double sy);
	CDPoint GetPoint(BOOL start = TRUE);
	void SetClosed(BOOL bok = TRUE);
	void MurgeTail();
	void RemoveAll();
	BOOL IsClosed();
	BOOL IsCloseElement();
	void SetCountinue(BOOL bok);
	BOOL IsCountinued();
	double GetLength();
	CDPoint FarPoint(CDPoint * pt, int &mode);
	CDPoint NearPoint(CDPoint * pt, int &mode);
	BOOL GetPerpendicular(CDPoint v,CDPoint & ip,double & lng);
	CDraw * FindPerpendicular(CDPoint v,CDPoint & ip,double & lng);
	CDPoint GetRectTranslate(CDPoint & lb,CDPoint &rt,double & wd,double & ht);
	BOOL IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type);

	CDPoint Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	BOOL IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt);
	BOOL Insert(int no,CDraw * pIns);
	BOOL Insert(CDraw * p1st,CDraw * pIns);
	CDraw * MakeCircle();
	CDraw * CreateEle();
	void Duplicate(CDraw * pDraw);
	UINT GetSize(){return m_nVertex;}
	void SetCount();

	void SetLayer(short lay,bool bChild = false);
	void SetLineType(int type,bool bChild = false);
	void SetColor(int col,bool bChild = false);

	void SetSize(UINT no){m_nVertex = no;}
	UINT GetShapeTypeBits(){return MY_POLYLINE;}
	void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo);
	void Explode_InPLine();
	BOOL CL_Add(int color,CCl_Group * pGrp,CDPoint & ptOld);
	BOOL CheckOffset(CWireData * pWireInfor,CDPoint ptCen);
	BOOL Chain(CCl_Group * pGrp,CDPoint ptStart,CDPoint ptSelect);
	BOOL Chain_Water(CCl_Group * pGrp,CDPoint ptStart,CDPoint ptSelect);
	BOOL ChainOpen(CCl_Group * pGrp,CDPoint ptStart,CDPoint ptSelect);

	BOOL SearchNear_Perpendicular_DrawGroup_Thread(double gap,CDPoint * ptCursor,CDrawLinkGroup * pDrawGrop,DOUBLELNG4 & lng_news,CDraw ** pFind);
	BOOL SearchNear_Perpendicular_PolyLine_Thread(double gap,CDPoint * ptCursor,CDrawLinkGroup * pDrawGroup,DOUBLELNG4 & lng_news,CDraw ** pFind);
	BOOL SearchNear_Perpendicular_PolyLine_Follow(double gap,CDPoint * ptCursor,CDrawLinkGroup * pDrawGroup,DOUBLELNG4 & lng_news,CDraw ** pFind);
	BOOL Search_Nearest_Follow_Element(double gap,CDraw * pFollow,CDraw * p1stMove, CDrawLinkGroup * pDrawGroup,double & mx,double & my);

	DECLARE_SERIAL(CPolyLine)
};
