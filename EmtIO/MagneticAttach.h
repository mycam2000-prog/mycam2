#pragma once
#include "createdraw.h"
#include "cl_copy.h"
#define LNG_ATTACH 30.

#define EDGE_TO_CURVE 0
#define CURVE_TO_EDGE 1
#define ARC_EDGE_START 2

#define MSG_ROTATE 0
#define MSG_MIRROR 1
#define MSG_ROTATE_DEG 2

class CMagneticAttach : public CCl_Multi_Select
{
public:
	CMagneticAttach(void);
	virtual ~CMagneticAttach(void);

protected:
	SGLMatrix44 * m_pMat;
	CClLinkList * m_pChoiceGrp,* m_pSelLinkList;
	CDrawLinkProperty * m_pSelArrange;
	bool m_bIsExit;
	CDraw * m_pFind[4];
	double m_gap,m_ang;
	DOUBLELNG4 m_lng_news;
	BOOL m_bAttach,m_Mirror_X,m_Mirror_Y,m_bAttachMove;
	CPtrList	* m_pListGroup;
	CDPoint m_ptCenCl,m_ptUcs,m_ptOrg;

	void SetProperty(CClLinkList * pLink);
	CDPoint SetSingleDetected(int type,CDraw * pBase,CDraw * pMove);
	BOOL MoveFollowToOrigin(int type,CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL MoveFirstStep(int type,CDraw * pBase,CDraw * pMove,CDPoint & ptMove,CDPoint & ptUCS,CDraw ** pFollow);

	BOOL FindExist2Move(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindExist2Move_L_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindExist2Move_L_LA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindExist2Move_L_AA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindExist2Move_LA_LA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);

	BOOL FindMove2Exist(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindMove2Exist_L_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindMove2Exist_L_AA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindMove2Exist_L_AL(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindMove2Exist_AL_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindMove2Exist_AA_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindMove2Exist_A_AA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);

	CDPoint SetDoubleDetected(int type,CDraw * pProd,CDraw * pProd2,CDraw * pArr,CDraw * pArr2);
	void Calculate_Matrix_Translate_Group(CDPoint point,double ang ,BOOL xm ,BOOL ym);
	void Calculate_Matrix_Translate(CDPoint point,double ang ,BOOL xm ,BOOL ym);

public:

	friend class CLaserArangeCopyMagnet;
	CWinThread* m_pFinderThread;
	HANDLE m_hFinderAbortEvent;

	void ThreadSuspend();
	void ThreadResume();
	void FindThreadEnd();
	void FindThreadStart();
	void ThreadCreateFinder();
	void ThreadCreateFinder_List();
	void SetInitThreadCondition();
	static UINT ThreadFunction(LPVOID pParam); 
	static UINT ThreadFunction_List(LPVOID pParam); 

	void SetLinkProperty_Attach(CDrawLinkProperty * p){m_pSelArrange = p;}
};

