#pragma once
#include "createclgroup_wire.h"

class WIRE_EXPORT CCreateWireClose : 	public CCreateCLGroup_Wire
{
public:

	CCreateWireClose(void);
	CCreateWireClose(int nMode);
	virtual ~CCreateWireClose(void);

protected:
	BOOL m_bApply,m_bMouse,m_bKeyIn;
	bool m_bClose,m_bSel;
	int m_nCutModeOpen,m_nEjectMode,m_pathType;
	int m_nFlagLbtn;//원 가공시 선택점으로 진입
	CDraw * m_pEleEnd,* m_pEleSt,* m_pPtEnd;//,* m_pNearEle;
	double m_z1,m_z2,m_z5,m_dTaperEnd,m_lgTan,m_htPd,m_angStart;
	CCl_Ele * m_pUnder;
	double m_lng_punchland;

public:
	int GetTurnType(){return m_pathType;}
	void SetTurnType(int type){m_pathType = type;}
	void Search_Start_EndPoint(CDraw * p1st,CDPoint pthome);
	int GetCutMode() {return m_nCutMode;}
	void Reposion_Punch_Done();
	void RePosition_Punch(CCl_Group * pGrp,double lng);
	BOOL LoadParameter();
	BOOL Load();
	void MakeWireInfor(int nocut,int nomat,int nothk,CDPoint ptStart,CDPoint ptEnd,CDPoint pt2nd,CDPoint pt3rd,CDraw * pEle2nd,CDraw * pEleEnd);
	void DrillCut(CDPoint ptCen,CCl_Group * pGrp);
	CCl_Group * CircleCut(CDPoint ptCen,CDraw * pCir,CDPoint ptPick);
	BOOL CreateCLData(CDPoint ptPick,CDPoint ptStart,CCl_Group * pClGrp,CDraw * pEntFirst);
	BOOL CreateCLDataOpen(CCl_Group * pClGrp,CDPoint ptStart,CDPoint ptEnd,CDraw * pEntFirst,CDraw * pEntEnd,BOOL bChain = TRUE);
	void InitSetCreateMessage();
	BOOL ProcessInput(CCl_Group * pClGrp,CDraw * p2nd,CDPoint pt,BOOL bKeyIn,BOOL Rbtn=FALSE);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	BOOL SetParam(CDraw * p2nd,CDPoint ptPick);
	BOOL SetParam_4Axis(CDraw * p2nd,CDPoint ptPick);
	BOOL SetParamOpen(CDPoint ptStart,CDPoint ptEnd,CDraw * pDraw1st,CDraw * pDraw2nd,BOOL bChain = TRUE);
	CCl_Group * LoadParam();
	void DrawSpecialElement(CPoint pt);

	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void NextProcess(CDPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
};
////////////////////////////////////////////////////////////////////////////////
////// glue 경로를 생성한다
//////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CDefineMachine : 	public CCreateCLGroup_Wire
{
public:
	CDefineMachine(void);
	CDefineMachine(int mode);
	virtual ~CDefineMachine(void);

protected:
	bool m_bClose;
	CDraw * m_pDraw2nd;

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void InitSetCreateMessage();
	void ProcessInput(UINT nFlags,CDPoint pt,BOOL bKeyIn,BOOL Rbtn=FALSE);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	BOOL SetMode(int type);
	void SetGlueProperty();
	void SaveNC(CString stfile);
	void ProcessClearAll();

};
