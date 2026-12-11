// MyComboBoxButton.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Mycam2.h"
#include "MyComboLineButton.h"
#include "MyComboLine.h"


/////////////////////////////////////////////////////////////////////
// CMyComboBoxButton
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CMyComboLineButton, CMFCToolBarComboBoxButton, 1)
CMyComboLineButton::CMyComboLineButton() : 
	CMFCToolBarComboBoxButton()
{
}

CMyComboLineButton::CMyComboLineButton(UINT uiId, int iImage, DWORD dwStyle, int iWidth) :
	CMFCToolBarComboBoxButton(uiId, iImage, dwStyle, iWidth)
{
}

CMyComboLineButton::~CMyComboLineButton()
{
}

// CMyComboBoxButton 멤버 함수


CComboBox* CMyComboLineButton::CreateCombo(CWnd* pWndParent, const CRect& rect)
{
	 
	CMyComboLine* pWndCombo = new CMyComboLine;
	if (!pWndCombo->Create(m_dwStyle, rect, pWndParent, m_nID))
	{
		delete pWndCombo;
		return NULL;
	}

	// VSCROLLBAR 보이기
	pWndCombo->SetMinVisibleItems(6);
	pWndCombo->SetDroppedWidth(100);
	return pWndCombo;
}



/////////////////////////////////////////////////////////////////////
// CMyComboLineWidthButton
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CMyComboLineWidthButton, CMFCToolBarComboBoxButton, 1)
CMyComboLineWidthButton::CMyComboLineWidthButton() : 	CMFCToolBarComboBoxButton()
{
}

CMyComboLineWidthButton::CMyComboLineWidthButton(UINT uiId, int iImage, DWORD dwStyle, int iWidth) :CMFCToolBarComboBoxButton(uiId, iImage, dwStyle, iWidth)
{
}

CMyComboLineWidthButton::~CMyComboLineWidthButton()
{
}

// CMyComboBoxButton 멤버 함수


CComboBox* CMyComboLineWidthButton::CreateCombo(CWnd* pWndParent, const CRect& rect)
{
	 
	CMyComboLineWidth* pWndCombo = new CMyComboLineWidth;
	if (!pWndCombo->Create(m_dwStyle, rect, pWndParent, m_nID))
	{
		delete pWndCombo;
		return NULL;
	}

	// VSCROLLBAR 보이기
	pWndCombo->SetMinVisibleItems(20);

	return pWndCombo;
}



/////////////////////////////////////////////////////////////////////
// CMyComboColorButton
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CMyComboColorButton, CMFCToolBarComboBoxButton, 1)
CMyComboColorButton::CMyComboColorButton() : 	CMFCToolBarComboBoxButton()
{
}

CMyComboColorButton::CMyComboColorButton(UINT uiId, int iImage, DWORD dwStyle, int iWidth) :CMFCToolBarComboBoxButton(uiId, iImage, dwStyle, iWidth)
{
}

CMyComboColorButton::~CMyComboColorButton()
{
}

// CMyComboBoxButton 멤버 함수


CComboBox* CMyComboColorButton::CreateCombo(CWnd* pWndParent, const CRect& rect)
{
	 
	CMyComboColor* pWndCombo = new CMyComboColor;
	if (!pWndCombo->Create(m_dwStyle, rect, pWndParent, m_nID))
	{
		delete pWndCombo;
		return NULL;
	}

	// VSCROLLBAR 보이기
	pWndCombo->SetMinVisibleItems(20);

	return pWndCombo;
}


/////////////////////////////////////////////////////////////////////
// CMyComboLayer
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CMyComboLayerButton, CMFCToolBarComboBoxButton, 1)
CMyComboLayerButton::CMyComboLayerButton() : 	CMFCToolBarComboBoxButton()
{
}

CMyComboLayerButton::CMyComboLayerButton(UINT uiId, int iImage, DWORD dwStyle, int iWidth) :CMFCToolBarComboBoxButton(uiId, iImage, dwStyle, iWidth)
{
}

CMyComboLayerButton::~CMyComboLayerButton()
{
}

// CMyComboBoxButton 멤버 함수


CComboBox* CMyComboLayerButton::CreateCombo(CWnd* pWndParent, const CRect& rect)
{
	 
	CMyComboLayer* pWndCombo = new CMyComboLayer;
	if (!pWndCombo->Create(m_dwStyle, rect, pWndParent, m_nID))
	{
		delete pWndCombo;
		return NULL;
	}

	// VSCROLLBAR 보이기
	pWndCombo->SetMinVisibleItems(5);

	return pWndCombo;
}

