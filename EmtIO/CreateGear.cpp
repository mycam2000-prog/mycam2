#include "StdAfx.h"
#include "CreateGear.h"

#include "../mydraw/mytext.h"

//#include "GearSpecsDlg.h"

CCreateGear::CCreateGear(void)
{
}

CCreateGear::CCreateGear(HDC hdc,HGLRC hglrc,CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	CString str = _T("**CCreateGear Start");
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	SetCreateMessage(0,IDS_MESSAGE_2);
	SetCreateMessage(1,IDS_MESSAGE_88);
	LoadDlg();
}

CCreateGear::~CCreateGear(void)
{
	CString str = _T("**CCreateGear End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

bool CCreateGear::ReDraw(int mode)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
	glPushMatrix();
  glDrawBuffer(GL_FRONT);
	glColor3f(1.f,1.f,1.f);

  drawer.DrawGL();

	glDrawBuffer(GL_BACK);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(hDC, hglRC);

	return true;
}


void CCreateGear::LoadDlg(void)
{
	CGearDlg dlg(pLine,m_pView->color,m_pView->layer);
	if(dlg.DoModal() == IDOK)
	{
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		spec = dlg.m_spec;
	}
}

	void CCreateGear::OnLButtonDown(UINT nFlags, CPoint point)
	{
		CDPoint pt;
		pt = point;
		pt = pt.Screen2Real(m_pView);
		switch(m_iLBtnCount)
		{
			case 0:
			{
				DrawGear(pt);
				m_iLBtnCount = 1;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}break;
			case 1:
			{
				DrawSpecs(pt);
			}break;
		}
	}

bool CCreateGear::Escape(int mode)
{
	return false;
}

BOOL CCreateGear::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL rt = TRUE;
	if(str)
	{
		double x,y;
		CDPoint pt;
		if(IsNumeric_XY(str,x,y,TRUE))
		{
			pt.x = x;
			pt.y = y;
			switch(m_iLBtnCount)
			{
				case 0:
				{
					DrawGear(pt);
					m_iLBtnCount = 1;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}break;
				case 1:
				{
					DrawSpecs(pt);
				}break;
			}
		}
		else
			SendMessageCommand(MSG_ERROR,GetCreateMessage(IDS_MESSAGE_ERR_POSI));
	}
	else
		SendMessageCommand(MSG_ERROR,GetCreateMessage(IDS_MESSAGE_ERR_POSI));
	return rt;
}

void InvGearSpecToArray(const InvGearSpec& spec, double arr[15])
{
    arr[0]  = (double)spec.bInternalGear;
    arr[1]  = spec.dModule;
    arr[2]  = (double)spec.nTeeth;
    arr[3]  = spec.dPressureAngle;
    arr[4]  = spec.dClearance;
    arr[5]  = spec.dShiftCoeff;
    arr[6]  = spec.dRootFilletR;
    arr[7] = spec.dAddendum;
    arr[8] = spec.dDedendum;
    arr[9]  = spec.dPitchDiam;
    arr[10]  = spec.dBaseDiam;
    arr[11] = spec.dSpanTeeth;
    arr[12] = spec.dSpanThickness;
    arr[13] = spec.dOverPinDiam;
    arr[14] = spec.dOverPinDist;
}

void CCreateGear::DrawGear(CDPoint pt)
{
	CString err;
	if(!CInvGearBuilder::CreateGear(spec, pLine,
	                                pt.x, pt.y,   // 기어 중심
	                                m_pView->color, m_pView->layer, &err))
	{
		AfxMessageBox(err);
		return;
	}
	CDraw * pEle = pLine.GetHead();
/*
	while(pEle)
	{
		pEle->Move(pt.x,pt.y,0);
		pEle->MoveRect(pt.x,pt.y,0);
		pEle = pEle->GetNext();
	}
*/
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();

	pLine.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pLine.GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->AddPolyLine(&pLine);
	pEle = pLine.GetAt(0);
	while(pEle)
	{
		pGrp->GetHead()->AddUndo(pEle);
		pEle->SetRect();
		pEle = pEle->GetNext();
	}
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
	pLine.SetHead(NULL);
	pLine.SetTail(NULL);
}

void CCreateGear::DrawSpecs(CDPoint pt)
{
	CDPoint ptshift;
	CStringArray arr;
	CString str;
	CString token;
	str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_GEARSPECS);
	while (AfxExtractSubString(token, str, arr.GetSize(), _T(',')))
	{
			arr.Add(token);
	}

	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();

	const double shift_y = 1.3;
	const double shift_x1 = 8.;
	const double shift_x2 = 15.;
	const double shift_indent = 2.;
	const int no_arr = 15;
	ptshift = pt;
	const int ht = 3;
	CDraw * pDraw;
	for (int i = 0; i < arr.GetSize(); i++)
	{
		pDraw = new CMyText(m_pView->color,m_pView->layer);
		pDraw->SetOriginPoint(ptshift);
		((CMyText*)pDraw)->SetSecondAlignmentPoint(ptshift);
		((CMyText*)pDraw)->SetHeight(ht);
		((CMyText*)pDraw)->SetRotationAngle(0);
		((CMyText*)pDraw)->SetWidthFactor(0.8);
		((CMyText*)pDraw)->SetJustification(TJ_BOTTOMLEFT);
		((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPCTSTR)arr[i]);
		pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDraw->GetColorRGB());
	//	pDraw->SetRect();

		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pDraw);
		pGrp->GetHead()->AddUndo(pDraw);
		ptshift.y -= ht*shift_y;
	}

// value
	ptshift = pt;
	ptshift.x += ht * shift_x1;
	double darr[no_arr];
	InvGearSpecToArray(spec,darr);
	for (int i = 0; i < arr.GetSize(); i++)
	{
		pDraw = new CMyText(m_pView->color,m_pView->layer);
		pDraw->SetOriginPoint(ptshift);
		((CMyText*)pDraw)->SetSecondAlignmentPoint(ptshift);
		((CMyText*)pDraw)->SetHeight(ht);
		((CMyText*)pDraw)->SetRotationAngle(0);
		((CMyText*)pDraw)->SetWidthFactor(0.8);
		((CMyText*)pDraw)->SetJustification(TJ_BOTTOMLEFT);
		if(i == 0)
		{
			str = ((int)darr[i] == 0) ? _T("External") : _T("internal");
			((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPCTSTR)str);
		}
		else if(i == 2)
		  str.Format(_T("%d"),(int)darr[i]);
		else
		  str.Format(_T("%.*f"), 3, darr[i]);

		((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPCTSTR)str);
		pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDraw->GetColorRGB());
	//	pDraw->SetRect();

		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pDraw);
		pGrp->GetHead()->AddUndo(pDraw);
		ptshift.y -= ht*shift_y;
	}
// Line horizontail
	CDPoint ptend,ptver;
	ptshift = pt;
	ptend = pt;
	ptshift.x -= shift_indent;
	ptend.x += ht * shift_x2;
	ptend.y = ptshift.y += ht*shift_y;
	const double hori_end = ptend.x;
	for (int i = 0; i <= arr.GetSize(); i++)
	{
		pDraw = new CLine(m_pView->color,m_pView->layer,ptshift,ptend);
		ptshift.y -= ht*shift_y;
		ptend.y -= ht*shift_y;
		pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDraw->GetColorRGB());
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pDraw);
		pGrp->GetHead()->AddUndo(pDraw);
	}
// Line vertical
	ptshift = pt;
	ptshift.x -= shift_indent;
	ptshift.y +=  ht*shift_y;
	ptend = ptshift;
	ptend.y -= ht*shift_y * no_arr;
	for (int i = 0; i < 3; i++)
	{
		pDraw = new CLine(m_pView->color,m_pView->layer,ptshift,ptend);
		ptend.x = ptshift.x += (ht * shift_x1) -5 ;
//		 += ht * shift_x1;
		pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDraw->GetColorRGB());
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pDraw);
		pGrp->GetHead()->AddUndo(pDraw);
		if(i == 1)
		{
			ptend.x = ptshift.x = hori_end;
		}
	}
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

}
