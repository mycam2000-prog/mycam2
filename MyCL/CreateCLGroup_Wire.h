#pragma once
#include "createwire.h"
#include "../mydraw/WireSetInfor.h"

#define LNG_ARROW 1.5  // 실제길이 반
#define LNG_MOVE_WIDTH 0.5
#define NO_ARROW_ELE 1
#define NO_LAYER_ARROW 2

#define PICK_POINT 0
#define PICK_1ST_ELEMENT 1
#define OPEN_1ST_ELEMENT 2
#define OPEN_2ND_ELEMENT 3
#define OPEN_3RD_ELEMENT 4
#define OPEN_4TH_ELEMENT 5

#define CHAIN_BREAKED 7
#define ELEMENT_OVERLAP 10
#define PICK_PUNCH_POSITION 12
#define PICK_PUNCH_4AXIS 13
#define PICK_CL_GROUP 14
#define PICK_4AXIS_2ND 15
#define NONE_SKIP_CHAIN -1

#define TEMP_COL_CIRCLE RGB(255,0,0)
#define TEMP_COL_GRAY RGB(128,128,128)

class CCircle;
class CCreateCLGroup_Wire :	public CCreateWire
{
public:
	CCreateCLGroup_Wire(void);
	virtual ~CCreateCLGroup_Wire(void);


protected:
	bool JoinTwoElement(CDraw * pTail,CDraw * pSel,CDPoint &ptInt);
	CDPoint GetChainTailPoint();
	void ZoomExtend(CPtrArray * pArr);
	int NextVal(int nCur);
	bool Join_TwoBreakElement(CPoint pt);
	int ReStartChain(CDPoint * pts,CDPoint * pte,CDraw * pEle1st = NULL);
	void RemoveDrawDirectionArrow(CDraw * pStart,CDPoint ptPick);
	void DrawDirectionArrow(CDraw * pStart,CDPoint ptPick);
	void DrawDirectionArrowOn(CDPoint ptPick);
	void DrawChainElement(CCl_Group * pGrp,CCl_Group * p4Grp);
	void DrawChainElementIndi(CDPoint pt,CDraw * pEle,COLORREF rgb);
	BOOL ChainPolygon(int color,CCl_Group * pCl,CDPoint ptPick,CDPoint * ptStart,CDraw * pDraw2nd,BOOL bIn);
	BOOL Chain(int colskip,CCl_Group * pCl,CDPoint ptStart,CDraw * pDraw2nd);
	BOOL ChainOpen(int color,CCl_Group * pCl,CDPoint ptNear,CDPoint ptStart,CDPoint ptEnd,CDraw * pDraw1st,CDraw * pDraw2nd);
	void ClConvert(CCl_Group * pCl);
	CDPoint GetFirstAndEndCloseCut(CCl_Group * pCl,CDPoint ptStart,CDraw * pFirst);
	CDraw * SearchStartElement(CDPoint ptBase,CDPoint & ptInt);
	CWireSetInfor * GetCondition(){return m_pInforOrg;}
	void SetColorSkip(int col){m_nColSkip = col;}
	int GetColorSkip(){return m_nColSkip;}
	bool IsPunchCcut();
	void ClearOverLap_Array();
	void Set_Selected_OverLap_Array();
	void Draw_Circle_boundary(CDPoint ptCen,double rad);

protected:
	CCircle * m_pCircle;
	double m_angCircleApp,m_rad_punch;
	CPtrArray m_arrChain,m_arrOverLap;
	int m_nCutMode,m_modeAdd,m_bMiddle,m_iStPoint;  // linklist에 더할때 장단을 구분한다
	CWireSetInfor * m_pInforOrg;
	bool m_bClose,m_bDraw_ArrowOn;
	BOOL m_bIsland,m_b4Axis,m_bBoth,m_bProcess4axis,m_bPunchPick;
	CString m_sName;
	int m_nVersion,m_NoSel,m_noPolyline,m_nColSkip;
	CDPoint m_ptStart,m_ptEnd,m_ptFar,m_ptBreak,m_pt_st_search,m_pt_end_search;
	CDraw * m_pDrawStart,* m_pDrawEnd,* m_pDraw2nd,* m_pSelArr;
	CCl_Group * m_pGroup,* m_pOrigin,* m_p4AxisCl;
	CDraw * m_pHiArrow,* m_pHiArrow_old;
	CDPoint m_ptCen;

public:
	void RemoveFirstAndEnd();
	void Decide_Finish();
	void Decide_Finish_Circle(CCl_Group * pGrp);
	void Decide_Finish_Open(int type);
	BOOL FinishProcess_4Axis(CCl_Group ** pxy,CCl_Group ** puv);
	void FinishProcess(CCl_Group * pGrp);
	BOOL Make4Axis(double tol,CCl_Group * pGxy,CCl_Group * pGuv);
	void Make_Cl_Group(CCl_Group ** pGrp,CPtrArray * pArr);
	void Make_Cl_Group_Open(int type,CCl_Group ** pGrp,CPtrArray * pArr);
	void DrawEjectPin_Arrow(CDPoint ptbase, CCl_Ele * pXY);
};

