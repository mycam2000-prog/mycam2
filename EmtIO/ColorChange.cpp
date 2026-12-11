#include "StdAfx.h"
#include "ColorChange.h"


CColorChange::CColorChange(void)
{
}

CColorChange::CColorChange(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CRemoveElement"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
  CRect rect;
  pMainWnd->GetWindowRect(rect);

//	m_ColorBtn.Create(
//		(CPoint(rect.left, rect.bottom),pMainWnd->GetCurSel(),pMainWnd,0);
}

CColorChange::~CColorChange(void)
{
}
