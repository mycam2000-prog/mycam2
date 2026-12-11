#pragma once
#include "createwire.h"
#include "../mydraw/WireSetInfor.h"

class CCreateCLGroup_Wire :	public CCreateWire
{
public:
	CCreateCLGroup_Wire(void);
	virtual ~CCreateCLGroup_Wire(void);


protected:
	BOOL ChainPolygon(int color,CCl_Group * pCl,CDPoint ptPick,CDPoint * ptStart,CDraw * pDraw2nd,BOOL bIn);
	BOOL Chain(int color,CCl_Group * pCl,CDPoint ptStart,CDraw * pDraw2nd);
	BOOL ChainOpen(int color,CCl_Group * pCl,CDPoint ptNear,CDPoint ptStart,CDPoint ptEnd,CDraw * pDraw1st,CDraw * pDraw2nd);
	void ClConvert(CCl_Group * pCl);
	CDPoint GetFirstAndEndCloseCut(CCl_Group * pCl,CDPoint ptStart,CDraw * pFirst);
	CDraw * SearchStartElement(CDPoint ptBase,CDPoint & ptInt);


protected:
	int m_modeAdd,m_bMiddle,m_iStPoint;  // linklist에 더할때 장단을 구분한다
	CWireSetInfor * m_pInforOrg;
	bool m_bClose;
	BOOL m_bIsland;
	CString m_sName;
	int m_nVersion,m_NoSel,m_noPolyline;
	CDPoint m_ptStart,m_ptEnd,m_ptFar,m_ptBreak;;
	CDraw * m_pDrawStart,* m_pDrawEnd,* m_pDraw2nd;
public:
	void RemoveFirstAndEnd();

};

