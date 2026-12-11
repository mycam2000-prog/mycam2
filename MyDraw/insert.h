#pragma once
#include "stdafx.h"
#include "draw.h"

#include <vector>

class CDrawLinkProperty;
class CCl_Group;
class CPolyLine;
/////////////////////////////////////////////////////////////
///// CInsert
///////////////////////////////////////////////////////////
class DRAW_EXPORT CInsert :	public CDraw
{
public:
	CInsert(void);
	~CInsert(void);

public:
	ENTINSERT m_blockData;
	BLOCKHEADER m_blockHeader;
	CDrawLinkProperty * m_pBlock;
//	CDraw * m_pBlockEntity;
public:
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);
	BOOL isBlockViewable(CDraw * pDraw,VIEW * pView);
	void SetBlockScale(REALRECT * pRect,double mx,double my,double xs,double ys,double zs,double rot);
	void SetRect();
	void SetDataParam(CInsert * pIns);
	CDraw * CreateEle();
	void Duplicate(CDraw * pDraw);
	void SetData(PENTINSERT pdata){m_blockData = *pdata;}
	void SetBlockHeader(BLOCKHEADER * pBlock);
	BLOCKHEADER * GetBlockHeader(){return &m_blockHeader;}
	LPCTSTR GetStrBlockName();
	void SetStrBlockName(LPCTSTR szname);
	UINT GetBlockHeaderHandle(){return m_blockHeader.Objhandle;}
	void SetBlockHeaderHandle(UINT blockhdl){m_blockHeader.Objhandle=blockhdl;}
	UINT GetBlockHandle(){return m_blockData.BlockHeaderObjhandle;}
	void SetBlockHandle(UINT blockhdl){m_blockData.BlockHeaderObjhandle=blockhdl;}
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	void Serialize(CArchive& ar);
	void SetOriginPoint(CDPoint pt);
	CDPoint GetMovePoint();
	CDPoint GetBasePoint();
	void SetBasePoint(double x,double y,double z);
	void SetRotateAngle(double ang);
	double GetRotateAngle();
	double glGetRotateAngle();
	CDPoint GetScaleXYZ();
	double GetScaleX(){return m_blockData.XScale;}
	double GetScaleY(){return m_blockData.YScale;}
	BOOL Extrusion(double * pExt);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Move(CDPoint pt);
	void Move(double x,double y,double z=0);
	void Rotate(CDPoint ptCen,double ang);
	BOOL ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
	void SplitPoly(VIEW * pView,CDPoint pt,CPolyLine * pPoly,CPtrList * pList);
	CString GetMessageInfo(CDPoint ptOrg,int mode);

	void SetMovePoint(double x,double y,double z,double xScale,double yScale,double zScale,double Rotate,bool bRad=false);
	ENTINSERT GetBlockData(){return m_blockData;}
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DefineDisplay(double scale=1,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySelectedColor(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	UINT GetShapeTypeBits(){return MY_INSERT;}
	void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo);
	void SetBlock(CDrawLinkProperty * pBlock);
	void SetBlockPost();
	CDrawLinkProperty * GetBlock(){return m_pBlock;}
	BOOL Chain(CCl_Group * pBlock,VIEW * pView,CDraw * pDraw,CDPoint ptStart,CDPoint ptSelect,CPtrArray * pArrSel);
	DECLARE_SERIAL(CInsert)
};
