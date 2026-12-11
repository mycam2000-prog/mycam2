#include "StdAfx.h"
#include "Simulator.h"
#include "..\mydraw\drawpattern.h"
#include "..\mydraw\polyline.h"

#include "../mydraw/global_draw.h"
#include "../mydraw/mymtext.h"
#include "../mydraw/readncdata.h"

#include "Resource.h"

CSimulator::CSimulator(void)
{
}

CSimulator::CSimulator(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str = _T("**CSimulator-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage();
}

CSimulator::~CSimulator(void)
{
	CString str = _T("**CSimulator-End");
	if(m_pTransferThread)
	{
		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
				m_pTransferThread->ResumeThread();
				SetEvent(m_hTransferAbortEvent);
				Sleep(1000);
		}
	}
	if(m_pEleCur)
		m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray->GetAt(m_pView->layer)->GetHeadCL()->RemoveAllSimulatorEle();
	m_pDArray->SetWorkArea(FALSE);
}
void CSimulator::ThreadCreateSimulator()
{
//	m_hTransferAbortEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
//	ASSERT(m_hTransferAbortEvent);
	if(m_pTransferThread == NULL)
	{
		m_bresume = true;
		m_hTransferAbortEvent = CreateEvent(NULL,TRUE,FALSE,NULL);
		ASSERT(m_hTransferAbortEvent);

		m_pTransferThread = AfxBeginThread(ThreadFunction, this);
		ASSERT(m_pTransferThread);
	}
}

UINT CSimulator::ThreadFunction(LPVOID pParam) 
{
	CSimulator* pSim = (CSimulator*)pParam;
	ASSERT(pSim);
	CCl_Ele * pEle = pSim->m_pEleCur;
	while(pSim->m_pEleCur)
	{
		if(::WaitForSingleObject(pSim->m_hTransferAbortEvent,10) == WAIT_OBJECT_0)
		{
			CloseHandle(pSim->m_hTransferAbortEvent);
			return 0;
		}
		else
		{
			COLORREF rgbcol = pSim->m_pEleCur->GetColorRGB();
			pSim->m_pEleCur->glPlotEntity(pSim->GetViewHDC(),pSim->GetViewHGLRC(),pSim->m_pView,RGB(255,0,0));
			Sleep(pSim->m_delayTime);
			pSim->m_pEleCur->glPlotEntity(pSim->GetViewHDC(),pSim->GetViewHGLRC(),pSim->m_pView,rgbcol);
			pSim->m_pEleCur = pSim->m_pEleCur->m_pNext;
		}
	}
	return 0;
}

void CSimulator::InitSetCreateMessage()
{
	m_pTransferThread = NULL;
	m_Count = 0;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	int lay = m_pView->layer;
	m_pDArray->GetAt(lay)->GetHeadCL()->RemoveAllSimulatorEle();
	m_pDArray->GetAt(lay)->GetHeadCL()->MachSimulator();
	m_pOrigin = m_pEleCur = m_pDArray->GetAt(lay)->GetHeadCL()->GetSimulatorEle();
	m_delayTime = 300;
	m_pEleCur = NULL;
	//	ThreadCreateSimulator();
}

BOOL CSimulator::SetInput(UINT nChar,LPCTSTR str)
{
	return TRUE;
}

void CSimulator::OnKeyDown(UINT nChar)
{
	switch(nChar)
	{
		case VK_ADD:
		{
			if(m_delayTime > 50)
				m_delayTime -= 50;
		}break;
		case VK_SUBTRACT:
		{
			if(m_delayTime < 1000)
				m_delayTime += 50;
		}break;
		case VK_SPACE:
		{
 			if(m_pTransferThread)
			{
				DWORD nExitCode = NULL;
				GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
				if(nExitCode != 0)
				{
					m_bresume ^= true;
					if(m_bresume)
						m_pTransferThread->ResumeThread();
					else
						m_pTransferThread->SuspendThread();
				}
				else
				{
					m_pEleCur = m_pOrigin;
					m_bresume = true;
//					m_pTransferThread->ResumeThread();
					TerminateThread(m_pTransferThread->m_hThread,nExitCode);
					m_pTransferThread = NULL;
					ThreadCreateSimulator();
				}
			}
			else
 				ThreadCreateSimulator();
		}break;
		case VK_HOME:
		{
			m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
			m_pEleCur = m_pDArray->GetAt(m_pView->layer)->GetHeadCL()->GetSimulatorEle();
		}break;
		case VK_END:
		{
			m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
			m_pEleCur = m_pDArray->GetAt(m_pView->layer)->GetHeadCL()->GetSimulatorEleTail();
		}break;
		case VK_UP:
		{
			if(m_pEleCur->m_pNext)
			{
				m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
				m_pEleCur = m_pEleCur->m_pNext;
				m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			}
		}break;
		case VK_DOWN:
		{
			if(m_pEleCur->m_pReverse)
			{
				m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
				m_pEleCur = m_pEleCur->m_pReverse;
				m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			}
		}break;
	}
}

CCl_Ele * CSimulator::FindItem(CDPoint pt)
{
	CCl_Ele * pEle;
	CClLinkList * pLink;
	CDPoint ptPick;
	pLink = m_pDArray->GetAt(m_pView->layer)->GetHeadCL();
	pEle = pLink->FindSimulator(0,0,m_pView,pt,ptPick);
	return pEle;
}

void CSimulator::OnMouseMove(UINT nFlags, CPoint point)
{
		if(m_pEleCur)
			m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
}

void CSimulator::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	CCl_Ele * pEle;
	pEle = FindItem(ptReal);
	if(pEle)
	{
		if(m_pEleCur)
			m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
		m_pEleCur = pEle;
		m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	}
	else
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	}
}


///////////////////////////////////////////////////////////
//시물레이터 데이터를 생성한다
//////////////////////////////////////////////////////////
#include "../mydraw/InforWireSummaryDlg.h"
CWireInforSummary::CWireInforSummary(void)
{
}

CWireInforSummary::CWireInforSummary(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str = _T("**CWireInforSummary-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage();
}

CWireInforSummary::~CWireInforSummary(void)
{
	CString str = _T("**CWireInforSummary-End");
	int no = 0;
	if(m_pDraw)
		delete m_pDraw;
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	DrawPrintRect(m_ptLastCursor,true);
	g_SendMessageGL_VIEW(BOOL_RULER_ON,(PVOID)&no);
	g_SendMessageGL_VIEW(RULER_ON,NULL);
}

void CWireInforSummary::InitSetCreateMessage()
{
	m_pDraw = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_108);
	CInforWireSummaryDlg dlg(m_pDArray,m_pDArray->GetViewProperty()->layer);
	if(dlg.DoModal() == IDOK)
	{
		int cnt = dlg.m_arrStr.GetSize();
		for(int i = 0; i < cnt; i++)
			m_arrStr.Add(dlg.m_arrStr[i]);
		m_ht = dlg.m_ht;
		m_mode = dlg.m_nType;
		SetData();
//		m_ptLastCursor.x = m_pView->WindowCen_X;
//		m_ptLastCursor.y = m_pView->WindowCen_Y;
		g_SendMessageGL_VIEW(RULER_OFF,NULL);
		DrawPrintRect(m_ptLastCursor,true);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}

bool CWireInforSummary::ReDraw(int mode)
{
	bool rt = false;
	if(m_pDraw)
	{
		DrawPrintRect(m_ptLastCursor,true);
		rt = true;
	}
	return rt;
}
bool CWireInforSummary::Escape(int mode)
{
	bool rt=false;
	switch(mode)
	{
		case RT_WHILL:
			DrawPrintRect(m_ptLastCursor,true);
		break;
	}
	return rt;
}
void CWireInforSummary::SetData()
{
	m_pDraw = new CPolyLine();
	if(m_ht == 0) m_ht =g_GetHeightText();
	m_pDraw->SetProperty(m_pView);
	((CPolyLine*)m_pDraw)->SetClosed(FALSE);
	((CPolyLine*)m_pDraw)->SetCountinue(FALSE);
//	m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
	m_pt1st = CDPoint(0,0,0);
	CString str;
	int cnt = m_arrStr.GetSize();
	m_x = 0.;
	double lg;
	CDraw * pDraw;
	int color = 0;
	m_pt1st.y += (m_ht +1+(m_ht/2));
	bool bEng;
	for(int i=0; i < cnt; i++)
	{
		str = m_arrStr.GetAt(i);
		if(str.GetAt(0) == '<')
		{
			m_pt1st.y -= (m_ht +m_ht+(m_ht/2));
			bEng = false;
			int cntno = str.ReverseFind('>');
			CString temp = str.Mid(cntno+1);
			str = str.Left(cntno+1);
			color = _ttoi(temp);
		}
		else
		{
			if(i > (cnt-3))
				color = 0;
			m_pt1st.y -= (m_ht + m_ht);
			bEng = true;
		}
/*		if(bEng == true)
		{
			pDraw = new CMyTextSimple(0,0);
			pDraw->SetOriginPoint(m_pt1st);
			((CMyTextSimple*)pDraw)->SetSecondAlignmentPoint(m_pt1st);
			((CMyTextSimple*)pDraw)->SetHeight(m_ht);
			((CMyTextSimple*)pDraw)->SetRotationAngle(0);
			((CMyTextSimple*)pDraw)->SetJustification(TJ_TOPLEFT);
			((CMyTextSimple*)pDraw)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		}
		else
		{
			pDraw = new CMyText(0,0);
			pDraw->SetOriginPoint(m_pt1st);
			((CMyText*)pDraw)->SetSecondAlignmentPoint(m_pt1st);
			((CMyText*)pDraw)->SetHeight(m_ht);
			((CMyText*)pDraw)->SetRotationAngle(0);
			((CMyText*)pDraw)->SetWidthFactor(0.8);
			((CMyText*)pDraw)->SetJustification(TJ_TOPLEFT);
			((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		}
*/
		pDraw = new CMyText(0,0);
		pDraw->SetOriginPoint(m_pt1st);
		((CMyText*)pDraw)->SetSecondAlignmentPoint(m_pt1st);
		((CMyText*)pDraw)->SetHeight(m_ht);
		((CMyText*)pDraw)->SetRotationAngle(0);
		((CMyText*)pDraw)->SetWidthFactor(0.8);
		((CMyText*)pDraw)->SetJustification(TJ_TOPLEFT);
		((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);

		lg = ((CMyText*)pDraw)->GetLngRect_X();
		((CPolyLine*)m_pDraw)->AddVertex(pDraw);
		pDraw->SetColor(color);
		if(lg > m_x)
			m_x = lg;
	}
	m_y = m_pt1st.y;
	pDraw->Move(0,-(m_ht/2),0);
}

void CWireInforSummary::Done()
{
	if(m_pDraw)
	{
		m_pDraw->Move(m_pt1st.x,m_pt1st.y);
		m_pDraw->SetRect();
		m_pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pDraw->GetColorRGB());
		CDraw * pNew = m_pDArray->GetAt(GetACtiveLayer())->GetHead()->AddNew(&m_pDraw);
		m_pDArray->m_pUndo->SaveUndo(pNew);
	}
	g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}

BOOL CWireInforSummary::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	if(IsNumeric_XY(str,m_pt1st.x,m_pt1st.y,TRUE))
	{
		Done();
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	return TRUE;
}
void CWireInforSummary::Move(double x,double y,double z)
{
}
void CWireInforSummary::OnLButtonDown(UINT nFlags, CPoint pt)
{
	CDPoint ptPick;
	FindItem(0,pt,m_pt1st,m_cnt,0,NULL);
	if(m_cnt >= 0)
		Done();
}
void CWireInforSummary::OnMouseMove(UINT nFlags, CPoint point)
{
	DrawPrintRect(point);
}

void CWireInforSummary::DrawPrintRect(CPoint point,bool bReset/* false */)
{
		static CPoint last(point);
		if(bReset)
		{
			last = point;
		}

		double Width,Height;	

		Width = (m_x /* m_pView->ZoomLevel*/);
		Height = (-m_y /** m_pView->ZoomLevel*/);


    HDC hDC = wglGetCurrentDC();
    HGLRC hglRC = wglGetCurrentContext();
		wglMakeCurrent(m_hdcView, m_hglrc);

	// set drawing mode to front-buffer, etc
    glDrawBuffer(GL_FRONT);

//		glPushAttrib(GL_ALL_ATTRIB_BITS);
		glEnable(GL_COLOR_LOGIC_OP);
		glLogicOp(GL_XOR);
		glDisable(GL_LINE_STIPPLE);

	// restore the old modelview and projection matrices
		glPushMatrix();
		glLoadIdentity();

		CDPoint pt,ptReal,ptLB,ptUT;
		double rl,rr,rt,rb;
		CDPoint ptCir;
		if(!bReset)  //m_ptLastCursor
		{
			pt = last;
			ptReal = pt.Screen2Real(m_pView);
			rl = ptReal.x;
			rr = ptReal.x + Width;
			rb = ptReal.y - Height;
			rt = ptReal.y;
			glColor3ub(128, 128, 128);
//			glRectf(rl, rt, rr, rb); 
			// 사각
			glBegin(GL_LINE_LOOP);
			glVertex3d(rl, rt, 0.0f);
			glVertex3d(rr, rt, 0.0f);
			glVertex3d(rr, rb, 0.0f);
			glVertex3d(rl, rb, 0.0f);
			glEnd();
		}
		pt = point;
		ptReal = pt.Screen2Real(m_pView);
		rl = ptReal.x;
		rr = ptReal.x + Width;
		rb = ptReal.y - Height;
		rt = ptReal.y;
    glColor3ub(128, 128, 128);
			// 사각
			glBegin(GL_LINE_LOOP);
			glVertex3d(rl, rt, 0.0f);
			glVertex3d(rr, rt, 0.0f);
			glVertex3d(rr, rb, 0.0f);
			glVertex3d(rl, rb, 0.0f);
			glEnd();

	// restore all the drawing modes
//	glPopAttrib();
	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);

	glPopMatrix();

	glFlush();

	wglMakeCurrent(hDC, hglRC);
	last = point;	
	m_ptLastCursor = point;
}

/////////////////////////////////////////////////////////////////////////////
// NC Trace
/////////////////////////////////////////////////////////////////////////////
CNC_Trace::CNC_Trace(void)
{
}

CNC_Trace::CNC_Trace(CWnd * pMainWnd,CDrawLinkArray * pArr,CString * szFileName)
{
	CString str = _T("**CNC_Trace-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage(szFileName);
	m_bIsExit = false;
//	::SetCursor(LoadCursor(NULL, MAKEINTRESOURCE(IDC_CROSS)));

}

CNC_Trace::~CNC_Trace(void)
{
	if(m_pTransferThread)
	{
		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
//				m_pTransferThread->ResumeThread();
				m_bIsExit = true;
        int supendCount;
        do{//재실행이 됨을 보장한다.
            supendCount = m_pTransferThread->ResumeThread();
        }while(supendCount > 0);
				Sleep(1000);
//				SetEvent(m_hTransferAbortEvent);
//			TerminateThread(m_pTransferThread->m_hThread,nExitCode);
		}
//		else
//			CloseHandle(m_hTransferAbortEvent);
//		m_pTransferThread = NULL;
//		delete m_pTransferThread;
		m_pDArray->SetWorkArea(FALSE);
		g_SendMessageGL_VIEW(EMT_ZOOM_EXT,NULL);
		g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
	m_pEleCur = m_pDArray->GetAt(0)->GetHeadCL()->GetAt(0)->GetAtIndi(0,0);
//	m_pDArray->GetAt(0)->GetHeadCL()->RemoveAllSimulatorEle();
	m_pDArray->GetAt(0)->GetHeadCL()->RemoveAll();
	m_pDArray->GetAt(0)->GetHead()->RemoveAll();
	CString str = _T("**CNC_Trace-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray->SetWorkArea(FALSE);
}
void CNC_Trace::ThreadCreateSimulator()
{
//	m_hTransferAbortEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
//	ASSERT(m_hTransferAbortEvent);
	if(m_pTransferThread == NULL)
	{
		m_bresume = true;
		m_hTransferAbortEvent = CreateEvent(NULL,TRUE,FALSE,NULL);
		ASSERT(m_hTransferAbortEvent);

		m_pTransferThread = AfxBeginThread(ThreadFunction, this);
		ASSERT(m_pTransferThread);
//		CloseHandle(m_pTransferThread);
	}
}

void CNC_Trace::InitSetCreateMessage(CString * pName)
{
	m_pTransferThread = NULL;
	m_Count = 0;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	unsigned __int16 lay = 0;
	m_CurkeyNo = 0;
	m_delayTime = 50;
	m_pEleCur = NULL;
	m_bDone = false;
 	m_pDArray->SetWorkArea(TRUE);
	CReadNCData readnc;
	m_pCl = readnc.Load(*pName,m_pDArray,0,1,0);

	m_pCl->m_ArrSqc.Add(lay);
//	m_pCl->DisplayOffset(m_pView);
	m_pCl->Move(m_pView->Origin_X,m_pView->Origin_Y,0);


	g_SendMessageGL_VIEW(EMT_ZOOM_EXT,NULL);
	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
	m_pEleCur = m_pDArray->GetAt(0)->GetHeadCL()->GetAt(0)->GetAtIndi(0,0);
	m_pOrigin = m_pEleCur;
	m_pTail = m_pDArray->GetAt(0)->GetHeadCL()->GetAt(0)->GetAtIndi(0,-1);
  return;
}

UINT CNC_Trace::ThreadFunction(LPVOID pParam) 
{
	CNC_Trace* pSim = (CNC_Trace*)pParam;
	ASSERT(pSim);
	CCl_Ele * pEle = pSim->m_pEleCur;
	while(pEle)
	{
		if(::WaitForSingleObject(pSim->m_hTransferAbortEvent,0) == WAIT_OBJECT_0)
		{
			CloseHandle(pSim->m_hTransferAbortEvent);
			return 0;
		}
		if(pSim->m_bIsExit == true)
		{
			CloseHandle(pSim->m_hTransferAbortEvent);
			return 0;
		}
		if(pEle->GetElement())
		{
			if(pSim->m_bIsExit == true)
			{
				CloseHandle(pSim->m_hTransferAbortEvent);
				return 0;
			}
//			if(pEle->GetElement())
//				pEle->GetElement()->glPlotTrace(pSim->GetViewHDC(),pSim->GetViewHGLRC(),pSim->m_pView,RGB(255,0,0));
//			if(pEle->GetElementXY())
//				pEle->GetElementXY()->glPlotTrace(pSim->GetViewHDC(),pSim->GetViewHGLRC(),pSim->m_pView,RGB(255,0,0));
			Sleep(pSim->m_delayTime);
			if(pSim->m_bIsExit == true)
			{
				CloseHandle(pSim->m_hTransferAbortEvent);
				return 0;
			}
			if(pEle->GetElement())
			{
				pEle->GetElement()->glPlotTrace(pSim->GetViewHDC(),pSim->GetViewHGLRC(),pSim->m_pView,0);
				Sleep(50);
				pEle->GetElement()->glPlotTrace(pSim->GetViewHDC(),pSim->GetViewHGLRC(),pSim->m_pView,pEle->GetElement()->GetColorRGB());
			}
		}
			if(pSim->m_bIsExit == true)
			{
				CloseHandle(pSim->m_hTransferAbortEvent);
				return 0;
			}
			pEle = pEle->m_pNext;
			if(pSim->m_bIsExit == true)
			{
				CloseHandle(pSim->m_hTransferAbortEvent);
				return 0;
			}
		pSim->m_pEleCur = pEle;
	}
	pSim->m_bDone = true;
	if(pSim->m_bIsExit == true)
	{
		CloseHandle(pSim->m_hTransferAbortEvent);
		return 0;
	}
	else
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	return 0;
}


BOOL CNC_Trace::SetInput(UINT nChar,LPCTSTR str)
{
	return TRUE;
}

void CNC_Trace::OnKeyDown(UINT nChar)
{
	switch(nChar)
	{
		case VK_ADD: // +
		{
//			if(m_delayTime > 5)
//				m_delayTime -= 20;
		}break;
		case VK_SUBTRACT: // -
		{
//			if(m_delayTime < 900)
//				m_delayTime += 10;
		}break;
		case VK_PRIOR: // pgUp
		case VK_RIGHT:
				DrawPageUp(10);break;
		case VK_NEXT: // pgDn
		case VK_LEFT:
		{
			DrawPageDown(-10);
			g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		}break;
		case VK_SPACE:
		{ 
 			if(m_pTransferThread)
			{
				DWORD nExitCode = NULL;
				GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
				if(nExitCode != 0)
				{
					m_bresume ^= true;
  					if(m_bresume)
					{
						g_SendMessageGL_VIEW(RULER_OFF,NULL);
						m_pTransferThread->ResumeThread();
					}
					else
					{
						g_SendMessageGL_VIEW(RULER_ON,NULL);
						m_pTransferThread->SuspendThread();
					}
				}
				else
				{
					g_SendMessageGL_VIEW(RULER_OFF,NULL);
					m_pEleCur = m_pOrigin;
					m_bresume = true;
//					m_pTransferThread->ResumeThread();
					TerminateThread(m_pTransferThread->m_hThread,nExitCode);
					m_pTransferThread = NULL;
					ThreadCreateSimulator();
				}
			}
			else
			{
				g_SendMessageGL_VIEW(RULER_OFF,NULL);
				g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
 				ThreadCreateSimulator();
			}
		}break;
		case VK_HOME:
		{
			m_pEleCur = m_pOrigin;
			m_bresume = m_bDone = false;
			if(m_pEleCur->GetElement())
				m_pEleCur->GetElement()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
			g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		}break;
		case VK_END:
		{
			m_pEleCur = m_pTail;
			m_bDone = true;
			Draw();
		}break;
		case VK_UP:
		{
			if(m_CurkeyNo == VK_DOWN)
			{
//				if(m_pEleCur)
//					m_pEleCur = m_pEleCur->GetNext();
			}
			while(m_pEleCur)
			{
//				glFlush();
				if(m_pEleCur->IsInMoveCode() == TRUE)
				{
					m_pEleCur->GetElement()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,0);
					Sleep(m_delayTime);
					m_pEleCur->GetElement()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetElement()->GetColorRGB());
					::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)&m_pEleCur->GetProperty()->strMisc[0]);
					m_pEleCur = m_pEleCur->GetNext();
					break;
				}
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)&m_pEleCur->GetProperty()->strMisc[0]);
				m_pEleCur = m_pEleCur->GetNext();
			}
		}break;
		case VK_DOWN:
		{
			if(m_CurkeyNo == VK_UP)
			{
//				if(m_pEleCur)
//					m_pEleCur = m_pEleCur->GetPre();
			}
			if(m_pEleCur == NULL)
				m_pEleCur = m_pTail;
			while(m_pEleCur)
			{
				if(m_pEleCur->IsInMoveCode() == TRUE)
				{
					m_pEleCur = m_pEleCur->GetPre();
					g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
					::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)&m_pEleCur->GetProperty()->strMisc[0]);
					break;
				}
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)&m_pEleCur->GetProperty()->strMisc[0]);
				m_pEleCur = m_pEleCur->GetPre();
			}
		}break;
	}
	m_CurkeyNo = nChar;
}

void CNC_Trace::Draw()
{
	CCl_Ele * pDraw = m_pOrigin;
	if(m_pOrigin == NULL) return;

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);
	while(pDraw != m_pEleCur)
	{
		if(pDraw->GetElement()->GetShapeType() != ENT_POINT)
		{
			if(pDraw->GetElement())
				pDraw->GetElement()->DisplaySub(m_pView,pDraw->GetElement()->GetColorRGB(),pDraw->GetElement()->GetLineType());
//			if(pDraw->GetElementXY())
//				pDraw->GetElementXY()->DisplaySub(m_pView,pDraw->GetElementXY()->GetColorRGB(),pDraw->GetElement()->GetLineType());
		}
		pDraw = pDraw->m_pNext;
	}
/*	if(pDraw)
	{
		if(pDraw->GetElement()->GetShapeType() != ENT_POINT)
		{
			if(pDraw->GetElement())
 				pDraw->GetElement()->DisplaySub(m_pView,pDraw->GetElement()->GetColorRGB(),pDraw->GetElement()->GetLineType());
//			if(pDraw->GetElementXY())
// 				pDraw->GetElementXY()->DisplaySub(m_pView,pDraw->GetElementXY()->GetColorRGB(),pDraw->GetElement()->GetLineType());
		}
	}
*/
	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CNC_Trace::DrawPageUp(int cnt)
{
	CCl_Ele * pDraw = m_pEleCur;

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);
	int no_oldgrp,no_curGrp;
	if(pDraw)
	{
		no_curGrp = no_oldgrp = pDraw->GetSequenceNo_ReadNc();
	}
	while(pDraw)
	{
		if(pDraw->GetElement())
		{
			if(no_oldgrp != no_curGrp)
				break;
			if(pDraw->GetElement()->GetShapeType() != ENT_POINT)
			{
				pDraw->GetElement()->DisplaySub(m_pView,0,pDraw->GetElement()->GetLineType());
	glFlush();
				Sleep(m_delayTime);
				pDraw->GetElement()->DisplaySub(m_pView,pDraw->GetColorRGB(),pDraw->GetElement()->GetLineType());
	glFlush();
			}
			no_curGrp = pDraw->GetSequenceNo_ReadNc();
		}
		m_pEleCur = pDraw;
		pDraw = pDraw->m_pNext;
	}
	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CNC_Trace::DrawPageDown(int cnt)
{
	CCl_Ele * pDraw = m_pEleCur;

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);
	int no_oldgrp,no_curGrp;
	if(pDraw)
	{
		no_curGrp = no_oldgrp = pDraw->GetSequenceNo_ReadNc();
	}
	while(pDraw)
	{
		if(pDraw->GetElement())
		{
			if(no_oldgrp != no_curGrp)
				break;
			if(pDraw->GetElement()->GetShapeType() != ENT_POINT)
			{
				pDraw->GetElement()->DisplaySub(m_pView,0,pDraw->GetElement()->GetLineType());
	glFlush();
//				Sleep(m_delayTime);
//				pDraw->GetElement()->DisplaySub(m_pView,pDraw->GetColorRGB(),pDraw->GetElement()->GetLineType());
//	glFlush();
			}
			no_curGrp = pDraw->GetSequenceNo_ReadNc();
		}
		m_pEleCur = pDraw;
		pDraw = pDraw->m_pReverse;
	}

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

bool CNC_Trace::ReDraw(int mode)
{
	bool rt=true;
	mode = mode & MK_MBUTTON;
	switch(mode)
	{
		case 0:
		case RT_WHILL:
		{
			Draw();
		}break;
	}
	return rt;
}
void CNC_Trace::OnMouseMove(UINT nFlags, CPoint point)
{
	if((nFlags & MK_MBUTTON) > 0)
	{
		TRACE(_T(" CNC_Trace::OnMouseMove\n"));  
		Draw();
	}
}

