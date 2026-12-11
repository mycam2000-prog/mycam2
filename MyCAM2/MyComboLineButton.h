#pragma once



/////////////////////////////////////////////////////////////
// CMyComboBoxButton 명령 대상입니다.
/////////////////////////////////////////////////////////////
class CMyComboLineButton : public CMFCToolBarComboBoxButton
{
	DECLARE_SERIAL(CMyComboLineButton)

public:
	CMyComboLineButton();
	CMyComboLineButton(UINT uiID, int iImage, DWORD dwStyle = CBS_DROPDOWNLIST, int iWidth = 0);
	virtual ~CMyComboLineButton();

public:
// Overrides:
	virtual CComboBox* CreateCombo(CWnd* pWndParent, const CRect& rect);
};


/////////////////////////////////////////////////////////////
// CMyComboLineWidthButton 명령 대상입니다.
/////////////////////////////////////////////////////////////
class CMyComboLineWidthButton : public CMFCToolBarComboBoxButton
{
	DECLARE_SERIAL(CMyComboLineWidthButton)

public:
	CMyComboLineWidthButton();
	CMyComboLineWidthButton(UINT uiID, int iImage, DWORD dwStyle = CBS_DROPDOWNLIST, int iWidth = 0);
	virtual ~CMyComboLineWidthButton();

public:
// Overrides:
	virtual CComboBox* CreateCombo(CWnd* pWndParent, const CRect& rect);
};

/////////////////////////////////////////////////////////////
// CMyComboColorButton 명령 대상입니다.
/////////////////////////////////////////////////////////////
class CMyComboColorButton : public CMFCToolBarComboBoxButton
{
	DECLARE_SERIAL(CMyComboColorButton)

public:
	CMyComboColorButton();
	CMyComboColorButton(UINT uiID, int iImage, DWORD dwStyle = CBS_DROPDOWNLIST, int iWidth = 0);
	virtual ~CMyComboColorButton();

public:
// Overrides:
	virtual CComboBox* CreateCombo(CWnd* pWndParent, const CRect& rect);
};

/////////////////////////////////////////////////////////////
// CMyComboLayer 명령 대상입니다.
/////////////////////////////////////////////////////////////
class CMyComboLayerButton : public CMFCToolBarComboBoxButton
{
	DECLARE_SERIAL(CMyComboLayerButton)

public:
	CMyComboLayerButton();
	CMyComboLayerButton(UINT uiID, int iImage, DWORD dwStyle = CBS_DROPDOWNLIST, int iWidth = 0);
	virtual ~CMyComboLayerButton();

public:
// Overrides:
	virtual CComboBox* CreateCombo(CWnd* pWndParent, const CRect& rect);
};



