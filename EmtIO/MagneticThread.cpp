#include "StdAfx.h"
#include "MagneticThread.h"
#include "../mydraw/circle.h"

CMagneticThread::CMagneticThread(void)
{
	m_pMat = g_New_Matrix();
	g_Get_Matrix_identity();
	m_pFinderThread = NULL;
	m_pChoicePoly = m_pBasePoly = NULL;
	m_bIsExit = false;
	m_bAttach = m_Mirror_X = m_Mirror_Y = m_bAttachMove = FALSE;
	m_ang = 0.;
	memset(m_pFind,0,sizeof(m_pFind));
}


CMagneticThread::~CMagneticThread(void)
{
	m_bIsExit = true;
	Sleep(500);
	g_Delete_Matrix(m_pMat);
	if(m_pChoicePoly != NULL)
		delete m_pChoicePoly;
	m_pChoicePoly = NULL;
	FindThreadEnd();
}

void CMagneticThread::SetInitThreadCondition()
{
	m_lng_news.type = 0;
	m_lng_news.length[0] = 1.e10;
	m_lng_news.length[1] = 1.e10;
	m_lng_news.length[2] = 1.e10;
	m_lng_news.length[3] = 1.e10;
	memset(m_pFind,0,sizeof(m_pFind));
}

void CMagneticThread::SetProperty(CPolyLine * pLink)
{
	m_pChoicePoly = pLink;
	ASSERT(m_pChoicePoly);
}

void CMagneticThread::ThreadSuspend()
{
	if(m_pFinderThread)
	{
		m_pFinderThread->SuspendThread();
	}
}

void CMagneticThread::ThreadResume()
{
	if(m_pFinderThread)
		m_pFinderThread->ResumeThread();
}

void CMagneticThread::ThreadCreateFinder()
{
	if(m_pFinderThread == NULL)
	{
		m_hFinderAbortEvent = CreateEvent(NULL,FALSE,FALSE,NULL);
		ASSERT(m_hFinderAbortEvent);

		m_pFinderThread = AfxBeginThread(ThreadFunction, this);
		ASSERT(m_pFinderThread);
	}
}

void CMagneticThread::FindThreadStart()
{
	ThreadCreateFinder();
}


void CMagneticThread::FindThreadEnd()
{
	if(m_pFinderThread)
	{
		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pFinderThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
        int supendCount;
        do{//재실행이 됨을 보장한다.
            supendCount = m_pFinderThread->ResumeThread();
        }while(supendCount > 0);
		}
		if(m_hFinderAbortEvent != NULL)
		{
			CloseHandle(m_hFinderAbortEvent);
			m_hFinderAbortEvent = NULL;
		}
		m_pFinderThread = NULL;
	}
}

UINT CMagneticThread::ThreadFunction(LPVOID pParam) 
{
	CMagneticThread* pSim = (CMagneticThread*)pParam;
	ASSERT(pSim);
	CDraw * pHead,* pCur;
	CDrawLinkProperty * pProperty;
	CPolyLine	* pChoicePoly;
	pProperty = pSim->m_pSelArrange;
	pChoicePoly = pSim->m_pChoicePoly;
	CDrawLinkGroup * pDrawGrop = pProperty->GetHead();
	CPoint ptOld_Cursor;
	CDPoint ptCur;
	BOOL rt1,rt2,rtsum;
	while(1)
	{
RESTART:
		rtsum = FALSE;
		ptCur = pSim->m_ptCurrentCursor;
		ptCur = ptCur.Screen2Real(pSim->m_pView);
		if(::WaitForSingleObject(pSim->m_hFinderAbortEvent,0) == WAIT_OBJECT_0)
		{
			CloseHandle(pSim->m_hFinderAbortEvent);
			return 0;
		}
		if(pSim->m_bIsExit == true)
		{
			if(pSim->m_hFinderAbortEvent != NULL)
			{
				CloseHandle(pSim->m_hFinderAbortEvent);
				pSim->m_hFinderAbortEvent = NULL;
			}
			return 0;
		}
		pSim->SetInitThreadCondition();
//		rt1 = pChoicePoly->SearchNear_Perpendicular_DrawGroup_Thread(pSim->m_gap,&ptCur,pDrawGrop,pSim->m_lng_news,pSim->m_pFind);
		pSim->m_bAttach = pChoicePoly->SearchNear_Perpendicular_PolyLine_Thread(pSim->m_gap,&ptCur,pDrawGrop,pSim->m_lng_news,pSim->m_pFind);
		if(ptOld_Cursor != pSim->m_ptCurrentCursor)
		{
			ptOld_Cursor = pSim->m_ptCurrentCursor;
			goto RESTART;
		}
	}
	return 0;
}

CDPoint CMagneticThread::SetSingleDetected(int type,CDraw * pBase,CDraw * pMove)
{
	double lng,lng1;
	CDPoint ptp,ptp1,ptTar,ptBase;
	switch(pMove->GetShapeType())
	{
		case ENT_LINE:
		{
			if(type == 0)
			{
				pBase->GetPerpendicular(pMove->GetPoint(),ptp,lng);
				pBase->GetPerpendicular(pMove->GetPoint(FALSE),ptp1,lng1);
				if(lng < lng1)
				{
					ptBase = pMove->GetPoint();
					ptTar = ptp - ptBase;
				}
				else
				{
					ptBase = pMove->GetPoint(FALSE);
					ptTar = ptp1 - ptBase;
				}
			}
			else if(type != 0)
			{
				pMove->GetPerpendicular(pBase->GetPoint(),ptp,lng);
				pMove->GetPerpendicular(pBase->GetPoint(FALSE),ptp1,lng1);
				if(lng < lng1)
				{
					ptBase = pBase->GetPoint();
					ptTar = ptBase - ptp;
				}
				else
				{
					ptBase = pBase->GetPoint(FALSE);
					ptTar = ptBase - ptp1;
				}
			}
		}break;
		case ENT_ARC:
		{
			double ang;
			pBase->GetPerpendicular(pMove->GetCenterPoint(),ptp,lng);
			ang = pMove->GetCenterPoint().Angle(ptp);
			ptp1 = pMove->GetCenterPoint().Rotate(ang,pMove->GetRadius());
//			ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//			ptp1.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			ptTar = ptp - ptp1;
		}break;
	}
	return ptTar;
}

BOOL CMagneticThread::MoveFirstStep(int type,CDraw * pBase,CDraw * pMove,CDPoint & ptMove,CDPoint & ptUCS,CDraw ** pFollow)
{
	BOOL rt = TRUE;
	double lng,lng1,ang;
	CDPoint ptp,ptp1,ptBase;
	int type_dir;
	BOOL b1,b2;

	rt = pBase->IsPerpendicular(pMove,ptp,lng,type_dir);
	if(rt == TRUE)
	{
		if(type_dir == NEARPOINT_START)
			ptMove = ptp - pMove->GetPoint();
		else if(type_dir == NEARPOINT_END)
			ptMove = ptp - pMove->GetPoint(FALSE);
		else
		{
			CDPoint pttmp;
			pttmp = pMove->GetNearPoint(ptp);
			ptMove = ptp - pttmp;
		}
	}
/*	switch(pMove->GetShapeType())
	{
		case ENT_LINE:
		{
			if(rt == TRUE)
			{
				if(type_dir == NEARPOINT_START)
					ptMove = ptp - pMove->GetPoint();
				else if(type_dir == NEARPOINT_END)
					ptMove = ptp - pMove->GetPoint(FALSE);
				else
				{
					CDPoint pttmp;
					pttmp = pMove->GetNearPoint(ptp);
					ptMove = ptp - pttmp;
				}
			}
			else
				rt = FALSE;
		}break;
		case ENT_ARC:
		{
			BOOL b1,b2;
			double ang;
			CDPoint ptr;
			pBase->GetPerpendicular(pMove->GetCenterPoint(),ptp,lng);
			b1 = pBase->IsPtOnLineLaser(ptp,ptp1,lng);
			if(b1 == TRUE)
			{
				ang = pMove->GetCenterPoint().Angle(ptp);
				ptr = pMove->GetCenterPoint().Rotate(ang,pMove->GetRadius());
				b2 = pMove->IsPtOnLineLaser(ptr,ptp1,lng);
				if(b2 == TRUE)
				{
					ang = pMove->GetCenterPoint().Angle(ptp);
					ptUCS = pMove->GetCenterPoint().Rotate(ang,pMove->GetRadius());
					ptMove = ptp - ptUCS;
				}
				else
				{
					double lng1;
					CDPoint pttmp;
					pBase->GetPerpendicular(pMove->GetPoint(),ptp,lng);
					b1 = pBase->IsPtOnLineLaser(ptp,pttmp,lng);
					pBase->GetPerpendicular(pMove->GetPoint(FALSE),ptp1,lng1);
					b2 = pBase->IsPtOnLineLaser(ptp1,pttmp,lng);
					if(b1&&b2)
					{
						if(lng < lng1)
						{
							ptMove = ptp - pMove->GetPoint();
						}
						else
						{
							ptMove = ptp1 - pMove->GetPoint(FALSE);
						}
					}
					else if(b1)
					{
							ptMove = ptp - pMove->GetPoint();
					}
					else if(b2)
					{
						ptMove = ptp1 - pMove->GetPoint(FALSE);
					}
					else
						rt = FALSE;
				}
			}
			else
			{
				double lng1;
				CDPoint pttmp;
				pBase->GetPerpendicular(pMove->GetPoint(),ptp,lng);
				b1 = pBase->IsPtOnLineLaser(ptp,pttmp,lng);
				pBase->GetPerpendicular(pMove->GetPoint(FALSE),ptp1,lng1);
				b2 = pBase->IsPtOnLineLaser(ptp1,pttmp,lng);
				if(b1&&b2)
				{
					if(lng < lng1)
					{
						ptMove = ptp - pMove->GetPoint();
					}
					else
					{
						ptMove = ptp1 - pMove->GetPoint(FALSE);
					}
				}
				else if(b1)
				{
						ptMove = ptp - pMove->GetPoint();
				}
				else if(b2)
				{
					ptMove = ptp1 - pMove->GetPoint(FALSE);
				}
				else
					rt = FALSE;
			}
		}break;
	}
*/
	if(type == ARRAY_TO_POLY)
	{
		ptMove.x = 0 - ptMove.x;
		ptMove.y = 0 - ptMove.y;
	}
	return rt;
}

BOOL CMagneticThread::FindExist2Move_L_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng;
	CDraw *pOff1;
	CDPoint ptp,pto;

	pFollow[0]->GetPerpendicular(pBase->GetPoint(),ptp,lng);
	if(lng > ZERO)
	{
		pOff1 = pFollow[0]->Offset(pGrp->GetPoint(),lng);
		pGrp->Intersection(pOff1,pGrp->GetPoint(),pto,ele);
		if(ele.no != 0)
		{
#ifdef _DEBUG
//		pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//		pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
			ptTar = pBase->GetPoint() - pto;
		}
		else
			rt = FALSE;
		delete pOff1;
	}
	else
		rt = FALSE;
	return rt;
}

BOOL CMagneticThread::FindExist2Move_L_LA(CDraw * pFix,CDraw * pMove,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng;
	CDraw *pOff1,*pOff2;
	CDPoint ptp,pto,ptm;
	int type_dir;
	pMove->IsPerpendicular(pFix,ptp,lng,type_dir);
	ptm = pMove->GetNearPoint(ptp);
	lng = ptm.Length(ptp);
	pOff1 = pMove->Offset(ptp,lng);
//	pOff1 = pMove->Move(ptp);
#ifdef _DEBUG
	pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
	ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	ptTar = pto - ptp;

//	delete pOff1;
//	delete pOff2;
	return rt;
}

BOOL CMagneticThread::FindExist2Move_LA_LA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng;
	CDraw *pOff1,*pOff2;
	CDPoint ptp,pto;

	pOff1 = new CCircle(pFollow[1]->GetPoint(),pGrp->GetRadius());
	pOff2 = new CCircle(pBase->GetPoint(),pGrp->GetRadius());
	pOff2->Intersection(pOff1,pGrp->GetCenterPoint(),ptp,ele);
	if(ele.no != 0)
	{
		ptTar = ptp - pGrp->GetCenterPoint();
		if((ptTar.x < -1.e10) || (ptTar.x > 1.e10))
		{
			TRACE(_T("ptTar FindExist2Move_LA_LA %0.2f,%0.2f\n"),ptTar.x,ptTar.y);
		}
	}
	else 
		rt = FALSE;

#ifdef _DEBUG
//			pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//			pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//			pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//			ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	delete pOff1;
	delete pOff2;
	return rt;
}
/////////////////////////////////
//
/////////////////////////////////////
BOOL CMagneticThread::FindExist2Move_A_AL(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	CDraw *pOff1;
	pOff1 = new CLine(pFollow[0]->GetPoint(),pFollow[0]->GetPoint(FALSE));
	CDPoint ptp,pto;
	double lng,lngbt,lngrad,ang;
	pOff1->Move((pGrp->GetCenterPoint().x - pFollow[0]->GetPoint().x),(pGrp->GetCenterPoint().y - pFollow[0]->GetPoint().y));
	pOff1->GetPerpendicular(pBase->GetCenterPoint(),ptp,lng);
#ifdef _DEBUG
			pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	ang = ptp.Angle(pGrp->GetCenterPoint());
	lngrad = pBase->GetRadius() + pGrp->GetRadius();
	lngbt = sqrt((lngrad*lngrad) - (lng * lng));
	pto = ptp.Rotate(ang,lngbt);
#ifdef _DEBUG
			pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	ptTar = pto - pGrp->GetCenterPoint();
	delete pOff1;
	return rt;
}

BOOL CMagneticThread::FindExist2Move_L_AA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng,lngoff,lngmov;
	CDraw *pOff1,*pOff2,*pOff3;
	CDPoint ptp,pto;
	pOff1 = pFollow[0]->Offset(pFollow[1]->GetCenterPoint(),pFollow[1]->GetRadius());
	pGrp->GetPerpendicular(pBase->GetPoint(),ptp,lngoff);
	pGrp->GetPerpendicular(pFollow[1]->GetCenterPoint(),ptp,lngmov);
	pOff2 = pGrp->Offset(pFollow[1]->GetCenterPoint(),lngmov);
	pOff3 = pOff2->Offset(pBase->GetPoint(),lngoff);
	pOff3->Intersection(pOff1,pFollow[1]->GetCenterPoint(),pto,ele);
#ifdef _DEBUG
			pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pOff3->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	delete pOff1;
	delete pOff2;
	delete pOff3;
	if(ele.no != 0)
		ptTar = pto - pFollow[1]->GetCenterPoint();
	else
		rt = FALSE;

	return rt;
}

BOOL CMagneticThread::FindExist2Move(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = FALSE;
	switch(pBase->GetShapeType())
	{
		case ENT_LINE:
		{
			if((pFollow[0]->GetShapeType() == ENT_ARC) && (pFollow[1]->GetShapeType() == ENT_ARC))
			{
				TRACE(_T("case ENT_LINE:-1\n"));
				rt = FindExist2Move_L_AA(pBase,pGrp,pFollow,ptTar);
			}
			else if((pFollow[0]->GetShapeType() == ENT_ARC) && (pFollow[1]->GetShapeType() == ENT_LINE))
			{
				if(pGrp->GetShapeType() == ENT_LINE)
				{
					TRACE(_T("case ENT_LINE:-2\n"));
					rt = FindMove2Exist_L_AL(pBase,pGrp,pFollow,ptTar);
				}
				else
				{
//					TRACE(_T("case ENT_LINE:-3\n"));
					rt = FindExist2Move_LA_LA(pBase,pGrp,pFollow,ptTar);
				}
			}
			else if((pFollow[0]->GetShapeType() == ENT_LINE) && (pFollow[1]->GetShapeType() == ENT_ARC))
			{
				if(pGrp->GetShapeType() == ENT_LINE)
				{
					TRACE(_T("case ENT_LINE:-4\n"));
					rt = FindMove2Exist_L_AL(pBase,pGrp,pFollow,ptTar);
				}
				else
				{
					TRACE(_T("case ENT_LINE:-5\n"));
					rt = FindExist2Move_LA_LA(pBase,pGrp,pFollow,ptTar);
				}
			}
			else
			{
				TRACE(_T("case ENT_LINE:-6\n"));
				rt = FindExist2Move_L_L(pBase,pGrp,pFollow,ptTar);
			}
		}break;
		case ENT_ARC:
		{
			TRACE(_T("case ENT_LINE:-7\n"));
			if(pGrp->GetShapeType() == ENT_LINE)
				rt = FindExist2Move_L_LA(pBase,pGrp,pFollow,ptTar);
			else
				rt = FindExist2Move_A_AL(pBase,pGrp,pFollow,ptTar);
		}break;
	}
	return rt;
}


BOOL CMagneticThread::FindMove2Exist(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	ELEMENT ele;
	BOOL rt = TRUE;
	double lng;
	CDPoint ptp,pto,pttmp;
	CDraw *pOff1,*pOff2;
	switch(pGrp->GetShapeType())
	{
		case ENT_LINE:
		{
//			if(pGrp->GetPoint().Length(pFollow[0]->GetPoint()) < ZERO)
//				return FALSE;


			if((pFollow[0]->GetShapeType() == ENT_ARC) && (pFollow[1]->GetShapeType() == ENT_ARC))
			{
				TRACE(_T("FindMove2Exist-1\n"));
				rt = FindMove2Exist_L_AA(pBase,pGrp,pFollow,ptTar);
			}
			else if((pFollow[0]->GetShapeType() == ENT_ARC) && (pFollow[1]->GetShapeType() == ENT_LINE))
			{
				TRACE(_T("FindMove2Exist-2\n"));
				rt = FindMove2Exist_L_AL(pBase,pGrp,pFollow,ptTar);
			}
			else
			{
				TRACE(_T("FindMove2Exist-3\n"));
				rt = FindMove2Exist_L_L(pBase,pGrp,pFollow,ptTar);
			}
		}break;
		case ENT_ARC:
		{
			if((pFollow[0]->GetShapeType() == ENT_ARC) && (pFollow[1]->GetShapeType() == ENT_ARC))
			{
				TRACE(_T("FindMove2Exist-4\n"));
				rt = FindMove2Exist_A_AA(pBase,pGrp,pFollow,ptTar);
			} // 둘다 원호일때
			else if((pFollow[0]->GetShapeType() == ENT_LINE) && (pFollow[1]->GetShapeType() == ENT_LINE))
			{
				if(pBase->GetShapeType() == ENT_LINE)
				{
					TRACE(_T("FindMove2Exist-5\n"));
					rt = FindMove2Exist_AL_L(pBase,pGrp,pFollow,ptTar);
				}
				else
				{
					TRACE(_T("FindMove2Exist-6\n"));
					rt = FindMove2Exist_AA_L(pBase,pGrp,pFollow,ptTar);
				}
			}
			else if(pFollow[0]->GetShapeType() == ENT_LINE)
			{
				TRACE(_T("FindMove2Exist-7\n"));
				rt = FindMove2Exist_AL_L(pBase,pGrp,pFollow,ptTar);
			}
		}break;
	}
	return rt;
}

///////////////////////////////
// 그룹 끝점에서 배열점을 찾고 따라가야할 요소가 직선 일때
//////////////////////////////////
BOOL CMagneticThread::FindMove2Exist_L_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng;
	CDraw *pOff1;
	CDPoint ptp;

	pFollow[0]->GetPerpendicular(pGrp->GetPoint(),ptp,lng);
	pOff1 = pFollow[0]->Offset(pGrp->GetPoint(),lng);
	pBase->Intersection(pOff1,pGrp->GetPoint(),ptp,ele);
#ifdef _DEBUG
//	pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//	ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	if(ele.no == 0)
		rt = FALSE;
	else
		ptTar = ptp - pGrp->GetPoint();
	delete pOff1;
	return rt;
}

///////////////////////////////
// 그룹 끝점에서 배열점을 찾고 따라가야할 요소가 원호 일때
//////////////////////////////////
BOOL CMagneticThread::FindMove2Exist_L_AA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng;
	CDraw *pOff1,*pOff2,*pOff3;
	CDPoint ptp,pto;
	pOff1 = pFollow[0]->Offset(pGrp->GetPoint(),pFollow[1]->GetRadius());
	pBase->GetPerpendicular(pFollow[1]->GetCenterPoint(),ptp,lng);
	pOff2 = pBase->Offset(pFollow[1]->GetCenterPoint(),lng);

	pBase->GetPerpendicular(pGrp->GetPoint(),ptp,lng);
	pOff3 = pOff2->Offset(ptp,lng);
	pOff3->Intersection(pOff1,ptp,pto,ele);
	if(ele.no != 0)
	{
		ptTar = pto - pFollow[1]->GetCenterPoint();

#ifdef _DEBUG
//			pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//			pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//			pOff3->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//			pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	}
	else
		rt = FALSE;
	delete pOff1;
	delete pOff2;
	delete pOff3;
	return rt;
}

///////////////////////////////
// 그룹 끝점에서 배열점을 찾고 따라가야할 요소가 원호 이고 끝점과 일치 할때
//////////////////////////////////
BOOL CMagneticThread::FindMove2Exist_L_AL(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng;
	CDraw *pOff1,*pOff2;
	CDPoint ptp;
	pBase->GetPerpendicular(pFollow[1]->GetPoint(),ptp,lng);
	pOff1 = pBase->Offset(ptp,lng);
	pBase->GetPerpendicular(pGrp->GetPoint(),ptp,lng);
	pOff2 = pOff1->Offset(pGrp->GetPoint(),lng);
	pOff2->Intersection(pFollow[0],pFollow[1]->GetPoint(),ptp,ele);
#ifdef _DEBUG
//			pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//			pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//			ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	if(ele.no == 2)
	{
		ptTar = ptp - pFollow[1]->GetPoint();
	}
	else
		rt = FALSE;
	delete pOff1;
	delete pOff2;

	return rt;
}

BOOL CMagneticThread::FindMove2Exist_AL_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng,ang;
	CDraw *pOff1;
	CDPoint ptp,pto,pttmp;
	BOOL rt1,rt2;
	pBase->GetPerpendicular(pGrp->GetCenterPoint(),pto,lng);
	ang = pGrp->GetCenterPoint().Angle(pto);
	ptp = pGrp->GetCenterPoint().Rotate(ang,pGrp->GetRadius());
	rt1 = pBase->IsPtOnLineLaser(pto,pttmp,lng);
	rt2 = pGrp->IsPtOnLineLaser(ptp,pttmp,lng);
	if(rt1 && rt2)
	{ //원호 중심과 만날때
		pFollow[0]->GetPerpendicular(ptp,pttmp,lng);
		pOff1 = pFollow[0]->Offset(ptp,lng);
	}
	else
	{
		CDPoint pt1,pt2;
		pBase->GetPerpendicular(pGrp->GetStartPoint(),pt1,lng);
		pBase->GetPerpendicular(pGrp->GetEndPoint(),pt2,lng);
		if(pGrp->GetStartPoint().Length(pt1) < pGrp->GetEndPoint().Length(pt2))
			pto =pt1;
		else
			pto = pt2;
		pFollow[0]->GetPerpendicular(pto,pttmp,lng);
		pOff1 = pFollow[0]->Offset(pto,lng);
	}
#ifdef _DEBUG
//		pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//		ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//		pttmp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif


	pBase->Intersection(pOff1,pto,ptp,ele);
	if(ele.no == 0)
		rt= FALSE;
	pGrp->Intersection(pOff1,pto,pto,ele);
#ifdef _DEBUG
//pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	if(ele.no != 0)
	{
		ptTar = ptp - pto;
	}
	else
		rt= FALSE;

	delete pOff1;
	return rt;
}

BOOL CMagneticThread::FindMove2Exist_AA_L(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{

	BOOL rt = TRUE;
	ELEMENT ele;
	CDPoint ptp,pto,pttmp;
	double lng,lngoff,lngmov;
	CDraw *pOff1,*pOff2;
	pOff1 = pBase->Offset(pGrp->GetCenterPoint(),pGrp->GetRadius());
	pFollow[0]->GetPerpendicular(pGrp->GetCenterPoint(),ptp,lngoff);
	pOff2 = pFollow[0]->Offset(pGrp->GetCenterPoint(),lngoff);
	pOff2->Intersection(pOff1,pGrp->GetCenterPoint(),pto,ele);
	if(ele.no != 0)
	{
		ptTar = pto - pGrp->GetCenterPoint();
	}
	else
		rt= FALSE;

#ifdef _DEBUG
//			pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//			pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//			pFollow[1]->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//			pFollow[0]->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//			pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//			ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif

	delete pOff1;
	delete pOff2;
//	delete pOff3;
	return rt;
}

BOOL CMagneticThread::FindMove2Exist_A_AA(CDraw * pBase,CDraw * pGrp,CDraw ** pFollow,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng,ang;
	CDraw *pOff1,*pOff2;
	CDPoint ptp,pto;
	ptp = pGrp->GetCenterPoint();
	lng = pFollow[0]->GetCenterPoint().Length(pGrp->GetCenterPoint());
	pOff1 = pFollow[0]->Offset(ptp,lng - pFollow[0]->GetRadius());
	lng = pBase->GetCenterPoint().Length(pGrp->GetCenterPoint());
	double lng1 = lng - (pBase->GetRadius() + pGrp->GetRadius());
	pOff2 = pBase->Offset(ptp,lng - pBase->GetRadius() - lng1);
	pOff2->Intersection(pOff1,ptp,pto,ele);
	if(ele.no == 0)
		rt = FALSE;
	else
	{
		ptTar = pto - ptp;
	}
#ifdef _DEBUG
			pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			pto.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	delete pOff1;
	delete pOff2;
	return rt;
}

CDPoint CMagneticThread::SetDoubleDetected(int type,CDraw * pProd,CDraw * pProd2,CDraw * pArr,CDraw * pArr2)
{
	ELEMENT ele;
	CDPoint ptp1,ptp2,ptTar,ptinttar,ptintorg,pt1,pt2,ptm;
	CCircle cir1,cir2;
	CDraw * pProMove,* pProMove2;
	double lng,ang;
	switch(type)
	{
		case 0:
		{
			double lng,ang;
			CDraw * Find[2];
//					pArr->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
///					pArr2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
//					pProd->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//					pProd2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			pArr->Intersection(pArr2,pArr->GetPoint(),ptinttar,ele);

			if(pProd->GetShapeType() == ENT_LINE)
				pt1 = pProd->GetPoint();
			else
			{
				pArr->GetPerpendicular(pProd->GetCenterPoint(),pt1,lng);
				ang = pProd->GetCenterPoint().Angle(pt1);
				pt1 = pProd->GetCenterPoint().Rotate(ang,pProd->GetRadius());
			}

			if(pProd2->GetShapeType() == ENT_LINE)
				pt2 = pProd2->GetPoint();
			else
			{
				pArr2->GetPerpendicular(pProd2->GetCenterPoint(),pt2,lng);
				ang = pProd2->GetCenterPoint().Angle(pt2);
				pt2 = pProd2->GetCenterPoint().Rotate(ang,pProd2->GetRadius());
			}

		//			pFind[0]->GetPerpendicular(pt1,ptp1,lng);
		//			pFind[1]->GetPerpendicular(pt2,ptp2,lng);
			ptp1 = pArr->GetPoint();
			ptp2 = pArr2->GetPoint();

			Find[0] = pArr->CreateEle();
			Find[1] = pArr2->CreateEle();
			Find[0]->Move(pt1.x - ptp1.x,pt1.y - ptp1.y);
			Find[1]->Move(pt2.x - ptp2.x,pt2.y - ptp2.y);
//					Find[0]->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
//					Find[1]->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			Find[0]->Intersection(Find[1],Find[0]->GetPoint(),ptintorg,ele);
			if(ele.no == 0)
			{
				ptintorg.x = ptintorg.y = 0;
				ptinttar.x = 0; ptinttar.y = 0;
			}
#ifdef _DEBUG
		//			ptinttar.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
		//			ptintorg.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
	delete Find[0];
	delete Find[1];
		}break;
		case 1:
		{
#ifdef _DEBUG
			pArr->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pArr2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			pProd->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pProd2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
			switch(pProd->GetShapeType())
			{
				case ENT_LINE:
				{
					switch(pArr->GetShapeType())
					{
						case ENT_LINE:
						{
							pProd->GetPerpendicular(pArr->GetPoint(),pt1,lng);
							ptm = pArr->GetPoint() -  pt1;
							m_pt2nd += ptm;
							Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);
							return ptTar;
						}break;
						case ENT_ARC:
						{
							pProd->GetPerpendicular(pArr->GetCenterPoint(),pt1,lng);
							ang = pArr->GetCenterPoint().Angle(pt1);
							pt2= pArr->GetCenterPoint().Rotate(ang,pArr->GetRadius());
							ptm = pt2 - pt1;
							m_pt2nd += ptm;
							Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);
						}break;
					}
				}break;
				case ENT_ARC:
				{
					switch(pArr->GetShapeType())
					{
						case ENT_LINE:
						{
							cir1.SetOriginPoint(pArr->GetPoint());
							cir1.SetRadius(pProd->GetRadius());
//		cir1.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
						}break;
					}
				}break;
			}

			switch(pProd2->GetShapeType())
			{
				case ENT_LINE:
				{
					switch(pArr2->GetShapeType())
					{
						case ENT_LINE:
						{
							pProMove = pProd->CreateEle();
							ptm = pArr2->GetPoint() - pProMove->GetPoint();
							pProMove->Move(ptm);
							pProd2->Intersection(pProMove,ptm,pt1,ele);
							if(ele.no != 0)
							{
								ptm = pArr2->GetPoint() - pt1;
								m_pt2nd += ptm;
								Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);
							}
							delete pProMove;
						}break;
					}
				}break;
				case ENT_ARC:
				{
					switch(pArr2->GetShapeType())
					{
						case ENT_LINE:
						{
							cir2.SetOriginPoint(pArr2->GetPoint());
							cir2.SetRadius(pProd2->GetRadius());
//		cir2.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
							cir1.Intersection(&cir2,pProd->GetCenterPoint(),pt1,ele);
							if(ele.no != 0)
							{
				#ifdef _DEBUG
								pt1.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
				#endif
								ptm = pt1 - pProd->GetCenterPoint();
								m_pt2nd += ptm;
								Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);
							}
						}break;
					}
				}break;
			}
		}break; // case 1
		////////////////////////////////////////////////////////////////////////
// 1.두번째 이동 요소에 가까운 점을 배열2에서 찾는다.
// 2.1에서 찾은 점을 기준으로 수직점을 얻는다.
///////////////////////////////////////////////////////////////////////
		case 2:
		{
#ifdef _DEBUG
			pArr->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pArr2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			pProd->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pProd2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
			double lngs,lnge;
			CDPoint pts,pte,ptm,ptOrg,ptOrg2;
			pt1 = pArr2->GetPoint();
			pt2 = pArr2->GetPoint(FALSE);
			pProd2->GetPerpendicular(pt1,pts,lngs);
			pProd2->GetPerpendicular(pt2,pte,lnge);
			if(lngs < lnge)
			{
				ptOrg = pt1;
				ptm = pt1 - pts;
			}
			else
			{
				ptOrg = pt2;
				ptm = pt2 - pte;
			}
			m_pt2nd += ptm;
			Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);

			CDraw * ptmpDraw = pProd2->CreateEle();
			pt1 = pProd->GetPoint();
			pt2 = pProd->GetPoint(FALSE);
			pArr->GetPerpendicular(pt1,pts,lngs);
			pArr->GetPerpendicular(pt2,pte,lnge);
			if(lngs < lnge)
			{
				ptm = pt1 - ptOrg;
				ptintorg = pt1;
			}
			else
			{
				ptm = pt2 - ptOrg;
				ptintorg = pt2;
			}
			ptmpDraw->Move(ptm);
//			ptmpDraw->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));

			pArr->Intersection(ptmpDraw,ptintorg,ptinttar,ele);
			if(ele.no == 0)
			{
				ptintorg.x = ptintorg.y = 0;
				ptinttar.x = 0; ptinttar.y = 0;
			}

			delete ptmpDraw;
		}break;
		case 3:
		{
#ifdef _DEBUG
			pArr->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pArr2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
			pProd->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
			pProd2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
#endif
			switch(pProd->GetShapeType())
			{
				case ENT_LINE:
				{
					switch(pArr->GetShapeType())
					{
						case ENT_LINE:
						{
							pProd->GetPerpendicular(pArr->GetPoint(),pt1,lng);
							ptm = pArr->GetPoint() -  pt1;
							m_pt2nd += ptm;
							Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);
							return ptTar;
						}break;
						case ENT_ARC:
						{
							pProd->GetPerpendicular(pArr->GetCenterPoint(),pt1,lng);
							ang = pArr->GetCenterPoint().Angle(pt1);
							pt2= pArr->GetCenterPoint().Rotate(ang,pArr->GetRadius());
							ptm = pt2 - pt1;
							m_pt2nd += ptm;
							Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);
						}break;
					}
				}break;
				case ENT_ARC:
				{
					switch(pArr->GetShapeType())
					{
						case ENT_LINE:
						{
							cir1.SetOriginPoint(pArr->GetPoint());
							cir1.SetRadius(pProd->GetRadius());
//		cir1.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
						}break;
					}
				}break;
			}

			switch(pProd2->GetShapeType())
			{
				case ENT_LINE:
				{
					switch(pArr2->GetShapeType())
					{
						case ENT_LINE:
						{
							pProMove = pProd->CreateEle();
							ptm = pArr2->GetPoint() - pProMove->GetPoint();
							pProMove->Move(ptm);
							pProd2->Intersection(pProMove,ptm,pt1,ele);
							if(ele.no != 0)
							{
								ptm = pArr2->GetPoint() - pt1;
								m_pt2nd += ptm;
								Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);
							}
							delete pProMove;
						}break;
					}
				}break;
				case ENT_ARC:
				{
					switch(pArr2->GetShapeType())
					{
						case ENT_LINE:
						{
							cir2.SetOriginPoint(pArr2->GetPoint());
							cir2.SetRadius(pProd2->GetRadius());
//		cir2.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
							cir1.Intersection(&cir2,pProd->GetCenterPoint(),pt1,ele);
							if(ele.no != 0)
							{
				#ifdef _DEBUG
								pt1.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
				#endif
								ptm = pt1 - pProd->GetCenterPoint();
								m_pt2nd += ptm;
								Calculate_Matrix_Translate_Group(m_pt2nd,0,FALSE,FALSE);
							}
						}break;
					}
				}break;
			}
		}break; //case 3
	}
	ptTar = ptintorg - ptinttar;
	return ptTar;
}


BOOL CMagneticThread::FindLineFollow_Array(int typeapp, CDraw * pFix,CDraw * pMove,CDraw * pFollow,CDraw * p1stMove,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	ELEMENT ele;
	double lng;
	CDraw *pOff1,*pOff2;
	CDPoint ptp,ptm,pti,pt1,pt2;
	int no,type_dir;
	CDPoint ptfm,ptfn,pto;

	if(p1stMove->GetShapeType() == ENT_LINE)
	{
		pFollow->IsPerpendicular(p1stMove,pt1,lng,type_dir);
		pOff1 = pFollow->Offset(p1stMove->GetPoint(),0);
	}
	else
	{
		pFollow->IsPerpendicular(p1stMove,pt1,lng,type_dir);
		if(type_dir == NEARPOINT_CENTER)
		{
			pOff1 = pFollow->Offset(p1stMove->GetCenterPoint(),p1stMove->GetRadius());
			pt1 = p1stMove->GetCenterPoint();
		}
		else
			pOff1 = pFollow->Offset(p1stMove->GetPoint(),0);
	}
	#ifdef _DEBUG
		pt1.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
		pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
	#endif
/////////////////////////
	if(pMove->GetShapeType() == ENT_LINE)
	{
		pFix->IsPerpendicular(pMove,pt2,lng,type_dir);
	#ifdef _DEBUG
		pt2.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
	#endif
		if(type_dir == NEARPOINT_CENTER)
		{
			pt2 = pMove->GetNearPoint(pt2);
		}
		else
		{
			pt2 = pMove->NearPoint(&pt2,no);
		}
		pOff2 = pFix->Offset(pMove->GetPoint(),0);
	}
	else
	{
		pFix->IsPerpendicular(pMove,pt2,lng,type_dir);
		if(type_dir == NEARPOINT_CENTER)
		{
			pOff2 = pFix->Offset(pMove->GetCenterPoint(),pMove->GetRadius());
			pt2 = pMove->GetCenterPoint();
		}
		else
		{
			pt2 = pMove->NearPoint(&pt2,no);
			pOff2 = pFix->Offset(pMove->GetPoint(),0);
		}
	}
	#ifdef _DEBUG
		pt2.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
		pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
	#endif

	ptm = pt2 - pt1;
	pOff1->Move(ptm);
	ptp = pOff1->Intersect(pOff2,pt2,no,lng);
	if(typeapp == POLY_TO_ARRAY)
			ptTar = ptp - pt2;
	else
			ptTar = pt2 - ptp;

	#ifdef _DEBUG
		pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
		ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
	#endif

	delete pOff1;
	delete pOff2;
	if(no == 0)
		rt = FALSE;
#if 0

						pOff1 = pFollow->Offset(p1stMove->GetCenterPoint(),p1stMove->GetRadius());
						ptTar = pMove->GetCenterPoint() - p1stMove->GetCenterPoint();
						pOff1->Move(ptTar);
						pOff2 = pFix->Offset(pMove->GetCenterPoint(),pMove->GetRadius());
						ptp = pOff1->Intersect(pOff2,pMove->GetCenterPoint(),no,lngoff);
						ptm = pMove->GetCenterPoint();
						if(typeapp == POLY_TO_ARRAY)
							ptTar = ptp - ptm;				
						else
							ptTar = ptm - ptp;				

	if(pFollow->GetShapeType() == ENT_LINE)
	{
		switch(type_dir)
		{
			case NEARPOINT_START:
			case NEARPOINT_END:
			{
				if(type_dir == NEARPOINT_START)
					ptm = pMove->GetPoint();
				else
					ptm = pMove->GetPoint(FALSE);
				ptp = pFollow->GetNearPoint(ptm);
				lng = ptp.Length(ptm);
				pOff1 = pFollow->Offset(ptm,lng);
				ptp = pOff1->Intersect(pFix,ptm,no,lng);

	#ifdef _DEBUG
		ptm.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
		pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
		ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
	#endif
			if(typeapp = POLY_TO_ARRAY)
					ptTar = ptm - ptp;
			else
					ptTar = ptp - ptm;

				delete pOff1;
			}break;
			case NEARPOINT_CENTER:
			{
				double ang;
				ptp = pFollow->GetNearPoint(pMove->GetCenterPoint());
				lng = pMove->GetCenterPoint().Length(ptp);
				pOff1 = pFollow->Offset(pMove->GetCenterPoint(),lng);
				pOff2 = pFix->Offset(pMove->GetCenterPoint(),pMove->GetRadius());
				ptp = pOff1->Intersect(pOff2,pMove->GetCenterPoint(),no,lng);

				if(typeapp == POLY_TO_ARRAY)
					ptTar = ptp - pMove->GetCenterPoint();				
				else
					ptTar = pMove->GetCenterPoint() - ptp;				

	#ifdef _DEBUG
		pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
		pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
		ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
	#endif
	/*
				pOff1 = pMove->Offset(pFix->GetPoint(),lng);
				ptp = pOff1->GetNearPoint(ptp);
				ptm = pFollow->GetNearPoint(ptp);
				lng = ptm.Length(ptp);
				pOff2 = pFollow->Offset(ptp,lng);
				pti = pMove->Intersect(pOff2,ptp,no,lng);
	*/
				delete pOff1;
				delete pOff2;
			}break;
		}
	}
	else
	{ // follow = arc
		switch(type_dir)
		{
			case NEARPOINT_START:
			case NEARPOINT_END:
			{
				double tmplng;
				if(type_dir == NEARPOINT_START)
					ptm = pMove->GetPoint();
				else
					ptm = pMove->GetPoint(FALSE);
				lng = ptp.Length(ptm);
				if(typeapp == ARRAY_TO_POLY)
					pto = ptm - ptp;
				else
					pto = ptp - ptm;
				ptfm = pFollow->Intersect(p1stMove,ptp,no,tmplng);
				ptfn = pFix->GetNearPoint(ptfm);
/*	#ifdef _DEBUG
		ptm.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
		ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
		ptfm.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
		ptfn.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
	#endif
*/
				tmplng = ptfm.Length(ptfn);
				pOff1 = pFix->Offset(ptfm,tmplng);
				ptfn = ptfm + pto;
				pOff2 = pOff1->Offset(ptfn,lng);
				ptm = pFollow->Intersect(pOff2,ptfm,no,tmplng);
/*
#ifdef _DEBUG
		pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
		pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
		ptm.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
		ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
#endif
*/
				ptTar = ptm - ptfm;
				delete pOff1;
				delete pOff2;
			}break;
			case NEARPOINT_CENTER:
			{
				int tmp_dir;
				double lngoff;
				switch(p1stMove->GetShapeType())
				{
					case ENT_LINE:
					{
						pFollow->IsPerpendicular(p1stMove,ptm,lng,tmp_dir);
						ptp = pFix->GetNearPoint(ptm);
						lng = ptp.Length(ptm);
						pOff1 = pFix->Offset(ptm,lng);

						ptp = pFix->GetNearPoint(pMove->GetCenterPoint());
						lngoff = pMove->GetCenterPoint().Length(ptp) - pMove->GetRadius();
						pOff2 = pOff1->Offset(ptp,lngoff);
						ptp = pFollow->Intersect(pOff2,ptp,no,lngoff);
		#ifdef _DEBUG
				pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
				pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
				ptm.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
				ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
		#endif
						if(typeapp == POLY_TO_ARRAY)
							ptTar = ptp - ptm;				
						else
							ptTar = ptm - ptp;				
					}break;
					case ENT_ARC:
					{
						pOff1 = pFollow->Offset(p1stMove->GetCenterPoint(),p1stMove->GetRadius());
						ptTar = pMove->GetCenterPoint() - p1stMove->GetCenterPoint();
						pOff1->Move(ptTar);
						pOff2 = pFix->Offset(pMove->GetCenterPoint(),pMove->GetRadius());
						ptp = pOff1->Intersect(pOff2,pMove->GetCenterPoint(),no,lngoff);
						ptm = pMove->GetCenterPoint();
						if(typeapp == POLY_TO_ARRAY)
							ptTar = ptp - ptm;				
						else
							ptTar = ptm - ptp;				
		#ifdef _DEBUG
				pOff1->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
				pOff2->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
				ptm.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
				ptp.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
		#endif
						delete pOff1;
						delete pOff2;
					}break;
				}
			}break;
		}
	}
#endif
	return rt;
}

BOOL CMagneticThread::MoveFollowToOrigin(int type,CDraw * pFix,CDraw * pMove,CDraw * pFollow,CDraw * p1stMove,CDPoint & ptTar)
{
	BOOL rt = TRUE;
	double lng,lng1;
	CDPoint ptp,ptp1,ptm,ptBase;
	CDraw * pProMove,*pOff1,*pOff2;
	ELEMENT ele;
	pProMove = NULL;

/*	if(type == POLY_TO_ARRAY)
		rt = FindLineFollow_Array(pFix,pMove,pFollow,p1stMove,ptTar);
	else
		rt = FindLineFollow(pFix,pMove,pFollow,p1stMove,ptTar);
*/
	rt = FindLineFollow_Array(type,pFix,pMove,pFollow,p1stMove,ptTar);
/*
	if(rt == TRUE)
	{
		if(type == ARRAY_TO_POLY)
		{
			ptTar.x = 0. - ptTar.x;
			ptTar.y = 0. - ptTar.y;
		}
//			if(ptTar.Length(CDPoint(0,0)) > (m_gap*2))
//			rt = FALSE;
	}
*/	
	return rt;
}



void CMagneticThread::Calculate_Matrix_Translate_Group(CDPoint point,double ang ,BOOL xm ,BOOL ym)
{
		g_Get_Matrix_identity();
		g_Get_Matrix_accumtranslate(point.x,point.y,0);
		if(xm == TRUE)
			g_Get_Matrix_accummirror_X();
		if(ym == TRUE)
			g_Get_Matrix_accummirror_Y();
		g_Get_Matrix_accumrotateZ(ang);
		g_Get_Matrix_accumtranslate(-m_ptCenCl.x,-m_ptCenCl.y,0);

		CPolyLine * pTar;
		POSITION pos;
		pos = m_ListGroup.GetHeadPosition();
		while (pos != NULL)
		{
			pTar = (CPolyLine*)m_ListGroup.GetNext(pos);
			pTar->Translate(0,0,1,1,0,0,0,FALSE,FALSE);
//			if((xm + ym) == 1)
//				pTar->Adjust_Mirror();
			}
		m_ptCenCl = point;
		g_Get_Matrix_identity();
}

void CMagneticThread::Calculate_Matrix_Translate(CDPoint point,double ang ,BOOL xm ,BOOL ym)
{
	if(m_pChoicePoly)
	{
		g_Get_Matrix_identity();
		g_Get_Matrix_accumtranslate(point.x,point.y,0);
		if(xm == TRUE)
			g_Get_Matrix_accummirror_X();
		if(ym == TRUE)
			g_Get_Matrix_accummirror_Y();
		g_Get_Matrix_accumrotateZ(ang);
		g_Get_Matrix_accumtranslate(-m_ptCenCl.x,-m_ptCenCl.y,0);
		m_pChoicePoly->Translate(0,0,1,1,ang,0,0,FALSE,FALSE);
		if((xm + ym) == 1)
			m_pChoicePoly->Adjust_Mirror();

		m_ptCenCl = point;
		g_Get_Matrix_identity();
	}
}



