#include "StdAfx.h"
#include "Create_Nurbs.h"
#include "resource.h"


CCreate_Nurbs::CCreate_Nurbs(void)
{
}


CCreate_Nurbs::~CCreate_Nurbs(void)
{
}
CCreate_Nurbs::CCreate_Nurbs(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
//	//LogWrite(_T("Line"),_T("Start"));
	CString str= _T("**Spline-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	m_snap = m_pView->snap;
}

void CCreate_Nurbs::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	SetCreateMessage(0,IDS_MESSAGE_0);
	SetCreateMessage(1,IDS_MESSAGE_17);
	SetCreateMessage(2,IDS_MESSAGE_45);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}

void CCreate_Nurbs::OnLButtonDown(UINT nFlags, CPoint point)
{ 
}