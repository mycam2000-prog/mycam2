#pragma once
#include "CreateEditArray.h"
#include "DefaultColourPicker.h"

class CChangeColor : public CCreateEditArray
{
public:
	CChangeColor(void);
	CChangeColor(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CChangeColor(void);

	CPickerDefaultColour m_dlgColor;

	void Initial();
	void OnRButtonDown(UINT nFlags, CPoint point);
	void LoadColorDlg();
	CPickerDefaultColour * GetColorButton(){return & m_dlgColor;}
};

