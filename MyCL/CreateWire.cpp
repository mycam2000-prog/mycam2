#include "stdafx.h"
#include "createwire.h"
//#include <afxmt.h>
#include <time.h>

#include "Calculator.h"
#include "resource.h"
#include "global_wire.h"
#include "../mydraw/global_draw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static CRITICAL_SECTION s_csGLFrontWire;
struct GLFrontWireInit {
    GLFrontWireInit()  { InitializeCriticalSection(&s_csGLFrontWire); }
    ~GLFrontWireInit() { DeleteCriticalSection(&s_csGLFrontWire); }
};
static GLFrontWireInit s_glFrontWireInit;
static void EnterGLFrontWire() { EnterCriticalSection(&s_csGLFrontWire); }
static void LeaveGLFrontWire() { LeaveCriticalSection(&s_csGLFrontWire); }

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

CCreateWire::CCreateWire()
{
	//LogWrite(_T("CCreateDraw"),_T("Start"));
	m_pInforOrg = NULL;
	m_mode = 0;
//	m_thread_bit = 0;
	m_iLBtnCount = 0;
	m_cntSel = 0;
	bSnapSpecial = FALSE;  //  SNAP mode를 P/G가 지정한데로 TRUE이면 snapmode FALSE이면 G_Snap
  bFindedEnt = FALSE;   //  반드시 요소를 선택해야 된다.
	m_bContolMask = true;
	m_bIsRulerFlag = false;
	m_bZoom = FALSE;
	m_pFind1st = m_pSel = m_pDraw = NULL;
	m_thread_bit = m_itemmask = MY_MASK_ALL;
//	m_bRbutton_tool = 0;
//	m_modeSelect = -1;
	m_pt1st = CDPoint(0,0,0);
	m_pt2nd = CDPoint(0,0,0);
	m_pt3rd = CDPoint(0,0,0);
	m_mask = MY_MASK_NONE;
	m_pDrawInt =NULL;
	m_pFind1st = NULL;
	m_pFind2nd = NULL;
	m_pFind3rd = NULL;
	m_pSel = NULL;
	m_pDraw = NULL;
	m_noIntClick = 0;
	m_mode = 0;
	m_cnt = 0;
	m_hwndView = g_GetWireViewWnd();
	m_hdcView = g_GetViewHDC();
	m_hglrc = g_GetOpenGLHDC();
	m_pDArray = g_GetArrayWire();
	m_pDArray->ClearAllFlag();
	m_pView = g_GetViewProperty();
	m_bDrawSnap = FALSE;
	m_nMaxGap = (int)g_GetLngSelectEleWire();
	if(m_nMaxGap < 0) m_nMaxGap = 50;
	m_absInc = 0;
	m_ArrSnap.RemoveAll();
	m_pFinderThread = NULL;
	m_hFinderAbortEvent = NULL;
	m_hFinderRunEvent = NULL;
	m_hFinderPausedEvent = NULL;
	m_pThreadEle = NULL;
	m_pHiLightEle = NULL;
	m_pHiLightDrawn = NULL;
	m_hglrcThread = NULL;
	m_pHiLightThreadDrawn = NULL;
	//	g_pViewProperty->bDrawCallList = false;
//	InitSet();
}


CCreateWire::~CCreateWire()
{
	//LogWrite(_T("CCreateDraw"),_T("End\n"));
	SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_68,NULL);
	FindThreadEnd();
	Clear();
	DrawHiLight(TRUE);
	m_pHiLightEle = NULL;
	m_pHiLightDrawn = NULL;
};

void CCreateWire::Clear()
{
	m_ArrSnap.RemoveAll();
	ClearAllSelected(&m_ArrSel);
	RemoveAll_PointData(&m_Arr);
	if(g_GetArrayWire())
		g_GetArrayWire()->ClearAllFlag();
	if(m_pFind1st)
	{
		m_pFind1st->ClearSelect(TRUE);
		m_pFind1st->glDefineDisplay(g_GetViewHDC(),g_GetOpenGLHDC(),m_pView);
		m_pFind1st = NULL;
	}
	if(m_pFind2nd)
	{
		m_pFind2nd->ClearSelect(TRUE);
		m_pFind2nd->glDefineDisplay(g_GetViewHDC(),g_GetOpenGLHDC(),m_pView);
		m_pFind2nd = NULL;
	}
	if(m_pFind3rd)
	{
		m_pFind3rd->ClearSelect();
		m_pFind3rd->glDefineDisplay(g_GetViewHDC(),g_GetOpenGLHDC(),m_pView);
		m_pFind3rd = NULL;
	}
	if(m_pSel)
	{
		m_pSel->ClearSelect(TRUE);
		m_pSel->glDefineDisplay(g_GetViewHDC(),g_GetOpenGLHDC(),m_pView);
		m_pSel = NULL;
	}
	if(m_pDrawInt)
	{
		m_pDrawInt->ClearSelect(TRUE);
		m_pDrawInt->glDefineDisplay(g_GetViewHDC(),g_GetOpenGLHDC(),m_pView);
		m_pDrawInt = NULL;
	}
}
BOOL CCreateWire::IsSnapMode()
{
	BOOL rt;
	if((m_pView->SelectMode & 0x100) > 0)
		rt = TRUE;
	else
		rt = FALSE;
	return rt;
}

BOOL CCreateWire::IsPointSnap()
{
	BOOL rt;
	if(IsSnapMode() == FALSE) 
		rt = FALSE;
	else
		rt = m_bDrawSnap;
	return rt;
}


void CCreateWire::DrawHiLight(BOOL bStart)
{
	CDraw * pEle = m_pHiLightEle;	// snapshot; the finder thread may update this concurrently
//TRACE(_T("m_pHiLightEle %p  == %p\n"),m_pHiLightEle,m_pHiLightDrawn);
	if(pEle == m_pHiLightDrawn)
		return;
	HDC   hDC   = wglGetCurrentDC();
	HGLRC hglRC = wglGetCurrentContext();
	if(wglMakeCurrent(m_hdcView,m_hglrc))
	{
    glDrawBuffer(GL_FRONT_AND_BACK);
//		glDrawBuffer(GL_FRONT);
//		glLogicOp(GL_XOR);

			if(m_pHiLightDrawn)
			{
				glDisable(GL_COLOR_LOGIC_OP);
				m_pHiLightDrawn->DisplaySub(m_pView,m_pHiLightDrawn->GetColorRGB());	// erase the previous highlight (XOR)
			}
		if(pEle)
		{
      glDisable(GL_COLOR_LOGIC_OP);
			if(pEle->GetColorNo() == COLOR_RED)
				pEle->DisplaySub(m_pView,RGB(255,255,255));				// draw the current highlight (XOR)
			else
				pEle->DisplaySub(m_pView,RGB(255,0,0));				// draw the current highlight (XOR)
		}
		glFlush();
		glDisable(GL_COLOR_LOGIC_OP);
		glDrawBuffer(GL_BACK);
		m_pHiLightDrawn = pEle;
	}
	wglMakeCurrent(hDC,hglRC);
}



void CCreateWire::DrawHiLight_Thread(HDC hdc, HGLRC hRC, CDraw* pNew)
{
    if(pNew == m_pHiLightThreadDrawn) return;

    static COLORREF Col_ruler = RGB(0,127,255);
    HDC   oldhDC   = wglGetCurrentDC();
    HGLRC oldhglRC = wglGetCurrentContext();

    EnterGLFrontWire();
    BOOL bOK = (hRC != NULL) && wglMakeCurrent(hdc, hRC);
    if(!bOK)
    {
        if(m_hglrcThread) { wglDeleteContext(m_hglrcThread); m_hglrcThread = NULL; }
        if(m_hglrc && m_hdcView)
        {
            m_hglrcThread = wglCreateContext(m_hdcView);
            if(m_hglrcThread) wglShareLists(m_hglrc, m_hglrcThread);
        }
        if(!m_hglrcThread || !wglMakeCurrent(m_hdcView, m_hglrcThread))
        {
            LeaveGLFrontWire();
            return;
        }
    }

    if(m_pView)
    {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(m_pView->ViewLeft, m_pView->ViewRight,
                m_pView->ViewBottom, m_pView->ViewTop,
                -1.0e7, 1.0e7);
        glViewport(0, 0, m_pView->WindowRight, m_pView->WindowBottom);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    glDrawBuffer(GL_FRONT_AND_BACK);
    glEnable(GL_COLOR_LOGIC_OP);
    glLogicOp(GL_XOR);
    CDraw::SetHiLightWidth(5.0f);

    if(m_pHiLightThreadDrawn)
        m_pHiLightThreadDrawn->DisplaySub(m_pView, Col_ruler);
    if(pNew)
        pNew->DisplaySub(m_pView, Col_ruler);

    CDraw::SetHiLightWidth(0.0f);
    glFlush();
    glDisable(GL_COLOR_LOGIC_OP);
    glDrawBuffer(GL_BACK);

    m_pHiLightThreadDrawn = pNew;
    m_pHiLightDrawn = pNew;

    wglMakeCurrent(oldhDC, oldhglRC);
    LeaveGLFrontWire();
}
void CCreateWire::DrawSnapPoint() 
{
//	pCreateDraw->m_ptThread = ptNear;
	if(IsSnapMode() == FALSE) return;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
//	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	wglMakeCurrent(m_hdcView,m_hglrc);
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

void CCreateWire::glPlotSnapEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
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

CClLinkList * CCreateWire::FindItemCL(CDPoint pt,CCl_Group ** pClGroup,CCl_Ele ** pEle)
{
	CClLinkList * pList = NULL;
	CDPoint ptPick;
	int noFindEnt;
	pList = m_pDArray->FindItemCL(FIND_NEAR,MY_LINE | MY_ARC,m_pView,pt,ptPick,pClGroup,pEle,noFindEnt);
	return pList;
}

BOOL CCreateWire::ThreadCreateFinder(int nType)
{
    // 이전 스레드가 남아 있으면: 실행 중이면 거부, 끝났으면 정리
    if(m_pFinderThread != NULL)
    {
        DWORD dwExit = 0;
        if(GetExitCodeThread(m_pFinderThread->m_hThread, &dwExit) && dwExit == STILL_ACTIVE)
            return FALSE;
        FindThreadEnd();
    }

    AFX_THREADPROC pfnThread = NULL;
    switch(nType)
    {
    case FINDER_TYPE_1: pfnThread = ThreadFindElement; break;
    case FINDER_TYPE_2: pfnThread = ThreadFunction_2;  break;
    default:
        ASSERT(FALSE);
        return FALSE;
    }

    // 모두 수동 리셋 이벤트
    m_hFinderAbortEvent  = CreateEvent(NULL, TRUE, FALSE, NULL);   // 중단 요청
    m_hFinderRunEvent    = CreateEvent(NULL, TRUE, TRUE,  NULL);   // 신호 상태 = 실행, 비신호 = 일시정지
    m_hFinderPausedEvent = CreateEvent(NULL, TRUE, FALSE, NULL);   // 스레드가 일시정지에 들어갔음
    ASSERT(m_hFinderAbortEvent && m_hFinderRunEvent && m_hFinderPausedEvent);
    if(m_hFinderAbortEvent == NULL || m_hFinderRunEvent == NULL || m_hFinderPausedEvent == NULL)
    {
        FindThreadEnd();    // m_pFinderThread 가 NULL 이므로 이벤트만 정리
        return FALSE;
    }

    m_nFinderType = nType;

    CWinThread* pThread = AfxBeginThread(pfnThread, this,
                                         THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED);
    if(pThread == NULL)
    {
        FindThreadEnd();
        return FALSE;
    }

    pThread->m_bAutoDelete = FALSE;   // delete는 FindThreadEnd에서
    m_pFinderThread = pThread;
    pThread->ResumeThread();
    return TRUE;
}

void CCreateWire::FindThreadEnd()
{
    if(m_pFinderThread)
    {
        HANDLE hThread = m_pFinderThread->m_hThread;
        DWORD  dwExit  = 0;

        if(GetExitCodeThread(hThread, &dwExit) && dwExit == STILL_ACTIVE)
        {
            // 혹시 다른 곳에서 SuspendThread 로 멈춰 두었을 경우를 대비해 깨운다
            // (이벤트 방식 일시정지는 아래 SetEvent(abort) 로 풀린다)
            int nSuspend;
            do {
                nSuspend = (int)m_pFinderThread->ResumeThread();
            } while(nSuspend > 1);

            if(m_hFinderAbortEvent)
                SetEvent(m_hFinderAbortEvent);

            // 정상 종료를 먼저 기다리고, 안 되면 최후 수단
            if(WaitForSingleObject(hThread, 3000) == WAIT_TIMEOUT)
            {
                TRACE(_T("Finder thread timeout - TerminateThread\n"));
                if(!TerminateThread(hThread, 1))
                    TRACE(_T("TerminateThread Error Code: %d\n"), GetLastError());
                WaitForSingleObject(hThread, INFINITE);
            }
        }

        delete m_pFinderThread;   // m_hThread도 CWinThread 소멸자가 닫음
        m_pFinderThread = NULL;
    if(m_hglrcThread) { wglDeleteContext(m_hglrcThread); m_hglrcThread = NULL; }
    m_pHiLightThreadDrawn = NULL;
    }

    if(m_hFinderAbortEvent)
    {
        CloseHandle(m_hFinderAbortEvent);
        m_hFinderAbortEvent = NULL;
    }
    if(m_hFinderRunEvent)
    {
        CloseHandle(m_hFinderRunEvent);
        m_hFinderRunEvent = NULL;
    }
    if(m_hFinderPausedEvent)
    {
        CloseHandle(m_hFinderPausedEvent);
        m_hFinderPausedEvent = NULL;
    }
}
#if 0
void CCreateWire::FindThreadEnd()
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

BOOL CCreateWire::ThreadCreateFinder(int nType)
{
    if(m_pFinderThread != NULL)
        return FALSE;               // 이미 실행 중

/*    if(m_hFinderAbortEvent == NULL)
    {
        m_hFinderAbortEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
        ASSERT(m_hFinderAbortEvent);
    }
    else
        ResetEvent(m_hFinderAbortEvent);
*/

    m_hFinderAbortEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
    ASSERT(m_hFinderAbortEvent);

    AFX_THREADPROC pfnThread = NULL;
    switch(nType)
    {
    case FINDER_TYPE_1: pfnThread = ThreadFindElement;   break;
    case FINDER_TYPE_2: pfnThread = ThreadFunction_2; break;
    default:
        ASSERT(FALSE);
        return FALSE;
    }

    m_nFinderType   = nType;
    m_pFinderThread = AfxBeginThread(pfnThread, this);
    ASSERT(m_pFinderThread);

    return (m_pFinderThread != NULL);
}
#endif

void CCreateWire::FindThreadStart(int nType)
{
	ThreadCreateFinder(nType);
}

#if 0
void CCreateWire::SuspendThread()
{
	if(m_pFinderThread)
		m_pFinderThread->SuspendThread();
}

void CCreateWire::ResumeThread()
{
	if(m_pFinderThread)
		m_pFinderThread->ResumeThread();
}
#endif
// 일시정지 요청: 실행 이벤트를 내리고, 스레드가 대기 지점에 들어갈 때까지 기다린다.
// ::SuspendThread 와 달리 여러 번 호출해도 한 번의 ResumeThread() 로 풀린다.
void CCreateWire::SuspendThread()
{
	if(m_pFinderThread == NULL || m_hFinderRunEvent == NULL)
		return;

	DWORD dwExit = 0;
	if(!GetExitCodeThread(m_pFinderThread->m_hThread, &dwExit) || dwExit != STILL_ACTIVE)
		return;

	ResetEvent(m_hFinderRunEvent);
	if(m_hFinderPausedEvent)
	{
		if(WaitForSingleObject(m_hFinderPausedEvent, 500) == WAIT_TIMEOUT)
			TRACE(_T("[CCreateWire::SuspendThread] pause acknowledge timeout\n"));
	}
}

void CCreateWire::ResumeThread()
{
	if(m_hFinderRunEvent)
		SetEvent(m_hFinderRunEvent);
}

void CCreateWire::SetThreadBit(int bit,bool byctl)
{
		m_thread_bit = bit;
		m_bContolMask = byctl;
/*	if(abs == true)
		m_thread_bit = bit;
	else
	{
		BOOL gb = g_GetDrawItemMask();
		m_thread_bit = bit & gb;
	}
*/
}
UINT CCreateWire::GetThreadBit()
{
/*
	UINT rt;
	if(m_bContolMask == true)
		rt = m_itemmask & g_GetDrawItemMask();
	else
		rt = m_thread_bit;
	return rt;
*/
	return m_thread_bit;
}

// Finder 스레드 중단 신호 확인. dwWait > 0 이면 Sleep 대신 그 시간만큼 대기하다가
// 중단 신호가 오면 즉시 TRUE 를 돌려준다.
static inline BOOL IsFinderAbort(HANDLE hEvent, DWORD dwWait = 0)
{
	if(hEvent == NULL)
	{
		if(dwWait > 0)
			Sleep(dwWait);
		return FALSE;
	}
	return (WaitForSingleObject(hEvent, dwWait) == WAIT_OBJECT_0);
}

// Finder 스레드 점검 지점: 중단 요청과 일시정지 요청을 함께 처리한다.
//   FINDER_CONTINUE : 계속 진행
//   FINDER_ABORT    : 종료해야 함
//   FINDER_RESUMED  : 일시정지 후 재개됨 - 그동안 도면이 바뀌었을 수 있으므로 처음부터 다시 탐색
enum { FINDER_CONTINUE = 0, FINDER_ABORT = 1, FINDER_RESUMED = 2 };

static int FinderCheckpoint(HANDLE hAbort, HANDLE hRun, HANDLE hPaused, DWORD dwWait = 0)
{
	if(hRun && WaitForSingleObject(hRun, 0) == WAIT_TIMEOUT)
	{
		// 실행 이벤트가 다시 켜질 때까지 대기. 대기 중에는 아무 작업도 하지 않는다.
		while(WaitForSingleObject(hRun, 0) == WAIT_TIMEOUT)
		{
			if(hPaused)
				SetEvent(hPaused);

			DWORD dwRet;
			if(hAbort)
			{
				HANDLE hWait[2] = { hAbort, hRun };
				dwRet = WaitForMultipleObjects(2, hWait, FALSE, INFINITE);
			}
			else
			{
				dwRet = WaitForSingleObject(hRun, INFINITE);
				if(dwRet == WAIT_OBJECT_0)
				dwRet = WAIT_OBJECT_0 + 1;   // 재개 (중단과 구분)
			}

			if(hPaused)
				ResetEvent(hPaused);

			if(dwRet == WAIT_OBJECT_0)
				return FINDER_ABORT;
			if(dwRet == WAIT_FAILED)
			{
				Sleep(10);
				break;
			}
		}
		return FINDER_RESUMED;
	}

	return IsFinderAbort(hAbort, dwWait) ? FINDER_ABORT : FINDER_CONTINUE;
}

// 스레드 함수 안에서 쓰는 축약 매크로
#define FINDER_CHECK(wait)	FinderCheckpoint(pCreateDraw->m_hFinderAbortEvent, pCreateDraw->m_hFinderRunEvent, pCreateDraw->m_hFinderPausedEvent, (wait))

UINT CCreateWire::ThreadFindElement(LPVOID pParam) 
{
	#define lng_sel 20
	#define no_max_sel 8
	#define Sleep_time 30

	CCreateWire * pCreateDraw = (CCreateWire*)pParam;
	CDrawLinkArray * pDArr = pCreateDraw->m_pDArray;
	CDrawLinkProperty * pGroup;
	CDPoint ptPick,ptNear;
	CPoint ptold;
	CDPoint * ptBase,ptint,ptOld_Thread;
	CDPoint ptsnap[no_max_sel];
	CDraw * pDraw,* pSelect,* p2nd,* pDrawNear;
	CPtrArray listdata;
	ptBase = NULL;
	int cnt;
	double tol = -1;
	double tmplng,lngnear;
	ptold.SetPoint(-1,-1);
	ptOld_Thread.SetPoint(1.e10,1.e10,1.e10);
	int nbit = SEL_THREAD_SERACH;
	int nAbortCheck = 0;
		while(1)
		{
RESTART:
				if(FINDER_CHECK(0) == FINDER_ABORT)
					return 1;

				lngnear = 500.;
				pCreateDraw->m_pThreadEle = NULL;
				listdata.RemoveAll();
				pDrawNear = pSelect = NULL;
				pGroup = pDArr->GetAt(1);
				while(pGroup)
				{
					ptPick = pCreateDraw->m_ptCurrentCursor;
					ptPick = ptPick.Screen2Real(pCreateDraw->m_pView);
					if(pGroup->IsDraw() == TRUE)
					{
						pDraw = pGroup->GetHead()->GetHead();
						while(pDraw)
						{
							// 도면이 클 때 순회 중에도 중단/일시정지 확인 (256개마다)
							if((++nAbortCheck & 0xFF) == 0)
							{
								int nCheck = FINDER_CHECK(0);
								if(nCheck == FINDER_ABORT)
									return 1;
								if(nCheck == FINDER_RESUMED)
									goto RESTART;	// 일시정지 동안 pDraw 가 지워졌을 수 있음
							}
//							if((pDraw->GetShapeTypeBits() & pCreateDraw->GetThreadBit()) > 0)
							if(pDraw->GetShapeTypeBits() & pCreateDraw->GetThreadBit())
							{
								if(pDraw->isInViewableArea(pCreateDraw->m_pView))
								{
									tol = pDraw->FindItem(FIND_NEAR,pCreateDraw->m_pView,FIND_RADIUS,ptPick,ptNear,lng_sel,ptBase);
									if(tol == 1)
									{
										pCreateDraw->m_ptThreadNear = ptNear;
										if(listdata.GetSize() == 0)
										{
											listdata.Add(pDraw);
											pSelect = pDraw;
										}
										else
										{
											if(pSelect->IntersectionBOth(pDraw,ptNear,ptint) == TRUE)
											{
												listdata.Add(pDraw);
												pSelect = pDraw;
											}
										}
									} // tol = 1
									else if((tol > 1) && (tol <= lngnear/*lng_sel*/) && (tol <= lng_sel))
									{
										if(tol < lngnear)
										{
											pCreateDraw->m_ptThreadNear = ptNear;
											lngnear = tol;
											pSelect = pDrawNear = pDraw;
										}
									}
									else
									{
										TRACE("None Selected\n");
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
/*							else if((listdata.GetSize() == 1) && (pCreateDraw->GetSnap() == FIND_INT) && (pCreateDraw->m_pFind1st != NULL))
								goto DONE;
*/
						}
						pDraw = pDraw->m_pNext;
					}
				}
				pGroup = pGroup->m_pNext;
			}
DONE:
			 cnt = 0;
			// record the element under the cursor; the UI thread draws the highlight in OnMouseMove
			pCreateDraw->m_pHiLightEle = pSelect;
			pCreateDraw->DrawHiLight_Thread(
				pCreateDraw->m_hdcView,
				pCreateDraw->m_hglrcThread,
				pSelect
			);
			if((pCreateDraw->GetSnap() != 0) && (pCreateDraw->m_pHiLightEle))
			{
				if(pDrawNear && (listdata.GetSize() == 0))
				{
					listdata.Add(pDrawNear);
					pSelect = pDrawNear;
				}

				if(listdata.GetSize() == 0)
				{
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
				}
				else if(listdata.GetSize() == 1)
				{
//					TRACE(_T("[CLine Thread bFind =  TRUE\n"));
					if((pCreateDraw->GetSnap() & FIND_CEN) > 0)
					{
						if(pSelect->GetShapeType() == ENT_CIRCLE)
						{
							if(pCreateDraw->IsSnapCircleOnly() == TRUE)
							{
								pCreateDraw->m_pThreadEle = pSelect;
								ptsnap[cnt] = pSelect->GetCenterPoint();
								ptsnap[cnt].SetDrawStyle(POINT_CIRCLE,DRAW_SNAP_SIZE);
								cnt++;
							}
						}
						else if(pSelect->GetShapeType() == ENT_ARC)
						{
							if(pCreateDraw->IsSnapArcOnly() == TRUE)
							{
								pCreateDraw->m_pThreadEle = pSelect;
								ptsnap[cnt] = pSelect->GetCenterPoint();
								ptsnap[cnt].SetDrawStyle(POINT_CIRCLE,DRAW_SNAP_SIZE);
								cnt++;
							}
						}
					}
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
				else if(listdata.GetSize() == 2)
				{
					pCreateDraw->m_pThreadEle = pSelect;
					if((pCreateDraw->GetSnap() & FIND_INT) > 0)					
					{
						p2nd = (CDraw*)listdata.GetAt(0);
						if(pSelect->IntersectionBOth(p2nd,ptNear,ptint) == TRUE)
						{
							ptsnap[cnt] = ptint;
							ptsnap[cnt].SetDrawStyle(POINT_CROSS,DRAW_SNAP_SIZE);
							cnt++;
						}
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
				while(ptold == pCreateDraw->m_ptCurrentCursor)
				{
//				TRACE(_T(" Sleep\n"));
					int nCheck = FINDER_CHECK(Sleep_time);
					if(nCheck == FINDER_ABORT)
						return 1;
					if(nCheck == FINDER_RESUMED)
						goto RESTART;
				}
			}//if(pSelect != NULL)
			else
			{
//				TRACE(_T("[CLine Thread bFind =                 FALSE\n"));
				pCreateDraw->m_pThreadEle = NULL;
				pCreateDraw->m_pHiLightEle = NULL;
				pCreateDraw->DrawHiLight_Thread(
					pCreateDraw->m_hdcView,
					pCreateDraw->m_hglrcThread,
					NULL
				);
				ptOld_Thread.SetPoint(1.e10,1.e10,1.e10);
				if(FINDER_CHECK(Sleep_time) == FINDER_ABORT)
					return 1;
			}
	}
	listdata.RemoveAll();
	return 0;
}


/////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////

UINT CCreateWire::ThreadFunction_2(LPVOID pParam) 
{
	#define lng_sel 20
	#define no_max_sel 8
	#define Sleep_time 30

	CCreateWire * pCreateDraw = (CCreateWire*)pParam;
	CDrawLinkArray * pDArr = pCreateDraw->m_pDArray;
	CDrawLinkProperty * pGroup;
	CCl_Group * pCl;
	CCl_Ele * pFind;
	CDPoint ptPick,ptNear;
	CPoint ptold;
	CDPoint * ptBase,ptint,ptOld_Thread;
	CDPoint ptsnap[no_max_sel];
	CDraw * pSelect,* p2nd,* pDrawNear;
	CPtrArray listdata;
	ptBase = NULL;
	int cnt;
	double tol = -1;
	double tmplng,lngnear;
	ptold.SetPoint(-1,-1);
	ptOld_Thread.SetPoint(1.e10,1.e10,1.e10);
	int nbit = SEL_THREAD_SERACH;
	int nAbortCheck = 0;
	while(1)
	{
RESTART:
		if(FINDER_CHECK(0) == FINDER_ABORT)
			return 1;

		lngnear = 500.;
		pCreateDraw->m_pThreadEle = NULL;
		listdata.RemoveAll();
		pDrawNear = pSelect = NULL;
		pGroup = pDArr->GetAt(1);
		while(pGroup)
		{
			ptPick = pCreateDraw->m_ptCurrentCursor;
			ptPick = ptPick.Screen2Real(pCreateDraw->m_pView);
			if(pGroup->IsDrawCL() == TRUE)
			{
				pCl = pGroup->GetHeadCL()->GetHead();
				while(pCl)
				{
					if((++nAbortCheck & 0xFF) == 0)
					{
						int nCheck = FINDER_CHECK(0);
						if(nCheck == FINDER_ABORT)
							return 1;
						if(nCheck == FINDER_RESUMED)
						goto RESTART;	// 일시정지 동안 pCl 가 지워졌을 수 있음
					}
					if(pCl->isInViewableArea(pCreateDraw->m_pView))
					{
						pFind = pCl->FindItemThread(pCreateDraw->m_pView,lng_sel,ptPick,ptNear,ptBase);
					}
					if(ptold != pCreateDraw->m_ptCurrentCursor)
					{
						ptold = pCreateDraw->m_ptCurrentCursor;
						goto RESTART;
					}
					pCl = pCl->GetNext();
				}
			}
			pGroup = pGroup->m_pNext;
		}
		// 쉬지 않고 재스캔하면 CPU 를 계속 점유하므로 대기 (중단 신호 오면 즉시 종료)
		if(FINDER_CHECK(Sleep_time) == FINDER_ABORT)
			return 1;
	}
	listdata.RemoveAll();
	return 0;
}
#undef FINDER_CHECK


CDraw * CCreateWire::GetThreadEle()
{
	return m_pHiLightEle;
}


CDraw * CCreateWire::FindSnapCenterPoint(CDPoint ptPick,double gap)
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

void CCreateWire::AddSnapCenterPoint(CDraw * pCircle)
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

void CCreateWire::SetSnapZero()
{
	m_pView->snap &= 0xffff0000;
}

UINT CCreateWire::GetSnap()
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

BOOL CCreateWire::IsSnapCircleOnly()
{
	BOOL rt = FALSE;
	int nbit = FIND_TAN | FIND_PER | FIND_QRT | FIND_NEAR;
	if((GetSnap() & FIND_CEN) > 0)
	{
		if((GetSnap() & nbit) == 0)
			rt = TRUE;
	}
	return rt;
}

BOOL CCreateWire::IsSnapArcOnly()
{
	BOOL rt = FALSE;
//	int nbit = FIND_TAN | FIND_PER | FIND_QRT | FIND_NEAR;
	if(GetSnap() == FIND_CEN)
	{
//		if((GetSnap() & nbit) == 0)
			rt = TRUE;
	}
	return rt;
}


void CCreateWire::RemoveAll_PointData(CPtrList * pList)
{
	if(pList==NULL) return;
	CDraw * pDraw;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(g_GetViewHDC(), g_GetOpenGLHDC());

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

void CCreateWire::ClearAllSelected(CPtrArray * pArr)
{
	if(pArr == NULL) return;
	int cnt = pArr->GetSize();
	CDraw * pDraw;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(g_GetViewHDC(), g_GetOpenGLHDC());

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

BOOL CCreateWire::IsNumeric_XY(CString strSource,double & xx,double & yy,BOOL bOrigin)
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
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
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
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
	}
	return rt;
}

BOOL CCreateWire::IsNumeric(const CString& strSource,double & val,bool bMsg)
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
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
        return FALSE;
      } 
      //소수점이 있는 경우
      int iDotPos = strData.Find(_T(".")); 
      if (0 <= iDotPos)
      {
        if (0<= strData.Find(_T("."), iDotPos + 1))    // 두번째 "."
        {
						if(bMsg)
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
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
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
						return FALSE;
					}
				}
			else //정수인 경우
				{
					if(bNextSign)
					{
						if(bMsg)
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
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
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
					return FALSE;
				}
		 }
		 else
			 return FALSE;
  }
  catch(...)
  {
				if(bMsg)
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
        return FALSE;
  }
}

CString CCreateWire::GetMessageStr(int mode,int n,double valDefault)
{
	CString str;
	switch(mode)
	{
		case MSG_COMMAND:
		{
			str.LoadStringW(g_hInstanceWire,n);
			WireTranslate(str);
			::SendMessage(m_hwndView, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&str);
		}break;
		case MSG_COMMAND_DEFAULT:
		{
			str.LoadStringW(g_hInstanceWire,n);
			WireTranslate(str);
			double dVal = ROUNDING(valDefault,3);
			CString strRad;
			strRad.Format(_T("%0.3f"),dVal);
			str = str + '<' + strRad + '>';
		}break;
		case MSG_COMMAND_LAYER:
		{
			str.LoadStringW(g_hInstanceWire,n);
			WireTranslate(str);
			str.Format(str,(int)valDefault);
			::SendMessage(g_GetWireCommandWnd(), WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_INFO:
		{
			str.LoadStringW(g_hInstanceWire,n);
			WireTranslate(str);
		}break;
	}
	return str;
}
void CCreateWire::SendMessagePrevious()
{
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//	::SendMessage(GetCommandWnd(), WM_USER_MESSAGE, MSG_COMMAND_DEFAULT,(LPARAM)this);
}

void CCreateWire::DrawScaleRect(UINT nFlags,CDPoint pivot,CDPoint tail,BOOL reset /* FALSE */)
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

void CCreateWire::SetSelectMode(short mode)
{
	m_modeSelect = mode;
	switch(m_modeSelect)
	{
		case SEL_MODE_INDI:
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));break;
		case SEL_MODE_CHAIN:
			m_iLBtnCount = SEL_MODE_CHAIN;
			SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_CL_58);
			SetCreateMessage(SEL_COLOR_MSG-1,IDS_MESSAGE_CL_110);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(SEL_COLOR_MSG));break;
		case SEL_MODE_COLOR:
			m_iLBtnCount = SEL_MODE_COLOR;
			SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_CL_109);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(SEL_COLOR_MSG));break;
			break;
		case SEL_MODE_WINDOW:
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_21);
			m_iLBtnCount = 0;
			break;
		case SEL_MODE_OVERLAP:
			{
				CString str,strinfo;
				int cnt;
				cnt =m_pDArray->FindDuplicateItem(&m_Arr,m_hdcView,m_hglrc);
				str.LoadStringW(g_hInstanceWire,IDS_MESSAGE_CL_160);
				strinfo.Format(str,cnt);
				::SendMessage(g_GetWireCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strinfo.GetBuffer());
			}break;
		default:
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));break;
	}
}


void CCreateWire::DisplayCL_Offset(CCl_Group * pGrp)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	
	glPushMatrix();
  glDrawBuffer(GL_BACK);

	pGrp->SetDisplayOffsetDirty();
	pGrp->DisplayOffset(m_pView);

	glFlush();

	// restore all the drawing modes
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}
CCreateWire::PICK_RESULT
CCreateWire::AcquirePoint(UINT nFlags, CPoint point, CDPoint& ptOut,
                          CDraw** ppEnt, BOOL bOrtho, UINT nSnapOffMask,BOOL bSnap)
{
	if(ppEnt) *ppEnt = NULL;

	// 1) 파인더 스레드가 이미 스냅점을 확정한 경우
	if((IsPointSnap() == TRUE) && (bSnap == TRUE))
	{
		ptOut = GetThreadPoint();
		m_bDrawSnap = FALSE;
		DrawSnapPoint();
		if(ppEnt) *ppEnt = GetThreadEle();
//		m_pThreadEle = NULL;   // ★
//		m_bDrawSnap  = FALSE;  // ★
		return PICK_OK;
	}

	int snap;
	if((nFlags & nSnapOffMask) > 0)
		snap = FIND_NONE;
	else
		snap = GetSnapLocal();

	// 2) 스냅 없음 -> 커서 좌표 (직교모드 적용)
	if(snap == FIND_NONE)
	{
		CPoint ptScreen1st = m_pt1st.Real2Screen(m_pView);;
		ptOut = point;
		ptOut = ptOut.Screen2Real(m_pView);
/*
		if(bOrtho == TRUE && (g_IsOrthoMode() == TRUE || (nFlags & MK_SHIFT) > 0))
		{
			if(abs(ptScreen1st.x - (int)point.x) >= abs(ptScreen1st.y - (int)point.y))
				ptOut.y = m_pt1st.y;
			else
				ptOut.x = m_pt1st.x;
		}
*/
		return PICK_OK;
	}

	// 3) 스냅 검색 ? 교점 처리 포함, 에러 메시지도 FindItem 내부에서 이미 전송됨
	CDraw* pDraw = FindItem(snap, point, ptOut, m_cnt, g_GetDrawItemMask());

	switch(m_cnt)
	{
	case SEL_MODE_INT:		return PICK_PENDING;	// -2
	case SEL_MODE_MULTI:	return PICK_MULTI;		// -3
	case 0:					return PICK_OK;			// 스냅 미적용 좌표
	case 1:
		if(ppEnt) *ppEnt = pDraw;
		m_pThreadEle = NULL;   // ★
		m_bDrawSnap  = FALSE;  // ★
		return PICK_OK;
	default:				return PICK_FAIL;		// -1
	}
}


BOOL CCreateWire::FindMultiEntities(int mode,CPtrArray * pArr,CDraw ** pSel)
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

CDraw * CCreateWire::FindArray(CPtrArray * pArr, CDPoint pt,int & cnt)
{
	CDraw * pEle,* pSel;
	double lng,tmp;
	lng = 1.e10;
	int size = pArr->GetSize();
	if(size == 0) return NULL;
	pSel = NULL;
	pt = pt.Screen2Real(m_pView);
	for(int i = 0; i < size; i++)
	{
		pEle = (CDraw*)pArr->GetAt(i);
		switch(pEle->GetShapeType())
		{
			case ENT_LINE:
			{
				if(((CLine*)pEle)->FindItem(pt,m_pView->ZoomLevel,10.,tmp) == TRUE)
				{
					if(tmp < lng)
					{
						cnt = i;
						lng = tmp;
						pSel = pEle;
					}
				}
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pEle)->FindItem(pt,m_pView->ZoomLevel,10.,tmp) == TRUE)
				{
					if(tmp < lng)
					{
						cnt = i;
						lng = tmp;
						pSel = pEle;
					}
				}
			}break;
		}
	}
	return pSel;
}

CDraw * CCreateWire::FindItem(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CDPoint * ptBase)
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
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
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
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_MULTI_SEL);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_MULTI);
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
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_5);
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

CDraw * CCreateWire::FindItemReal(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CPtrArray * pList,CDPoint * ptBase)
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
/*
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
						SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_5);
						MessageBeep((WORD)-1);
						m_noIntClick = 1;
					}
					else if(m_pDrawInt == pDraw)
					{
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SAME_ELE);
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
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_INT);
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
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_INT);
						}
					}
				}
			}break;
		}//switch
	}
*/
	return pDraw;
}

void CCreateWire::RegenSequence(int no,CCl_Group * pGroup,bool bOne)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(g_GetViewHDC(), g_GetOpenGLHDC());
	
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

int CCreateWire::GetACtiveLayer()
{
	int lay;
	if(m_pView->Viewable == TRUE)
		lay = 0;
	else
		lay = m_pView->layer;
	return lay;
}

void CCreateWire::PostFind(int cnt,CDraw * pDraw)
{
	switch(cnt)
	{
		case -1:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		break;
		case SEL_MODE_INT:
		{
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_5);
			MessageBeep((WORD)-1);
		}break;
		case -3:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SAME_ELE);
		break;
		case -4:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_INT);
		break;
	}
	return;
}
void CCreateWire::RemoveSequence(CCl_Group * pGroup,bool bOne)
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

void CCreateWire::OnMouseMove(UINT nFlags, CPoint point)
{
	DrawSnapPoint();
	m_ptCurrentCursor = m_ptLastCursor = point;
	glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
}

BOOL CCreateWire::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	m_ArrSnap.RemoveAll();
	return TRUE;
}

BOOL CCreateWire::SetInput(UINT nChar,LPCTSTR str)
{
	return FALSE;
}
bool CCreateWire::Escape(int mode)
{
	return false;
}

void CCreateWire::Add_RemoveAtArr(CPtrList * pList,CDraw * pRemove)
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

BOOL CCreateWire::FindItemSel(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CDPoint * ptBase)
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