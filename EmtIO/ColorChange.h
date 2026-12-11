#pragma once
#include "createdraw.h"
//#include "GenericPicker.h"
//#include "DefaultColourPicker.h"

class EMTIO_EXPORT CColorChange :	public CCreateDraw
{
public:
	CColorChange(void);
	CColorChange(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode=MISC_DEL);
	virtual ~CColorChange(void);

public:
//	CGenericPickerPopup m_ColorBtn;
//	CPickerDefaultColour m_ColorBtn;

};

