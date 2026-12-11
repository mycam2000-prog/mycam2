#include "StdAfx.h"
#include "ChangeLayer.h"

#include "ChangeLayerDlg.h"
#include "ChangeLinetypeDlg.h"

CChangeLayer::CChangeLayer(void)
{
}

CChangeLayer::CChangeLayer(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CChangeLayer-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
}

CChangeLayer::~CChangeLayer(void)
{
	CString str = _T("**CChangeLayer-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CChangeLayer::Initial()
{
	CChangeLayerDlg dlg(m_pDArray);
	if(dlg.DoModal() == IDOK)
	{
		m_layer = dlg.m_nLayer;
		m_layer++;
		SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
		FindThreadStart();
	}
	else
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}

void CChangeLayer::OnLButtonDown(UINT nFlags, CPoint point)
{
	CCreateSelect::OnLButtonDown(nFlags,point);
};
void CChangeLayer::OnRButtonDown(UINT nFlags, CPoint point)
{
	CCreateSelect::OnRButtonDown(nFlags,point);
	if(IsFinishSelect() == TRUE)
	{
		if(DoChangeLayer(m_layer) == false)
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		else
			SetFinishSelect(FALSE);
	}
	return;
}

bool CChangeLayer::DoChangeLayer(int no)
{
	bool rt = false;
	if(m_Arr.GetCount() > 0)
	{
		CDraw * pDraw,* pNew;
		m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		POSITION pos;
		pos = m_Arr.GetHeadPosition();
		while (pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			if(pDraw->Extract() == false)
			{
				m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
			}
			pNew = pDraw->CreateEle();
			pNew->SetLayer(no);
			pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pNew->GetColorRGB());
			m_pDArray->GetAt(no)->GetHead()->Add(pNew);
			m_pUndo->GetHead()->AddUndo(pNew);
			m_pUndo->GetHead()->AddUndoDelete(pDraw);
/*			if((pDraw->m_pPre != NULL) && (pDraw->m_pNext != NULL)) 
			{
				pDraw->Extract();
			}
			else
			{
				m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
			}
*/
		}  //while
		m_Arr.RemoveAll();
		rt = true;
	}
	return rt;
}


//////////////////////////////////////////////////////////////////////////////
// CChangeLineType
//////////////////////////////////////////////////////////////////////////////
CChangeLineType::CChangeLineType(void)
{
}

CChangeLineType::CChangeLineType(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CChangeLineType-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
}

CChangeLineType::~CChangeLineType(void)
{
	CString str = _T("**CChangeLineType-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CChangeLineType::Initial()
{
	CChangeLineTypeDlg dlg;
	if(dlg.DoModal() == IDOK)
	{
		m_ltype = dlg.m_nLType;
		m_lwidth = dlg.m_nLWidth;
		if((m_ltype == 0) && (m_lwidth == 0))
		{
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			return;
		}
		SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
		FindThreadStart(MY_LINE|MY_ARC|MY_CIRCLE);
	}
	else
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}

void CChangeLineType::OnLButtonDown(UINT nFlags, CPoint point)
{
	CCreateSelect::OnLButtonDown(nFlags,point);
};
void CChangeLineType::OnRButtonDown(UINT nFlags, CPoint point)
{
	CCreateSelect::OnRButtonDown(nFlags,point);
	if(IsFinishSelect() == TRUE)
	{
		if(DoChangeLineType(m_ltype,m_lwidth) == false)
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		else
			SetFinishSelect(FALSE);
	}
	return;
}

bool CChangeLineType::DoChangeLineType(int ltype,int lwidth)
{
	bool rt = false;
	if(m_Arr.GetCount() > 0)
	{
		CDraw * pDraw,* pNew;
		m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		POSITION pos;
		pos = m_Arr.GetHeadPosition();
		while (pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			if(pDraw->Extract() == false)
			{
				m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
			}
			pNew = pDraw->CreateEle();
			if(ltype != 0)
				pNew->SetLineType(ltype);
			if(lwidth != 0)
				pNew->SetWidth(lwidth);

			pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pNew->GetColorRGB());
			m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Add(pNew);
			m_pUndo->GetHead()->AddUndo(pNew);
			m_pUndo->GetHead()->AddUndoDelete(pDraw);
		}  //while
		m_Arr.RemoveAll();
		rt = true;
	}
	return rt;
}
