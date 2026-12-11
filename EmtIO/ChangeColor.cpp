#include "StdAfx.h"
#include "ChangeColor.h"

#include "resource.h"

CChangeColor::CChangeColor(void)
{
}
CChangeColor::CChangeColor(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CChangeColor-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
}



CChangeColor::~CChangeColor(void)
{
	CString str = _T("**CChangeColor-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


void CChangeColor::Initial()
{
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
//	m_bRbutton_tool = BAR_SELECT;
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CChangeColor::LoadColorDlg()
{
	int col = GetColorButton()->GetColour();
//	BOOL rt;
//	rt = m_dlgColor.Create(_T("xxx"),WS_CHILD|WS_VISIBLE,itemRect,this,IDC_COLOR_BTN);
}

void CChangeColor::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			switch(m_iLBtnCount)
			{
				case 0:
				{
					if((m_bZoom) && (m_ZoomCnt == 1))
					{
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
						m_bZoom = FALSE;
						g_SendMessageGL_VIEW(RULER_ON,NULL);
					}
					else if(m_Arr.GetSize() > 0)
						LoadColorDlg();
					else
		 				g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
				}break;
				case SEL_MODE_COLOR:
				{
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
				}break;
				case SEL_MODE_CHAIN:
				{
						LoadColorDlg();
				}break;
				case SEL_MODE_CHAIN_NEXT:  // chain 선택에서 두번째
				{
					g_pDArray->ChainSelect(&m_pt1st,NULL,m_pFind1st,NULL,&m_Arr);
					ExecSelectMode(SEL_MODE_CHAIN);
				}break;
				case SEL_MODE_NEXTPCS:
				{
					m_bSel = FALSE;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}break;
				case SEL_MODE_NEXT_NEXTPCS:
				{
//					DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
	 				g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
				}break;
				default:
				{
					if(m_bIsDone)
						DoExec(false);
				}
			}
		}
	}
	else
	::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SELECT);

	return;
}
