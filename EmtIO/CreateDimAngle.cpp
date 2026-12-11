#include "StdAfx.h"
#include "CreateDimAngle.h"
#include "../mydraw/insert.h"
#include "../mydraw/dimension.h"
#include "../mydraw/DrawPattern.h"

#include "../mydraw/GlobalSet_Draw.h"
#include "resource.h"


/////////////////////////////////////////////////////////
// 각도
///////////////////////////////////////////////////////

CCreateDimAngle::CCreateDimAngle(void)
{
		CString str = _T("**CCreateDimAngle Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_2);
		SetCreateMessage(1,IDS_MESSAGE_4);
		SetCreateMessage(2,IDS_MESSAGE_0);
		SetCreateMessage(3,IDS_MESSAGE_1);
}

CCreateDimAngle::CCreateDimAngle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
		CString str = _T("**CCreateDimAngle Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	PreSet();
	InitSet();
	Initial();
}

CCreateDimAngle::~CCreateDimAngle(void)
{
	if(m_pText != NULL)
		delete m_pText;
	CString str = _T("**CCreateDimAngle End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateDimAngle::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	memset(m_arr,0,sizeof(m_arr));
	m_pText = NULL;
	m_nQuadrant = 0;
	SetCreateMessage(0,IDS_MESSAGE_80);
	SetCreateMessage(1,IDS_MESSAGE_267);
	SetCreateMessage(2,IDS_MESSAGE_101);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	g_SetSnapMode(FALSE);
	FindThreadStart(MY_LINE);
}

void CCreateDimAngle::AddAngle()
{
	m_ang= g_BetweenAng(m_ang1st,m_ang2nd);
	if(m_ang > PI)
	{
		m_ang = PI+PI-m_ang;
		g_swap(m_ang1st,m_ang2nd,m_ang1st,m_ang2nd);
		CDraw * pTemp;
		pTemp = m_pFind1st;
		m_pFind1st = m_pFind2nd;
		m_pFind2nd = pTemp;
	}
	m_pText = new CMyText(m_pView->color,m_pView->layer);
	((CMyText*)m_pText)->SetJustification(TJ_CENTER);
	((CMyText*)m_pText)->SetHeight(g_GetHeightDim());
	((CMyText*)m_pText)->SetWidthFactor(1);
	double ang = m_ang*PI_DEG;
	ang = ROUNDING(ang,3);
	CString str;
	str.Format(_T("%0.3f"),ang);
	str = ((CMyText*)m_pText)->Delete_Zero(str);
	str += _T("%%D");
	((CMyText*)m_pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
	m_lngTxt = ((CMyText*)m_pText)->GetLngRect_X();
}

BOOL CCreateDimAngle::GetAngle()
{
	BOOL rt = FALSE;
	ELEMENT ele;
	if(m_pFind1st->Intersection(m_pFind2nd,m_pt2nd,m_pt3rd,ele) == 1)
	{
		rt = TRUE;
		m_nQuadrant = 0;
		m_pt3rd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
#ifdef _DEBUG
		m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_GREEN_RGB);
		m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_BLUE_RGB);
#endif
		m_arr[0] = m_ang1st = m_pt3rd.Angle(m_pt1st);
		m_arr[2] = m_arr[0] + PI;
		if(m_arr[2] > (PI + PI))
			m_arr[2] -= (PI + PI);
		m_arr[1] = m_ang2nd = m_pt3rd.Angle(m_pt2nd);
		m_arr[3] = m_arr[1] + PI;
		if(m_arr[3] > (PI + PI))
			m_arr[3] -= (PI + PI);

		m_ang= g_BetweenAng(m_arr[0],m_arr[1]);
		if(m_ang > PI)
		{
			double tmp = m_arr[1];
			m_arr[1] = m_arr[3];
			m_arr[3] = tmp;
			m_nQuadrant = 3;
		}
		m_bang[0]= g_BetweenAng(m_arr[0],m_arr[1]);
		m_bang[1]= m_bang[0] + g_BetweenAng(m_arr[1],m_arr[2]);
		m_bang[2]= m_bang[1] + g_BetweenAng(m_arr[2],m_arr[3]);
		m_bang[3]= m_bang[2] + g_BetweenAng(m_arr[3],m_arr[0]);
		if(m_nQuadrant == 3)
		{
			m_ang= g_BetweenAng(m_arr[3],m_arr[0]);
			g_swap(m_ang1st,m_ang2nd,m_ang1st,m_ang2nd);
		}
		else
			m_ang= g_BetweenAng(m_arr[m_nQuadrant],m_arr[m_nQuadrant+1]);

/*
		m_ang= g_BetweenAng(m_ang1st,m_ang2nd);
		if(m_ang > PI)
		{
			m_ang = PI+PI-m_ang;
			g_swap(m_ang1st,m_ang2nd,m_ang1st,m_ang2nd);
			CDraw * pTemp;
			pTemp = m_pFind1st;
			m_pFind1st = m_pFind2nd;
			m_pFind2nd = pTemp;
		}
		m_pText = new CMyText(m_pView->color,m_pView->layer);
		((CMyText*)m_pText)->SetJustification(TJ_CENTER);
		((CMyText*)m_pText)->SetHeight(g_GetHeightDim());
		((CMyText*)m_pText)->SetWidthFactor(1);
		double ang = m_ang*PI_DEG;
		ang = ROUNDING(ang,3);
		CString str;
		str.Format(_T("%0.3f"),ang);
		str = ((CMyText*)m_pText)->Delete_Zero(str);
		TCHAR aaa = 0x02da; // 파이 0x00f8; // 파이 // 도 0x02da
		str += aaa;
		((CMyText*)m_pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		m_lngTxt = ((CMyText*)m_pText)->GetLngRect_X();
*/
	}
	return rt;
}

void CCreateDimAngle::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int cnt;
	CDPoint ptPick;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pFind1st = GetThreadFind(m_pt1st);
			if(m_pFind1st)
			{
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			m_pFind2nd = GetThreadFind(m_pt2nd);
			if(m_pFind2nd)
			{
				if(GetAngle() == TRUE)
				{
					DrawRuler(pt,TRUE);
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
				}
			}break;
			case 2:
			{
				ptPick = pt;
				ptPick = ptPick.Screen2Real(m_pView);
				DrawRuler(pt,TRUE);
				Add(ptPick);
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}break;
		}
}

bool CCreateDimAngle::ReDraw(int mode)
{
	if(m_iLBtnCount == 2)
		DrawRuler(m_ptCurrentCursor,TRUE);
	return true;
}
void CCreateDimAngle::CreateLeadPoint(CDrawLinkProperty * pGroup,CDraw * pEle,double lngExt,CDPoint pt1)
{
	CLine * pLine;
	double ang;
	CDPoint n1,n2,p2;
	if(pt1.Length(pEle->GetPoint()) < pt1.Length(pEle->GetPoint(FALSE)))
		p2 = pEle->GetPoint();
	else
		p2 = pEle->GetPoint(FALSE);
	ang = p2.Angle(pt1);
	n1 = pt1.Rotate(ang,lngExt);
	n2 = p2.Rotate(ang,lngExt);
	pLine = new CLine(n1,n2); 
	pGroup->GetHead()->Add(pLine);
}

void CCreateDimAngle::CreateLeadElement(CDrawLinkProperty * pGroup,double lngExt,CArc * pArc)
{
	double l1,l2;
	CDPoint pt1,pt2,pti1,pti2,p1,p2;
	pt1 = pArc->GetPoint();
	pt2 = pArc->GetPoint(FALSE);
	pti1 = m_pFind1st->GetNearPoint(pt1);
	pti2 = m_pFind2nd->GetNearPoint(pt1);
	l1 = pt1.Length(pti1);
	l2 = pt1.Length(pti2);
	if(l1 < l2)
	{
		if(m_pFind2nd->IsPtOn(pt2) == FALSE)
			CreateLeadPoint(pGroup,m_pFind2nd,lngExt,pt2);
		if(m_pFind1st->IsPtOn(pt1) == FALSE)
			CreateLeadPoint(pGroup,m_pFind1st,lngExt,pt1);
	}
	else
	{
		if(m_pFind2nd->IsPtOn(pt1) == FALSE)
			CreateLeadPoint(pGroup,m_pFind2nd,lngExt,pt1);
		if(m_pFind1st->IsPtOn(pt2) == FALSE)
			CreateLeadPoint(pGroup,m_pFind1st,lngExt,pt2);
	}
}
BOOL CCreateDimAngle::GetLeadPont(BOOL bStart,double lngExt,CDPoint * ptBase,CDPoint &p1,CDPoint &p2)
{
	CDPoint pt1,pt2;
	BOOL rt,rt1;
	double lmin;
	rt = m_pFind1st->IsPtOn(*ptBase);
	rt1 = m_pFind2nd->IsPtOn(*ptBase);
	if(rt || rt1)
		return FALSE;
	lmin = ptBase->Length(m_pFind1st->GetPoint());
#ifdef _DEBUG
		ptBase->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,255,255));
#endif
	pt1 = m_pFind1st->GetNearPoint(*ptBase);
	pt2 = m_pFind2nd->GetNearPoint(*ptBase);
	if(ptBase->Length(pt1) < ptBase->Length(pt2))
	{
		if(ptBase->Length(m_pFind1st->GetPoint()) < ptBase->Length(m_pFind1st->GetPoint(FALSE)))
			p1 = m_pFind1st->GetPoint();
		else
			p1 = m_pFind1st->GetPoint(FALSE);
	}
	else
	{
		if(ptBase->Length(m_pFind2nd->GetPoint()) < ptBase->Length(m_pFind2nd->GetPoint(FALSE)))
			p1 = m_pFind2nd->GetPoint();
		else
			p1 = m_pFind2nd->GetPoint(FALSE);
	}

	double ang = p1.Angle(*ptBase);
	p1 = p1.Rotate(ang,lngExt);
	p2 = ptBase->Rotate(ang,lngExt);
	return TRUE;
}

void CCreateDimAngle::Add(CDPoint pt)
{
	CDraw * pDim,* pLine;
	pDim = new CDimension();
	pDim->SetProperty(m_pView);
	((CDimension*)pDim)->SetSizeArrow(g_GetDimArrowSize());
	((CDimension*)pDim)->SetLengthOffset(g_GetDimGap());
	((CDimension*)pDim)->SetDefPoint(m_pt1st,m_pt2nd,m_pt3rd);
	DWORD hdl;
	hdl = m_pDArray->GetBlockLastHandle();
	hdl++;
	((CDimension*)pDim)->m_BlockHeader.Objhandle = hdl;
	((CDimension*)pDim)->SetBaseProperty(hdl,0);
	wsprintf(((CDimension*)pDim)->m_BlockHeader.Name, _T("_D%d"),hdl);
	((CDimension*)pDim)->m_BlockHeader.BasePoint.x = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.y = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.z = 0;
	((CDimension*)pDim)->SetSizeArrow(GetDimArrowSize());

	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty(((CDimension*)pDim)->GetBlockHeader());
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = m_pDArray->GetLayerHandle(1);
	pLt = m_pDArray->GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);
	AddAngle();

	CDraw * pArc;
	CDPoint ptText;
	double rad;
	rad = m_pt3rd.Length(pt);
	if(m_bIsInside == true)
	{
		double ang = m_ang1st+(m_ang/2);
		ptText = m_pt3rd.Rotate(ang,rad);
		if(ang > PI)
			ang -= PI;
		((CMyText*)m_pText)->Move(ptText);
		((CMyText*)m_pText)->Rotate(ptText,ang-(PI/2));
		m_pText->SetRect();

		pArc = new CArc(m_pt3rd,rad,m_ang1st,m_ang2nd);
		pGroup->GetHead()->Add(pArc);
		((CDimension*)pDim)->m_pEnt = pGroup;
// lead line
		CDPoint p1,p2;
		CreateLeadElement(pGroup,((CDimension*)pDim)->GetLengthExtension(),(CArc*)pArc);
/*		if(GetLeadPont(TRUE,((CDimension*)pDim)->GetLengthExtension(),&pArc->GetPoint(),p1,p2) == TRUE)
		{
			pLine = new CLine(p1,p2); 
			pGroup->GetHead()->Add(pLine);
		}
		if(GetLeadPont(FALSE,((CDimension*)pDim)->GetLengthExtension(),&pArc->GetPoint(FALSE),p1,p2) == TRUE)
		{
			pLine = new CLine(p1,p2); 
			pGroup->GetHead()->Add(pLine);
		}
*/
//  화살표
		CDraw * pIns,* pIns1;
		pIns = new CInsert();
		CDrawLinkProperty * pBlock;
		pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
		((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlock(pBlock);
		CDPoint pt = m_pt3rd.Rotate(m_ang1st,rad);
		((CInsert*)pIns)->SetMovePoint(pt.x,pt.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,m_ang1st-(PI/2),true);
		pIns->SetRect();
		pGroup->GetHead()->Add(pIns);

		pIns1 = pIns->CreateEle();
		pt = m_pt3rd.Rotate(m_ang2nd,rad);
		((CInsert*)pIns1)->SetMovePoint(pt.x,pt.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,m_ang2nd+(PI/2),true);
		pIns1->SetRect();
		pGroup->GetHead()->Add(pIns1);
	}
	else
	{
		double ang = m_pt3rd.Angle(pt);
		ptText = m_pt3rd.Rotate(ang,rad);
		if(ang > PI)
			ang -= PI;
		((CMyText*)m_pText)->Move(ptText);
		((CMyText*)m_pText)->Rotate(ptText,ang-(PI/2));
		((CMyText*)m_pText)->SetJustification(TJ_CENTER);
		pArc = m_arc1.CreateEle();
		pGroup->GetHead()->Add(pArc);
		((CDimension*)pDim)->m_pEnt = pGroup;
		CDraw * pArc2;
		pArc2 = m_arc2.CreateEle();
		pGroup->GetHead()->Add(pArc2);

		double add,angt;
		angt = m_pt3rd.Angle(pt);
		add = (m_lngTxt / rad) / 2;
		if(pt.Length(pArc->GetPoint(FALSE)) < pt.Length(pArc2->GetPoint()))
		{
			((CArc*)pArc)->SetAngle(angt-add);
		}
		else
		{
			((CArc*)pArc2)->SetAngle(angt+add,FALSE);
		}

		CDraw * pIns,* pIns1;
		pIns = new CInsert();
		CDrawLinkProperty * pBlock;
		pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
		((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlock(pBlock);
		CDPoint pt = m_pt3rd.Rotate(m_ang1st,rad);
#ifdef _DEBUG
		pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
#endif
		((CInsert*)pIns)->SetMovePoint(pt.x,pt.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,m_ang1st+(PI/2),true);
		pIns->SetRect();
		pGroup->GetHead()->Add(pIns);

		pIns1 = pIns->CreateEle();
		CDPoint pt1 = m_pt3rd.Rotate(m_ang2nd,rad);
#ifdef _DEBUG
		pt1.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
#endif
		((CInsert*)pIns1)->SetMovePoint(pt1.x,pt1.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,m_ang2nd-(PI/2),true);
		pIns1->SetRect();
		pGroup->GetHead()->Add(pIns1);
// lead line
		CDPoint p1,p2;
		if(GetLeadPont(TRUE,((CDimension*)pDim)->GetLengthExtension(),&pt,p1,p2) == TRUE)
		{
			pLine = new CLine(p1,p2); 
			pGroup->GetHead()->Add(pLine);
		}
		if(GetLeadPont(FALSE,((CDimension*)pDim)->GetLengthExtension(),&pt1,p1,p2) == TRUE)
		{
			pLine = new CLine(p1,p2); 
			pGroup->GetHead()->Add(pLine);
		}
	}

	pGroup->GetHead()->Add(m_pText);
	pGroup->SetRect();
	pDim->SetRect();

	m_pDArray->AddBlock(pGroup);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDim);
	hdl = ((CDimension*)pDim)->GetBlockHandle();
	pGroup = m_pDArray->FindBlockHandle(hdl);
	m_pDArray->m_pUndo->SaveUndo(pDim);
	pDim->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDim->GetColorRGB());
	m_pText = NULL;
}

void CCreateDimAngle::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 2)
	{
		if((nFlags & MK_CONTROL) != MK_CONTROL)
		{
			int i;
			double ang,bang;
			CDPoint ptlast;
			ptlast = point;
			ptlast = ptlast.Screen2Real(m_pView);
			ang = m_pt3rd.Angle(ptlast);
			bang = g_BetweenAng(m_arr[0],ang);
			for(i=0; i < 4; i++)
			{
				if(m_bang[i] > bang)
				{
					if(m_nQuadrant != i)
					{
						DrawRuler(m_ptLastCursor,TRUE);
						m_ang1st = m_arr[i];
						if(i == 3)
							m_ang2nd = m_arr[0];
						else
							m_ang2nd = m_arr[i+1];
						m_nQuadrant = i;
						DrawRuler(point,TRUE);
					}
					break;
				}
			}
		}
		DrawRuler(point);
	}
	m_ptLastCursor = point;
}

#ifdef _DEBUG
void CCreateDimAngle::DrawRuler(CPoint tail, BOOL reset)
{
//TRACE(_T("CCreateLine::DrawRuler\n"));
	static CPoint last(tail);
	if(reset)
	{
		last = tail;
	}
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	COLORREF col = RGB(128,128,128);
	CDPoint ptlast = tail;
	ptlast = ptlast.Screen2Real(m_pView);
	double angtemp = m_pt3rd.Angle(ptlast);
	double ang1,ang2;
	double rad = m_pt3rd.Length(ptlast);
	ang1 = g_BetweenAngSmall(m_ang1st,angtemp);
	ang2 = g_BetweenAngSmall(m_ang2nd,angtemp);
	if((m_ang + 0.01) > (ang1+ang2))
	{
		if(m_bIsInside == false)
		{
			ptlast = last;
			ptlast = ptlast.Screen2Real(m_pView);
			rad = m_pt3rd.Length(ptlast);
			CArc arc3(m_pt3rd,rad,m_ang1st-0.2,m_ang1st,1);
			arc3.DisplaySub(m_pView,col);
			CArc arc2(m_pt3rd,rad,m_ang2nd,m_ang2nd+0.2,1);
			arc2.DisplaySub(m_pView,col);
			reset = TRUE;
			ptlast = tail;
			ptlast = ptlast.Screen2Real(m_pView);
			rad = m_pt3rd.Length(ptlast);
		}
		m_bIsInside = true;
		double angMid = m_ang1st + (m_ang / 2);
		CDPoint ptMid = m_pt3rd.Rotate(angMid,rad);
		m_DimAngle = angMid - ( PI / 2);
		m_arc1.SetOriginPoint(m_pt3rd);
		m_arc1.SetRadius(rad);
		m_arc1.SetAngle(m_ang1st,m_ang2nd);
		m_arc1.DisplaySub(m_pView,col);

		if(!reset)
		{
			ptlast = last;
			ptlast = ptlast.Screen2Real(m_pView);
			rad = m_pt3rd.Length(ptlast);
			CArc arc(m_pt3rd,rad,m_ang1st,m_ang2nd,1);
			arc.DisplaySub(m_pView,col);
		}
	}
	else
	{
		if(m_bIsInside == true)
		{
			ptlast = last;
			ptlast = ptlast.Screen2Real(m_pView);
			rad = m_pt3rd.Length(ptlast);
			CArc arc(m_pt3rd,rad,m_ang1st,m_ang2nd,1);
			arc.DisplaySub(m_pView,col);
			reset = TRUE;
			ptlast = tail;
			ptlast = ptlast.Screen2Real(m_pView);
			rad = m_pt3rd.Length(ptlast);
		}
		m_bIsInside = false;
		m_arc1.SetOriginPoint(m_pt3rd);
		m_arc1.SetRadius(rad);
		m_arc1.SetAngle(m_ang1st-0.2,m_ang1st);
		m_arc1.DisplaySub(m_pView,col);
		CArc arc2(m_pt3rd,rad,m_ang2nd,m_ang2nd+0.2,1);
		m_arc2.SetOriginPoint(m_pt3rd);
		m_arc2.SetRadius(rad);
		m_arc2.SetAngle(m_ang2nd,m_ang2nd+0.2);
		m_arc2.DisplaySub(m_pView,col);
		if(!reset)
		{
			ptlast = last;
			ptlast = ptlast.Screen2Real(m_pView);
			rad = m_pt3rd.Length(ptlast);
			CArc arc(m_pt3rd,rad,m_ang1st-0.2,m_ang1st,1);
			arc.DisplaySub(m_pView,col);
			CArc arc2(m_pt3rd,rad,m_ang2nd,m_ang2nd+0.2,1);
			arc2.DisplaySub(m_pView,col);
		}
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	last = tail;
}
#else
void CCreateDimAngle::DrawRuler(CPoint tail, BOOL reset)
{
//TRACE(_T("CCreateLine::DrawRuler\n"));
	static CPoint last(tail);
	if(reset)
	{
		last = tail;
	}
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	COLORREF col = RGB(128,128,128);
	CDPoint ptlast = tail;
	ptlast = ptlast.Screen2Real(m_pView);
	double angtemp = m_pt3rd.Angle(ptlast);
	double ang1,ang2;
	double rad = m_pt3rd.Length(ptlast);
	ang1 = g_BetweenAngSmall(m_ang1st,angtemp);
	ang2 = g_BetweenAngSmall(m_ang2nd,angtemp);
	m_bIsInside = true;
	double angMid = m_ang1st + (m_ang / 2);
	CDPoint ptMid = m_pt3rd.Rotate(angMid,rad);
	m_DimAngle = angMid - ( PI / 2);
	m_arc1.SetOriginPoint(m_pt3rd);
	m_arc1.SetRadius(rad);
	m_arc1.SetAngle(m_ang1st,m_ang2nd);
	m_arc1.DisplaySub(m_pView,col);

	if(!reset)
	{
		ptlast = last;
		ptlast = ptlast.Screen2Real(m_pView);
		rad = m_pt3rd.Length(ptlast);
		CArc arc(m_pt3rd,rad,m_ang1st,m_ang2nd,1);
		arc.DisplaySub(m_pView,col);
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	last = tail;
}
#endif

BOOL CCreateDimAngle::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	return TRUE;
}
bool CCreateDimAngle::Escape(int mode)
{
	bool rt = true;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount > 0)
		{
			if(m_iLBtnCount == 2)
				DrawRuler(m_ptCurrentCursor,TRUE);
			m_iLBtnCount--;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
			rt = false;
	}
	else
	{	
		if(m_iLBtnCount == 1)
				m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		if(m_iLBtnCount == 2)
		{
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			m_pSel->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			DrawRuler(m_ptCurrentCursor,TRUE);
		}
	}
	return rt;
}
