#pragma once
#include "createdraw.h"
#include "..//mydraw//Polyline.h"

#define LNG_ATTACH 30.

#define EDGE_TO_CURVE 0
#define CURVE_TO_EDGE 1
#define ARC_EDGE_START 2

#define MSG_ROTATE 0
#define MSG_MIRROR 1
#define MSG_ROTATE_DEG 2

class CMagneticThread :	public CCreateDraw
{
public:
	CMagneticThread(void);
	~CMagneticThread(void);

protected:
	SGLMatrix44 * m_pMat;
	CPolyLine * m_pChoicePoly, * m_pBasePoly;
	CDraw * m_pFind[4];
	double m_gap,m_ang;
	DOUBLELNG4 m_lng_news;
	BOOL m_bAttach,m_Mirror_X,m_Mirror_Y,m_bAttachMove;
	CPtrList	m_ListGroup;
	CDPoint m_ptCenCl,m_ptUcs,m_ptOrg;
	CDrawLinkProperty * m_pSelArrange;
	bool m_bIsExit;

	CDPoint SetSingleDetected(int type,CDraw * pBase,CDraw * pMove);
	BOOL MoveFollowToOrigin(int type,CDraw * pFix,CDraw * pMove,CDraw * pFollow,CDraw * p1stMove,CDPoint & ptTar);
	BOOL MoveFirstStep(int type,CDraw * pBase,CDraw * pMove,CDPoint & ptMove,CDPoint & ptUCS,CDraw ** pFollow);
	BOOL FindLineFollow_Array(int typeapp, CDraw * pFix,CDraw * pMove,CDraw * pFollow,CDraw * p1stMove,CDPoint & ptTar);

	BOOL FindExist2Move(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindExist2Move_L_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindExist2Move_L_LA(CDraw * pFix,CDraw * pMove,CDraw ** pFollow,CDPoint & ptTar);
	BOOL FindExist2Move_L_AA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
	
	BOOL FindExist2Move_A_AL(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar);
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
	CWinThread* m_pFinderThread;
	HANDLE m_hFinderAbortEvent;

	void ThreadSuspend();
	void ThreadResume();
	void FindThreadEnd();
	void FindThreadStart();
	void ThreadCreateFinder();
//	void ThreadCreateFinder_List();
	void SetInitThreadCondition();
	static UINT ThreadFunction(LPVOID pParam); 
//	static UINT ThreadFunction_List(LPVOID pParam); 

	void SetProperty(CPolyLine * pLink);
};

