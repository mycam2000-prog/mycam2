#include "stdafx.h"
#include "createDraw.h"
//#include <afxmt.h>
#include <time.h>

#include "resource.h"
#include "global.h"
#include "../mydraw/global_draw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

/*
__forceinline HMODULE get_my_module_handle( void )
{
 static int s_module_marker = 0;
 MEMORY_BASIC_INFORMATION memory_basic_information;
 if( !VirtualQuery( &s_module_marker, &memory_basic_information, sizeof( memory_basic_information ) ) )
 {
  return NULL;
 }
 return (HMODULE)memory_basic_information.AllocationBase;
}
*/

char* String2Char(CString str)
{
    char *szStr = NULL;
#if defined(UNICODE) || defined(_UNICODE)
    int nLen = str.GetLength() + 1;
    TCHAR *tszTemp = NULL;
    tszTemp = new TCHAR[nLen];
    memset(tszTemp, 0x00, nLen*sizeof(TCHAR));
		_tcscpy(tszTemp, str);
    // Get size (실제사용되는바이트사이즈)
    int nSize = WideCharToMultiByte(CP_ACP, 0, tszTemp, -1, NULL, NULL, NULL, NULL);
    szStr = new char[nSize];
    memset(szStr, 0x00, nSize);
    WideCharToMultiByte(CP_ACP, 0, tszTemp, -1, szStr, nSize, NULL, NULL);
    if(tszTemp)
    {
        delete [] tszTemp;
        tszTemp = NULL;
    }
#else
    int nLen = str.GetLength() + 1;
    szStr = new char[nLen];
    memset(szStr, 0x00, nLen);
    strcpy(szStr, str);
#endif
    return szStr;
}

CCreateDraw::CCreateDraw()
{
	//LogWrite(_T("CCreateDraw"),_T("Start"));
	m_mode = 0;
	m_iLBtnCount = 0;
	m_cntSel = 0;
	bSnapSpecial = FALSE;  //  SNAP mode를 P/G가 지정한데로 TRUE이면 snapmode FALSE이면 G_Snap
  bFindedEnt = FALSE;   //  반드시 요소를 선택해야 된다.
	m_bZoom = FALSE;
	m_pFind1st = m_pSel = m_pDraw = NULL;
	m_bIsRulerFlag = false;
//	m_bRbutton_tool = 0;
//	m_modeSelect = -1;
	m_pt1st = CDPoint(0,0,0);
	m_pt2nd = CDPoint(0,0,0);
	m_pt3rd = CDPoint(0,0,0);
	m_mask = MY_MASK_NONE;
	m_hdcView = NULL;
	m_hglrc = NULL;
	m_pDrawInt =NULL;
	m_pFind1st = NULL;
	m_pFind2nd = NULL;
	m_pFind3rd = NULL;
	m_pSel = NULL;
	m_pDraw = NULL;
	m_noIntClick = 0;
	m_mode = 0;
	m_cnt = 0;
	m_nMaxGap = g_Get_Select_Length();
	m_absInc = 0;
	m_itemmask = MY_MASK_ALL;
	m_pPointThread_1 = NULL;
	m_pPointThread_2 = NULL;
	m_pPointThread_3 = NULL;
	m_pFinderThread = NULL;
	m_pThreadEle = NULL;
	m_bDrawSnap = FALSE;
	m_ArrSnap.RemoveAll();

	m_bDrawSnap = FALSE;

	//	g_pViewProperty->bDrawCallList = false;
//	InitSet();
}


/*void CCreateDraw::BDLL_SetHandle(HWND hWnd, int MessageID)
{
 if (!hWnd)
        PostMessage (hWnd, MessageID, 1, 2);
}
*/
/* 
파일의 dll이나 exe 에 대한 버전 정보를 가져오는데 있어 특정 Flag만 리턴되는 경우가 있습니다.
2010 버전에서는 특정 flag가 리턴 되지 않는 일이 발생합니다. (6.0에서는 확인해보지 않았습니다.)
제가 테스트해보니 2010 버전의 *rc 파일에서는 몇가지의 flag가 삭제 되어 있습니다.
 
즉, 해결방법은 *.rc 파일에 flag를 강제적으로 define 해야합니다.
 
먼저  VerQueryValue 함수에 flag를 "Comments" 주고 가져오면 null이 리턴 됩니다. (특정 flag를 리턴 받아보시기 바랍니다.)
 
2010에서는 현재 아래와 같은 것만 적용이 됩니다.
CompanyName, FileDescription, FileVersion, InternalName, LegalCopyright, OriginalFilename, ProductName, ProductVersion
 
특정 flag를 넣기 위해
*.rc 파일을 열어 "StringFileInfo"를 검색합니다.
 
검색하면
BEGIN
    BLOCK "StringFileInfo"
    BEGIN
        BLOCK "041204b0"
        BEGIN
            VALUE "CompanyName", "HyVision System"
            VALUE "FileDescription", "HVS_Platform"
            VALUE "FileVersion", "1.0.0.1"
            VALUE "InternalName", "HVSBase.exe"
            VALUE "LegalCopyright", "TODO: (c) <HyVison System>.  모든 권리 보유."
            VALUE "OriginalFilename", "HVSBase.exe"
            VALUE "ProductName", "TODO: <HVS_Platform>"
            VALUE "ProductVersion", "1.0.0.1"
            VALUE "ItemName", "HVSPlatform"
            VALUE "Comments", "HyVision System Integration Platform"
        END
    END
    BLOCK "VarFileInfo"
    BEGIN
        VALUE "Translation", 0x412, 1200
    END
END
 
이런식으로 검색 결과가 나올 것인데 중간에 "Comments"를 넣어주면 Comments flag를 주어 값을 가져 올 수 있습니다.
 
 
추가로 직접 만든 함수가 있으니 가져다가 쓰시면 될 것 같습니다.
 

CString GetFileVersionInformation(CString strFileName, CString strFlag)
{
 struct LANGANDCODEPAGE {
  WORD wLanguage;
  WORD wCodePage;
 } *lpTranslate;
 DWORD dwSize = GetFileVersionInfoSize( strFileName , 0 );
 char * buffer = new char[dwSize];
 memset(buffer, 0, dwSize);
 GetFileVersionInfo( strFileName, 0, dwSize, buffer);
 UINT cbTranslate;
 UINT dwBytes;
 LPBYTE lpBuffer = NULL;
 VerQueryValue(buffer, TEXT("\\VarFileInfo\\Translation"), (LPVOID*)&lpTranslate, &cbTranslate);
 if(cbTranslate != 0) // 버전 정보가 없을 경우 "
 {
  CString strSub;
  strSub.Format("\\StringFileInfo\\%04x%04x\\%s", lpTranslate[0].wLanguage, lpTranslate[0].wCodePage, strFlag);
  VerQueryValue(buffer, (LPTSTR)(LPCTSTR)strSub, (LPVOID*)&lpBuffer, &dwBytes); 
 }
 
 CString strReturn;
 strReturn.Format("%s", lpBuffer);
 delete [] buffer;
 return strReturn;
}
 
 
ex)
TCHAR szPath[MAX_PATH];
 ::GetModuleFileName(::AfxGetInstanceHandle(), szPath, _MAX_PATH);
 
 CString strTemp1 = GetFileVersionInformation(szPath, "FileVersion");
 CString strTemp2 = GetFileVersionInformation(szPath, "InternalName");
 CString strTemp3 = GetFileVersionInformation(szPath, "OriginalFilename");
 CString strTemp4 = GetFileVersionInformation(szPath, "ProductVersion");
 CString strTemp5 = GetFileVersionInformation(szPath, "ProductName");
 CString strTemp6 = GetFileVersionInformation(szPath, "Comments");
 CString strTemp7 = GetFileVersionInformation(szPath, "CompanyName");
 
 
[출처] MFC File Version 및 file 정보 얻기(exe, dll, *.*)|작성자 시퐁
*/

CCreateDraw::~CCreateDraw()
{
	//LogWrite(_T("CCreateDraw"),_T("End\n"));
	SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_68);
//	m_modeSelect = m_bRbutton_tool = 0;
/*
	if(m_pFinderThread)
	{
		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pFinderThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
//				m_pTransferThread->ResumeThread();
				m_bIsExit = true;
        int supendCount;
        do{//재실행이 됨을 보장한다.
            supendCount = m_pFinderThread->ResumeThread();
        }while(supendCount > 0);
				Sleep(100);
//				SetEvent(m_hFinderAbortEvent);
//				TerminateThread(m_pFinderThread->m_hThread,nExitCode);
		}
	}
*/
//	g_SendMessageGL_VIEW(RULER_ON,NULL);
	FindThreadEnd();
	Clear();
};

void CCreateDraw::Clear()
{
	m_ArrSnap.RemoveAll();
	ClearAllSelected(&m_ArrSel);
	RemoveNoneSel();
	RemoveAll_MultiData();
//	RemoveAll_PointData(&m_Arr);
	if(m_pDArray)
		m_pDArray->ClearAllFlag();
	if(m_pFind1st)
	{
		m_pFind1st->ClearSelect(TRUE);
		m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pFind1st = NULL;
	}
	if(m_pFind2nd)
	{
		m_pFind2nd->ClearSelect(TRUE);
		m_pFind2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pFind2nd = NULL;
	}
	if(m_pFind3rd)
	{
		m_pFind3rd->ClearSelect();
		m_pFind3rd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pFind3rd = NULL;
	}
	if(m_pSel)
	{
		m_pSel->ClearSelect(TRUE);
		m_pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pSel = NULL;
	}
	if(m_pDrawInt)
	{
		m_pDrawInt->ClearSelect(TRUE);
		m_pDrawInt->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pDrawInt = NULL;
	}
}

void CCreateDraw::SetSnapZero()
{
	m_pView->snap &= 0xffff0000;
}

UINT CCreateDraw::GetSnap()
{
	UINT rt;
	rt = m_pView->snap & 0xffff;
	if(rt == 0)
	{
		rt = m_pView->snap & 0xffff0000;
		rt >>= 16;
	}
	return rt;
}

void CCreateDraw::AddSnapCenterPoint(CDraw * pCircle)
{
	CDraw * pDraw;
	int size = m_ArrSnap.GetSize();
	for(int i=0; i < size; i++)
	{
		pDraw = (CDraw*)m_ArrSnap.GetAt(i);
		if(pDraw == pCircle)
			return;
	}
	m_ArrSnap.Add(pCircle);
}

CDraw * CCreateDraw::FindSnapCenterPoint(CDPoint ptPick,double gap)
{
//	BOOL rt;
	CDraw * pDraw;
	CDPoint ptCen;
	int size = m_ArrSnap.GetSize();
	for(int i=0; i < size; i++)
	{
		pDraw = (CDraw*)m_ArrSnap.GetAt(i);
		ptCen = pDraw->GetCenterPoint();
		if(ptCen.Find(GetViewProperty(),ptPick,gap) == TRUE)
			return pDraw;

	}
	return NULL;
}

void CCreateDraw::FindThreadEnd()
{
//	m_pFinderThread->SuspendThread();
	if(m_pFinderThread)
	{
/*		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pFinderThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
//				m_pTransferThread->ResumeThread();
				m_bIsExit = true;
        int supendCount;
        do{//재실행이 됨을 보장한다.
            supendCount = m_pFinderThread->ResumeThread();
        }while(supendCount > 0);
//				Sleep(1000);
//				SetEvent(m_hTransferAbortEvent);
//			TerminateThread(m_pTransferThread->m_hThread,nExitCode);
		}
//		else
//			CloseHandle(m_hTransferAbortEvent);
//		m_pTransferThread = NULL;
//		delete m_pTransferThread;
	}
*/
		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pFinderThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
        int supendCount;
        do{//재실행이 됨을 보장한다.
            supendCount = m_pFinderThread->ResumeThread();
        }while(supendCount > 0);
		}
		SetEvent(m_hFinderAbortEvent);
		CloseHandle(m_hFinderAbortEvent);
		if(TerminateThread(m_pFinderThread->m_hThread,nExitCode) == FALSE)
			TRACE(_T("WaitForSingleObject Error Code: %d\n"), GetLastError());

	// 쓰레드 종료 확인 사살
	if(WaitForSingleObject(m_pFinderThread->m_hThread, INFINITE) == WAIT_FAILED)
			TRACE(_T("WaitForSingleObject Error Code: %d\n"), GetLastError());

	//	CloseHandle(m_pFinderThread->m_hThread);
	//	m_pFinderThread->m_hThread = NULL;
		delete m_pFinderThread;
		m_pFinderThread = NULL;
	}
}
void CCreateDraw::FindThreadStart()
{
	ThreadCreateFinder();
}
void CCreateDraw::ThreadCreateFinder()
{
//	m_hTransferAbortEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
//	ASSERT(m_hTransferAbortEvent);
	if(m_pFinderThread == NULL)
	{
		m_hFinderAbortEvent = CreateEvent(NULL,FALSE,FALSE,NULL);
		ASSERT(m_hFinderAbortEvent);

		m_pFinderThread = AfxBeginThread(ThreadFunction, this);
		ASSERT(m_pFinderThread);
//	CloseHandle(m_pFinderThread->m_hThread);
//	m_pFinderThread->m_hThread = NULL;
//		CloseHandle(m_pFinderThread);
	}
}

UINT CCreateDraw::ThreadFunction(LPVOID pParam) 
{
//	DWORD ret;
	CCreateDraw * pCreateDraw = (CCreateDraw*)pParam;
	CDrawLinkArray * pDArr = pCreateDraw->m_pDArray;
	CDrawLinkProperty * pGroup;
	CDPoint ptPick,ptNear;
	CPoint ptold;
	CDPoint * ptBase,ptint;
	CDPoint ptsnap[10],ptOld_Thread;
	CDraw * pDraw,* pSelect,* p2nd,*pDrawNear;
	CPtrArray listdata;
	ptBase = NULL;
	double tol = -1;
	double tmplng,lngnear;
	ptold.SetPoint(-1,-1);
	ptOld_Thread.SetPoint(1.e10,1.e10,1.e10);
	int cnt;//,zzz;
	int nbit = MY_LINE | MY_CIRCLE | MY_ARC | MY_POINT;//SEL_THREAD_SERACH;
//	if(pDArr)
//	{
		while(1)
		{
RESTART:
				lngnear = 500.;
				pCreateDraw->m_pThreadEle = NULL;
				listdata.RemoveAll();
				pDrawNear = pSelect = NULL;
				pGroup = pDArr->GetAt(1);
				while(pGroup)
				{
//					ret = WaitForSingleObject(pCreateDraw->m_hFinderAbortEvent,0);
//					if(ret == WAIT_FAILED)
//						return 0;
//					{
/*						if(::WaitForSingleObject(pCreateDraw->m_hFinderAbortEvent,0) == WAIT_OBJECT_0)
						{
							CloseHandle(pCreateDraw->m_hFinderAbortEvent);
							return 0;
						}
						if(pCreateDraw->m_bIsExit == true)
						{
							CloseHandle(pCreateDraw->m_hFinderAbortEvent);
							return 0;
						}
*/
					//						ptold = pCreateDraw->m_ptCurrentCursor;
						ptPick = pCreateDraw->m_ptCurrentCursor;
						ptPick = ptPick.Screen2Real(pCreateDraw->m_pView);
//TRACE(_T("CCreateLine::ThreadFunction %0.3f,%0.3f\n"),ptPick.x,ptPick.y);
//					}
					if(pGroup->IsDraw() == TRUE)
					{
						pDraw = pGroup->GetHead()->GetHead();
						while(pDraw)
						{
							if((pDraw->GetShapeTypeBits() & nbit) > 0)
							{
								if(pDraw->isInViewableArea(pCreateDraw->m_pView))
								{
									tol = pDraw->FindItem(FIND_NEAR,pCreateDraw->m_pView,FIND_RADIUS,ptPick,ptNear,15,ptBase);
									if(tol == 1)
									{
										listdata.Add(pDraw);
										pSelect = pDraw;
									} // tol = 1
									else if(tol > 1.)
									{
											lngnear = tol;
											pSelect = pDrawNear = pDraw;
									}
									if(pSelect)
									{
										if(((pSelect->GetShapeTypeBits() & (MY_CIRCLE | MY_ARC)) > 0) && ((pCreateDraw->GetSnap() & FIND_CEN) > 0))
											pCreateDraw->AddSnapCenterPoint(pSelect);
									}
								if(ptold != pCreateDraw->m_ptCurrentCursor)
								{
									ptold = pCreateDraw->m_ptCurrentCursor;
									goto RESTART;
								}
							}
							if((listdata.GetSize() == 1) && ((pCreateDraw->GetSnap() & FIND_INT) == 0))
								goto DONE;
							else if((listdata.GetSize() == 2) && ((pCreateDraw->GetSnap() & FIND_INT) > 0))
								goto DONE;
						}
						pDraw = pDraw->m_pNext;
					}
				}
				pGroup = pGroup->m_pNext;
			}
DONE:
			 cnt = 0;
			if(pCreateDraw->GetSnap() != 0)
			{
				if(pDrawNear && (listdata.GetSize() == 0))
				{
					listdata.Add(pDrawNear);
					pSelect = pDrawNear;
				}
//// 중심점 추가
				if((pCreateDraw->GetSnap() & FIND_CEN) > 0)
				{
					pDrawNear = pCreateDraw->FindSnapCenterPoint(ptPick,15);
					if(pDrawNear)
					{
						pCreateDraw->m_pThreadEle = pDrawNear;
						if(pDrawNear->GetCenterPoint().Find(pCreateDraw->GetViewProperty(),ptPick,15) == TRUE)
						{
							ptsnap[cnt] = pDrawNear->GetCenterPoint();
							ptsnap[cnt].SetDrawStyle(POINT_CIRCLE,DRAW_SNAP_SIZE);
							cnt++;
						}
					}
				}
///////////////////////
				if(listdata.GetSize() == 1)
				{
					if((pCreateDraw->GetSnap() & FIND_END) > 0)
					{
						if(pSelect->GetShapeType() != ENT_CIRCLE)
						{
							pCreateDraw->m_pThreadEle = pSelect;
							if(ptNear.Length(pSelect->GetPoint()) < ptNear.Length(pSelect->GetPoint(FALSE)))
								ptsnap[cnt] = pSelect->GetPoint();
							else
								ptsnap[cnt] = pSelect->GetPoint(FALSE);
							ptsnap[cnt].SetDrawStyle(POINT_RECT,DRAW_SNAP_SIZE);
							cnt++;
						}
					}
					if((pCreateDraw->GetSnap() & FIND_MID) > 0)
					{
						if(pSelect->GetShapeType() != ENT_CIRCLE)
						{
							pCreateDraw->m_pThreadEle = pSelect;
							ptsnap[cnt] = pSelect->GetMiddlePoint();
							ptsnap[cnt].SetDrawStyle(POINT_TRYANGLE,DRAW_SNAP_SIZE);
							cnt++;
						}
					}
					if((pCreateDraw->GetSnap() & FIND_PER) > 0)
					{
						if(pCreateDraw->GetLButtonNo() >= 1)
						{
							double lng;
							pCreateDraw->m_pThreadEle = pSelect;
							pSelect->GetPerpendicular(*pCreateDraw->GetFirstPoint(),ptsnap[cnt],lng);
							ptsnap[cnt].SetDrawStyle(POINT_PERPEN,DRAW_SNAP_SIZE);
							cnt++;
						}
					}
/*
					if((pCreateDraw->GetSnap() & FIND_TAN) > 0)
					{
						if((pCreateDraw->GetLButtonNo() == 0) && ((pSelect->GetShapeTypeBits() & (MY_CIRCLE | MY_ARC)) > 0))
						{
							if(pCreateDraw->GetSnap() == FIND_TAN)
							{
								((CCreateDraw*)pCreateDraw)->m_snap1st = FIND_TAN;
								pCreateDraw->m_pThreadEle = pSelect;
								pSelect->GetPerpendicular(ptPick,ptNear,tmplng);
								ptsnap[cnt] = ptNear;
								ptsnap[cnt].SetDrawStyle(POINT_TAN,DRAW_SNAP_SIZE);
								cnt++;
							}
						}
						else if((pCreateDraw->GetLButtonNo() >= 1) && ((pSelect->GetShapeTypeBits() & (MY_CIRCLE | MY_ARC)) > 0))
						{
							ELEMENT ele,ele1;
							memset(&ele,0,sizeof(ELEMENT));
							pCreateDraw->m_pThreadEle = pSelect;
							pSelect->LineTangent(*pCreateDraw->GetFirstPoint(),pSelect->GetOriginPoint(),pSelect->GetRadius(),ele);
							pSelect->LineTangent(*pCreateDraw->GetFirstPoint(),pSelect->GetOriginPoint(),-pSelect->GetRadius(),ele1);
							if(ptNear.Length(ele.Strp) < ptNear.Length(ele1.Strp))
								ptsnap[cnt] = ele.Strp;
							else
								ptsnap[cnt] = ele1.Strp;
							ptsnap[cnt].SetDrawStyle(POINT_TAN,DRAW_SNAP_SIZE);
							cnt++;
						}
					}
*/
					if((pCreateDraw->GetSnap() & FIND_QRT) > 0)
					{
						if((pSelect->GetShapeTypeBits() & (MY_CIRCLE | MY_ARC)) > 0)
						{
							CDPoint ptqrd[4];
							double ang = 0;
							double pihalf = PI / 2.;
							for(int i=0; i < 4; i++)
							{
								ptqrd[i].x = pSelect->GetCenterPoint().x + (cos(ang) * pSelect->GetRadius());
								ptqrd[i].y = pSelect->GetCenterPoint().y + (sin(ang) * pSelect->GetRadius());
								ang += pihalf;
							}
							ang = 1.e10;
							int no=-1;
							for(int i=0; i < 4; i++)
							{
								if(pSelect->IsPtOn(ptqrd[i]) == TRUE)
								{
									pihalf = ptPick.Length(ptqrd[i]);
									if(pihalf < ang)
									{
										ang = pihalf;
										no = i;
									}
								}

							}
							if(no >= 0)
							{
								pCreateDraw->m_pThreadEle = pSelect;
								ptsnap[cnt] = ptqrd[no];
								ptsnap[cnt].SetDrawStyle(POINT_DIAMOND,DRAW_SNAP_SIZE);
								cnt++;
							}
						}
					}
					if((pCreateDraw->GetSnap() & FIND_NEAR) > 0)
					{
						pCreateDraw->m_pThreadEle = pSelect;
						pSelect->GetPerpendicular(ptPick,ptNear,tmplng);
						ptsnap[cnt] = ptNear;
						ptsnap[cnt].SetDrawStyle(POINT_NEAR,DRAW_SNAP_SIZE);
						cnt++;
					}
				}
				else if((listdata.GetSize() == 2) && ((pCreateDraw->GetSnap() & FIND_INT) > 0))
				{
					pCreateDraw->m_pThreadEle = pSelect;
					p2nd = (CDraw*)listdata.GetAt(0);
					if(pSelect->IntersectionBOth(p2nd,ptNear,ptint) == TRUE)
					{
						ptsnap[cnt] = ptint;
						ptsnap[cnt].SetDrawStyle(POINT_CROSS,DRAW_SNAP_SIZE);
						cnt++;
					}
				}

				double lng = 1.e10;
				double lg;
				int no=0;
				for(int i=0; i < cnt; i++)
				{
					lg = ptPick.Length(ptsnap[i]);
					if(ptsnap[i].GetDrawStyle() == POINT_NEAR)
						lg *= 2.;
					if(lg < lng)
					{
						no = i;
						lng = lg;
					}
				}
				pCreateDraw->m_ptThread = ptsnap[no];
				ptOld_Thread = pCreateDraw->m_ptThread;
//				TRACE(_T(" bFind = TRUE  no = %d\n"),no);
				while(ptold == pCreateDraw->m_ptCurrentCursor)
				{
//				TRACE(_T(" Sleep\n"));
					Sleep(10);
				}
			}//if(pSelect != NULL)
			else
			{
//				TRACE(_T(" bFind =                 FALSE\n"));
				pCreateDraw->m_pThreadEle = NULL;
				ptOld_Thread.SetPoint(1.e10,1.e10,1.e10);
			}
	}
//	CloseHandle(pCreateDraw->m_hFinderAbortEvent);
	return 0;
}

void CCreateDraw::glPlotSnapEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	int size = m_ArrSnap.GetSize();
	if(size == 0) return;
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	::wglMakeCurrent(hdc, hRC);

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);
	CDraw * pDraw;
	for(int i=0; i < size; i++)
	{
		pDraw = (CDraw*)m_ArrSnap.GetAt(i);
		pDraw->GetCenterPoint().Display(pView,rgbcolor);
	}

	glFlush();

	// restore all the drawing modes
//	::SwapBuffers(hdc);
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

BOOL CCreateDraw::IsSnapMode()
{
	BOOL rt;
	if((m_pView->SelectMode & 0x100) > 0)
		rt = TRUE;
	else
		rt = FALSE;
	return rt;
}
BOOL CCreateDraw::IsOrthoMode()
{
	BOOL rt;
	if((m_pView->SelectMode & 0x200) > 0)
		rt = TRUE;
	else
		rt = FALSE;
	return rt;
}

BOOL CCreateDraw::IsPointSnap()
{
	BOOL rt;
	if(IsSnapMode() == FALSE) 
		rt = FALSE;
	else
		rt = m_bDrawSnap;
	return rt;
}

void CCreateDraw::DrawSnapPoint() 
{
//	pCreateDraw->m_ptThread = ptNear;
	if(IsSnapMode() == FALSE) return;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	if(m_bDrawSnap == TRUE)
		GetSnapPoint()->Display(m_pView,RGB(0,255,0));
  if(m_pThreadEle)
	{
		m_ptThread.Display(m_pView,RGB(0,255,0));
		m_bDrawSnap = TRUE;
	}
	else
	{
		m_bDrawSnap = FALSE;
	}
	glFlush();
	m_ptOldSnap = m_ptThread;
	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
}


void CCreateDraw::InitSet()
{
	SetWindowHandle();
	m_itemmask = g_GetDrawItemMask();
}

bool CCreateDraw::Escape(int mode)
{
	bool rt = false;
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_bZoom == TRUE)
			{
				DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
				m_bZoom = FALSE;
				g_SendMessageGL_VIEW(RULER_ON,NULL);
			}
			SendMessagePrevious();
		}break;
	}
	return rt;
}

void	CCreateDraw::RedrawArray()
{
#ifdef _DEBUG
		clock_t start_time, end_time; 
		start_time = clock();
#endif

	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	CDraw * pDraw;
	glDrawBuffer(GL_FRONT);

//	m_pDArray->Render(GLWIREFRAME);
			POSITION pos = m_Arr.GetHeadPosition();
			while(pos != NULL)
			{
				pDraw = (CDraw*)m_Arr.GetNext(pos);
					switch(pDraw->GetShapeType())
					{
						case ENT_POINT:
						{
							pDraw->DefineDisplay(m_pView->ZoomLevel);
						}break;
						default:
							pDraw->DefineDisplay();
						break;
					}
//					pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColor(0));
			}


	glFlush();
//	::SwapBuffers(GetViewHDC());
	wglMakeCurrent(oldhDC, oldhglRC);
#ifdef _DEBUG
		end_time = clock();
		 TRACE(_T(" CCreateDraw::RedrawArray() : %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif
}
BOOL  CCreateDraw::GetCenptRad(CDPoint pt1,CDPoint pt2, CDPoint pt3,CDPoint & pt,double &rad)
{
	 return g_GetCen_3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt3.x,pt3.y,pt.x,pt.y,rad);
}

void CCreateDraw::SetContext(HDC hdc,HGLRC hglrc)
{
	m_hdcView=hdc;
	m_hglrc=hglrc;
}

void CCreateDraw::SendInitCommand()
{
//		TCHAR * str = GetMessageStr(GetCreateMessage(0));
//		::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND_STR,(LPARAM)str);
	::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(0));
}
void CCreateDraw::SendMessagePrevious()
{
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//	::SendMessage(GetCommandWnd(), WM_USER_MESSAGE, MSG_COMMAND_DEFAULT,(LPARAM)this);
}

void CCreateDraw::SetCommandWnd(HWND wnd)
{
	g_hwndCommand = m_hwndCommand = wnd;
}

void CCreateDraw::SetWindowHandle()
{
	g_pCWnd = m_pMainWnd;
	g_pDArray = m_pDArray;
	g_pViewProperty = m_pView;
//	SetCommandWnd(g_hwndCommand);
//	m_hwndView = m_pMainWnd->GetSafeHwnd();
	g_hdcView = m_hdcView = g_pCWnd->GetDC()->GetSafeHdc();
//	SetCommandWnd(m_pDArray->GetCommandHWND());
}

void CCreateDraw::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == TRUE)
		{
		}
		else
	 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

void CCreateDraw::OnZoomIn(CPoint pt,bool in) 
{
	CDPoint ptMouse,ptCen,ptPre;
	double dx,dy;
	ptMouse = pt;
	ptPre = ptMouse.Screen2Real(m_pView);
	if(in)
		m_pView->ZoomLevel /= ZOOMSCALE;
	else
		m_pView->ZoomLevel *= ZOOMSCALE;

	ptCen = ptMouse.Screen2Real(m_pView);
	dx = ptPre.x - ptCen.x;
	dy = ptPre.y - ptCen.y;
	m_pView->CenterX += dx;
	m_pView->CenterY += dy;
	///////////////////////////////
}


void CCreateDraw::SetSelectMode(short mode)
{
	m_modeSelect = mode;
	switch(m_modeSelect)
	{
		case SEL_MODE_INDI:
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));break;
		case SEL_MODE_CHAIN:
			m_iLBtnCount = SEL_MODE_CHAIN;
			SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_58);
			SetCreateMessage(SEL_COLOR_MSG-1,IDS_MESSAGE_110);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(SEL_COLOR_MSG));break;
		case SEL_MODE_COLOR:
			m_iLBtnCount = SEL_MODE_COLOR;
			SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_109);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(SEL_COLOR_MSG));break;
			break;
		case SEL_MODE_WINDOW:
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_21);
			m_iLBtnCount = 0;
			break;
		case SEL_MODE_OVERLAP:
			{
				CString str,strinfo;
				int cnt;
				cnt =g_pDArray->FindDuplicateItem(m_hdcView,m_hglrc);
				str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_160);
				strinfo.Format(str,cnt);
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strinfo.GetBuffer());
			}break;
		default:
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));break;
	}
}


CString CCreateDraw::GetStringComma(const CString& strSource,int no)
{
	CString str,xstr;
	str = strSource;
	str.Trim();
	xstr.Empty();
  int iCommaPos = str.Find(_T(",")); 
	if(iCommaPos > 0)
	{
		if(no == 0)
			xstr = str.Left(iCommaPos);
		else if(no == 1)
			str.Right(str.GetLength()-iCommaPos-1);
	}
	return xstr;
}

BOOL CCreateDraw::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
//		glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(0,0,0));
	m_ArrSnap.RemoveAll();
	return TRUE;
}


void CCreateDraw::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

BOOL CCreateDraw::IsNumeric_XY_Quite(CString strSource,double & xx,double & yy,BOOL bOrigin)
{
	BOOL rt = FALSE;
	strSource.Trim();
  int iCommaPos = strSource.Find(_T(",")); 
	if(iCommaPos > 0)
	{
		CString xstr = strSource.Left(iCommaPos);
		CString ystr = strSource.Right(strSource.GetLength()-iCommaPos-1);
		if(IsNumeric(xstr,xx) && IsNumeric(ystr,yy))
		{
			if(bOrigin)
			{
				xx += m_pView->Origin_X;
				yy += m_pView->Origin_Y;
			}
			rt = TRUE;
		}
	}
	return rt;
}

void CCreateDraw::SwapPoint(CDPoint & pt1,CDPoint & pt2)
{
	CDPoint ptTemp;
	ptTemp = pt2;
	pt2 = pt1;
	pt1 = ptTemp;
}

BOOL CCreateDraw::IsNumeric_XY(CString strSource,double & xx,double & yy,BOOL bOrigin)
{
	BOOL rt = FALSE;
	strSource.Trim();
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&strSource);
	m_absInc = INPUT_MODE_ABS;
  int iCommaPos = strSource.Find(_T(",")); 
	if(iCommaPos > 0)
	{
		CString ystr;
		CString xstr;
		CString strMode;
		AfxExtractSubString( xstr, strSource , 0, ',' );
		AfxExtractSubString( ystr, strSource , 1, ',' );
		AfxExtractSubString( strMode, strSource , 2, ',' );
		if(!strMode.IsEmpty())
		{
			switch(strMode[0])
			{
				case 'i':
				case 'I':
					m_absInc = INPUT_MODE_INC;
				break;
				case 'a':
				case 'A':
					m_absInc = INPUT_MODE_ANG;
				break;
				default:
					m_absInc = INPUT_MODE_ABS;
				break;
			}
		}
		if(IsNumeric(xstr,xx) && IsNumeric(ystr,yy))
		{
			if((bOrigin) && (m_absInc == INPUT_MODE_ABS))
			{
				xx += m_pView->Origin_X;
				yy += m_pView->Origin_Y;
			}
			rt = TRUE;
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	else
	{
		if(IsNumeric(strSource,xx))
		{
			rt = TRUE;
			yy = xx;
			if((bOrigin) && (m_absInc == INPUT_MODE_ABS))
			{
				xx += m_pView->Origin_X;
				yy += m_pView->Origin_Y;
			}
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	return rt;
}

BOOL CCreateDraw::IsNumeric(const CString& strSource,double & val,bool bMsg)
{
	val = -9999;
	if(bMsg)
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&strSource);
  try 
  {
      CString strData=strSource;
      strData=strData.Trim();
      if(strData.IsEmpty())
      {
				if(bMsg)
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
        return FALSE;
      } 
      //소숫점이 있는 경우
      int iDotPos = strData.Find(_T(".")); 
      if (0 <= iDotPos)
      {
        if (0<= strData.Find(_T("."), iDotPos + 1))    // 두번째 "."
        {
						if(bMsg)
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
            return FALSE;
        }
      } 
      int iCountE=0;
      BOOL bNextSign=FALSE;
      BOOL bNextNum=FALSE;
      for (int i = 0; i < strData.GetLength() ; i++) 
			{
				CString sChar =strData.Mid(i, 1);
				if(sChar.FindOneOf(_T("1234567890")) < 0)
				{
					if(sChar.FindOneOf(_T("-+.*/()")) <0)
					{
						if(bMsg)
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
						return FALSE;
					}
				}
				else //숫자인 경우
				{
					if(bNextSign)
					{
						if(bMsg)
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
						return FALSE;
					}
					bNextNum=FALSE;
				}
      }
			string postfixExpression;
			CT2CA pszConvertedAnsiString (strData);
			std::string s(pszConvertedAnsiString);
		 if(GetPostFix(s,postfixExpression) == true)
		 {
				if(Calculate(postfixExpression,val))
			    return TRUE;
				else
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
					return FALSE;
				}
		 }
		 else
			 return FALSE;
  }
  catch(...)
  {
				if(bMsg)
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
        return FALSE;
  }
}


CClLinkList * CCreateDraw::FindItemCL(CDPoint pt,CCl_Group ** pClGroup,CCl_Ele ** pEle)
{
	CClLinkList * pList = NULL;
	CDPoint ptPick;
	int noFindEnt;
	pList = m_pDArray->FindItemCL(FIND_NEAR,MY_LINE | MY_ARC,m_pView,pt,ptPick,pClGroup,pEle,noFindEnt);
	return pList;
}

int CCreateDraw::GetACtiveLayer()
{
	int lay;
	if(m_pView->Viewable == TRUE)
		lay = 0;
	else
		lay = m_pView->layer;
	return lay;
}

BOOL CCreateDraw::FindMultiEntities(int mode,CPtrArray * pArr,CDraw ** pSel)
{
	BOOL rt = FALSE;
	switch(mode)
	{
		case MK_LBUTTON:
		{
			if(pArr->GetSize() >= 1)
			{
				pSel[0] = (CDraw *)pArr->GetAt(m_cntMulti-1);
				pSel[0]->SetSelected(FALSE);
				pSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				pArr->RemoveAll();
				m_cntMulti = 0;
				rt = TRUE;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case MK_RBUTTON:
		{
			int size = pArr->GetSize();
			if(size > 1)
			{
				pSel[0] = (CDraw *)pArr->GetAt(m_cntMulti-1);
				pSel[0]->SetSelected(FALSE);
				pSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_cntMulti = (m_cntMulti % size) + 1;
//				m_cntMulti++;
//				if(m_cntMulti > (size-1)) m_cntMulti = 0;
				pSel[0] = (CDraw *)pArr->GetAt(m_cntMulti-1);
				pSel[0]->SetSelected(TRUE);
				pSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				rt = TRUE;
			}
		}break;
	}
	return rt;
}
void CCreateDraw::OnLButtonDown(UINT nFlags, CPoint point)
{
	int snap;
	if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) >= 1))
		snap = FIND_NONE;
	else
		snap = m_pView->snap;
	CDPoint ptPick;
	CDraw * pDraw=NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_snap1st = snap;
			pDraw =	FindItem(snap,point,ptPick,m_cnt,g_GetDrawItemMask());
			ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		}break;
		case 1:
		case 2:
		{
			m_snap2nd = snap;
			if((nFlags & MK_SHIFT) >= 1)
			{
				ptPick = point;
				ptPick = ptPick.Screen2Real(m_pView);
				if(abs(m_ptScreen1st.x - (int)point.x) >= abs(m_ptScreen1st.y - (int)point.y))
					ptPick.y = m_pt1st.y;
				else
					ptPick.x = m_pt1st.x;
			}
			else
			{
				pDraw =	FindItem(snap,point,ptPick,m_cnt,g_GetDrawItemMask());
				ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			}
		}break;
	}
}

CDraw * CCreateDraw::FindItem(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CDPoint * ptBase)
{
	CDraw * pDraw=NULL;
	CDPoint ptTemp;
	noFindEnt = -1;
	ELEMENT ele;
	pt = pt.Screen2Real(m_pView);
	if(FindMultiEntities(MK_LBUTTON,&m_Arrmulti,&pDraw) == FALSE)
	{ 
		if((snap & FIND_INT) > 0)
			iMask ^= MY_POINT;
		pDraw = FindItemReal(snap,pt,ptPick,noFindEnt,iMask,&m_Arrmulti,ptBase);
		SendMessageCommand(MSG_POINT,MSG_INFO_ADD_PROMPT,(PVOID)&ptPick);
		if((pDraw == NULL) && (snap != 0))
		{
			if((snap & 1) == 1)
				noFindEnt = 0;
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}
		int size =m_Arrmulti.GetSize();
		if(size == 1)
		{
			m_Arrmulti.RemoveAll();
			m_cntMulti = 0;
		}
		else if(size > 1)
		{
			m_ptMulti = pt;
			m_cntMulti = 1;
//			m_cntMulti = (m_cntMulti % size) + 1;
			pDraw = (CDraw *)m_Arrmulti.GetAt(0);
			pDraw->SetSelected(TRUE);
			pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			pDraw = NULL;
			noFindEnt = SEL_MODE_MULTI;
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_MULTI_SEL);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_MULTI);
		}
	}
	else
	{
		if((m_noIntClick == 0) && (snap==FIND_INT))
		{
			m_noIntClick = 1;
			m_pDrawInt = pDraw;
			m_pDrawInt->SetSelected(TRUE);
			m_pDrawInt->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			noFindEnt = -1;
			pDraw = NULL;
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_5);
		}
		else
		{
			ptPick = pDraw->FindSnapPoint(snap,m_pDrawInt,m_ptMulti,ptBase);
//			pDraw->FindItem(snap,m_pView,FIND_RADIUS,pt,ptPick,m_nMaxGap);
			m_noIntClick = 0;
			m_cntMulti = 0;
			noFindEnt = 1;
			if(m_pDrawInt)
			{
				m_pDrawInt->SetSelected(FALSE);
				m_pDrawInt->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_pDrawInt = NULL;
			}
		}

	}
	return pDraw;
}

CDraw * CCreateDraw::FindItemReal(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CPtrArray * pList,CDPoint * ptBase)
{
	CDraw * pDraw = NULL;
	CDPoint ptTemp;
	noFindEnt = -1;
	ELEMENT ele;
	if(snap == FIND_NONE)
	{
		noFindEnt = 0;
		ptPick = pt;
		return NULL;
	}
	pDraw = m_pDArray->FindItem(snap,iMask,m_pView,pt,ptPick,pList,m_nMaxGap,ptBase);
	int size = pList->GetSize();
	if(pDraw)
	{
		noFindEnt = 1;
		switch(snap & FIND_INT)
		{
			case FIND_INT:
			{
				if((size == 0) && pDraw)
				{ // 근접선택된 경우
					pList->Add(pDraw);
					size = 1;
				}

				if(size == 1)
				{
					if(m_pDrawInt==NULL)
					{
						pList->RemoveAll();
						m_pDrawInt = pDraw;
						noFindEnt = SEL_MODE_INT;
						m_pDrawInt->SetSelected(TRUE);
						m_pDrawInt->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
						SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_5);
						MessageBeep((WORD)-1);
						m_noIntClick = 1;
					}
					else if(m_pDrawInt == pDraw)
					{
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
						noFindEnt = -1;
					}
					else
					{
						if(m_pDrawInt->Intersection(pDraw,pt,ptPick,ele) >= 1)
						{
							noFindEnt = 1;
							m_pDrawInt->SetSelected(FALSE);
							m_pDrawInt->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
							m_pDrawInt = NULL;
							m_noIntClick = 0;
						}
						else
						{
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
							noFindEnt = -1;
							pDraw=NULL;
							pList->RemoveAll();
						}
					}
				}
				else if(size == 2)
				{
					if(m_pDrawInt ==NULL)
					{
						CDraw * pInt;
						pInt = (CDraw*)pList->GetAt(0);
						pDraw = (CDraw*)pList->GetAt(1);
						if(pInt->Intersection(pDraw,pt,ptPick,ele) > 0)
						{
							m_cntMulti = 0;
							noFindEnt = 1;
							pList->RemoveAll();
						}
						else
						{
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
						}
					}
				}
			}break;
		}//switch
	}
	return pDraw;
}



BOOL CCreateDraw::FindItemSel(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CDPoint * ptBase)
{
	BOOL rt;
	CDPoint ptTemp;
	noFindEnt = -1;
	ELEMENT ele;
	pt = pt.Screen2Real(m_pView);
	m_pSel = FindItemReal(snap,pt,ptPick,noFindEnt,iMask,&m_Arrmulti,ptBase);
	SendMessageCommand(MSG_POINT,MSG_INFO_ADD_PROMPT,(PVOID)&ptPick);
	if(m_pSel || (snap == FIND_NONE))
		rt = TRUE;
	else
		rt = FALSE;
	return rt;
}

void CCreateDraw::ClearAllSelected(CPtrArray * pArr)
{
	if(pArr == NULL) return;
	int cnt = pArr->GetSize();
	CDraw * pDraw;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	for(int i = 0; i < cnt; i++)
	{
		pDraw = (CDraw*)pArr->GetAt(i);
		pDraw->ClearSelect(TRUE);
		pDraw->DefineDisplay();
	}
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
	pArr->RemoveAll();
}


void CCreateDraw::RemoveAll_Arr(CPtrList * pArr)
{
	if(pArr == NULL) return;
	CDraw * pDraw;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	POSITION pos = pArr->GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)pArr->GetNext(pos);
		pDraw->ClearSelect();
		pDraw->DefineDisplay();
	}
	pArr->RemoveAll();

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CCreateDraw::RemoveAll_MultiData()
{
	CDraw * pDraw;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	int size = m_Arrmulti.GetSize();
	for(int i =0; i < size; i++)
	{
		pDraw = (CDraw*)m_Arrmulti.GetAt(i);
		pDraw->ClearSelect();
		pDraw->DefineDisplay();
	}
	m_Arrmulti.RemoveAll();

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}


void CCreateDraw::RemoveAtArr(CPtrList * pList,CDraw * pRemove)
{
	CDraw * pDraw;
	POSITION pos = pList->GetHeadPosition();
	POSITION posTemp;
	while(pos != NULL)
	{
		posTemp = pos;
		pDraw = (CDraw*)pList->GetNext(pos);
		if(pDraw == pRemove)
		{
			pList->RemoveAt(posTemp);
			pDraw->ClearSelect();
		}
	}
}

void CCreateDraw::Add_RemoveAtArr(CPtrList * pList,CDraw * pRemove)
{
	if(pRemove == NULL) return;
	if(pRemove->GetSelected() == TRUE)
		pList->AddTail(pRemove);
	else
	{
		CDraw * pDraw;
		POSITION pos = pList->GetHeadPosition();
		POSITION posTemp;
		while(pos != NULL)
		{
			posTemp = pos;
			pDraw = (CDraw*)pList->GetNext(pos);
			if(pDraw == pRemove)
			{
				pList->RemoveAt(posTemp);
				pDraw->ClearSelect();
				pDraw->DefineDisplay();
			}
		}
	}
}

void CCreateDraw::RemoveNoneSel()
{
	CDraw * pDraw;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);

	POSITION pos = m_Arr.GetHeadPosition();
	POSITION posTemp;
	while(pos != NULL)
	{
		posTemp = pos;
		pDraw = (CDraw*)m_Arr.GetNext(pos);
		if(pDraw->GetSelected() == TRUE)
		{
			m_Arr.RemoveAt(posTemp);
			pDraw->ClearSelect();
			switch(pDraw->GetShapeType())
			{
				case ENT_POINT:
				{
					pDraw->DefineDisplay(m_pView->ZoomLevel);
				}break;
				default:
				{
					pDraw->DefineDisplay();
				}break;
			}
		}
	}
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CCreateDraw::RemoveAll_PointData(CPtrList * pList)
{
	if(pList==NULL) return;
	CDraw * pDraw;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	POSITION pos = pList->GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)pList->GetNext(pos);
		pDraw->ClearSelect();
		pDraw->DefineDisplay();
	}
	pList->RemoveAll();

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

inline LPTSTR  CCreateDraw::LoadStringFromDLL(HMODULE hInst, int ids) 
{
	if (!hInst) {
		ASSERT(0);
		return _T("Error loading resource.");
	}
	CString str;
	TCHAR szTemp[256];		// Raise limit of 255 char if needed.
	int nLen;
	LPCTSTR lpszName = MAKEINTRESOURCE(ids);
	if (::FindResource(hInst, lpszName, RT_STRING) != NULL &&
		(nLen = ::LoadString(hInst, ids, szTemp, 255) != 0)) 
	{
		return _T("Error FindResource resource.");
	}

	HINSTANCE hOld = AfxGetResourceHandle();
	AfxSetResourceHandle(hInst);
	nLen = ::LoadString(hInst, ids, szTemp, 255);
	AfxSetResourceHandle(hOld);
	return (LPTSTR)*szTemp;
}

/*
TCHAR * CCreateDraw::GetMessageStr(int n)
{
	CString str;
//	str.LoadStringW(n);
	int nLen;
	TCHAR szTemp[256];		// Raise limit of 255 char if needed.

HRSRC hVersion = FindResource( m_hMod, 
    MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION );
  if (hVersion != NULL)
  {
    HGLOBAL hGlobal = LoadResource( m_hMod, hVersion ); 
	}

	HMODULE hOld = AfxGetResourceHandle();
	AfxSetResourceHandle(m_hMod);
	nLen = ::LoadString(m_hMod, n, szTemp, 255);
	AfxSetResourceHandle(hOld);
	TCHAR * tstr = new TCHAR[str.GetLength() + 1];
	_tcscpy(tstr,str);
	return tstr;
}
*/
CString CCreateDraw::GetMessageErrorStr(int mode,int n)
{
	CString str;
	switch(n)
	{
		case IDS_MESSAGE_ERR_STX_NO:str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_STX_NO);break;
	}
	
	return str;
}

int CCreateDraw::GetSnapMode(UINT nFlags)
{
	int snap;
	if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) >= 1))
		snap = FIND_NONE;
	else
		snap = m_pView->snap;
	return snap;
}
void CCreateDraw::SendMessageCommand(int mode,int n,PVOID pVoid)
{
	g_SendMessageCommand(mode,n,pVoid);
}

#if 0 
void CCreateDraw::SendMessageCommand(int mode,int n,PVOID pVoid)
{
	CString str;
	str.LoadStringW(g_hInstanceEmt,n);
//	::SendMessage((HWND)m_hDrawMod, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&str);
	switch(mode)
	{
		case MSG_COMMAND:
		{
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_DONE:
		{
			if(n == -1)
			{
				str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_61);
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)str.GetBuffer());
			}
			else
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)str.GetBuffer());
		}break;
		case MSG_COMMAND_DEFAULT:
		{
			double * pdreal;
			pdreal = (double*)pVoid;
			double dVal = ROUNDING(*pdreal,3);
			CString strRad;
			strRad.Format(_T("%0.3f"),dVal);
			str = str + '<' + strRad + '>';
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_COMMAND_DEFAULT_STR:
		{
 			CString * strRad = (CString*)pVoid;
//			strRad.Format(_T("%s"),&strRad);
			str = str + '<' + *strRad + '>';
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_COMMAND_DEFAULT_PNT:
		{
			CString stMsg;
			CDPoint * pt= (CDPoint*)pVoid;
			stMsg.Format(_T("%0.3f,%0.3f"),pt->x,pt->y);
//			strRad.Format(_T("%s"),&strRad);
			str = str + '<' + stMsg + '>';
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_INFO:
		{
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)str.GetBuffer());
		}break;
		case MSG_POINT:
		{
			CString stMsg;
			CDPoint * pt= (CDPoint*)pVoid;
			stMsg.Format(_T("%0.3f,%0.3f"),pt->x-m_pView->Origin_X,pt->y-m_pView->Origin_Y);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)stMsg.GetBuffer());
			else
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)stMsg.GetBuffer());
		}break;
		case MSG_DOUBLE:
		{
			CString stMsg;
			double * lng = (double*)pVoid;
			stMsg.Format(_T("%0.3f"),*lng);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)stMsg.GetBuffer());
			else
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)stMsg.GetBuffer());
		}break;
		case MSG_INT:
		{
			CString stMsg;
			double * lng = (double*)pVoid;
			stMsg.Format(_T("%d"),*lng);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)stMsg.GetBuffer());
			else
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)stMsg.GetBuffer());
		}break;
		case MSG_COMMAND_STR:
		{
			CString * strTemp = (CString*)pVoid;
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)strTemp->GetBuffer());
			else
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)strTemp->GetBuffer());
		}break;
		case MSG_ERROR:
		{
			switch(n)
			{
				case IDS_ERR_OUT_BND:str.LoadStringW(g_hInstanceEmt,IDS_ERR_OUT_BND);break;
				case IDS_MESSAGE_ERR_SAME_LAYEL: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_SAME_LAYEL);break;
				case IDS_MESSAGE_ERR_SYNTAX: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_SYNTAX);break;
				case IDS_MESSAGE_ERR_STX_NO: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_STX_NO);break;
				case IDS_MESSAGE_ERR_SYNTAX_POSI: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_POSI);break;
				case IDS_MESSAGE_ERR_INT: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_INT);break;
				case IDS_MESSAGE_ERR_UNKNOWN: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_UNKNOWN);break;
				case IDS_MESSAGE_ERR_TOOSHORT: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_TOOSHORT);break;
				case IDS_MESSAGE_ERR_SAME_ELE: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_SAME_ELE);break;
				case IDS_MESSAGE_NOT_TOOL:str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_GROUP);break;
				case IDS_MESSAGE_NOT_JOIN: str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_NOT_JOIN);break;
				case IDS_MESSAGE_ERR_NOTFOUND:
				case IDS_MESSAGE_ERR_NOTFOUND:
					str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_ERR_NOTFOUND);break;
				default:
				{
					str.LoadStringW(g_hInstanceEmt,n);break;
				}break;
			}
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)str.GetBuffer());
		}break;
	}
}
#endif

CString CCreateDraw::GetMessageStr(int mode,int n,double valDefault)
{
	CString str;
	switch(mode)
	{
		case MSG_COMMAND:
		{
			str.LoadStringW(g_hInstanceEmt,n);
			::SendMessage(m_hwndView, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&str);
		}break;
		case MSG_COMMAND_DEFAULT:
		{
			str.LoadStringW(g_hInstanceEmt,n);
			double dVal = ROUNDING(valDefault,3);
			CString strRad;
			strRad.Format(_T("%0.3f"),dVal);
			str = str + '<' + strRad + '>';
		}break;
		case MSG_COMMAND_LAYER:
		{
			str.LoadStringW(g_hInstanceEmt,n);
			str.Format(str,(int)valDefault);
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_INFO:
		{
			str.LoadStringW(g_hInstanceEmt,n);
		}break;
	}
	return str;
}
void CCreateDraw::DrawScaleRect(UINT nFlags,CDPoint pivot,CDPoint tail,BOOL reset /* FALSE */)
{
	static CDPoint lastPivot(pivot);
	static CDPoint last(tail);
	static UINT flags(nFlags);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
   glDrawBuffer(GL_FRONT);

//  glPushAttrib(GL_ALL_ATTRIB_BITS);
//	glDisable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_LOGIC_OP);
/*
	TRACE(_T("flags %d, nFlags %d\n"),flags,nFlags);
	if(flags != nFlags)
	{
		glLogicOp(GL_XOR);
		if((flags & MK_CONTROL) == 0)
		{
			glColor3ub(128, 128, 128);
			glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(lastPivot.x,lastPivot.y,lastPivot.z);
				glVertex3d(last.x,lastPivot.y,lastPivot.z);
				glVertex3d(last.x,last.y,lastPivot.z);
				glVertex3d(lastPivot.x,last.y,lastPivot.z);
			glEnd();
			glColor3ub(128, 0, 0);
		}
		else
		{
			glColor3ub(128, 128, 128);
			glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(lastPivot.x,lastPivot.y,lastPivot.z);
				glVertex3d(last.x,lastPivot.y,lastPivot.z);
				glVertex3d(last.x,last.y,lastPivot.z);
				glVertex3d(lastPivot.x,last.y,lastPivot.z);
			glEnd();
			glColor3ub(128, 0, 0);
		}
		flags = nFlags;
	}
	else
	{
		glLogicOp(GL_XOR);
		if((flags & MK_CONTROL) > 0)
			glColor3ub(128, 0, 0);
		else
			glColor3ub(128, 128, 128);
	}
*/
	bool bChange = false;
	glLogicOp(GL_XOR);
	if((nFlags & MK_CONTROL) > 0)
	{
		if(m_bIsRulerFlag == false)
		{
			glColor3ub(128, 128, 128);
			glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(lastPivot.x,lastPivot.y,lastPivot.z);
				glVertex3d(last.x,lastPivot.y,lastPivot.z);
				glVertex3d(last.x,last.y,lastPivot.z);
				glVertex3d(lastPivot.x,last.y,lastPivot.z);
			glEnd();
			bChange = true;
		}
		m_bIsRulerFlag = true;
		glColor3ub(128, 0, 0);
	}
	else
	{
		if(m_bIsRulerFlag == true)
		{
			glColor3ub(128, 0, 0);
			glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(lastPivot.x,lastPivot.y,lastPivot.z);
				glVertex3d(last.x,lastPivot.y,lastPivot.z);
				glVertex3d(last.x,last.y,lastPivot.z);
				glVertex3d(lastPivot.x,last.y,lastPivot.z);
			glEnd();
			bChange = true;
		}
		m_bIsRulerFlag = false;
		glColor3ub(128, 128, 128);
	}
	if(bChange == false)
	{
	glBegin(GL_LINE_LOOP);	
		glVertex3d(lastPivot.x,lastPivot.y,lastPivot.z);
		glVertex3d(last.x,lastPivot.y,lastPivot.z);
		glVertex3d(last.x,last.y,lastPivot.z);
		glVertex3d(lastPivot.x,last.y,lastPivot.z);
	glEnd();
	}
	if(!reset)
	{
	glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(pivot.x,pivot.y,lastPivot.z);
		glVertex3d(tail.x,pivot.y,lastPivot.z);
		glVertex3d(tail.x,tail.y,lastPivot.z);
		glVertex3d(pivot.x,tail.y,lastPivot.z);
	glEnd();
	}

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);

	wglMakeCurrent(hDC, hglRC);

	lastPivot = pivot;
	last = tail;
}



void CCreateDraw::DrawArc03Screen(CDPoint pt1, double radius, double angS, double angE,COLORREF Color)
{
	CDPoint old_pt,new_pt;
	double i = 0;
	double ang;
	ang = angE - angS;
	if(ang < 0.)
		ang = ang + PI + PI;

	glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
	while (i <= ang)
	{
		g_polarRad(pt1.x,pt1.y,i+angS,radius,new_pt.x,new_pt.y);
		glVertex3d(new_pt.x, new_pt.y, new_pt.z);
		i += 0.08;
	}
	g_polarRad(pt1.x,pt1.y,angE,radius,new_pt.x,new_pt.y);
	glVertex3d(new_pt.x, new_pt.y, new_pt.z);
	glEnd();
}


void CCreateDraw::DrawLine01Screen(CDC * pDC,CDPoint pt1, CDPoint pt2,COLORREF Color,  int nMode)
{
	pDC->SetROP2(nMode);
	CPen pen(PS_SOLID, 1, Color);
	CPen *old = pDC->SelectObject(&pen);
	pDC->MoveTo((int)ceil(pt1.x),(int)ceil(pt1.y));
	pDC->LineTo((int)ceil(pt2.x),(int)ceil(pt2.y));
	pDC->SelectObject(old);
}


void CCreateDraw::PostFind(int cnt,CDraw * pDraw)
{
	switch(cnt)
	{
		case -1:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		break;
		case SEL_MODE_INT:
		{
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_5);
			MessageBeep((WORD)-1);
		}break;
		case -3:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
		break;
		case -4:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
		break;
	}
	return;
}

double  CCreateDraw::StrSlash2double(CString str,double drad,double & srad)
{
	double rad;
	int n;
	srad = drad;
	n = str.Find('/');
	if(n < 0)
	{
		rad = _tstof(str);
		return rad;
	}
	CString s = str.Left(n);
	rad = _tstof(s);
	str.Delete(0,n+1);
	srad = _tstof(str);
	return rad;
}
void CCreateDraw::DisplaySelected_List()
{
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(),GetViewHGLRC());

	glDrawBuffer(GL_FRONT);

	CDraw * pEle;
	POSITION pos;//,posDel;
	pos = m_Arr.GetHeadPosition();
	while (pos != NULL)
	{
		pEle = (CDraw*)m_Arr.GetNext(pos);
		pEle->DefineDisplay();
	}	
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}
void CCreateDraw::DisplayCL_Offset(CCl_Group * pGrp)
{
#ifndef _WATERJET
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	
	glPushMatrix();
  glDrawBuffer(GL_BACK);

	if(pGrp->m_ngenOffset != 0)
	{
		glDeleteLists(pGrp->m_ngenOffset,1);
		pGrp->m_ngenOffset = 0;
	}
	pGrp->DisplayOffset(m_pView);

	glCallList(pGrp->m_ngenOffset);

	glFlush();

	// restore all the drawing modes
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
#endif
}

void CCreateDraw::RemoveSequence(CCl_Group * pGroup,bool bOne)
{
	while(pGroup)
	{
		if(pGroup->m_ngenNo != 0)
			glDeleteLists(pGroup->m_ngenNo,1);
		pGroup->m_ngenNo = 0;
//		glCallList(pGroup->m_ngenNo);
		if(bOne == true)
			break;
		pGroup = pGroup->m_pNext;
	}
}
void CCreateDraw::RegenSequence(int no,CCl_Group * pGroup,bool bOne)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	
	glPushMatrix();
  glDrawBuffer(GL_FRONT);
	int cnt = no+1;
	while(pGroup)
	{
		if(pGroup->m_ngenNo != 0)
			glDeleteLists(pGroup->m_ngenNo,1);
		pGroup->m_ngenNo = 0;
		pGroup->DisplayNumber(m_pView,cnt++);
		pGroup->CallSequenceList();
//		glCallList(pGroup->m_ngenNo);
		if(bOne == true)
			break;
		pGroup = pGroup->m_pNext;
	}
	glFlush();

	// restore all the drawing modes
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}
