#include "StdAfx.h"
#include "WireInforSummary.h"
#include "resource.h"
#include "InforWireSummaryDlg.h"
#include "Global_wire.h"

#include "../mydraw/Global_draw.h"
#include "../MyDraw/Polyline.h"
#include "../mydraw/insert.h"
#include "../MyDraw/mymtext.h"
///////////////////////////////////////////////////////////
//시물레이터 데이터를 생성한다
//////////////////////////////////////////////////////////
CWireInforSummary::CWireInforSummary(void)
{
//	CString str = _T("**CWireInforSummary-Start");
//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage();
}

CWireInforSummary::~CWireInforSummary(void)
{
//	CString str = _T("**CWireInforSummary-End");
//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	int no = 0;
	if(m_pIns)
		delete m_pIns;
	DrawPrintRect(m_ptLastCursor,true);
	g_SendMessage_VIEW(BOOL_RULER_ON,(PVOID)&no);
	g_SendMessage_VIEW(RULER_ON,NULL);
}

void CWireInforSummary::InitSetCreateMessage()
{
	m_pIns = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_9);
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
		g_SendMessage_VIEW(RULER_OFF,NULL);
		DrawPrintRect(m_ptLastCursor,true);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}

bool CWireInforSummary::ReDraw(int mode)
{
	bool rt = false;
	if(m_pIns)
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
	m_pIns = new CInsert();
	if(m_ht == 0) m_ht =g_GetHeightText();
	m_pIns->SetProperty(m_pView);
	int hdl = m_pDArray->GetBlockLastHandle()+1;
	m_pIns->SetBlockHandle(hdl);
	CString str;
	str.Format(_T("_SUM%d"),hdl);
	m_pIns->SetStrBlockName(str.GetBuffer());
	m_pIns->SetBasePoint(0,0,0);

	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty(((CInsert*)m_pIns)->GetBlockHeader());
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = m_pDArray->GetLayerHandle(1);
	pLt = m_pDArray->GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);
	m_pDArray->AddBlock(pGroup);
//	m_pEleCur->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
	m_pt1st = CDPoint(0,0,0);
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
		pDraw->SetColor(color);
		pGroup->GetHead()->Add(pDraw);
		if(lg > m_x)
			m_x = lg;
		pDraw->SetRect();
	}
	m_y = m_pt1st.y;
	pDraw->Move(0,-(m_ht/2),0);
	pDraw->SetRect();
	pGroup->GetHead()->SetRect();
	m_pIns->SetBlock(pGroup);
}

void CWireInforSummary::Done()
{
	if(m_pIns)
	{
		m_pIns->Move(m_pt1st.x,m_pt1st.y);
		m_pIns->SetRect();
		m_pIns->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pIns->GetColorRGB());
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(m_pIns);
		m_pDArray->m_pUndo->SaveUndo(m_pIns);
		m_pIns = NULL;
	}
	g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
}

BOOL CWireInforSummary::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	if(IsNumeric_XY(str,m_pt1st.x,m_pt1st.y,TRUE))
	{
		Done();
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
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
