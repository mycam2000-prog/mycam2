#include "StdAfx.h"
#include "ChangePropertyRapid.h"

#include "global_wire.h"
#include "propertyrapiddlg.h"

#include "resource.h"
///////////////////////////////////////////////////////////////////////////
// CChangePropertyRapid  급속이송 정보를 바꾼다
//////////////////////////////////////////////////////////////////////////
CChangePropertyRapid::CChangePropertyRapid(void)
{
	CString str= _T("**CChangePropertyRapid-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
}

CChangePropertyRapid::~CChangePropertyRapid()
{
	if(m_pGroup)
	{
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**CChangePropertyRapid-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CChangePropertyRapid::InitSetCreateMessage()
{
	m_bFirst = FALSE;
	m_pGroup = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_149);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

/*
void PropertyRapid::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_pGroup)
	{
		CPropertyRapidDlg dlg(NULL);
		if(dlg.DoModal() == IDOK)
		{
//			Done(m_pGroup,dlg.m_nCheck);
			m_pGroup = NULL;
		}
	}
}
*/

BOOL CChangePropertyRapid::SetInput(UINT nChar,LPCTSTR str)
{
	OnRButtonDown(0,CPoint(0,0));
	return TRUE;
}

void CChangePropertyRapid::ChangeProperty()
{
	for(int i=0; i < NO_CUT_GRID; i++)
	{
		if((m_pEleSel[i] != NULL) && (m_pEleSel[i]->GetMoveType() < MOVE_ARC_CW))
		{
			m_pEleSel[i]->SetMoveCode(m_nGCode);
			switch(m_nBreak)
			{
				case 0:
					m_nPauseCode = STR_STOP_PAUSE;
					m_pEleSel[i]->SetPause(m_nPauseCode);
				break;
				case 1:
					m_nPauseCode = STR_WIRE_BREAK;
					m_pEleSel[i]->SetPause(m_nPauseCode);
				break;
				case 2:
					m_nPauseCode = STR_WIRE_THREAD;
					m_pEleSel[i]->SetPause(m_nPauseCode);
				break;
				case 3:
					m_pEleSel[i]->SetMiscString(&m_szMisc);
				break;
			}
		}
	}
}

void CChangePropertyRapid::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	double tol;
/*	if(m_pGroup)
	{
		m_pGroup->FindItem(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,m_pEleSel);
	}
	else */
	if(FindItemRealCLRapid(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{
		int cnt;
		m_pGroup = m_pGroupSel[0];
		cnt = m_pGroup->FindRapidPoint(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,m_pEleSel);
		if((cnt >= 0) && (IsSelectEle() == TRUE))
		{
			CPropertyRapidDlg dlg(0,m_pEleSel);
			if(dlg.DoModal() == IDOK)
			{
/*				if(dlg.m_nBreak == 1)
				{
					int size = m_pGroup->m_pArrRapidPoint->GetSize();
					if(size > (cnt+1))
					{
						CCl_Ele * pEle;
						for(int i = (cnt+1); i < size; i++)
						{
							pEle = (CCl_Ele*)m_pGroup->m_pArrRapidPoint->GetAt(i);
							pEle->SetMoveCode(MOVE_LINE_RAPID);
						}
					}
				}
*/
				m_nGCode = dlg.m_nGCode;
				m_nPauseCode = dlg.m_nPauseCode;
				m_nBreak = dlg.m_nBreak;
				m_szMisc = dlg.m_szMisc;
				m_bFirst = TRUE;
				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
				m_pGroup = NULL;
			}
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}
		else
		{
			m_pGroup = NULL;
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}
	}
	else if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{
		m_pGroup = m_pGroupSel[0];
		if(IsSelectEle() == TRUE)
		{
			if(m_bFirst == TRUE)
			{
				ChangeProperty();
				m_pGroup->Remove_CallList();
				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
				ResetCondition();
				m_pGroup = NULL;
			}
			else
			{
				CPropertyRapidDlg dlg(1,m_pEleSel);
				if(dlg.DoModal() == IDOK)
				{
	/*				if(dlg.m_nBreak == 1)
					{
						int size = m_pGroup->m_pArrRapidPoint->GetSize();
						if(size > (cnt+1))
						{
							CCl_Ele * pEle;
							for(int i = (cnt+1); i < size; i++)
							{
								pEle = (CCl_Ele*)m_pGroup->m_pArrRapidPoint->GetAt(i);
								pEle->SetMoveCode(MOVE_LINE_RAPID);
							}
						}
					}
	*/
					m_nGCode = dlg.m_nGCode;
					m_nPauseCode = dlg.m_nGCode;
					m_nBreak = dlg.m_nBreak;
					m_szMisc = dlg.m_szMisc;
					m_bFirst = TRUE;
					m_pGroup->Remove_CallList();
					m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
					ResetCondition();
					m_pGroup = NULL;
				}
			}
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}
		else
		{
			m_pGroup = NULL;
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}
	}
}
