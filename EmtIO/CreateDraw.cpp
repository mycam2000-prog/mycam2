#include "stdafx.h"
#include "../mydraw/insert.h"
#include "createDraw.h"
//#include <afxmt.h>
#include <time.h>

#include "Calculator.h"
#include "resource.h"
#include "LangApply.h"
#include "global.h"
#include "../mydraw/global_draw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// [crosshair-ghost fix] Front-buffer GL overlays (cross cursor, rubber-band,
// highlight, snap marker) are drawn from BOTH the UI thread and the finder
// thread onto the same window DC. Concurrent wglMakeCurrent + XOR draws tear
// each other and leave trails, so serialize every front-buffer overlay with a
// single process-wide critical section.
CRITICAL_SECTION g_csGLFront;
struct GLFrontCSInit {
	GLFrontCSInit()  { InitializeCriticalSection(&g_csGLFront); }
	~GLFrontCSInit() { DeleteCriticalSection(&g_csGLFront); }
};
static GLFrontCSInit s_glFrontCSInit;

void g_EnterGLFront() { EnterCriticalSection(&g_csGLFront); }
void g_LeaveGLFront() { LeaveCriticalSection(&g_csGLFront); }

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
	m_ZoomCnt = m_cntSel = 0;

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
	m_pSnapInt = NULL;
	m_pDrawInt =NULL;
	m_pFind1st = NULL;
	m_pFind2nd = NULL;
	m_pFind3rd = NULL;
	m_pSel = NULL;
	m_pDraw = NULL;
	m_noIntClick = 0;
	m_mode = 0;
	m_cntMulti = m_cnt = 0;
	m_nMaxGap = g_Get_Select_Length();
	m_absInc = 0;
	m_itemmask = MY_MASK_ALL;
	m_pPointThread_1 = NULL;
	m_pPointThread_2 = NULL;
	m_pPointThread_3 = NULL;
	m_pFinderThread = NULL;
	m_hFinderAbortEvent = NULL;
	m_hFinderRunEvent = NULL;
	m_hFinderPausedEvent = NULL;
	m_hFinderDelayRestartEvent = NULL;
	m_pJustCreated = NULL;
	m_pThreadEle = NULL;
	m_ArrSnap.RemoveAll();
	m_pHiLightEle = NULL;
	m_pHiLightDrawn = NULL;
	m_pHiLightThreadDrawn = NULL;
	m_pSelelctThread = NULL;
	m_bDrawSnap = FALSE;
	SetSelectMode(SEL_MODE_INDI);
//	g_SetSnapMode(TRUE);
	SetItemMask(g_GetDrawItemMask());
	m_bThreadNextSearch = false;
	m_bSnapModeOrigin = g_IsSnapMode();
	//	g_pViewProperty->bDrawCallList = false;
//	InitSet();
}



CCreateDraw::~CCreateDraw()
{
	//LogWrite(_T("CCreateDraw"),_T("End\n"));
	FindThreadEnd();
	g_SendMessageGL_VIEW(ITEM_MASK,PVOID(FALSE));
	if(m_bDrawSnap == TRUE)
	{
	  m_pThreadEle = NULL;
//		DrawSnapPoint();
	}
	m_pHiLightEle = NULL;
	SetSelectThread(NULL);
	Clear();
	g_SetSnapMode(m_bSnapModeOrigin);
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
};


void CCreateDraw::DrawOriginColor(CDraw * pDraw)
{
	m_pHiLightDrawn = m_pHiLightEle = NULL;
	HDC   hDC   = wglGetCurrentDC();
	HGLRC hglRC = wglGetCurrentContext();
	if(wglMakeCurrent(m_hdcView,m_hglrc))
	{
		glDrawBuffer(GL_FRONT);
		glEnable(GL_COLOR_LOGIC_OP);
		glLogicOp(GL_COPY);
		pDraw->DisplaySub(m_pView,pDraw->GetColorRGB());	// erase the previous highlight (XOR)
		glFlush();
		glDisable(GL_COLOR_LOGIC_OP);
		glDrawBuffer(GL_BACK);
	}
	wglMakeCurrent(hDC,hglRC);
}

BOOL CCreateDraw::IsValidIntersectPoint( CDPoint pt)
{
/*
CRect rc;
	m_pView->GetClientRect(&rc);

	CPoint ptScr = pt.Real2Screen(m_pView);

	// 화면 크기의 200배를 넘어가면 사실상 평행으로 간주
	const long nLimitX = rc.Width()  * 200;
	const long nLimitY = rc.Height() * 200;

	if(ptScr.x < -nLimitX || ptScr.x > nLimitX) return FALSE;
	if(ptScr.y < -nLimitY || ptScr.y > nLimitY) return FALSE;
*/
	return TRUE;
}

void CCreateDraw::ResetHiLight()
{
	m_pHiLightEle = NULL;
	m_pHiLightDrawn = NULL;
}


#if 0
void CCreateDraw::DrawHiLight(BOOL bStart)
{
	CDraw * pEle = m_pHiLightEle;	// snapshot; the finder thread may update this concurrently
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
			if(pEle->GetShapeType() == ENT_INSERT)
			{
				if(pEle->GetColorNo() == COLOR_RED)
					((CInsert*)pEle)->DisplaySelectedColor(m_pView,RGB(255,255,255));				// draw the current highlight (XOR)
				else
					((CInsert*)pEle)->DisplaySelectedColor(m_pView,RGB(255,0,0));				// draw the current highlight (XOR)
			}
			else
			{
				if(pEle->GetColorNo() == COLOR_RED)
					pEle->DisplaySub(m_pView,RGB(255,255,255));				// draw the current highlight (XOR)
				else
					pEle->DisplaySub(m_pView,RGB(255,0,0));				// draw the current highlight (XOR)
			}
		}
		glFlush();
		glDisable(GL_COLOR_LOGIC_OP);
		glDrawBuffer(GL_BACK);
		m_pHiLightDrawn = pEle;
	}
	wglMakeCurrent(hDC,hglRC);
}
#endif

void CCreateDraw::DrawHiLight(BOOL bStart)
{
	static COLORREF Col_ruler = RGB(0,127,255);
	CDraw * pEle = m_pHiLightEle;	// snapshot; the finder thread may update this concurrently
	if((pEle == m_pHiLightDrawn) && !bStart)
		return;
	HDC   hDC   = wglGetCurrentDC();
	HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();   // [crosshair-ghost fix] serialize vs finder-thread snap
	if(wglMakeCurrent(m_hdcView,m_hglrc))
	{
		glDrawBuffer(GL_FRONT_AND_BACK);

		// XOR 모드 ON : 같은 색으로 두 번 그리면 지워지므로 하이라이트 토글에 사용
		glEnable(GL_COLOR_LOGIC_OP);
		glLogicOp(GL_XOR);

		// 하이라이트 선 두께 (glSetLineType 내부에서 적용됨)
		CDraw::SetHiLightWidth(5.0f);

		// 이전 하이라이트를 그릴 때와 동일한 색/두께로 다시 XOR 하여 지운다
		if(m_pHiLightDrawn)
		{
			if(m_pHiLightDrawn->GetShapeType() == ENT_INSERT)
				((CInsert*)m_pHiLightDrawn)->DisplaySelectedColor(m_pView,Col_ruler);	// erase the previous highlight (XOR)
			else
				m_pHiLightDrawn->DisplaySub(m_pView,Col_ruler);	// erase the previous highlight (XOR)
		}
		// 새 하이라이트를 두꺼운 선으로 XOR 그리기
		if(pEle)
		{
			if(!bStart)
			{
				if(pEle->GetShapeType() == ENT_INSERT)
					((CInsert*)pEle)->DisplaySelectedColor(m_pView,Col_ruler);				// draw the current highlight (XOR)
				else
					pEle->DisplaySub(m_pView,Col_ruler);				// draw the current highlight (XOR)
			}
			else
			{
				m_pHiLightDrawn = NULL;
				pEle = NULL;
			}
		}

		CDraw::SetHiLightWidth(0.0f);			// 하이라이트 두께 해제 (이후 일반 그리기는 원래 두께)
		glFlush();
		glDisable(GL_COLOR_LOGIC_OP);
		glDrawBuffer(GL_BACK);
		m_pHiLightDrawn = pEle;
	}
	wglMakeCurrent(hDC,hglRC);
	g_LeaveGLFront();
}

void CCreateDraw::DrawHiLight_Thread(HDC hdc, HGLRC hRC, CDraw* pNew)
{
    if(hRC == NULL) return;
    if(pNew == m_pHiLightThreadDrawn) return;

    static COLORREF Col_ruler = RGB(0,127,255);

    HDC   oldhDC  = wglGetCurrentDC();
    HGLRC oldhglRC = wglGetCurrentContext();

    g_EnterGLFront();
    if(!wglMakeCurrent(hdc, hRC))
    {
        // Thread RC 재생성 후 재시도
        if(m_hglrcThread) { wglDeleteContext(m_hglrcThread); m_hglrcThread = NULL; }
        if(m_hglrc && m_hdcView)
        {
            m_hglrcThread = wglCreateContext(m_hdcView);
            if(m_hglrcThread) wglShareLists(m_hglrc, m_hglrcThread);
        }
        if(!m_hglrcThread || !wglMakeCurrent(m_hdcView, m_hglrcThread))
        {
            g_LeaveGLFront();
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
    {
        if(m_pHiLightThreadDrawn->GetShapeType() == ENT_INSERT)
            ((CInsert*)m_pHiLightThreadDrawn)->DisplaySelectedColor(m_pView, Col_ruler);
        else
            m_pHiLightThreadDrawn->DisplaySub(m_pView, Col_ruler);
    }
    if(pNew)
    {
        if(pNew->GetShapeType() == ENT_INSERT)
            ((CInsert*)pNew)->DisplaySelectedColor(m_pView, Col_ruler);
        else
            pNew->DisplaySub(m_pView, Col_ruler);
    }
		else
		{
		}

    CDraw::SetHiLightWidth(0.0f);
    glFlush();
    glDisable(GL_COLOR_LOGIC_OP);
    glDrawBuffer(GL_BACK);

    m_pHiLightThreadDrawn = pNew;
    m_pHiLightDrawn = pNew;  // UI 스레드 DrawHiLight()가 중복 그리기 않도록 동기화

    wglMakeCurrent(oldhDC, oldhglRC);
    g_LeaveGLFront();
}

void CCreateDraw::SetSnapMode(BOOL rt)
{
	m_bDrawSnap = rt;
}

void CCreateDraw::SetPointSnap(BOOL rt)
{
	m_bDrawSnap = rt;
	if(rt == FALSE)
	  m_pThreadEle = NULL;
}

void CCreateDraw::Add(CDraw * pDraw)
{
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
//		m_pDArray->GetDoc()->UpdateAllViews(NULL);
		pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDraw->GetColorRGB());
		m_pDArray->m_pUndo->SaveUndo(pDraw);
}


void CCreateDraw::Clear()
{
	m_pSnapInt = NULL;
	g_SetSelectMode(SEL_MODE_INDI);
	ClearAllSelected(&m_ArrSel);
	RemoveAll_Arr(&m_Arr);
	RemoveNoneSel();
	RemoveAll_MultiData();
//	RemoveAll_PointData(&m_Arr);
	if(m_pDArray)
		m_pDArray->ClearAllFlag();
	if(m_pFind1st)
	{
		m_pFind1st->ClearSelect(TRUE);
//		m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pFind1st = NULL;
	}
	if(m_pFind2nd)
	{
		m_pFind2nd->ClearSelect(TRUE);
//		m_pFind2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pFind2nd = NULL;
	}
	if(m_pFind3rd)
	{
		m_pFind3rd->ClearSelect();
//		m_pFind3rd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pFind3rd = NULL;
	}
	if(m_pSel)
	{
		m_pSel->ClearSelect(TRUE);
//		m_pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pSel = NULL;
	}
	if(m_pDrawInt)
	{
		m_pDrawInt->ClearSelect(TRUE);
//		m_pDrawInt->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pDrawInt = NULL;
	}
	m_ArrSnap.RemoveAll();
	SetSnapZero();
}

void CCreateDraw::SetSnapZero()
{
//	if(g_IsSnapDefAbs() == FALSE)
//		m_pView->snap &= 0xffff0000;
}

UINT CCreateDraw::GetSnap()
{
	UINT rt = 0;
//	if(m_pView->SelectMode == FALSE) return 0;
	rt = m_pView->snap & 0xffff;
	if(rt == 0)
	{
		rt = m_pView->snap & 0xffff0000;
		rt >>= 16;
	}
	return rt;
}

BOOL CCreateDraw::IsSnapCircleOnly()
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

BOOL CCreateDraw::IsSnapArcOnly()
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

#if 0
void CCreateDraw::ThreadSuspend()
{
	if(m_pFinderThread)
	{
/*        int supendCount;
        do{//재실행이 됨을 보장한다.
            supendCount = m_pFinderThread->ResumeThread();
        }while(supendCount > 0);
*/
		m_pFinderThread->SuspendThread();
	}
}

void CCreateDraw::ThreadResume()
{
	if(m_pFinderThread)
		m_pFinderThread->ResumeThread();
}
#endif
// 일시정지 요청: 실행 이벤트를 내리고, 스레드가 대기 지점에 들어갈 때까지 기다린다.
// SuspendThread 와 달리 여러 번 호출해도 한 번의 ThreadResume() 으로 풀린다.
void CCreateDraw::ThreadSuspend()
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
			TRACE(_T("[ThreadSuspend] pause acknowledge timeout\n"));
	}
}

void CCreateDraw::ThreadResume()
{
	if(m_hFinderRunEvent)
		SetEvent(m_hFinderRunEvent);
}


void CCreateDraw::FindThreadEnd()
{
    // ★ Thread RC 해제
    if(m_hglrcThread)
    {
        wglDeleteContext(m_hglrcThread);
        m_hglrcThread = NULL;
    }
    m_pHiLightThreadDrawn = NULL;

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
    if(m_hFinderDelayRestartEvent)
    {
        CloseHandle(m_hFinderDelayRestartEvent);
        m_hFinderDelayRestartEvent = NULL;
    }
}
void CCreateDraw::TriggerFinderDelayedRestart()
{
    if(m_hFinderDelayRestartEvent)
        SetEvent(m_hFinderDelayRestartEvent);
}

void CCreateDraw::FindThreadStart(UINT mask)
{
	if(mask != 0)
		SetItemMask(mask);
    // ★ Thread 전용 RC 생성 (UI RC와 오브젝트 공유)
    // [snap-invisible fix] 여기(생성자 시점)서는 m_hdcView 가 임시 DC(g_pCWnd->GetDC()),
    // m_hglrc 가 NULL 이라 잘못된 컨텍스트가 만들어져 draw 시 wglMakeCurrent 가 실패한다.
    // 올바른 m_hDC/m_hRC 가 들어오는 SetContext() 에서 생성하도록 미룬다.
    m_bThreadSnapDrawn = false;
    m_ptThreadSnapOld.SetPoint(0,0,0);
	ThreadCreateFinder();
	TRACE(_T("[FindThreadStart] mask = 0x%X\n"),GetItemMask());
//	Sleep(10);
}

void CCreateDraw::DrawSnapPoint_Thread(HDC hdc, HGLRC hRC,
                                        CDPoint ptNew, bool bValid)
{
    if(g_IsSnapMode() == FALSE) return;
    if(hRC == NULL) return;

    HDC   oldhDC  = wglGetCurrentDC();
    HGLRC oldhglRC = wglGetCurrentContext();

    g_EnterGLFront();   // [crosshair-ghost fix] serialize vs UI-thread overlays
    if(!wglMakeCurrent(hdc, hRC))
    {
        // Thread RC가 현재 DC와 호환되지 않으면 재생성 후 재시도
        if(m_hglrcThread) { wglDeleteContext(m_hglrcThread); m_hglrcThread = NULL; }
        if(m_hglrc && m_hdcView)
        {
            m_hglrcThread = wglCreateContext(m_hdcView);
            if(m_hglrcThread) wglShareLists(m_hglrc, m_hglrcThread);
        }
        if(!m_hglrcThread || !wglMakeCurrent(m_hdcView, m_hglrcThread))
        {
            g_LeaveGLFront();
            return;
        }
    }

    // Thread RC는 projection/modelview가 identity → VIEW로부터 재구성해야 월드 좌표가 보임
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

    glDrawBuffer(GL_FRONT_AND_BACK);   // [snap-invisible fix] DWM: 양쪽 버퍼에 그려야 유지됨
    glEnable(GL_COLOR_LOGIC_OP);
    glLogicOp(GL_XOR);

    // ① 이전 스냅 마커 XOR 지우기
    if(m_bThreadSnapDrawn)
        m_ptThreadSnapOld.Display(m_pView, RGB(0,255,0));

    // ② 새 스냅 마커 XOR 그리기
    if(bValid)
    {
        ptNew.Display(m_pView, RGB(0,255,0));
        m_bThreadSnapDrawn = true;
    }
    else
    {
        m_bThreadSnapDrawn = false;
    }

    glFlush();
    m_ptThreadSnapOld = ptNew;

    glDisable(GL_COLOR_LOGIC_OP);
    glDrawBuffer(GL_BACK);

    wglMakeCurrent(oldhDC, oldhglRC);
    g_LeaveGLFront();

    // ★ UI 스레드 DrawSnapPoint()와 공유 변수도 동기화
    m_ptOldSnap  = ptNew;
    m_bDrawSnap  = bValid ? TRUE : FALSE;
}
void CCreateDraw::ThreadCreateFinder()
{
    // 이전 스레드가 남아 있으면: 실행 중이면 그대로 두고, 끝났으면 정리
    if(m_pFinderThread != NULL)
    {
        DWORD dwExit = 0;
        if(GetExitCodeThread(m_pFinderThread->m_hThread, &dwExit) && dwExit == STILL_ACTIVE)
            return;
        FindThreadEnd();
    }

    // 모두 수동 리셋 이벤트
    m_hFinderAbortEvent  = CreateEvent(NULL, TRUE, FALSE, NULL);   // 중단 요청
    m_hFinderRunEvent    = CreateEvent(NULL, TRUE, TRUE,  NULL);   // 신호 상태 = 실행, 비신호 = 일시정지
    m_hFinderPausedEvent = CreateEvent(NULL, TRUE, FALSE, NULL);   // 스레드가 일시정지에 들어갔음
    m_hFinderDelayRestartEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    ASSERT(m_hFinderAbortEvent && m_hFinderRunEvent && m_hFinderPausedEvent);
    if(m_hFinderAbortEvent == NULL || m_hFinderRunEvent == NULL || m_hFinderPausedEvent == NULL)
    {
        FindThreadEnd();    // m_pFinderThread 가 NULL 이므로 이벤트만 정리
        return;
    }

    CWinThread* pThread = AfxBeginThread(ThreadFunction, this,
                                         THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED);
    ASSERT(pThread);
    if(pThread == NULL)
    {
        FindThreadEnd();
        return;
    }

    pThread->m_bAutoDelete = FALSE;   // delete는 FindThreadEnd에서
    m_pFinderThread = pThread;
    pThread->ResumeThread();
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

// ThreadFunction 안에서 쓰는 축약 매크로
#define FINDER_CHECK(wait)	FinderCheckpoint(pCreateDraw->m_hFinderAbortEvent, pCreateDraw->m_hFinderRunEvent, pCreateDraw->m_hFinderPausedEvent, (wait))

UINT CCreateDraw::ThreadFunction(LPVOID pParam) 
{
	#define lng_sel 15
	#define no_max_sel 8
	#define Sleep_time 10

	CCreateDraw * pCreateDraw = (CCreateDraw*)pParam;
	CDrawLinkArray * pDArr = pCreateDraw->m_pDArray;
	CDrawLinkProperty * pGroup;
	CDPoint ptPick,ptNear;
	CPoint ptold;
	CDPoint * ptBase,ptint,ptOld_Thread;
	CDPoint ptsnap[no_max_sel];
	CDraw * pDraw,* pSelect,* p2nd,* pDrawNear;
	CPtrArray listdata;
	ptBase = NULL;
	bool bzero_sel;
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
				if(WaitForSingleObject(pCreateDraw->m_hFinderDelayRestartEvent, 0) == WAIT_OBJECT_0)
				{
					ResetEvent(pCreateDraw->m_hFinderDelayRestartEvent);
					for(int iDelay = 0; iDelay < 1; iDelay++)
					{
						int nDC = FINDER_CHECK(5);
						if(nDC == FINDER_ABORT) return 1;
						if(nDC == FINDER_RESUMED) goto RESTART;
					}
				}
				bzero_sel = false;
        // ★ Ctrl 키 감지: 탐색 중단 + ptsnap 초기화
        if (::GetAsyncKeyState(VK_CONTROL) & 0x8000)
        {
            pCreateDraw->m_pThreadEle = NULL;
            // ptsnap 초기화
            for (int i = 0; i < no_max_sel; i++)
                ptsnap[i].SetPoint(0, 0, 0);
            cnt = 0;
            pCreateDraw->m_ptThread = ptsnap[0];
            // 커서 이동 대기
           while (ptold == pCreateDraw->m_ptCurrentCursor)
            {
                int nCheck = FINDER_CHECK(10);
                if(nCheck == FINDER_ABORT)
                    return 1;
                if(nCheck == FINDER_RESUMED)
                    break;
            }
            ptold = pCreateDraw->m_ptCurrentCursor;
            goto RESTART;
        }
				lngnear = 100.;
				pCreateDraw->m_pThreadEle = NULL;
				pCreateDraw->m_pHiLightEle = NULL;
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
							if(pDraw == pCreateDraw->m_pJustCreated)
							{
								pCreateDraw->m_pJustCreated = NULL;
								pDraw = pDraw->GetNext();
								continue;
							}
							// 도면이 클 때 순회 중에도 중단/일시정지 확인 (256개마다)
							if((++nAbortCheck & 0xFF) == 0)
							{
								int nCheck = FINDER_CHECK(0);
								if(nCheck == FINDER_ABORT)
									return 1;
								if(nCheck == FINDER_RESUMED)
									goto RESTART;	// 일시정지 동안 pDraw 가 지워졌을 수 있음
							}
							if(pDraw->GetShapeTypeBits() & pCreateDraw->GetItemMask()) /*&& pDraw->IsNoneSelected())*/
							{
								if(pDraw->isInViewableArea(pCreateDraw->m_pView) && (pCreateDraw->GetSelectThread() != pDraw))
								{
									tol = pDraw->FindItem(FIND_NEAR,pCreateDraw->m_pView,FIND_RADIUS,ptPick,ptNear,lng_sel,ptBase);
									if((tol > 0) && (tol <= 1.))
									{
										lngnear = tol;
										bzero_sel = true;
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
										pCreateDraw->m_ptThreadNear = ptNear;
										if(tol < lngnear)
										{
											if(bzero_sel == false)
											{
												lngnear = tol;
												pSelect = pDrawNear = pDraw;
											}
										}
									}
//									else
//										pSelect = NULL;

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
			((CCreateDraw*)pCreateDraw)->m_pHiLightEle = pSelect;
        // Thread에서 즉시 하이라이트 표시
        pCreateDraw->DrawHiLight_Thread(
            pCreateDraw->m_hdcView,
            pCreateDraw->m_hglrcThread,
            pSelect
        );
			if(pCreateDraw->GetSnap() != 0)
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
					if(((pCreateDraw->GetSnap() & FIND_PER) > 0) && 
														(pCreateDraw->IsSearchPer_Tan() == true))
					{
						double lng;
						pCreateDraw->m_pThreadEle = pSelect;
						pSelect->GetPerpendicular(*pCreateDraw->GetFirstPoint(),ptsnap[cnt],lng);
						ptsnap[cnt].SetDrawStyle(POINT_PERPEN,DRAW_SNAP_SIZE);
						cnt++;
					}
					if((pCreateDraw->GetSnap() & FIND_TAN) > 0)
					{
						if((pCreateDraw->GetLButtonNo() == 0) && ((pSelect->GetShapeTypeBits() & 
																												(MY_CIRCLE | MY_ARC)) > 0))
						{
							if(pCreateDraw->GetSnap() == FIND_TAN)
							{
								((CCreateDraw*)pCreateDraw)->m_snap1st = FIND_TAN;
								pCreateDraw->m_pThreadEle = pSelect;
								((CCreateDraw*)pCreateDraw)->m_pFistTan = pSelect;
								pSelect->GetPerpendicular(ptPick,ptNear,tmplng);
								ptsnap[cnt] = ptNear;
								ptsnap[cnt].SetDrawStyle(POINT_TAN,DRAW_SNAP_SIZE);
								cnt++;
							}
						}
						else if((pCreateDraw->IsSearchPer_Tan() == true) && ((pSelect->GetShapeTypeBits() & (MY_CIRCLE | MY_ARC)) > 0))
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
					if(pCreateDraw->GetSnap() == FIND_INT)
					{
						pCreateDraw->m_pThreadEle = pSelect;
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

        // ★ 스냅점 확정 즉시 GL로 그리기 (커서 이동 대기 전에)
        pCreateDraw->DrawSnapPoint_Thread(
            pCreateDraw->m_hdcView,
            pCreateDraw->m_hglrcThread,
            ptsnap[no],
            (cnt > 0)   // 스냅점이 있으면 true
        );

				while(ptold == pCreateDraw->m_ptCurrentCursor)
				{
//				TRACE(_T(" Sleep\n"));
					int nCheck = FINDER_CHECK(Sleep_time);
					if(nCheck == FINDER_ABORT)
						return 1;
					if(nCheck == FINDER_RESUMED)
						goto RESTART;
				}
				ptold = pCreateDraw->m_ptCurrentCursor;
			}//if(pSelect != NULL)
			else
			{
//				TRACE(_T("[CLine Thread bFind =                 FALSE\n"));
				pCreateDraw->m_pThreadEle = NULL;
				((CCreateDraw*)pCreateDraw)->m_pHiLightEle = NULL;
				ptOld_Thread.SetPoint(1.e10,1.e10,1.e10);
        // 하이라이트 지우기
        pCreateDraw->DrawHiLight_Thread(
            pCreateDraw->m_hdcView,
            pCreateDraw->m_hglrcThread,
            NULL
        );
				// 쉬지 않고 재스캔하면 CPU 를 계속 점유하므로 대기 (중단 신호 오면 즉시 종료)
        // ★ 스냅 마커 지우기
        pCreateDraw->DrawSnapPoint_Thread(
            pCreateDraw->m_hdcView,
            pCreateDraw->m_hglrcThread,
            CDPoint(0,0,0),
            false  // 스냅 없음
        );

				while(ptold == pCreateDraw->m_ptCurrentCursor)
				{
					int nCheck = FINDER_CHECK(Sleep_time);
					if(nCheck == FINDER_ABORT)
						return 1;
					if(nCheck == FINDER_RESUMED)
						goto RESTART;
				}
				ptold = pCreateDraw->m_ptCurrentCursor;
			}
	}
	listdata.RemoveAll();
	return 0;
}
#undef FINDER_CHECK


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


CDPoint CCreateDraw::GetCurrentPoint_Screen()
{
	return m_ptCurrentCursor;
}

CDPoint CCreateDraw::GetCurrentPoint_UCS()
{
	CDPoint pt;
	pt = m_ptCurrentCursor;
	return pt.Screen2Real(m_pView);
}


CDPoint CCreateDraw::GetPickPoint_UCS()
{
	CDPoint pt;
	if(GetThreadEle() && (g_IsSnapMode() == TRUE))
		pt = m_ptThread;
	else
		pt = GetCurrentPoint_UCS();
	return pt;
}

BOOL CCreateDraw::IsPointSnap()
{
	BOOL rt;
	if(g_IsSnapMode() == FALSE) 
		rt = FALSE;
	else
		rt = m_bDrawSnap;
	return rt;
}


CPoint CCreateDraw::GetOrthoPoint(CDPoint ptbase,CPoint ptcur) 
{
	CPoint pt = ptcur;
	if(g_IsOrthoMode() == TRUE)
	{
		m_ptScreen1st = m_pt1st.Real2Screen(m_pView);
		if(abs(m_ptScreen1st.x - pt.x) >= abs(m_ptScreen1st.y - pt.y))
			pt.y = m_ptScreen1st.y;
		else
			pt.x = m_ptScreen1st.x;
	}
	return pt;
}

CDraw * CCreateDraw::GetThreadEle()
{
	if(m_pHiLightEle == NULL)
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	return m_pHiLightEle;
}

CDraw * CCreateDraw::GetThreadFind(CDPoint & pt)
{
	if(m_pHiLightEle == NULL)
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	pt = GetThreadNearPoint();
	SetSelectThread(m_pHiLightEle);
	return m_pHiLightEle;
}

void CCreateDraw::DrawSnapPoint() 
{
//	pCreateDraw->m_ptThread = ptNear;
	if((g_IsSnapMode() == FALSE) || ((GetSnapLocal() == FIND_INT)))return;
	// finder thread updates m_ptThread/m_pThreadEle asynchronously;
	// snapshot once so erase-old, draw-new and store-old use the same point (no XOR ghost)
	CDraw * pThreadEle = m_pThreadEle;
	CDPoint ptThread   = m_ptThread;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	if(m_bDrawSnap == TRUE)
		GetSnapPoint()->Display(m_pView,RGB(0,255,0));
  if(pThreadEle)
	{
		ptThread.Display(m_pView,RGB(0,255,0));
		m_bDrawSnap = TRUE;
	}
	else
	{
		m_bDrawSnap = FALSE;
	}
	glFlush();
	m_ptOldSnap = ptThread;
	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
}

void CCreateDraw::SetItemMask_Minus(UINT mask)
{
	m_itemmask ^= mask;
}

void CCreateDraw::SetItemMask(UINT mask)
{
	ThreadSuspend();
	m_itemmask = mask;
	ThreadResume(); 
}

void CCreateDraw::ClearBits(UINT mask)
{
	ThreadSuspend();
	m_itemmask = m_itemmask & ~mask;
	ThreadResume(); 
}

void CCreateDraw::SetItemMaskUI()
{
	m_itemmask = g_GetDrawItemMask();
	g_SendMessageGL_VIEW(ITEM_MASK,PVOID(FALSE));
}

void CCreateDraw::InitSet()
{
	SetWindowHandle();
//	m_itemmask = g_GetDrawItemMask();
}
bool CCreateDraw::ReDraw(int mode)
{
	m_pHiLightDrawn = NULL;
//	m_pHiLightThreadDrawn = NULL;  // SwapBuffers로 front buffer가 지워졌으므로 thread 상태 초기화
	SetPointSnap(FALSE);
	return false;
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
		case RT_TAB:
		{
			m_Arr.RemoveAll();
			m_pDArray->ReverseSelected(&m_Arr);
			m_pDArray->Render(GLWIREFRAME);
//			RemoveAll_PointData(&m_Arr);
			rt = true;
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
	// DC/RC 가 바뀔 때마다 Thread RC 를 재생성한다.
	// GLFront CS 안에서 처리해 파인더 스레드가 동시에 사용 중인 경우를 직렬화한다.
	g_EnterGLFront();

	if(m_hglrcThread) { wglDeleteContext(m_hglrcThread); m_hglrcThread = NULL; }
	if(m_hdcView != NULL && m_hglrc != NULL)
	{
		m_hglrcThread = wglCreateContext(m_hdcView);
		if(m_hglrcThread)
			wglShareLists(m_hglrc, m_hglrcThread); // UI RC의 display list 공유
	}
	g_LeaveGLFront();
}

double CCreateDraw::GetAngleBetweenSmall(double bs,double ms,double me)
{
	double a1,t1,t2;
	t1 = bs - ms;
	if(t1 < 0)
		t1 += (PI+PI);
	t2 = bs - me;
	if(t2 < 0)
		t2 += (PI+PI);

	if(fabs(t1) > PI)
	{
		t1 -= PI;
		t1 = t1 - PI;
	}
	if(fabs(t2) > PI)
	{
		t2 -= PI;
		t2 = t2 - PI;
	}
	if(fabs(t1) < fabs(t2))
		a1 = t1;
	else
		a1 = t2;
	return a1;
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

short CCreateDraw::GetSelectMode()
{
	return m_modeSelect;
}

void CCreateDraw::SetSelectMode(short mode)
{
	m_modeSelect = mode;
	g_SetSelectMode(m_modeSelect);
}

void CCreateDraw::ExecSelectMode(short mode)
{
	m_Arrcolor.RemoveAll();
	m_ZoomCnt = 0;
	switch(mode)
	{
		case SEL_MODE_INDI:
			ThreadResume();
			m_iLBtnCount = SEL_MODE_INDI;
			SetSelectMode(mode);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
			break;
		case SEL_MODE_CHAIN:
			ThreadResume();
			m_iLBtnCount = SEL_MODE_CHAIN;
			SetSelectMode(mode);
			SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_58);
			SetCreateMessage(SEL_COLOR_MSG-1,IDS_MESSAGE_110);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_58);
			break;
		case SEL_MODE_COLOR:
			ThreadResume();
			m_iLBtnCount = SEL_MODE_COLOR;
			SetSelectMode(mode);
			SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_109);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_109);
			break;
		case SEL_MODE_WINDOW:
			ThreadSuspend();
			m_iLBtnCount = SEL_MODE_WINDOW;
			SetSelectMode(mode);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_21);
			break;
		case SEL_MODE_OVERLAP:
			{
				CString str,strinfo;
				int cnt;
				if(m_Arr.GetCount() == 0)
				{
					cnt =g_pDArray->FindDuplicateItem(&m_Arr,m_hdcView,m_hglrc);
				}
				else
					cnt = FindDuplicateItem(m_hdcView,m_hglrc,&m_Arr);
				str = EmtLoadString(IDS_MESSAGE_160);
				strinfo.Format(str,cnt);
				::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strinfo.GetBuffer());
			}break;
		default:
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));break;
	}
}

int CCreateDraw::FindDuplicateItem(HDC hdc,HGLRC hglrc,CPtrList * pList)
{
	int cnt = 0;
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hglrc);
  glDrawBuffer(GL_FRONT);
	CDraw * pOrg,* pTar;
	POSITION pos,search;
	pos = pList->GetHeadPosition();
	while (pos != NULL)
	{
		pOrg = (CDraw *)pList->GetNext(pos);
		pOrg->SetSelected(FALSE);
	}	

	pos = pList->GetHeadPosition();
	while (pos != NULL)
	{
		pOrg = (CDraw *)pList->GetNext(pos);
		search = pList->GetHeadPosition();
		while (search != NULL)
		{
			pTar = (CDraw *)pList->GetNext(search);
			if((pOrg != pTar) && !pTar->GetSelected() && !pOrg->GetSelected())
			{
				if(pOrg->IsSamePosition(pTar))
				{
					pTar->SetSelected(TRUE);
					cnt++;
				}
			}
		}
	}	

	pos = pList->GetHeadPosition();
	while (pos != NULL)
	{
		pOrg = (CDraw *)pList->GetNext(pos);
		pOrg->DefineDisplay();
	}	

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
	return cnt;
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
	DrawHiLight_Thread(m_hdcView, m_hglrcThread,NULL);
	DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
//	m_pHiLightEle = m_pHiLightDrawn = NULL;	// the front-buffer overlay is gone after a full redraw
	return TRUE;
}

void CCreateDraw::OnMButtonUp(UINT nFlags, CPoint point)
{
	m_pHiLightThreadDrawn = NULL;
	m_bThreadSnapDrawn = FALSE;

//	DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
//	DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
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

//--------------------------------------------------------------------
// 모든 Create* 클래스의 공통 점 입력 진입점
//   교점(FIND_INT) 2단계 선택은 FindItemReal() 내부에서 이미 끝난다.
//   호출측은 PICK_OK 일 때만 다음 상태로 넘어가면 된다.
//--------------------------------------------------------------------
CCreateDraw::PICK_RESULT
CCreateDraw::AcquirePoint(UINT nFlags, CPoint point, CDPoint& ptOut,
                          CDraw** ppEnt, BOOL bOrtho, UINT nSnapOffMask,BOOL bSnap)
{
	if(ppEnt) *ppEnt = NULL;

	// 1) 파인더 스레드가 이미 스냅점을 확정한 경우
	if((IsPointSnap() == TRUE) && (bSnap == TRUE))
	{
		ptOut = GetThreadPoint();
		SetSnapMode(FALSE);
//		DrawSnapPoint();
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

		if(bOrtho == TRUE && (g_IsOrthoMode() == TRUE || (nFlags & MK_SHIFT) > 0))
		{
			if(abs(ptScreen1st.x - (int)point.x) >= abs(ptScreen1st.y - (int)point.y))
				ptOut.y = m_pt1st.y;
			else
				ptOut.x = m_pt1st.x;
		}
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

//--------------------------------------------------------------------
// 명령 취소 / 재시작 시 교점*중복선택 대기 상태 정리
//--------------------------------------------------------------------
void CCreateDraw::ResetPickState()
{
	if(m_pDrawInt)
	{
		m_pDrawInt->SetSelected(FALSE);
		m_pDrawInt->glDefineDisplay(GetViewHDC(), GetViewHGLRC(), m_pView);
		m_pDrawInt = NULL;
	}
	m_noIntClick = 0;
	m_cntMulti   = 0;
	m_Arrmulti.RemoveAll();
	SetSnapIntersectEnt(NULL);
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
			m_pSel = pDraw = (CDraw *)m_Arrmulti.GetAt(0);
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


void CCreateDraw::RemoveAll_Arr(CPtrList * pArr,BOOL bRemove)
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
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);

	if(bRemove == TRUE)
	pArr->RemoveAll();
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
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);

	m_Arrmulti.RemoveAll();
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
		case IDS_MESSAGE_ERR_STX_NO:str = EmtLoadString(IDS_MESSAGE_ERR_STX_NO);break;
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
			str = EmtLoadString(n);
			::SendMessage(m_hwndView, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&str);
		}break;
		case MSG_COMMAND_DEFAULT:
		{
			str = EmtLoadString(n);
			double dVal = ROUNDING(valDefault,3);
			CString strRad;
			strRad.Format(_T("%0.3f"),dVal);
			str = str + '<' + strRad + '>';
		}break;
		case MSG_COMMAND_LAYER:
		{
			str = EmtLoadString(n);
			str.Format(str,(int)valDefault);
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_INFO:
		{
			str = EmtLoadString(n);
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
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
   glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	bool bChange = false;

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
	g_LeaveGLFront();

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
#ifdef _WIRE_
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
