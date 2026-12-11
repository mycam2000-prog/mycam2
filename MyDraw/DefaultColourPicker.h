#pragma once

#include "GenericPicker.h"

extern COLORREF GetDefaultColour (int nColour); //0-255, Autocad colours

class CPickerDefaultColour : public CGenericPicker
{
public:
    DECLARE_DYNCREATE(CPickerDefaultColour);

	int GetColour () const;
	void SetColour (int nColour);

public:

protected:
	virtual void	DrawSubItemTxt (CDC * pDC,CRect rect,UINT state,POINTS ptCur,CString strText);
	virtual void MeasureSubItem(CSize &mis);
	virtual void DrawSubItem(const DrawItemSubStruct &dis);
	virtual BOOL ShowDefaultItem () const;
	virtual int	GetColumns () const;
	virtual int	GetRows () const;
};