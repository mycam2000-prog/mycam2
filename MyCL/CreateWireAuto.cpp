#include "StdAfx.h"
#include "CreateWireAuto.h"
#include "../mydraw/global_draw.h"
#include "../mycl/global_wire.h"
#include "wiresetdlg.h"
#include "autocutdlg.h"

CCreateWireAuto::CCreateWireAuto(void)
{
	CString str= _T("**CCreateWireAuto-Start");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_pDArray->ClearAllFlag();
	m_nCutMode = CUT_AUTO;
	InitSetCreateMessage();
	m_color = 0;
//  m_pAutoCutDlg  = 	new CAutoCutDlg(g_GetIniArray());
	CAutoCutDlg autodlg(g_GetIniArray());
	if(autodlg.DoModal() == IDOK)
	{
		m_modeAdd = autodlg.m_iPath;
		m_nCutType = autodlg.m_iCutCnd;
		m_lngmax = autodlg.m_dMaxDist;
		m_cirtype = autodlg.m_iCirCut;
		m_wdt = autodlg.m_dMaxWidth;
		m_path = autodlg.m_iPath;
		m_radmax = autodlg.m_dMaxRad;
		m_radmin = autodlg.m_dMinRad;
		if(autodlg.m_bColOnly == TRUE)
		{
			m_bColor = true;
			m_iLBtnCount = 2;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
			m_bColor = false;

		if(m_pInforOrg == NULL)
		{
			m_pInforOrg = new CWireSetInfor();
		}
		if(m_nCutType == MODE_AUTO_DRILL)
		{
			m_pInforOrg->SetMachineNo(0);
			m_pInforOrg->SetThickNo(0);
			m_pInforOrg->SetCuttingNo(1);
		}
		else
		{
			CWireSetDlg dlg(m_pInforOrg,NULL,m_sName,0,CLOSE_CUT);
			if(dlg.DoModal() == IDOK)
			{
				m_z1 = dlg.m_Ht_Z1;
				m_z2 = dlg.m_Ht_Z2;
				m_z5 = dlg.m_Ht_Z5;
				m_htPd = dlg.m_dHt_PD;
			}
		}
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CCreateWireAuto::~CCreateWireAuto(void)
{
	m_grpAdd.RemoveAll();
	if(m_pFind1st)
	{
		m_pFind1st->ClearSelect();
		m_pFind1st->PlotEntity(m_pView,GetViewHDC(),m_pFind1st->GetColor());
	}
	CString str= _T("**CCreateWireAuto-End");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
}

void CCreateWireAuto::CircleCut(CDPoint pt,CDraw * pCir,CCl_Group * pGrp)
{
	pGrp->SetHomeStartPoint(pt);
	if(pt.Length(pCir->GetCenterPoint()) < 0.01)
	{
	}
}

void CCreateWireAuto::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 1)
	{
		g_SendMessage_VIEW(RULER_OFF,NULL);
		m_pt2nd = point;
		m_pt2nd = m_pt2nd.Screen2Real(m_pView);
		DrawScaleRect(nFlags,m_pt1st,m_pt2nd);
	}
}

void CCreateWireAuto::OnRButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_bColor == true)
			{
				m_iLBtnCount = 2;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
		 		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
			}
		}break;
		case 2:
		{
			CDraw * pDraw=NULL;
			if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == TRUE)
			{
			}
			else
	 			g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
		}break;
		default:
	 		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
		break;
	}
}
void CCreateWireAuto::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	if(GetMode() != 0) return;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			CDPoint ptPick;
			m_pt1st = point;
			m_pt1st = m_pt1st.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
			SendMessageCommand(MSG_POINT,0,(PVOID)&m_pt1st);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}break;
		case 1:
		{
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			SendMessageCommand(MSG_POINT,0,(PVOID)&m_pt2nd);
			int item;
			if(m_cirtype == 0)
				item = MY_POINT;
			else if(m_cirtype == 1)
				item = MY_POINT + MY_CIRCLE;
			else
				item = MY_CIRCLE;

			m_pDArray->GetWindowSelectPoint(&m_grpAdd,m_pt1st,m_pt2nd,item,m_wdt,m_path);
			item = m_grpAdd.GetSize();
			if(item > 0)
			{
				m_grpAdd.Reverse();
				if(m_path == AUTOCUT_Y)
					 m_grpAdd.SortZigZagYAxis(m_wdt);  //X축을 지그자그로 변환한다.
				else
					 m_grpAdd.SortZigZagXAxis(m_wdt);  //X축을 지그자그로 변환한다.
				ProcessInput();
				m_grpAdd.RemoveAll();
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_275);
			g_SendMessage_VIEW(RULER_ON,NULL);
		}break;
		case 2:
		{
			m_pSel =  FindItem(FIND_NEAR,point,m_pt3rd,m_cnt,MY_POINT|MY_LINE|MY_CIRCLE|MY_ARC);
			if(m_pSel)
			{
				m_color = m_pSel->GetColorNo();
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_pSel->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
			}
		}break;
	}
/*	CDrawLinkGroup * pClGrp; 
	m_pFind1st = pDraw;
	m_pFind1st->SetFirst();
	m_pFind1st->SetSelected();
	pClGrp = Chain(WIRE_CLOSE,m_pFind1st,pt,NULL,pt);
	pClGrp->PlotEntity(m_pView,GetViewHDC(),pClGrp->GetColor());
	ClConvert(pClGrp);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
*/
	return;
}

void CCreateWireAuto::Make_CL()
{
	m_ptStart = m_pt1st;
	m_ptEnd = m_pt1st;
	m_pDraw2nd->SetSelected();
	m_pDArray->ClearAllFlag();
	Search_Start_EndPoint(m_pDraw2nd,m_pt1st);
	if(ReStartChain(&m_pt_st_search,&m_pt_end_search) == CL_JOIN_DONE)
	{
		Decide_Finish();
	}
}

void CCreateWireAuto::ProcessInput()
{
	CDraw * pDraw;
	pDraw = m_grpAdd.GetAt(0);
	m_nCutMode = FILE_CUT;
	CDPoint pt;
	while(pDraw)
	{
		m_iLBtnCount = 1;
		m_bClose = true;
		if(pDraw->GetShapeType() == ENT_POINT)
		{
			CDPoint ptInt;
			if(m_color >= 0) 
			{
				if(m_color == pDraw->GetColorNo())
				{
					m_pt1st = pDraw->GetOriginPoint();
					m_pDraw2nd = SearchStartElement(m_pt1st,ptInt);
					if(m_pt1st.Length(ptInt) <= m_lngmax)
						Make_CL();
					else
						m_pDraw2nd->SetSelected(FALSE);
				}
			}
			else
			{
				m_pt1st = pDraw->GetOriginPoint();
				if(m_nCutType == 2)
				{
					m_pGroup = LoadParam();
					DrillCut(m_pt1st,m_pGroup);
					m_pGroup->SetHomeEndPoint(m_pt1st);
					FinishProcess(m_pGroup);
				}
				else
				{
					m_pDraw2nd = SearchStartElement(m_pt1st,ptInt);
					if(m_pt1st.Length(ptInt) <= m_lngmax)
					{
						Make_CL();
					}
					else
						m_pDraw2nd->SetSelected(FALSE);
				}
			}
		}
		else
		{
			if((pDraw->GetRadius() >= m_radmin) && (pDraw->GetRadius() <= m_radmax))
			{
				if(m_color >= 0) 
				{
					if(m_color == pDraw->GetColorNo())
					{
						m_pt1st = pDraw->GetOriginPoint();
						SetParam(pDraw,pt);
					}
				}
				else
				{
						m_pt1st = pDraw->GetOriginPoint();
						if(m_nCutType == MODE_AUTO_DRILL)
						{
							CLinePoint drl;
							drl.SetPoint(m_pt1st);
							SetParam(&drl,pt);
						}
						else
						{
							SetParam(pDraw,pt);
						}
				}
			}
		}
		pDraw = pDraw->m_pNext;
	}
}
bool CCreateWireAuto::ReDraw(int mode)
{
	bool rt = true;
	if(m_iLBtnCount == 1)
			DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
	return rt;
}

BOOL CCreateWireAuto::SetInput(UINT nChar,LPCTSTR str)
{
	if((str == NULL) || (wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
	{
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		m_bZoom = TRUE;
	}
	return TRUE;
}

