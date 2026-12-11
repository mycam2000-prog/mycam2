#include "StdAfx.h"
#include "CreateKMD_Draw.h"

#include "../mydraw/circle.h"

#include "kmt_dlg.h"
#include "..\mycl/CreateWireOpencut.h"
#include "..\mycl/PostProcessor.h"
#include "CreateArc.h"

CCreateKMD_Draw::CCreateKMD_Draw(void)
{
}


CCreateKMD_Draw::CCreateKMD_Draw(HDC hdc,HGLRC hglrc,CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	CString str = _T("**CCreateKMD_Draw Start");
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	SetContext(hdc,hglrc);
	LoadDlg();
}

CCreateKMD_Draw::~CCreateKMD_Draw(void)
{
	CString str = _T("**CCreateKMD_Draw End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateKMD_Draw::LoadDlg(void)
{
//	m_pGear= new CSuperGear(m_pView->color,m_pView->layer,m_pView->linetype,m_pView->linewidth);
	CPolyLine * pLine = NULL;
	double data[40] = {0};
	CKMT_Dlg dlg(data);
	CDPoint pts,pte;
	if(dlg.DoModal() == IDOK)
	{
		m_wd = data[ARR_0_S];
		m_ht = data[ARR_0_S+1];
		m_ht_org = m_ht - dlg.m_Org;
		m_cnt_0 = 1;
		m_cnt_1 = 3;
		CDPoint pt3,pt1;
		switch(dlg.m_nNoTab)
		{
			case TAB_MODE_0 : 
			{
					MakeBody((int)data[ARR_0],data);
					MakePress((int)data[ARR_2],data,pt3);
/*
					pts = pt3;
					pts = pts.Move(1,-1);
					pt1 = pt3;
					pt1.x = 0 - pt1.x;
					pte = pt1;
					pte = pte.Move(-1,-1);
					int size = m_pDArray->GetAtCL(m_pView->layer)->GetSize();
					if(size == 0)
					{
						CCreateWireOpenCut * pCL;
						pCL = new CCreateWireOpenCut(CUT_OPEN);
						pCL->MakeWireInfor(m_cnt_1,0,0,pts,pte,pt3,pt1,m_p3rd_s,m_p3rd_e);
						m_pGrp = m_pDArray->GetAtCL(m_pView->layer)->GetAt(0);
						if(m_pGrp)
							m_pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
						delete pCL;
					}
					else
						m_pGrp = NULL;
*/
					MakeGuide((int)data[ARR_1],(int)data[ARR_2],data);
			}break;
			case TAB_MODE_1:
			{
				MakeBody((int)data[ARR_0],data);
				MakePressSpecial((int)data[ARR_2],data,pt3);
/*
				pts = pt3;
				pts = pts.Move(1,-1);
				pt1 = pt3;
				pt1.x = 0 - pt1.x;
				pte = pt1;
				pte = pte.Move(-1,-1);
				int size = m_pDArray->GetAtCL(m_pView->layer)->GetSize();
				if(size == 0)
				{
					CCreateWireClose * pCL;
					pCL = new CCreateWireClose(m_pMainWnd,m_pDArray,CUT_OPEN);
					pCL->MakeWireInfor(m_cnt_1,0,0,pts,pte,pt3,pt1,m_p3rd_s,m_p3rd_e);
					m_pGrp = m_pDArray->GetAtCL(m_pView->layer)->GetAt(0);
					if(m_pGrp)
						m_pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
					delete pCL;
				}
				else
					m_pGrp = NULL;
*/
				MakeGuide((int)data[ARR_1],(int)data[ARR_2],data);
			}break;
			case TAB_MODE_2:
			{
				if((int)data[ARR_2] != 7)
					MakeBody((int)data[ARR_0],data);

				MakePressSpecial_2((int)data[ARR_2],data,pt3);
				switch((int)data[ARR_2])
				{
					case 1:
					case 2:
					{
						pts = pt3;
						pts = pts.Move(1,-1);
						pt1 = pt3;
						pt1.x = 0 - pt1.x;
						pte = pt1;
						pte = pte.Move(-1,-1);

						int size = m_pDArray->GetAtCL(m_pView->layer)->GetSize();
						if(size == 0)
						{
							CCreateWireClose * pCL;
							pCL = new CCreateWireClose(m_pMainWnd,m_pDArray,CUT_OPEN);
							pCL->MakeWireInfor(m_cnt_1,0,0,pts,pte,pt3,pt1,m_p3rd_s,m_p3rd_e);
							m_pGrp = m_pDArray->GetAtCL(m_pView->layer)->GetAt(0);
							if(m_pGrp)
								m_pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
							delete pCL;
						}
						else
							m_pGrp = NULL;

						MakeGuide((int)data[ARR_1],(int)data[ARR_2],data);
					}break;
					case TAB_MODE_2_7:
					{
						pts = pt3;
						pts = pts.Move(1,1);
						pt1 = pt3;
						pt1.x = 0 - pt1.x;
						pte = pt1;
						pte = pte.Move(-1,1);

						int size = m_pDArray->GetAtCL(m_pView->layer)->GetSize();
						if(size == 0)
						{
							CCreateWireClose * pCL;
							pCL = new CCreateWireClose(m_pMainWnd,m_pDArray,CUT_OPEN);
							pCL->MakeWireInfor(m_cnt_1,0,0,pts,pte,pt3,pt1,m_p3rd_s,m_p3rd_e);
							m_pGrp = m_pDArray->GetAtCL(m_pView->layer)->GetAt(0);
							if(m_pGrp)
								m_pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
							delete pCL;
						}
						else
							m_pGrp = NULL;

						double ht,wd_bottom;
						ht = data[ARR_2_1+4];
						wd_bottom = data[ARR_2_1+7]/2;
						m_ht_org = data[ARR_2_1+8];
						CLine * pLine;

						m_pDArray->GetAt(m_pView->layer)->GetHeadCL()->MoveLinkHomeStartPoint(CDPoint(0,m_ht_org));
						m_pDArray->GetAt(m_pView->layer)->GetHeadCL()->SetRect();

						if(m_pGrp != NULL)
						{ //원점애서 수평 급속 이송을 추가한다
							CClLinkList * pList;
							CCl_Ele * pEle;
							pEle = new CCl_Ele(CDPoint(0,m_ht_org),CDPoint(wd_bottom+1,m_ht_org));
							pEle->SetMoveCode(MOVE_LINE_RAPID);
							pEle->GetElement()->SetLineType(LINETYPE_HIDDEN);

							pList = m_pDArray->GetAt(m_pView->layer)->GetHeadCL();
							pList->AddRapid(0,pEle);
							pEle = NULL;

							ChangeRapidPosition(TRUE,0);
						}

						pLine = NULL;
						pLine = new CLine(CDPoint(-wd_bottom,0),CDPoint(-wd_bottom,ht));
						pLine->SetRect();
						m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);

						pLine = NULL;
						pLine = new CLine(CDPoint(wd_bottom,ht),CDPoint(wd_bottom,0));
						pLine->SetRect();
						m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);

						pLine = NULL;
						pLine = new CLine(CDPoint(wd_bottom,0),CDPoint(-wd_bottom,0));
						pLine->SetRect();
						m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
					}break;
				}
			}break;
		}



#ifndef _DEBUG
		CClLinkList * pList;
		pList = m_pDArray->GetAtCL(m_pView->layer);
		pList->SetLinkHomeStartPoint(0,m_ht_org,0);
		m_pView->Origin_Y = m_ht_org;
		m_pDArray->GetAt(m_pView->layer)->SetOriginPoint(0,m_ht_org,0);
		CPostProcessor post(WIRE_SAVE);
		post.WriteKMT(0,dlg.m_sFolder_f+_T("\\")+dlg.m_szFilename);
		CWireSetInfor * pInforOrg = new CWireSetInfor();
		g_GetWireCondition()->Copy_Condition(pInforOrg);
		pInforOrg->SetCuttingNo(5);
		pInforOrg->SetMatrialNo(0);
		pInforOrg->SetThickNo(0);
		if(m_pGrp != NULL)
		{
			m_pGrp->GetCondition()->RemoveWire_Condition();
			m_pGrp->GetCondition()->SetData(pInforOrg);
			m_pGrp->Remove_CallList();
			m_pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGrp->GetColor());
			if(m_pGrp->CreateAll_Condition() == FALSE)
			{
				CDPoint pt;
				pt = m_pGrp->GetLastErrorPoint();
				g_SendMessageGL_VIEW(EMT_ZOOM_WINDOW_CEN,&pt);
			}
			if((dlg.m_nNoTab == TAB_MODE_2) && ((int)data[ARR_2] == TAB_MODE_2_7))
			{
				ChangeRapidPosition(FALSE,0);
			}
			delete pInforOrg;
			post.WriteKMT(1,dlg.m_sFolder_m+_T("\\")+dlg.m_szFilename);
		}
#endif
		g_SendMessageGL_VIEW(EMT_ZOOM_EXT,NULL);
	}
}

BOOL CCreateKMD_Draw::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL)
		LoadDlg();
	return TRUE;
}

void CCreateKMD_Draw::ChangeRapidPosition(BOOL bAdd,int NoChg)
{
	CDPoint ptStart;
	CCl_Ele * pEle;
	int noCut,rt,cnt;
	noCut = cnt= m_pGrp->GetCondition()->GetCutNoGrid();
	for(int i=cnt; i >= 0; i--)
	{
		rt  = m_pGrp->GetCondition()->IsSkipCut(i-1);
		if(rt == FALSE)
		{
			noCut = i;
			break;
		}
	}
	ptStart = m_pGrp->GetAtIndi(noCut-1,-1)->GetXYPoint();
	if(bAdd == TRUE)
	{
		pEle = new CCl_Ele(ptStart,CDPoint(ptStart.x,m_ht_org));
		pEle->SetMoveCode(MOVE_LINE_RAPID);
		pEle->GetElement()->SetLineType(LINETYPE_HIDDEN);
		m_pGrp->AddRapid(0,pEle);
	}
	else
	{
		pEle = (CCl_Ele*)m_pGrp->m_pArrRapidPoint->GetAt(NoChg);
		pEle->SetXYPoint(ptStart,FALSE);
		pEle->SetXYPoint(CDPoint(ptStart.x,m_ht_org));
	}

}
void CCreateKMD_Draw::MakeBody(int mode,double * pData)
{
	CDraw * pLine;
	CDPoint pt1,pt2,pt3,pt4;
	pt1 = CDPoint(pData[ARR_0_S]/2,0);
	pt2 = CDPoint(-pData[ARR_0_S]/2,0);
	pt3 = CDPoint(-pData[ARR_0_S]/2,pData[ARR_0_S+1]);
	pt4 = CDPoint(pData[ARR_0_S]/2,pData[ARR_0_S+1]);
	if(mode == 2)
	{
		pt3.y -= pData[ARR_0_S+3];
		pt4.y -= pData[ARR_0_S+3];
	}
	pLine = new CLine(m_pView->color,m_pView->layer,pt1,pt2);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
	pLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine->GetColorRGB());

	pLine = new CLine(m_pView->color,m_pView->layer,pt2,pt3);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
	pLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine->GetColorRGB());

	pLine = new CLine(m_pView->color,m_pView->layer,pt3,pt4);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
	pLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine->GetColorRGB());

	pLine = new CLine(m_pView->color,m_pView->layer,pt4,pt1);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
	pLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine->GetColorRGB());
	if(mode == 2)
	{
		pt1 = CDPoint(pData[ARR_0_S+2]/2,pData[ARR_0_S+1]-pData[ARR_0_S+3]);
		pt2 = CDPoint(-pData[ARR_0_S+2]/2,pData[ARR_0_S+1]-pData[ARR_0_S+3]);
		pt3 = CDPoint(-pData[ARR_0_S+2]/2,pData[ARR_0_S+1]);
		pt4 = CDPoint(pData[ARR_0_S+2]/2,pData[ARR_0_S+1]);
		pLine = new CLine(m_pView->color,m_pView->layer,pt2,pt3);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
		pLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine->GetColorRGB());

		pLine = new CLine(m_pView->color,m_pView->layer,pt3,pt4);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
		pLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine->GetColorRGB());

		pLine = new CLine(m_pView->color,m_pView->layer,pt4,pt1);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
		pLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine->GetColorRGB());
	}
}

void CCreateKMD_Draw::MakeGuide(int mode,int presstype,double * pData)
{
	CDPoint pt1,pt2,pt3,pt4;
	double ht,wd,rad,ang;
 	switch(mode)
	{
		case 2:
		{
			CDPoint ptCen;
			CDraw *pOffLine;
			ELEMENT ele;
			ht = pData[ARR_1_HT];
			rad = pData[ARR_1_ANG];
			wd = pData[ARR_1_WD];

			pt1 = CDPoint(-m_wd/2,ht);
			pt3 = CDPoint(-wd/2,0);
			pt4 = CDPoint(-wd/2,100);
			m_p1st_s = new CLine(m_pView->color,m_pView->layer,pt3,pt4);
			pOffLine = m_p1st_s->Offset(pt1,rad);
			CCircle cir(pt1,rad);
			int rt = pOffLine->Intersection(&cir,pt2,pt2,ele);
			if(ele.Strp.y < ele.Endp.y)
			{
				ptCen = ele.Strp;
			}
			else
			{
				ptCen = ele.Endp;
			}
			double sa,ea;
			double lng;
			ea = ptCen.Angle(pt1);
			rt = m_p1st_s->IsPtOnLine(ptCen,pt2,lng);
			sa = ptCen.Angle(pt2);
			m_p1st_s->SetPoint(pt2,FALSE);
			m_p1st_ms = m_p1st_s->CreateEle();
			m_p1st_s->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p1st_s->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_s);

			m_p1st_e = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptCen,rad,sa,ea);
			m_p1st_me = m_p1st_e->CreateEle();
			m_p1st_e->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p1st_e->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_e);

			m_p1st_ms->Mirror(CDPoint(0,0),CDPoint(0,10));
			m_p1st_ms->SetRect();
			m_p1st_ms->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p1st_ms->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_ms);
			m_p1st_me->Mirror(CDPoint(0,0),CDPoint(0,10));
			m_p1st_me->SetRect();
			m_p1st_me->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p1st_me->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_me);
			delete pOffLine;
		}break;
		case 3:
		{
			double radfil;
			ht = pData[ARR_1_HT];
			ang = pData[ARR_1_ANG];
			wd = pData[ARR_1_WD];
			radfil = pData[ARR_1_FIL];
			pt1 = CDPoint(-m_wd/2,ht);

			CDraw * pFil,* pFilm;
			pt2 = pt1.Rotate(g_d2r(ang)+(PI/2),50);
			pt3 = CDPoint(-((m_wd/2)-wd),0);
			pt4 = CDPoint(-((m_wd/2)-wd),100);
			m_p1st_e = new CLine(m_pView->color,m_pView->layer,pt1,pt2);
			m_p1st_s = new CLine(m_pView->color,m_pView->layer,pt4,pt3);
			int no;
			double lng;
			CDPoint ptInt;
			ptInt = m_p1st_e->Intersect(m_p1st_s,pt1,no,lng);
			m_p1st_e->SetPoint(ptInt,FALSE);
			m_p1st_s->SetPoint(ptInt);
			m_p1st_e->SetRect();
			m_p1st_s->SetRect();
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_e);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_s);
			if(radfil != 0)
			{
				DrawFillet(DIR_CCW,m_p1st_e,m_p1st_s,-radfil,&pFil);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pFil);
				pFilm = pFil->CreateEle();
				pFilm->Mirror(CDPoint(0,0),CDPoint(0,10));
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pFilm);
			}
			m_p1st_me = m_p1st_e->CreateEle();
			m_p1st_ms = m_p1st_s->CreateEle();
			m_p1st_me->Mirror(CDPoint(0,0),CDPoint(0,10));
			m_p1st_me->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p1st_me->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_me);
			m_p1st_ms->Mirror(CDPoint(0,0),CDPoint(0,10));
			m_p1st_ms->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p1st_ms->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_ms);
		}break;
		case 4:
		{
			ht = pData[ARR_1_HT];
			ang = g_d2r(pData[ARR_1_ANG]);
			pt1 = CDPoint(-m_wd/2,ht);
			pt2 = pt1.Rotate(ang+(PI/2),50);
			pt3 = CDPoint(-m_wd/2,0);
			pt4 = CDPoint(m_wd/2,0);
			m_p1st_e = new CLine(m_pView->color,m_pView->layer,pt1,pt2);
			m_p1st_s = NULL;
			int no;
			double lng;
			CLine line(m_pView->color,m_pView->layer,pt3,pt4);
			pt3 = m_p1st_e->Intersect(&line,pt1,no,lng);
			m_p1st_e->SetPoint(pt3,FALSE);
			m_p1st_e->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p1st_e->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_e);
			m_p1st_me = m_p1st_e->CreateEle();
			m_p1st_ms = NULL;
			m_p1st_me->Mirror(CDPoint(0,0),CDPoint(0,10));
			m_p1st_me->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p1st_me->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p1st_me);
		}break;
	}
	CDPoint pts,pte;
	pts = pt1;
	pts = pts.Move(-1,0);
	pte = pt3;
	pte = pt3.Move(-1,-1);
	int size = m_pDArray->GetAtCL(m_pView->layer)->GetSize();
	if((size == 1) && (mode != 1))
	{
		CCreateWireClose * pCL;
		pCL = new CCreateWireClose(m_pMainWnd,m_pDArray,CUT_OPEN);
		pCL->MakeWireInfor(m_cnt_0,0,0,pts,pte,pt1,pt3,m_p1st_e,m_p1st_s);
		CCl_Group * pGrp;
		size = m_pDArray->GetAtCL(m_pView->layer)->GetSize();
		pGrp = m_pDArray->GetAtCL(m_pView->layer)->GetAt(size-1);
		pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
		pGrp = m_pDArray->GetAtCL(m_pView->layer)->GetAt(size-2);
		CDPoint ptOld_s = pGrp->GetStartPoint_Indi(0);
		CCl_Ele * pEle = new CCl_Ele(ptOld_s,CDPoint(pts.x,ptOld_s.y));
		pEle->SetMoveCode(MOVE_LINE_RAPID);
		pEle->GetElement()->SetLineType(LINETYPE_HIDDEN);
		pGrp->AddRapid(0,pEle);
		pEle = NULL;
		pEle = new CCl_Ele(CDPoint(pts.x,ptOld_s.y),pts);
		pEle->SetMoveCode(MOVE_LINE_RAPID);
		pEle->GetElement()->SetLineType(LINETYPE_HIDDEN);
		pGrp->AddRapid(1,pEle);
		pEle = NULL;
		delete pCL;
//		if(presstype != 4)
		{
			pt1.x = 0 - pt1.x; 
			pt3.x = 0 - pt3.x; 
			pts.x = 0 - pts.x; 
			pte.x = 0 - pte.x; 
			pCL = new CCreateWireClose(m_pMainWnd,m_pDArray,CUT_OPEN);
			pCL->MakeWireInfor(m_cnt_0,0,0,pts,pte,pt1,pt3,m_p1st_me,m_p1st_ms);
			pGrp = m_pDArray->GetAtCL(m_pView->layer)->GetAt(size);
			if(pGrp)
			{
				pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
				pGrp = m_pDArray->GetAtCL(m_pView->layer)->GetAt(size-1);
				ptOld_s = pGrp->GetEndPoint_Indi(0);
				pEle = new CCl_Ele(ptOld_s,CDPoint(pts.x,ptOld_s.y));
				pEle->SetMoveCode(MOVE_LINE_RAPID);
				pEle->GetElement()->SetLineType(LINETYPE_HIDDEN);
				pGrp->AddRapid(0,pEle);
				pEle = NULL;
				pEle = new CCl_Ele(CDPoint(pts.x,ptOld_s.y),pts);
				pEle->SetMoveCode(MOVE_LINE_RAPID);
				pEle->GetElement()->SetLineType(LINETYPE_HIDDEN);
				pGrp->AddRapid(1,pEle);
				pEle = NULL;
			}
			delete pCL;
		}
	}
}

void CCreateKMD_Draw::MakePressSpecial_2(int mode,double * pData,CDPoint & pts)
{
	CDPoint ptCen,pt1,ptCen1,ptint;
	CDraw * pDraw1st,* pDraw2nd;
	switch(mode)
	{
		case 1:
		{
			double wd,ht,tplng,rad_guid,tpang,rad_fil,rad,ht_org;
			int no;
			rad_fil = pData[ARR_2_1+2];
			wd =  pData[ARR_2_1]/2;
			rad = pData[ARR_2_1+1];
			ht_org = pData[ARR_2_HEIGHT];
			ht = pData[ARR_0+2] - pData[ARR_2_1+2];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = ht_org - pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);

			double lng_t;
			ptCen = CDPoint(0,ht_org-rad);
			CCircle cir(ptCen,rad);
			CLine line(CDPoint(wd,ht_org),CDPoint(wd,0));
			ptint = line.Intersect(&cir,CDPoint(wd,ht_org),no,lng_t);
			CDraw * pArc;
			pArc = new CArc(COLOR_WHITE,1,ptCen,rad,ptint,CDPoint(-ptint.x,ptint.y));
			pArc->SetRect();
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);

			ptint = DrawAngle(ptint,tpang-(PI/2),tplng,&pDraw1st,&pDraw2nd);
			pts = DrawTanArc(ptint,tpang,rad_guid,0,&m_p3rd_e,&m_p3rd_s);
			if(rad_fil > 0)
			{
				CDraw * pFil;
				pDraw1st->SwapData();
				DrawFillet(DIR_CW,pDraw1st,pArc,rad_fil,&pFil);
				DrawFillet(DIR_CW,pArc,pDraw2nd,rad_fil,&pFil);
			}
		
			pts.x = 0 - pts.x;
		}break;
		case 2:
		{
			double ht,rad_guid,tplng,tpang,rad,wd,ht_1;
			ht = pData[ARR_2_HEIGHT];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);
			rad = pData[ARR_2_1];
			CDraw *pLine,*pLine1,*pArc;
			ht_1 = pData[ARR_0+2] - pData[ARR_2_1+1];
			wd = pData[ARR_2_1+2];
			ptCen = CDPoint(0,ht-rad);
			pArc = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptCen,rad,0,PI/2);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);

			pts = PressTanLine(ptCen,tpang-(PI/2),ht-tplng,pArc,pArc,&pLine,&pLine1);
			pts = DrawTanArc(pts,tpang,rad_guid,ht_1,&m_p3rd_e,&m_p3rd_s);

			pts = DrawUpBreak(TRUE,pts,-wd/2,wd/2,ht_1,&m_p3rd_e,&m_p3rd_s);

			pts = m_p3rd_s->GetPoint();
		}break;
		case 7:
		{
			double wd,rad,rad_fil,ang,ht_top,ht_2nd,ht_bottom,wd_bottom,org;
			wd =  pData[ARR_2_1]/2;
			rad = pData[ARR_2_1+1];
			ang = (g_d2r(pData[ARR_2_1+2])/2) - (PI/2);
			rad_fil = pData[ARR_2_1+3];
			ht_bottom = pData[ARR_2_1+4];
			ht_top = pData[ARR_2_1+5];
			ht_2nd = pData[ARR_2_1+6];
			wd_bottom = pData[ARR_2_1+7]/2;
			org = pData[ARR_2_1+8];
			CDPoint ptPick = CDPoint(wd,ht_top);
			CCircle cir(CDPoint(0,ht_2nd+rad),rad);
			CLine line(ptPick,CDPoint(-wd,ht_top));
			double lng;
			int no;
			CArc * pArc;

			if((fabs(rad) > ZERO) && (ht_2nd > ZERO))
			{
				pt1 = line.Intersect(&cir,ptPick,no,lng);
				pArc = new CArc(COLOR_WHITE,1,CDPoint(0,ht_2nd+rad),rad,CDPoint(-pt1.x,pt1.y),pt1);
				pArc->SetRect();
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);

				pDraw1st = new CLine(pt1,ptPick);
				pDraw1st->SetRect();
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st);
				pDraw2nd = pDraw1st->CreateEle();
				pDraw2nd->Mirror(CDPoint(0,0),CDPoint(0,10));
				pDraw2nd->SetRect();
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw2nd);
			}
			else
			{
				pt1 = ptPick;
				pt1.x = 0 - pt1.x;
				pDraw1st = new CLine(pt1,ptPick);
				pDraw1st->SetRect();
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st);
			}

			m_p3rd_s = new CLine(CDPoint(0,ht_bottom),CDPoint(wd_bottom,ht_bottom));
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p3rd_s);
			m_p3rd_e = m_p3rd_s->CreateEle();
			m_p3rd_e->Mirror(CDPoint(0,0),CDPoint(0,10));
			m_p3rd_e->SetRect();
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p3rd_e);

			CDraw * pLine_l,* pLine_r,*pA1;
			pt1 = CDPoint(wd,ht_top);
			ptint = DrawAngle(pt1,ang,ht_bottom,&pLine_r,&pLine_l,FALSE);

			DrawFillet(DIR_CW,pLine_r,m_p3rd_s,rad_fil,&pA1);
			DrawFillet(DIR_CCW,pLine_l,m_p3rd_e,-rad_fil,&pA1);
			pts = CDPoint(wd_bottom,ht_bottom);


		}break;
	}
}
void CCreateKMD_Draw::MakePressSpecial(int mode,double * pData,CDPoint & pts)
{
	CDPoint ptCen,pt1,ptCen1;
	CDraw * pDraw1st,* pDraw2nd;
	switch(mode)
	{
		case 1:
		{
			CDraw * pArc_r,* pArc_l;
			double wd,ht,tplng,rad_guid,tpang,wd_bottom,rad,ht_org;
			wd_bottom = pData[ARR_2_1+3];
			wd =  pData[ARR_2_1];
			rad = pData[ARR_2_1+1];
			ht_org = pData[ARR_2_HEIGHT];
			ht = pData[ARR_0+2] - pData[ARR_2_1+2];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);

			ptCen = CDPoint((wd/2)-rad,(ht_org-rad));

			DrawBrest(ptCen,rad,ht-tplng,&pArc_r,&pArc_l);
			pts = PressTanLine(ptCen,tpang-(PI/2),ht_org-tplng,pArc_r,pArc_l,&pDraw1st,&pDraw2nd); // 기본BC를 그린다.

			pts = DrawTanArc(pts,tpang,rad_guid,ht,&m_p3rd_s,&m_p3rd_e);
			DrawEscapeArc(rad,wd,pArc_r,pArc_l,pDraw1st,m_p3rd_s);

			if(mode == 1)
				pts = DrawUpBreak(TRUE,pts,-wd_bottom/2,wd_bottom/2,ht,&m_p3rd_e,&m_p3rd_s);
			else
				pts = DrawUpBreak(FALSE,pts,-wd_bottom/2,wd_bottom,ht,&m_p3rd_e,&m_p3rd_s);
		}break;
		case 2:
		{
			CDraw * pArc_r,* pArc_l;
			double ht,rad_guid,tplng,tpang,rad,wd;
			ht = pData[ARR_2_HEIGHT];
//			ht_org = pData[ARR_2_HEIGHT];

			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);
			wd =  pData[ARR_2_1]/2;
			rad = pData[ARR_2_1+1];
			ptCen = CDPoint((wd)-rad,(ht-rad));
			DrawBrest(ptCen,rad,ht-tplng,&pArc_r,&pArc_l);
			pts = PressTanLine(ptCen,tpang-(PI/2),ht-tplng,pArc_r,pArc_l,&pDraw1st,&pDraw2nd); // 기본BC를 그린다.

			m_p3rd_s = m_p3rd_e = NULL;
			if(pData[ARR_2_1+2] != 0)
			{
				double ht_2,ang1,ang2;
				ht_2 =  ht - pData[ARR_2_1+2];
				ang1 = g_d2r(pData[ARR_2_1+3]);
				ang2 = g_d2r(pData[ARR_2_1+4]);
				pts = DrawAngle(pts,ang1-(PI/2),ht_2,&m_p3rd_s,&m_p3rd_e);
				pts = DrawAngle(pts,ang2-(PI/2),0,&m_p3rd_e,&m_p3rd_s);
			}
			else
			{
				CDraw * pA1,* pA2;
				double ang = g_d2r(pData[ARR_2_1+4]);
				double radfillet = pData[ARR_2_1+3];
				pts = DrawAngle(pts,ang-(PI/2),0,&m_p3rd_e,&m_p3rd_s);
				DrawFillet(DIR_CW,pDraw1st,m_p3rd_e,radfillet,&pA1);
				DrawFillet(DIR_CCW,pDraw2nd,m_p3rd_s,-radfillet,&pA2);
			}
			pts = m_p3rd_s->GetPoint(FALSE);
			DrawEscapeArc(rad,wd,pArc_r,pArc_l,pDraw1st,m_p3rd_e);
		}break;
		case 3:
		{
			double ht_1,ht_2,ang0,ang1,ang2,ht_org,wd,rad;
			CDPoint pt1,pt2,ptint;
			ht_org = pData[ARR_2_HEIGHT];
			ht_1 = ht_org - pData[ARR_2_TAP_LNG];
			wd = pData[ARR_2_1]/2;
			rad = pData[ARR_2_1+1];
			ang0 = g_d2r(pData[ARR_2_TAP_ANG]);
			ang1 = g_d2r(pData[ARR_2_1+2]);
			ang2 = g_d2r(pData[ARR_2_1+3]);

			CDraw * pBase,* pLine,* pL1,* pArc_r,* pArc_l;
			pt1 = CDPoint(-wd+rad,ht_org);
			pt2 = CDPoint(wd-rad,ht_org);
			pBase = new CLine(m_pView->color,m_pView->layer,pt1,pt2);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pBase);

			ptCen = CDPoint(wd-rad,ht_org-rad);
			DrawBrest(ptCen,rad,ht_org-ht_1,&pArc_r,&pArc_l);
			((CArc*)pArc_r)->SetAngleEnd(PI/2);
			((CArc*)pArc_l)->SetAngleStart(PI/2);
			ptint = PressTanLine(ptCen,ang0-(PI/2),ht_1,pArc_r,pArc_l,&pDraw1st,&pDraw2nd); // 기본BC를 그린다.
			if(pData[ARR_2_1+4] == 0)
			{
				ht_2 = 0;
				ptint = DrawAngle(ptint,ang2-(PI/2),0,&m_p3rd_e,&m_p3rd_s);
				double rad_fil = pData[ARR_2_1+2];
				DrawFillet(DIR_CW,pDraw1st,m_p3rd_e,rad_fil,&pArc_r);
				DrawFillet(DIR_CCW,pDraw2nd,m_p3rd_s,-rad_fil,&pArc_l);
			}
			else
			{
				ht_2 = ht_org - pData[ARR_2_1+4];
				ptint = DrawAngle(ptint,ang1-(PI/2),ht_2,&pLine,&pL1);
				ptint = DrawAngle(ptint,ang2-(PI/2),0,&m_p3rd_e,&m_p3rd_s);
			}

			pts = m_p3rd_s->GetPoint(FALSE);
		}break;
		case 4:
		{
			CDraw * pArc_r,*pArc_l,* pLine,* pLine1;
			double ht,rad_guid,tplng,tpang,rad,wd,ang;
			ht = pData[ARR_2_HEIGHT];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);
			wd =  pData[ARR_2_1];
			rad = pData[ARR_2_1+1];
			ang = g_d2r(pData[ARR_2_1+2]);

			ptCen = CDPoint((wd/2)-rad,(ht-rad));
			DrawBrest(ptCen,rad,ht-tplng,&pArc_r,&pArc_l);
			((CArc*)pArc_r)->SetAngleEnd(PI/2);
			((CArc*)pArc_l)->SetAngleStart(PI/2);
			pts = pArc_r->GetPoint(FALSE);
			DrawAngleWidth(pts,(PI/2)-ang,0,&pLine,&pLine1,FALSE);
			DrawEscapeLine(0,0.3,pLine,pLine1,NULL,NULL);
			pts = PressTanLine(ptCen,tpang-(PI/2),ht-tplng,pArc_r,pArc_l,&pLine,&m_p3rd_e);
			pts = DrawTanArc(pts,tpang,rad_guid,0,&m_p3rd_e,&m_p3rd_s);
			pts = m_p3rd_s->GetPoint();
//			PressBaseWing(rad_guid,tpang,0,ptCen1,pt3,pt1,&m_p3rd_e,&m_p3rd_s);
		}break;
		case 5:
		{
			CDPoint ptint,ptJoin;
			double ht_org,rad_guid,tplng,tpang,wd,wd_up,ht_up,ang_up,ang_mid;
			ht_org = pData[ARR_2_HEIGHT];
			tplng = ht_org - pData[ARR_2_TAP_LNG];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);
			wd = pData[ARR_2_1]/2;
			wd_up = pData[ARR_2_1+1]/2;
			ht_up = ht_org - pData[ARR_2_1+2];
			ang_up = g_d2r(pData[ARR_2_1+3]);
			ang_mid = g_d2r(pData[ARR_2_1+4]);
			pt1 = CDPoint(0,ht_org);
			ptint = DrawAngleWidth(pt1,ang_up-(PI/2),wd_up,&pDraw1st,&pDraw2nd,FALSE);

			pt1 = CDPoint(wd,ht_up);
			ptJoin = DrawAngleWidth(pt1,ang_mid-(PI/2),wd_up,&pDraw1st,&pDraw2nd,FALSE);
			CDraw * pJoin,*pM;
			pJoin = new CLine(m_pView->color,m_pView->layer,ptint,ptJoin);
			pM = pJoin->CreateEle();
			pM->Mirror(CDPoint(0,-10),CDPoint(0,10));
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pJoin);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pM);

			ptint = DrawAngle(pt1,tpang-(PI/2),tplng,&pDraw1st,&pDraw2nd);
			ptint = DrawTanArc(ptint,tpang,rad_guid,0,&m_p3rd_e,&m_p3rd_s);
			pts = m_p3rd_s->GetPoint();
		}break;
		case 6:
		{
			CDraw *pLine1,*pLinem,*pArc,*pArcm,*pLineAng;
			double lng;
			int no;
			ELEMENT ele;
			double ht,rad_guid,tplng,tpang,rad,wd,join_ht,join_ang,wing_ang,wing_angm,wing_rad;
			ht = pData[ARR_2_HEIGHT];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);

			wd = pData[ARR_2_1];
			rad =  pData[ARR_2_1+1];
			join_ht = pData[ARR_2_1+2];
			join_ang = (PI/2)-g_d2r(pData[ARR_2_1+3]);
			wing_ang = g_d2r(pData[ARR_2_1+4])-(PI/2);
			wing_angm = (PI/2)-g_d2r(pData[ARR_2_1+4]);
			wing_rad = pData[ARR_2_1+5];
			ptCen = CDPoint((wd/2)-rad,(ht-rad));
			DrawBrest(ptCen,rad,ht-tplng,&pArc,&pArcm);
			pts = PressTanLine(ptCen,tpang-(PI/2),ht-tplng,pArc,pArcm,&pLine1,&pLinem);

			pArcm->Move(0,-join_ht);
			pLinem->Move(0,-join_ht);
			pLineAng = new CLine(m_pView->color,m_pView->layer,ptCen,join_ang,-10);
			pLineAng->Move(0,rad);
			CDPoint ptTemp = pLineAng->GetPoint();
			pArc->SetPoint(ptTemp,FALSE);
			pLineAng->Intersection(pArcm,pArc->GetPoint(FALSE),pt1,ele);
			pLineAng->SetPoint(pt1,FALSE);
			pLineAng->SetRect();
			pArcm->SetPoint(pt1,TRUE);
			pArcm->SetRect();
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLineAng);

			CLine line(CDPoint(-10,ht-tplng),CDPoint(10,ht-tplng));
			pts = line.Intersect(pLinem,pLinem->GetPoint(FALSE),no,lng);
			pLinem->SetRect();
			pLinem->SetPoint(pts,FALSE);

			pts = pLine1->GetPoint(FALSE);
			pts = DrawAngle(pts,wing_ang,0,&m_p3rd_e,NULL);
			pts = pLinem->GetPoint(FALSE);
			pts = DrawAngle(pts,wing_angm,0,&m_p3rd_s,NULL);
			if(wing_rad != 0)
			{
				CDraw * pFil;
				DrawFillet(DIR_CW,pLine1,m_p3rd_e,wing_rad,&pFil);
				DrawFillet(DIR_CCW,pLinem,m_p3rd_s,-wing_rad,&pFil);
			}
		}break;
	}
}

CDPoint CCreateKMD_Draw::DrawUpBreak(BOOL both,CDPoint pts,double wd_l,double wd_r,double ht,CDraw ** pDraw1st,CDraw ** pDraw2nd)
{
	CDraw *pLine;
	CDPoint pt1,pt2,ptint,ptend;

	ptend = CDPoint(wd_r,ht);
	pLine = new CLine(m_pView->color,m_pView->layer,pts,ptend);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
	pt1 = CDPoint(wd_r,0);
	pDraw1st[0] = new CLine(m_pView->color,m_pView->layer,ptend,pt1);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st[0]);

	ptend = pts;
	ptend.x = 0 - ptend.x;
	pt1 = CDPoint(wd_l,ht);
	pLine = new CLine(m_pView->color,m_pView->layer,pt1,ptend);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
	ptend = CDPoint(wd_l,0);
	pDraw2nd[0] = new CLine(m_pView->color,m_pView->layer,ptend,pt1);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw2nd[0]);
	return ptend;
}

void CCreateKMD_Draw::DrawFillet(int dir,CDraw * p1st,CDraw * p2nd,double rad,CDraw ** pDraw1st)
{
	double lng;
	ELEMENT ele;
	CDPoint ptint = p1st->GetPoint(FALSE);
	CDraw * pOff1,* pOff2;
	pOff1 = p1st->Offset(rad);
	pOff2 = p2nd->Offset(rad);
	CDPoint ptOff;
	pOff1->Intersection(pOff2,ptint,ptOff,ele);
	CDPoint ptPer1,ptPer2,ptPer3;
	p1st->GetPerpendicular(ptOff,ptPer1,lng);
	p2nd->GetPerpendicular(ptOff,ptPer2,lng);
	p2nd->SetPoint(ptPer2);
	p1st->SetPoint(ptPer1,FALSE);
	p1st->SetRect();
	p2nd->SetRect();
	if(dir == DIR_CCW)
		pDraw1st[0] = new CArc(m_pView->color,m_pView->layer,ptOff,fabs(rad),ptPer2,ptPer1);
	else
		pDraw1st[0] = new CArc(m_pView->color,m_pView->layer,ptOff,fabs(rad),ptPer1,ptPer2);

	pDraw1st[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st[0]);
	delete pOff1;
	delete pOff2;
}

CDPoint CCreateKMD_Draw::CreateType_1(CDPoint pts,double ang,double rad,CDraw * pDraw1st,CDraw * pDraw2nd)
{
	double lng;
	int no;
	CDPoint ptang,ptint;

	ptang = pts.Rotate(ang-(PI/2),0010);
	m_p3rd_e = new CLine(m_pView->color,m_pView->layer,pts,ptang);
	CLine line(CDPoint(-100,0),CDPoint(100,0));

	ptint = line.Intersect(m_p3rd_e,pts,no,lng);
	m_p3rd_e->SetPoint(ptint,FALSE);
	m_p3rd_e->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p3rd_e);
	if(rad != 0)
	{
//		CDraw * pArc,* pArc1;
//		DrawFillet(DIR_CW,pDraw1st,m_p3rd_e,rad,&pArc,&pArc1);
	}

	m_p3rd_s = m_p3rd_e->CreateEle();
	m_p3rd_s->Mirror(CDPoint(0,0),CDPoint(0,10));
	m_p3rd_s->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p3rd_s);
	ptint = m_p3rd_s->GetPoint(FALSE);
	return ptint;
}

CDPoint CCreateKMD_Draw::CreateDoubleAng(CDPoint pts,double ht_2,double ang1,double ang2)
{
	CDPoint ptEnd,ptang,ptint;
	ptint = DrawAngle(pts,ang1-(PI/2),ht_2,&m_p3rd_e,&m_p3rd_s);
	ptint = DrawAngle(ptint,ang2-(PI/2),0,&m_p3rd_e,&m_p3rd_s);
	ptEnd = m_p3rd_s->GetPoint(FALSE);
	return ptEnd;
}

CDPoint CCreateKMD_Draw::DrawTanArc(CDPoint pts,double ang,double rad,double ht,CDraw ** pDraw1st,CDraw ** pDraw2nd)
{
	double lng;
	int no;
	CDPoint ptCen,ptint;
	CLine line(CDPoint(-100,ht),CDPoint(100,ht));
	ptCen = pts.Rotate(ang,rad);
	pDraw1st[0] = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptCen,rad,ang+PI,PI+PI/2);
	ptint = line.Intersect(pDraw1st[0],CDPoint(-1e10,ht),no,lng);
	pDraw1st[0]->SetPoint(ptint,FALSE);
	pDraw1st[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st[0]);

	if(pDraw2nd != NULL)
	{
		pDraw2nd[0] = pDraw1st[0]->CreateEle();
		pDraw2nd[0]->Mirror(CDPoint(0,0),CDPoint(0,10));
		pDraw2nd[0]->SetRect();
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw2nd[0]);
	}
	return ptint;
}
void CCreateKMD_Draw::MakePress(int mode,double * pData,CDPoint & pt3)
{
	CDPoint ptCen,pt1,ptCen1;
	switch(mode)
	{
		case 1:
		{
			CDPoint pt2;
			double ht,rad_guid,tplng,tpang,rad;
			ht = pData[ARR_2_HEIGHT];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);
			rad = pData[ARR_2_1];
			CDraw *pLine,*pLine1;

			pt1 = CDPoint(rad/2,ht);
			pt2 = CDPoint(-rad/2,ht);
			pt3 = pt1.Rotate(g_d2r(tpang)-(PI/2),50);
			pLine1 = new CLine(m_pView->color,m_pView->layer,pt1,pt2);
			pLine1->SetRect();
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine1);
			pLine1 = NULL;

			pt3=	DrawAngle(pt1,tpang-(PI/2),ht-tplng,&pLine1,&pLine);
			pt1 = DrawTanArc(pt3,tpang,rad_guid,0,&m_p3rd_e,&m_p3rd_s);
			pt3 = pt1;
			pt3.x = 0 - pt3.x;

		}break;
		case 2:
		{
			double ht,rad_guid,tplng,tpang,rad;
			ht = pData[ARR_2_HEIGHT];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);
			rad = pData[ARR_2_1];
			CDraw *pLine,*pLine1,*pArc;

			ptCen = CDPoint(0,ht-rad);
			pArc = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptCen,rad,0,PI/2);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);

			pt3 = PressTanLine(ptCen,tpang-(PI/2),ht-tplng,pArc,pArc,&pLine,&pLine1);
			pt3 = DrawTanArc(pt3,tpang,rad_guid,0,&m_p3rd_e,&m_p3rd_s);
			pt3 = m_p3rd_s->GetPoint();
		}break;
		case 3:
		{
			CDraw * pArc_r,*pArc_l,* pLine;
			double ht,rad_guid,tplng,tpang,rad,wd;
			ht = pData[ARR_2_HEIGHT];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);
			wd =  pData[ARR_2_1];
			rad = pData[ARR_2_1+1];

			ptCen = CDPoint((wd/2)-rad,(ht-rad));
			DrawBrest(ptCen,rad,ht-tplng,&pArc_r,&pArc_l);
			pt3 = PressTanLine(ptCen,tpang-(PI/2),ht-tplng,pArc_r,pArc_l,&pLine,&m_p3rd_e);
			pt3 = DrawTanArc(pt3,tpang,rad_guid,0,&m_p3rd_e,&m_p3rd_s);
			pt3 = m_p3rd_s->GetPoint();
			DrawEscapeArc(rad,wd,pArc_r,pArc_l,pLine,m_p3rd_e);
//			PressBaseWing(rad_guid,tpang,0,ptCen1,pt3,pt1,&m_p3rd_e,&m_p3rd_s);
		}break;
		case 4:
		{
			CDraw *pLine1,*pLinem,*pArc,*pArcm,*pLineAng;
			double lng;
			int no;
			ELEMENT ele;
			double ht,rad_guid,tplng,tpang,rad,wd,join_ht,join_ang;
			ht = pData[ARR_2_HEIGHT];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = g_d2r(pData[ARR_2_TAP_ANG]);
			rad =  pData[ARR_2_1];
			join_ht = pData[ARR_2_1+1];
			join_ang = (PI/2)-g_d2r(pData[ARR_2_1+2]);
			wd = pData[ARR_2_1+3];
			ptCen = CDPoint((wd/2)-rad,(ht-rad));
			DrawBrest(ptCen,rad,ht-tplng,&pArc,&pArcm);
			pt3 = PressTanLine(ptCen,tpang-(PI/2),ht-tplng,pArc,pArcm,&pLine1,&pLinem);
			pt3 = DrawTanArc(pt3,tpang,rad_guid,0,&m_p3rd_e,NULL);

			pArcm->Move(0,-join_ht);
			pLinem->Move(0,-join_ht);
			pLineAng = new CLine(m_pView->color,m_pView->layer,ptCen,join_ang,-10);
			pLineAng->Move(0,rad);
			CDPoint ptTemp = pLineAng->GetPoint();
			pArc->SetPoint(ptTemp,FALSE);
			pLineAng->Intersection(pArcm,pArc->GetPoint(FALSE),pt1,ele);
			pLineAng->SetPoint(pt1,FALSE);
			pLineAng->SetRect();
			pArcm->SetPoint(pt1,TRUE);
			pArcm->SetRect();
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLineAng);

			CLine line(CDPoint(-10,ht-tplng),CDPoint(10,ht-tplng));
			pt3 = line.Intersect(pLinem,pLinem->GetPoint(FALSE),no,lng);
			pLinem->SetRect();
			pLinem->SetPoint(pt3,FALSE);

			CLine line1(CDPoint(-100,0),CDPoint(100,0));
			ptCen = pt3.Rotate(-tpang,-rad_guid);
			m_p3rd_s = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptCen,rad_guid,PI,-tpang);
			CDPoint ptint = line1.Intersect(m_p3rd_s,CDPoint(0,0),no,lng);
			m_p3rd_s->SetPoint(ptint);
			m_p3rd_s->SetRect();
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p3rd_s);
			pt3 = m_p3rd_s->GetPoint();
			pt1 = pt3;
			pt1.x = 0 - pt1.x;

		}break;
		case 5:
		{
			double lng;
			int no;
			double ht,rad_guid,tplng,tpang,rad,wd,join_ht,join_rad,low_rad;
			CDraw *pLine1,*pLinem,*pArc,*pJoinArc,*pLowarc;
			ht = pData[ARR_2_HEIGHT];
			rad_guid = pData[ARR_2_GUIDE_RAD];
			tplng = pData[ARR_2_TAP_LNG];
			tpang = pData[ARR_2_TAP_ANG];
			rad =  pData[ARR_2_1];
			join_ht = pData[ARR_2_1+1];
			join_rad = pData[ARR_2_1+2];
			wd = pData[ARR_2_1+4];
			low_rad = pData[ARR_2_1+3];
			ptCen = CDPoint((wd/2)-rad,(ht-rad));
			pt1 = ptCen.Rotate(g_d2r(tpang)-(PI/2),50);
			CDPoint ptMove;

			CLine lineTaper(m_pView->color,m_pView->layer,ptCen,pt1);
			pLine1 = lineTaper.Offset(rad);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine1);

			CLine lineIntTaper,lineintZero;
			CDPoint ptCen2;
			lineIntTaper.SetPoint(CDPoint(-10,ht-tplng));
			lineIntTaper.SetPoint(CDPoint(10,ht-tplng),FALSE);
			ptCen1 = pLine1->Intersect(&lineIntTaper,CDPoint(0,100),no,lng);
			pLine1->SetPoint(ptCen1,FALSE);
			pLine1->SetRect();
			pLine1->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine1->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine1);

			pArc = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptCen,rad,PI+(PI/2),PI/2);
			pt1 = pLine1->Intersect(pArc,CDPoint(0,100),no,lng);
			pArc->SetPoint(pt1);
			((CArc*)pArc)->SetAngle(PI/2,FALSE);
			pArc->SetPoint(CDPoint(pArc->GetOriginPoint().x,(ptCen.y+rad)),FALSE);  ////////////

			pt1 = ptCen1.Rotate(g_d2r(tpang),rad_guid);
			m_p3rd_e = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,pt1,rad_guid,g_d2r(tpang)+PI,PI+PI/2);
			lineintZero.SetPoint(CDPoint(-10,0));
			lineintZero.SetPoint(CDPoint(10,0),FALSE);
			pt1 = lineintZero.Intersect(m_p3rd_e,CDPoint(-1e10,0),no,lng);
			m_p3rd_e->SetPoint(pt1,FALSE);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p3rd_e);

			pLowarc = pArc->CreateEle();
			if(fabs(rad-low_rad) <= ZERO)
			{
				ptMove = CDPoint(0,-join_ht);
				pLowarc->Mirror(CDPoint(0,0),CDPoint(0,10));
				pLowarc->Move(ptMove);

				pLinem = pLine1->CreateEle();
				pLinem->Mirror(CDPoint(0,0),CDPoint(0,10));
				pLinem->Move(ptMove);

				ptCen1 = pLinem->Intersect(&lineIntTaper,CDPoint(0,100),no,lng);
				pLinem->SetPoint(ptCen1,FALSE);
				pLinem->SetRect();
				pt3 = ptCen1.Rotate(PI-g_d2r(tpang),rad_guid);
				m_p3rd_s = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,pt3,rad_guid,g_d2r(tpang)+PI,PI+PI/2);
				ELEMENT ele;
				lineintZero.Intersection(m_p3rd_s,CDPoint(1e10,0),pt3,ele);
				((CArc*)m_p3rd_s)->SetPoint(pt3,TRUE);
				((CArc*)m_p3rd_s)->SetPoint(pLinem->GetPoint(FALSE),FALSE);
				m_p3rd_s->SetRect();
			}
			else
			{
				pLowarc->Mirror(CDPoint(0,0),CDPoint(0,10));
				((CArc*)pLowarc)->SetRadius(low_rad);
				pLowarc->Move(low_rad-rad,0);

				pLinem = lineTaper.Offset(low_rad);
				pLinem->Mirror(CDPoint(0,0),CDPoint(0,10));
				pLinem->Move(low_rad-rad,0);
				ptCen2 = pLinem->Intersect(&lineIntTaper,CDPoint(0,100),no,lng);
				pLinem->SetPoint(ptCen2,FALSE);

				pt3 = pLinem->GetPoint(FALSE).Rotate(PI-g_d2r(tpang),rad_guid);
				m_p3rd_s = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,pt3,rad_guid,g_d2r(tpang)+PI,PI+PI/2);
				ELEMENT ele;
				m_p3rd_s->Intersection(&lineintZero,CDPoint(0,0),pt3,ele);
				((CArc*)m_p3rd_s)->SetPoint(pt3,TRUE);
				((CArc*)m_p3rd_s)->SetPoint(pLinem->GetPoint(FALSE),FALSE);
			}
			m_p3rd_s->SetRect();
			m_p3rd_e->SetRect();
			pLinem->SetRect();

			ELEMENT ele;
			CDPoint ptTemp;
			CCircle c1(pArc->GetOriginPoint(),rad+join_rad);
			CCircle c2(pLowarc->GetOriginPoint(),low_rad+join_rad);
			c1.Intersection(&c2,pArc->GetPoint(FALSE),ptTemp,ele);
			pJoinArc = new CArc(m_pView->color,m_pView->layer,ptTemp,join_rad,-PI,0);
			CDPoint ptint1,ptint2;
			pJoinArc->Intersection(pArc,pArc->GetPoint(FALSE),ptint1,ele);
			pJoinArc->Intersection(pLowarc,pArc->GetPoint(FALSE),ptint2,ele);
			((CArc*)pJoinArc)->SetPoint(ptint2,TRUE);
			((CArc*)pJoinArc)->SetPoint(ptint1,FALSE);

			pArc->SetPoint(ptint1,FALSE);
			pLowarc->SetPoint(ptint2,TRUE);
			pArc->SetRect();
			pLowarc->SetRect();

			m_p3rd_e->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p3rd_e->GetColorRGB());
			if(fabs(rad-low_rad) <= ZERO)
			{
			}
			else
			{
			}

			pJoinArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pJoinArc->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pJoinArc);

			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
			pLowarc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLowarc->GetColorRGB());
			pLinem->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLinem->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLinem);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLowarc);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);
			m_p3rd_s->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_p3rd_s->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_p3rd_s);
		}break;
	}
}

CDPoint CCreateKMD_Draw::DrawAngle(CDPoint pts,double ang,double ht,CDraw ** pDraw1st,CDraw ** pDraw2nd,BOOL dir)
{
	double lng;
	int no;
	CDPoint ptint,ptEnd;
	if(dir == TRUE)
		ptEnd = pts.Rotate(ang,100);
	else
		ptEnd = pts.Rotate(ang,-100);
	CLine line1(CDPoint(-100,ht),CDPoint(100,ht));
	pDraw1st[0] = new CLine(m_pView->color,m_pView->layer,pts,ptEnd);
	ptint = line1.Intersect(pDraw1st[0],pts,no,lng);
	pDraw1st[0]->SetPoint(ptint,FALSE);
	pDraw1st[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st[0]);

	if(pDraw2nd != NULL)
	{
		pDraw2nd[0] = pDraw1st[0]->CreateEle();
		pDraw2nd[0]->Mirror(CDPoint(0,0),CDPoint(0,10));
		pDraw2nd[0]->SetRect();
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw2nd[0]);
	}
	return ptint;
}

CDPoint CCreateKMD_Draw::DrawAngleWidth(CDPoint pts,double ang,double width,CDraw ** pDraw1st,CDraw ** pDraw2nd,BOOL dir)
{
	double lng;
	int no;
	CDPoint ptint,ptEnd;
	if(dir == TRUE)
		ptEnd = pts.Rotate(ang,100);
	else
		ptEnd = pts.Rotate(ang,-100);

	CLine line1(CDPoint(width,-100),CDPoint(width,100));
	pDraw1st[0] = new CLine(m_pView->color,m_pView->layer,pts,ptEnd);
	ptint = line1.Intersect(pDraw1st[0],pts,no,lng);
	pDraw1st[0]->SetPoint(ptint,FALSE);
	pDraw1st[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st[0]);

	pDraw2nd[0] = pDraw1st[0]->CreateEle();
	pDraw2nd[0]->Mirror(CDPoint(0,0),CDPoint(0,10));
	pDraw2nd[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw2nd[0]);
	return ptint;
}

void CCreateKMD_Draw::DrawBrest(CDPoint ptCen,double rad,double ht,CDraw ** pDraw1st,CDraw ** pDraw2nd)
{
/*
	int no;
	double lng;
	CLine line(CDPoint(-100,ht),CDPoint(100,ht));
	CDPoint ptint,ptPer,ptend;
	ptint = line.Intersect(pLine,pLine->GetPoint(),no,lng);
	pLine->SetPoint(ptint,FALSE);
	pLine->GetPerpendicular(ptCen,ptPer,lng);
	pLine->SetPoint(ptPer);
	ptend = ptCen;
	ptend.x = ptCen.x - rad;
*/
	pDraw1st[0] = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptCen,rad,0,PI);
	pDraw1st[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st[0]);

	pDraw2nd[0] = pDraw1st[0]->CreateEle();
	pDraw2nd[0]->Mirror(CDPoint(0,0),CDPoint(0,10));
	pDraw2nd[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw2nd[0]);
}

int CCreateKMD_Draw::DrawEscapeLine(double rad,double wd,CDraw * ptrim1st,CDraw * ptrim2nd,CDraw * p1st,CDraw * p2nd)
{
	int rt=0;
	CLine * pEscLine;
	ELEMENT ele;
	CDPoint ptend = ptrim1st->GetPoint(FALSE);
	CDPoint pt1,pt2,pt3,pt4;
	CLine line(CDPoint(wd,20),CDPoint(wd,0));
	int no = line.Intersection(ptrim2nd,ptend,pt1,ele);
	ptrim2nd->SetPoint(pt1,FALSE);
	pt2 = pt1;pt2.y -= 0.6;
	pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,pt1,pt2);
	pEscLine->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);

	pt1 = pt2;pt1.x -= 0.6;
	pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,pt2,pt1);
	pEscLine->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);

	pt2 = pt1;pt2.y += 0.6;
	pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,pt1,pt2);
	pEscLine->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);

	ptrim1st->SetPoint(pt2,FALSE);
	return rt;
}
int CCreateKMD_Draw::DrawEscapeArc(double rad,double wd,CDraw * parc1st,CDraw * parc2nd,CDraw * p1st,CDraw * p2nd)
{
	int rt=0;
	double escrad = 0.3;
	if((rad > (escrad+0.5)) && (((rad*4)-wd) > ((escrad+0.5)*2)))
	{
		CDPoint ptNear,ptesc1,ptesc2;
		ptNear = CDPoint(0,p1st->GetPoint().y+0.1);
		CCreateArc_TanTanRad cArctan;
		cArctan.m_rad = escrad;
		cArctan.Calculate_Tangent_CC(parc1st,m_p3rd_s,escrad);
		ptNear = cArctan.GetCenterPoint(ptNear);
		CCircle cir(ptNear,escrad);
		ELEMENT ele;
		int nNo = cir.Intersection(parc1st,CDPoint(0,100),ptesc1,ele);
		parc1st->SetPoint(ptesc1,FALSE);
		nNo = cir.Intersection(m_p3rd_s,CDPoint(0,100),ptesc2,ele);
		parc2nd->SetPoint(ptesc2,TRUE);
		CArc * pEsc = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNear,escrad,ptesc1,ptesc2);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEsc);
		pEsc->SetRect();
		rt = 1;
	}
	else
	{
		CLine * pEscLine;
		CDPoint ptNear,ptesc1,ptesc2,ptLast,ptNext;
		ptNear = p1st->GetPoint(FALSE);
		ptesc1 = parc1st->GetCenterPoint();
		ptesc1.x -= ((CArc*)parc1st)->GetRadius();
		((CArc*)parc1st)->SetPoint(ptesc1,FALSE);
		ptesc2 = ptesc1;
		ptesc2.x = 0 - ptesc1.x;
		((CArc*)parc2nd)->SetPoint(ptesc2,TRUE);
		if(p1st->GetPoint(TRUE).x > 0.8)
		{
			CLine line(CDPoint(-0.1,0),CDPoint(-0.1,10));
			ELEMENT ele;
			int nNo = line.Intersection(parc1st,CDPoint(-0.1,100),ptNear,ele);
			if(nNo == 0)
			{
				ptNear = parc1st->GetCenterPoint();
				ptNear.x -= ((CArc*)parc1st)->GetRadius();
			}
			ptNext = ptNear;
			ptNext.x = 0 - ptNext.x;
			((CArc*)parc1st)->SetPoint(ptNear,FALSE);
			((CArc*)parc2nd)->SetPoint(ptNext,TRUE);
	
			ptLast = ptNear;
			ptNext.x = -0.3;
			ptNext.y =ptNear.y;
			pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNext);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
			pEscLine->SetRect();
			pEscLine = NULL;

			ptLast = ptNext;
			ptLast.y -= 0.6;
			pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNext,ptLast);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
			pEscLine->SetRect();
			pEscLine = NULL;

			ptNext = ptLast;
			ptNext.x = 0.3;
			pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNext);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
			pEscLine->SetRect();
			pEscLine = NULL;

			ptLast = ptNext;
			ptLast.y += 0.6;
			pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNext,ptLast);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
			pEscLine->SetRect();
			pEscLine = NULL;

			ptNear.x = 0 - ptNear.x;
			pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNear);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
			pEscLine->SetRect();
			pEscLine = NULL;
			rt = 2;
		}
		else
		{
			if(ptNear.x >= 0.8)
			{
				ptLast = CDPoint(ptesc1.x,ptNear.y);
				pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptesc1,ptLast);
				pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
				pEscLine->SetRect();
				pEscLine = NULL;

				ptNext = ptLast;
				ptNext.x = -0.3;
				pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNext);
				pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
				pEscLine->SetRect();
				pEscLine = NULL;

				ptLast = ptNext;
				ptLast.y -= 0.6;
				pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNext,ptLast);
				pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
				pEscLine->SetRect();
				pEscLine = NULL;

				ptNext = ptLast;
				ptNext.x = 0.3;
				pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNext);
				pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
				pEscLine->SetRect();
				pEscLine = NULL;

				ptLast = ptNext;
				ptLast.y += 0.6;
				pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNext,ptLast);
				pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
				pEscLine->SetRect();
				pEscLine = NULL;

				ptNext = CDPoint(ptesc2.x,ptNear.y);
				pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNext);
				pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
				pEscLine->SetRect();
				pEscLine = NULL;

				pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNext,ptesc2);
				pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
				pEscLine->SetRect();
				pEscLine = NULL;
			}
			else
			{
				CLine line(CDPoint(0.9,100),CDPoint(0.9,0));
				ELEMENT ele;
				int nNo = line.Intersection(p2nd,CDPoint(0.8,0),ptNear,ele);
				if(nNo != 0)
				{
					CLine * pEscLine;
					ptLast = CDPoint(ptesc1.x,ptNear.y);
					pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptesc1,ptLast);
					pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
					m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
					pEscLine->SetRect();
					pEscLine = NULL;

					ptNext = ptLast;
					ptNext.x = -0.3;
					pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNext);
					pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
					m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
					pEscLine->SetRect();
					pEscLine = NULL;

					ptLast = ptNext;
					ptLast.y -= 0.6;
					pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNext,ptLast);
					pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
					m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
					pEscLine->SetRect();
					pEscLine = NULL;

					ptNext = ptLast;
					ptNext.x = 0.3;
					pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNext);
					pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
					m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
					pEscLine->SetRect();
					pEscLine = NULL;

					ptLast = ptNext;
					ptLast.y += 0.6;
					pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNext,ptLast);
					pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
					m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
					pEscLine->SetRect();
					pEscLine = NULL;

					ptNext = CDPoint(ptesc2.x,ptNear.y);
					pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptLast,ptNext);
					pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
					m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
					pEscLine->SetRect();
					pEscLine = NULL;

					pEscLine = new CLine(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,ptNext,ptesc2);
					pEscLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEscLine->GetColorRGB());
					m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEscLine);
					pEscLine->SetRect();
					pEscLine = NULL;
				}
			}
			rt = 3;
		}
	}
	return rt;
}

CDPoint CCreateKMD_Draw::PressTanLine(CDPoint ptCen,double ang ,double ht_bottom,CDraw * pArc_r,CDraw * pArc_l,CDraw ** pDraw1st,CDraw ** pDraw2nd)
{
	CDPoint pt1,ptint,pte;
	pt1 = ptCen.Rotate(ang,50);
	double rad = pArc_r->GetRadius();
	CLine off(ptCen,pt1);
	pDraw1st[0] = off.Offset(rad);

	double lng;
	int no;
	CLine line(CDPoint(-100,ht_bottom),CDPoint(100,ht_bottom));
	pte = line.Intersect(pDraw1st[0],CDPoint(0,100),no,lng);
	pDraw1st[0]->SetPoint(pte,FALSE);
	ptint = pArc_r->Intersect(pDraw1st[0],pDraw1st[0]->GetPoint(),no,lng);
	pDraw1st[0]->SetPoint(ptint);
	pArc_r->SetPoint(ptint);
	ptint.x = 0 - ptint.x;
	pArc_l->SetPoint(ptint,FALSE);
//원호를 그린다
//	pts = DrawBrest(ptCen,rad,ht-tplng,pDraw1st[0],&pArc,&pArc1);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st[0]);
//////////////
	pDraw2nd[0] = pDraw1st[0]->CreateEle();
	pDraw2nd[0]->Mirror(CDPoint(0,0),CDPoint(0,10));
	pDraw2nd[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw2nd[0]);
	return pte;
}

void CCreateKMD_Draw::PressBaseWing(double rad,double ang,double ht,CDPoint ptCen,CDPoint & pts,CDPoint & pte,CDraw ** pDraw1st,CDraw ** pDraw2nd)
{
	double lng;
	int no;
	CDPoint pt1;

	CLine line(CDPoint(-10,ht),CDPoint(10,ht));

	pte = ptCen.Rotate(ang,rad);
	pDraw1st[0] = new CArc(m_pView->color,m_pView->layer,LINETYPE_CONTINUOS,m_pView->linewidth,pte,rad,ang+PI,PI+PI/2);
	pte = line.Intersect(pDraw1st[0],CDPoint(-1e10,ht),no,lng);
	pDraw1st[0]->SetPoint(pte,FALSE);
	pDraw1st[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw1st[0]);

	pDraw2nd[0] = pDraw1st[0]->CreateEle();
	pDraw2nd[0]->Mirror(CDPoint(0,0),CDPoint(0,10));
	pDraw2nd[0]->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw2nd[0]);
	pts = pte;
	pts.x = 0 - pte.x;
}
