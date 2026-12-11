#include "StdAfx.h"
#include "..\mydraw\drawlinkarray.h"
#include "..\mydraw\cl_group.h"
#include "..\mydraw\cllinklist.h"
#include "..\mydraw\arc.h"
#include "GlueDlg.h"

#include "RemoveElement.h"
#include "Resource.h"


CRemoveElement::CRemoveElement(void)
{
	InitSet();
}

CRemoveElement::CRemoveElement(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CRemoveElement"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();

	m_pDArray->ClearAllFlag();
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_pDraw2nd = NULL;
	m_pFind1st = NULL;
	SetType(mode);
	if(mode == MISC_DEL)
	{
		SetCreateMessage(0,IDS_MESSAGE_20);
		SetCreateMessage(1,IDS_MESSAGE_21);
		SetCreateMessage(2,IDS_MESSAGE_22);
		SetCreateMessage(3,IDS_MESSAGE_44);
//		m_bRbutton_tool = BAR_SELECT;
	}
	else if(mode == WIRE_CLOSE)
	{
		SetCreateMessage(0,IDS_MESSAGE_15);
	}
	else if(mode == WIRE_OPEN)
	{
		SetCreateMessage(0,IDS_MESSAGE_15);
		SetCreateMessage(1,IDS_MESSAGE_16);
	}
	else if(mode == WIRE_REMOVEAT)
	{
		SetCreateMessage(0,IDS_MESSAGE_20);
		SetCreateMessage(1,IDS_MESSAGE_21);
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CRemoveElement::~CRemoveElement(void)
{
	if(m_pDraw2nd)
	{
		m_pDraw2nd->ClearSelect(TRUE);
		m_pDraw2nd->PlotEntity(m_pView,GetViewHDC(),m_pDraw2nd->GetColorRGB());
	}
	m_pDraw2nd = NULL;

	if(m_ZoomCnt == 1)
		DrawScaleRect(0,m_ptPreviouPoint,m_ptCurrentCursor,TRUE); //ZOOM_RECT//

	//LogWrite(_T("CRemoveElement"),_T("End"));
}


void CRemoveElement::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	ProcessInput(nFlags,pt,FALSE);
	return;
}

void CRemoveElement::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_bZoom)
	{
		m_bZoom = false;
//		m_bRbutton_tool = BAR_SELECT;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		if(m_ZoomCnt == 1)
			DrawScaleRect(nFlags,m_ptPreviouPoint,point,TRUE); //ZOOM_RECT//
	}
	else
	{
		if(m_mode == MISC_DEL)
		{
			ProcessInput(nFlags,point,FALSE,TRUE);
		}
		else if(m_pFind1st)
		{
			m_bSel = FALSE;
			m_iLBtnCount = 3;
			ProcessInput(nFlags,point,FALSE,TRUE);
		}
		else
				SendMessageCommand(MSG_ERROR,FLG_NONE);
	}
	return;
}


void CRemoveElement::DoExplode()
{
	CDrawLinkProperty * pGrp,*pDelGroup,* pGrpAdd;
	CDPoint ptPick;
	CDraw * pEle,* pEleTmp;
	pGrp = m_pDArray->GetAt(0);
	pDelGroup = new CDrawLinkProperty();
	pGrpAdd = new CDrawLinkProperty();
//	pDelGroup = m_pDArray->m_pUndo->SaveUndo();
	while(pGrp)
	{
		if(pGrp->IsDraw() && pGrp->IsSelected())
		{
			pEleTmp = pGrp->GetHead()->GetHead();
			while(pEleTmp && pEleTmp->m_pNext)
			{
				if(pEleTmp->m_pNext->GetSelected())
				{  // 다음 요소가 선택 되었다. 
					if((pEleTmp->m_pNext->GetShapeType() == ENT_ELLIPSE) ||
						(pEleTmp->m_pNext->GetShapeType() == ENT_TEXT) ||
						((pEleTmp->m_pNext->GetShapeType() >= ENT_PATTERN_JANG_TAN) && (pEleTmp->m_pNext->GetShapeType() <= ENT_RECT)))
					{
						pEleTmp->m_pNext->SetSelected(false);
						pEle = pEleTmp->m_pNext;
						pEleTmp->m_pNext = pEleTmp->m_pNext->m_pNext;
						if(pEleTmp->m_pNext)
							pEleTmp->m_pNext->m_pPre = pEleTmp;
						pEle->m_pNext = NULL;
						pEle->PlotEntity(m_pView,GetViewHDC(),pEle->GetColorRGB());
						if(!pEleTmp->m_pNext)
							pGrp->GetHead()->SetTail(pEleTmp);
						pEle->Explode(pGrpAdd->GetHead(),pDelGroup->GetHead());
						pDelGroup->GetHead()->AddUndoDelete(pEle);
					}
					else
					{
						pEleTmp->m_pNext->SetSelected(FALSE);
						pEleTmp->m_pNext->PlotEntity(m_pView,GetViewHDC(),pEleTmp->m_pNext->GetColorRGB());
						pEleTmp = pEleTmp->m_pNext;
					}
				}
				else
				{
					pEleTmp = pEleTmp->m_pNext;
				}
			}
// 처음 요소를 검사한다.
			pEleTmp = pGrp->GetHead()->m_pHead;
			if(pEleTmp && pEleTmp->GetSelected())
			{
					if((pEleTmp->GetShapeType() == ENT_ELLIPSE) ||
						(pEleTmp->GetShapeType() == ENT_TEXT) ||
					((pEleTmp->GetShapeType() >= ENT_PATTERN_JANG_TAN) && (pEleTmp->GetShapeType() <= ENT_RECT)))
					{
						pEleTmp->SetSelected(false);
						pGrp->GetHead()->Extract(pEleTmp);
						pEleTmp->PlotEntity(m_pView,GetViewHDC(),COLOR_NORMAL);
						pEleTmp->Explode(pGrpAdd->GetHead(),pDelGroup->GetHead());
						pDelGroup->GetHead()->AddUndoDelete(pEleTmp);
					}
					else
					{
						pEleTmp->SetSelected(FALSE);
						pEleTmp->PlotEntity(m_pView,GetViewHDC(),pEleTmp->GetColorRGB());
					}
			}
			pGrp->GetHead()->AddGroup(-1,pGrpAdd->GetHead());
		}
		pGrp = pGrp->m_pNext;
	}
	if(pDelGroup->GetHead()->m_pArrDelete->GetSize() > 0)
	{
		TRACE("size arr %d\n",pDelGroup->GetHead()->m_pArrDelete->GetSize());
		m_pDArray->m_pUndo->SaveUndo(pDelGroup);
	}
	else
	{
		delete pDelGroup;
		pDelGroup = NULL;
	}

	delete pGrpAdd;
	m_Arr.RemoveAll();
}
void CRemoveElement::DoDel()
{
	bool rt = 0;
	CDrawLinkProperty * pGrp,*pDelGroup;
	CDPoint ptPick;
	CDraw * pEleTmp;
	pGrp = m_pDArray->GetAt(0);
	pDelGroup = new CDrawLinkProperty();
	while(pGrp)
	{
		if(pGrp->IsDraw() && pGrp->IsSelected())
		{
			pEleTmp = pGrp->GetHead()->m_pHead;
			bool bsel = false;
			while(pEleTmp)
			{
				if(pEleTmp->GetSelected())
				{
					pEleTmp->PlotEntity(m_pView,GetViewHDC(),0);
					bsel = true;
				}
				pEleTmp = pEleTmp->m_pNext;
			}
			if(bsel)
				pGrp->GetHead()->RemoveSelectedAll(pDelGroup->GetHead());
		}
		pGrp = pGrp->m_pNext;
	}

	if(pDelGroup->GetHead()->m_pArrDelete->GetSize() > 0)
	{
		TRACE("size arr %d\n",pDelGroup->GetHead()->m_pArrDelete->GetSize());
		m_pDArray->m_pUndo->SaveUndo(pDelGroup);
	}
	else
		delete pDelGroup;

	m_Arr.RemoveAll();
}


// 그림을 가공 데이타로 변경한다
void CRemoveElement::ClConvert(CDrawLinkProperty * pCl)
{
		if(pCl->GetSize() <= 0)
		{
				delete pCl;
				return;
		}
		CDraw * pEle;
		CWinApp *pApp = AfxGetApp();
		CString str = pApp->GetProfileString(_T("GLUE_SET"),_T("LENGTH"),_T("3."));
		double lng = fabs(_wtof(str));
		if(lng > 0)
		{
			CDPoint pt;
			pEle = pCl->GetHead()->SplitEnt(lng,pt);
			if(pEle)
			{
				CDraw * pAdd;
				pAdd = pEle->CreateEle();
				pEle->SetStringMisc(_T("\nM50"));
				if(pEle->Add(pAdd,pt) == FALSE)
					pCl->GetHead()->SetTail(pAdd);
			}
			CDC * pDC = m_pMainWnd->GetDC();
			pt.plotEntityScreen(m_pView,pDC,COLOR_NORMAL);
			m_pMainWnd->ReleaseDC(pDC);
		}
		else
		{
			pEle = pCl->GetHead()->m_pTail;
			pEle->SetStringMisc(_T("\nM50"));
		}
		m_pDArray->GetAtCL(m_pView->layer)->Add(pCl);
}

void CRemoveElement::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_bZoom && (m_ZoomCnt == 1))
	{
		DrawScaleRect(nFlags,m_ptPreviouPoint,point);
	}
}


void CRemoveElement::ProcessDel(UINT nFlags,CDPoint pt,BOOL bKeyIn)
{
	CDraw * pDraw;
	CDPoint ptPick;
	if(m_bZoom)
	{
		if(m_ZoomCnt == 0)
		{
				m_ZoomCnt ++;
				m_ptPreviouPoint = m_ptCurrentCursor;
				::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
				DrawScaleRect(nFlags,m_ptPreviouPoint,m_ptCurrentCursor,TRUE); //ZOOM_RECT//
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
//				m_bRbutton_tool = 0;
		}
		else
		{
				m_ZoomCnt ++;
		}
		if((m_bZoom) && (m_ZoomCnt == 2))
		{
//				m_bRbutton_tool = BAR_SELECT;
				m_ZoomCnt = 0;
				DrawScaleRect(nFlags,m_ptPreviouPoint,m_ptCurrentCursor,TRUE); //ZOOM_RECT//
				::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,TRUE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
				m_pDArray->FindItemRect(m_pView,m_ptPreviouPoint,m_ptCurrentCursor,0xff,nFlags,&m_Arr);
				POSITION pos = m_Arr.GetHeadPosition();
				while(pos != NULL)
				{
					pDraw = (CDraw*)m_Arr.GetNext(pos);
					pDraw->SetSelected(TRUE);
					pDraw->PlotEntity(m_pView,GetViewHDC(),pDraw->GetColor(COLOR_REMOVE));
//					pDraw->plotEntityScreen(m_pView,pDC,COLOR_NORMAL);
				}
		}
	}
	else
	{
		int no;
		pDraw = FindItem(FIND_NEAR,pt,ptPick,no,MY_MASK_ALL);
		if(pDraw)
		{
			m_Arr.AddTail(pDraw);
			pDraw->SetSelected(!pDraw->GetSelected());
			pDraw->PlotEntity(m_pView,GetViewHDC(),pDraw->GetColor(COLOR_REMOVE));
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
		}
		else
				SendMessageCommand(MSG_ERROR,FLG_NONE);
	}
}


void CRemoveElement::ProcessClearAll()
{
//	m_pDArray->GetHeadCL()->RemoveAll();
	m_pMainWnd->RedrawWindow(NULL, NULL,RDW_INVALIDATE );
}
void CRemoveElement::ProcessOpen(UINT nFlags,CDPoint pt,BOOL bKeyIn,BOOL bRbt)
{
	CDraw * pDraw;
	CDPoint ptPick;
	pDraw = m_pDArray->FindItem(0,m_pView->itemmask,m_pView,pt,ptPick);
	if(bRbt == TRUE)
	{
		pDraw = m_pFind1st;
	}
	else if((pDraw == NULL) && (bRbt == FALSE))
	{
			SendMessageCommand(MSG_ERROR,FLG_NONE);
		return;
	}
	CDC * pDC = m_pMainWnd->GetDC();
	if(m_iLBtnCount == 0)
	{
		m_pDArray->ClearAllFlag();
		m_pt1st = ptPick;
		m_iLBtnCount = 1;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_pFind1st = pDraw;
		m_pFind1st->SetFirst();
		m_pFind1st->SetSelected();
		m_pFind1st->plotEntityScreen(m_pView,pDC,COLOR_NORMAL);
		int z;
		m_pt1st = m_pFind1st->NearPoint(&ptPick,z);
		m_pt1st.plotEntityScreen(m_pView,pDC,COLOR_NORMAL);
	}
	else
	{
		m_pDraw2nd = pDraw;
		if(pDraw)
		{
			m_pDraw2nd->SetSecond();
			m_pDraw2nd->SetSelected();
			int z;
			pt = m_pDraw2nd->NearPoint(&ptPick,z);
			pt.plotEntityScreen(m_pView,pDC,COLOR_NORMAL);
		}
		else
			pt = m_pt1st;

		CDrawLinkProperty * pClGrp; 
		pClGrp = Chain(WIRE_OPEN,m_pFind1st,m_pt1st,m_pDraw2nd,pt);
		if(pClGrp)
		{
			pClGrp->SetOriginPoint(m_pt1st);
			pClGrp->GetHead()->plotEntityScreen(m_pView,pDC);
			ClConvert(pClGrp);
			delete pClGrp;
		}
		else
		{
			SendMessageCommand(MSG_ERROR,FLG_NONE);
			m_pFind1st->ClearSelect(TRUE);
			m_pFind1st->plotEntityScreen(m_pView,pDC,COLOR_NORMAL);
		}
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_pFind1st->ClearSelect(TRUE);
		m_pDraw2nd->ClearSelect(TRUE);
		m_pFind1st = NULL;
		m_pDraw2nd = NULL;
	}
	m_pMainWnd->ReleaseDC(pDC);
}

void CRemoveElement::ProcessInput(UINT nFlags,CDPoint pt,BOOL bKeyIn,BOOL Rbtn)
{
	switch(m_mode)
	{
		case MISC_DEL:
		{
			if(Rbtn)
			{
				DoDel();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
			}
			else
			{
				ProcessDel(nFlags,pt,bKeyIn);
			}
		}break;
	}
}

void CRemoveElement::SetInput(CString str)
{
	str.Trim();
	if(m_bSel)
	{
		if((str == 'w') || (str == 'W'))
		{
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
			m_bZoom = TRUE;
//			m_bRbutton_tool = 0;
		}
		else if(str.IsEmpty())
			DoDel();
	}
	else
	{
	}
}

void CRemoveElement::SaveNC(CString stfile)
{
	CStdioFile Outputfile;
	CFileException FileExc;
	UINT nOpenFlags;
	nOpenFlags = CFile::modeWrite | CFile::modeCreate;
	if(!Outputfile.Open(stfile, nOpenFlags, &FileExc))
	{
		FileExc.ReportError();
		return;
	}
	else
	{
/*
		CString stData;
		CWinApp *pApp = AfxGetApp();
		int feed = pApp->GetProfileInt(_T("GLUE_SET"),_T("FEEDRATE"),2500);
		stData.Format(_T("G90 F%d\n"),feed);
		Outputfile.WriteString(stData);
		CDrawLinkGroup * pGrp,* pCl;
		CDraw * pEle;
		pGrp = m_pDArray->m_pHead;
		CDPoint ptOld,pt;
		int gcode,size;
		while(pGrp)
		{
			size = pGrp->GetSizeCL();
			for(int k = 0; k < size; k++)
			{
				pCl = pGrp->GetAtCL(k);
				pEle = pCl->GetHead();
				if(pEle == NULL)
				{
					pGrp = pGrp->m_pNext;
					continue;
				}
				ptOld = pCl->GetOriginPoint();
				ptOld = pEle->NearPoint(ptOld,gcode);
				stData.Format(_T("G41 D01 G00 X%0.3f Y%0.3f\nM60\n"),
					ptOld.x - m_pView->Origin_X,ptOld.y - m_pView->Origin_Y);
				Outputfile.WriteString(stData);
				ptOld = pEle->GetFirstPoint();
				while(pEle)
				{
					switch(pEle->GetShapeType())
					{
						case ENT_LINE:
						{
							pt = pEle->FarPoint(ptOld,gcode);
							stData.Format(_T("G01 X%0.3f Y%0.3f%s\n"),pt.x - m_pView->Origin_X,
								pt.y - m_pView->Origin_Y,pEle->m_stMisc);
						}break;
						case ENT_ARC:
						{
							pt = pEle->FarPoint(ptOld,gcode);
							double ix = pEle->GetCenterPoint().x - ptOld.x;
							double iy = pEle->GetCenterPoint().y - ptOld.y;
							stData.Format(_T("G0%d X%0.3f Y%0.3f I%0.3f J%0.3f%s\n"),pEle->GetDir()+2,
								pt.x - m_pView->Origin_X,pt.y - m_pView->Origin_Y,
								ix,iy,pEle->m_stMisc);
						}break;
					}
					Outputfile.WriteString(stData);
					ptOld = pt;
					pEle = pEle->m_pNext;
				}
				stData.Format(_T("G40\n"));
				Outputfile.WriteString(stData);
			}
			pGrp = pGrp->m_pNext;
		}
*/
	}
	Outputfile.Close();
}


void CRemoveElement::SetType(int type)
{
	m_mode = type;
	m_pDArray->ClearAllFlag();
	switch(m_mode)
	{
		case WIRE_MACH_SET:
		{
			CWinApp *pApp = AfxGetApp();
			int feed = pApp->GetProfileInt(_T("GLUE_SET"),_T("FEEDRATE"),2500);
			CString str = pApp->GetProfileString(_T("GLUE_SET"),_T("LENGTH"),_T("3."));
			CGlueDlg dlg(feed,str);
//			CLayerDlg dlg(g_pDArray);
			if(dlg.DoModal() == IDOK)
			{
				pApp->WriteProfileInt(_T("GLUE_SET"),_T("FEEDRATE"),dlg.m_feed);
				str.Format(_T("%0.3f"),dlg.m_length);
				pApp->WriteProfileString(_T("GLUE_SET"),_T("LENGTH"),str);
			}
		}break;
		case WIRE_CLEARALL: ProcessClearAll();break;
		case WIRE_OPEN:
		case WIRE_CLOSE:
		{
			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(0));
		}break;
		case WIRE_SAVE:
		{
			CString str =_T("NC files(*.nc)|*.nc||");
			CString ext = _T(".nc");
			CString strfile;
			CFileDialog dlg(FALSE,ext,strfile,OFN_OVERWRITEPROMPT ,str, NULL);
			if (dlg.DoModal() == IDOK)
			{
				SaveNC(dlg.GetPathName());
			}
		}break;
	}
}

CDrawLinkProperty * CRemoveElement::Chain(int type,CDraw * pDraw1st,CDPoint pt1st,CDraw * pDraw2nd,CDPoint pt2nd)
{
	CDraw * pEle;
	ELEMENT ele1st,ele2nd;
	m_pDArray->ClearAllFlag();
	CDrawLinkProperty * pCl;
	pCl = NULL;
	if(type == WIRE_CLOSE)
	{
		CDPoint ptint;
		double lng;
		pDraw1st->IsPtOnLine(pt1st,ptint,lng);
		pDraw1st->Duplicate(ele1st);
		pCl = m_pDArray->ChainElement(COLOR_RED,ptint,ptint,ptint,ele1st,ele2nd,TRUE,&m_ArrSel);
	}
	else if(type == WIRE_OPEN)
	{
		if(pDraw1st == pDraw2nd)
		{
			int z;
			pCl = new CDrawLinkProperty();
			if(pDraw1st->GetShapeType() == ENT_CIRCLE)
			{
				pEle = new CArc(2,0,pDraw1st->GetCenterPoint(),pDraw1st->GetRadius(),0,PI);
//				pEle->SetDir(1);
//				pEle->SetCL();
				pCl->GetHead()->Add(pEle);
				m_pt1st = pEle->GetPoint();
				pEle = new CArc(2,0,pDraw1st->GetCenterPoint(),pDraw1st->GetRadius(),PI,0);
//				pEle->SetDir(1);
//				pEle->SetCL();
				pCl->GetHead()->Add(pEle);
			}
			else
			{
				pEle = pDraw1st->CreateEle();
				pEle->SetColor(2);
				pEle->NearPoint(&pt1st,z);
//				pEle->SetDir(z);
//				pEle->SetCL();
				pCl->GetHead()->Add(pEle);
			}
			return pCl;
		}
		pDraw1st->Duplicate(ele1st);
		if(pDraw2nd)
			pDraw2nd->Duplicate(ele2nd);
		else
			pDraw1st->Duplicate(ele2nd);

		pCl = m_pDArray->ChainElement(COLOR_RED,pt1st,pt1st,pt2nd,ele1st,ele2nd,TRUE,&m_ArrSel);
		if(pCl == NULL)
			return NULL;
	}
	pEle = pCl->GetHead()->GetHead();
	while(pEle)
	{
//		pEle->SetCL();
		pEle = pEle->m_pNext;
	}
	return pCl;
}
// 12/12/24 dll에서 다이어로그 부르기
//AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	CLayerDlg dlg;
//	if(dlg.DoModal() == IDOK)
//	{
//	}


//////////////////////////////////////////////////////////////////
////////   작업 영역을 설정한다
//////////////////////////////////////////////////////////////////
CSetWorkArea::CSetWorkArea(void)
{
	InitSet();
}

CSetWorkArea::CSetWorkArea(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CRemoveElement"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();

	m_pDArray->ClearAllFlag();
	SetCreateMessage(0,IDS_MESSAGE_21);
	SetCreateMessage(1,IDS_MESSAGE_22);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CSetWorkArea::~CSetWorkArea(void)
{
		if(m_iLBtnCount == 1)
			DrawScaleRect(0,m_ptPreviouPoint,m_ptCurrentCursor,TRUE); //ZOOM_RECT//
/*	int size = m_arr.GetSize();
	if(size)
	{
		CDraw * pDraw;
		CDC * pDC = m_pMainWnd->GetDC();
		for(int i = 0 ; i < size; i++)
		{
			pDraw = (CDraw*)m_arr.GetAt(i);
			pDraw->ClearSelect();
			pDraw->plotEntityScreen(m_pView,pDC,COLOR_NORMAL);
		}
		m_pMainWnd->ReleaseDC(pDC);
		m_arr.RemoveAll();
	}
*/
	//LogWrite(_T("CRemoveElement"),_T("End"));
}


void CSetWorkArea::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
//	ProcessInput(nFlags,pt,FALSE);
	return;
}

void CSetWorkArea::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_bZoom)
	{
		m_bZoom = false;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		if(m_ZoomCnt == 1)
			DrawScaleRect(nFlags,m_ptPreviouPoint,point,TRUE); //ZOOM_RECT//
	}
	else
	{
		if(m_mode == MISC_DEL)
		{
//			ProcessInput(nFlags,point,FALSE,TRUE);
		}
		else if(m_pFind1st)
		{
			m_bSel = FALSE;
			m_iLBtnCount = 3;
//			ProcessInput(nFlags,point,FALSE,TRUE);
		}
		else
				SendMessageCommand(MSG_ERROR,FLG_NONE);
	}
	return;
}

void CSetWorkArea::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_bZoom && (m_ZoomCnt == 1))
	{
		DrawScaleRect(nFlags,m_ptPreviouPoint,point);
	}
}

void CSetWorkArea::ProcessInput(UINT nFlags,CDPoint pt,BOOL bKeyIn)
{
/*
	switch(m_mode)
	{
		case EDIT_EXPLODE:
		{
			if(Rbtn)
			{
				DoExplode();
			}
			else
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ProcessDel(nFlags,pt,bKeyIn);
			}
		}break;
		case MISC_DEL:
		{
			if(Rbtn)
			{
				DoDel();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
			}
			else
			{
				ProcessDel(nFlags,pt,bKeyIn);
			}
		}break;
		case WIRE_OPEN: ProcessOpen(nFlags,pt,bKeyIn,Rbtn);break;
		case WIRE_CLOSE:
		{
		}break;
		case WIRE_REMOVEAT:
			ProcessDel_CL(nFlags,pt,bKeyIn);break;
	}
*/
}

void CSetWorkArea::SetInput(CString str)
{
	str.Trim();
	if(m_bSel)
	{
		if((str == 'w') || (str == 'W') || str.IsEmpty())
		{
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
			m_bZoom = TRUE;
		}
	}
	else
	{
	}
}

