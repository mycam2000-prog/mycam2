#pragma once
#include "stdafx.h"

// CDrawLink 명령 대상입니다.
#include "Draw.h"
#define MAX_TOL 50
#define FIND_RADIUS 7

class CPolyLine;
class CCl_Group;
class DRAW_EXPORT CDrawLinkGroup : public CObject
{
public:
	CDrawLinkGroup();
	void Initial();
	virtual ~CDrawLinkGroup();
protected:
//	HMODULE m_hMod;
	int m_color,m_layer;
public:
	GLuint m_ngenList;
	bool m_bfirstTime;
	CDraw * m_pHead,* m_pTail;
	CPtrArray * m_pArr,* m_pArrDelete;//,* m_pClArray;
	TABLES * m_pTable;
	REALRECT m_Rect;

	LTYPE * GetLineType(unsigned no);
	unsigned long GetSize();
	double GetLength();
	CDraw * GetAt(int n);
	void AddPolyLine(CPolyLine * pLine);
	bool Add(CDraw *pDraw, BOOL bChkLng = FALSE);
	void Append(CDrawLinkGroup * pDraw);
	bool AddHead(CDraw *pDraw, BOOL bChkLng = FALSE);
//	CDraw * AddNew(CDraw **pOld, BOOL bChkLng = FALSE);
	void ReverseSelected(CPtrList * pList);
	void Reverse();
	void ReverseDir();
	void AddUndo(CDraw * pDraw);
	void ExtractUndoElement();
	void AddUndoDelete(CDraw * pDraw);
	CDraw * GetHead(){return m_pHead;}
	void SetLTypeAndLayer(TABLES * pTable);
	CDPoint GetPointRectTopLeft();
	CDPoint GetPointRectButtomRight();
	void Copy(CDrawLinkGroup * pGrp);
	void CopyTail(CDrawLinkGroup * pGrp);
	void  SetVisible();
	bool DuplicatePointXAxis(CDraw* pDraw, double Tolerance);
	bool DuplicatePointYAxis(CDraw* pDraw, double Tolerance);
	BOOL ExchangElement(int n1, int n2);
	BOOL SortZigZagXAxis(double Dist);
	BOOL SortZigZagYAxis(double Dist);
	BOOL PopGroup_Arrange(CDrawLinkGroup * pLink);
	BOOL PushGroup_Arrange(CDrawLinkGroup * pLink);

	void Scale(CDPoint ptbase,double sx,double sy);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Move(double x,double y,double z=0);
	void Rotate(CDPoint ptCen,double ang);
	void Reset();
	void SetRect();
	void SetRect(CDraw * pDraw);
	void SetRect(REALRECT	* pRect);
	REALRECT * GetRect();
	void DrawtoCl(CDPoint pt1,CDPoint pt2);
	void AddGroup(int layer, CDrawLinkGroup * pGroup);
	void AppendGroup(int layer,CDrawLinkGroup * pGroup,double mx,double my,double mz,double sx,double sy, double sz,double ang);
	CDraw* DuplicateElement(ELEMENT eleDraw);
	CDraw*  SplitEnt(double lng,CDPoint & pt);
	void SetInsertParam(CDraw * pDraw);
	void DrawRect(VIEW * pView,HDC hdc, COLORREF rgbcolor);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color = COLOR_NORMAL);
	UINT Display(CDraw * pDraw,VIEW * pView, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	UINT DisplayBlock(VIEW * pView,COLORREF col,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void SetSelectAll();
	void glRedraw(HDC hdc, HGLRC hRC);
	void WriteBitmap(VIEW * pView, CDC * pDC,HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glGenPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc,int color=COLOR_MYSELF, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0, double cx=0, double cy=0);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int nColor);
	int ChainSelectAll(int no,int mask,double lngJoin,BOOL bReverse,CDPoint * ptStart, CDPoint * ptEnd, CDraw* pDrawStart, CDraw* pDrawEnd,CPtrList * pArr,BOOL & bSum);
	BOOL ChainElement(int color,CCl_Group * pCl,CDPoint ptStart, CDPoint ptFar, CDPoint ptEnd, CDraw * pStart,CDraw * pEnd,CDraw * pSel,CPtrArray * pArrSel,bool bStart = true);
	CDPoint JoinNextElement(int color,CCl_Group * pCl,CDPoint ptStart,CDPoint & ptEnd,CDPoint & ptFar,CDraw * pStart,CDraw * pEnd,bool & bReversePline,bool bStart = true);
	bool IsJoinElement(int color,CCl_Group * pCl,CDraw * pLast,CDraw * pNext,CDPoint & pt);
	CDraw * FindNear(CDPoint ptNear,CDPoint & ptInt,double & tol);
	CDraw * FindNearAbs(UINT ItemM,CDPoint ptNear,CDPoint & ptInt,double & tol,BOOL & rt);
	CDraw * FindItem(int SnapM, UINT ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol,CPtrArray * pList,int nMaxGap,CDPoint * ptBase);
	CDraw * FindItemAll(int SnapM, UINT ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol);
	ULONG FindItemRect(UINT itemmask,VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT iItem,UINT nFlags,CPtrList	 * pArr,int nCol=-1);
	ULONG FindItemRectAll(UINT itemmask,VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT iItem,UINT nFlags,CPtrList	 * pArr);
	void Extract(CDraw * pEle);
	CDraw * ExtractAndNext(CDraw * pEle);
	BOOL RemoveAt(unsigned int cnt);
	BOOL RemoveAt(CDraw * pCl);
	void RemoveAll();
	BOOL RemoveSelectedAll(CDrawLinkGroup * pUndo);
	BOOL ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2);
	CDraw * GetTail();
	void SetTail(CDraw * pDraw);
	int GetSizePoint();
	void SetTable(TABLES * pTable);
	void GetElementCenter(BOOL bLayIgnore, double &cx, double &cy, double &ratio,ELEMENT & eleExtend);
	void PaintBlock(HDC hdc,RECT * pRect);
	void InitBlockDisplayLists(HDC hdc, HGLRC hRC,VIEW * pView);
	void DefineDisplay();
	void 	ReGenerate();
	void RemoveAll_CallList(VIEW * pView);
	int GetUndoSize();
	DECLARE_SERIAL(CDrawLinkGroup)
	void Serialize(CArchive& ar);
};


