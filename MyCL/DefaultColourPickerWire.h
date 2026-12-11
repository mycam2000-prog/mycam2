#pragma once

#include "GenericPickerwire.h"

extern COLORREF GetDefaultColour (int nColour); //0-255, Autocad colours

class CPickerDefaultColourWire : public CGenericPickerWire
{
public:
    DECLARE_DYNCREATE(CPickerDefaultColourWire);

	int GetColour () const;
	void SetColour (int nColour);

protected:
	virtual void	DrawSubItemTxt (CDC * pDC,CRect rect,UINT state,POINTS ptCur,CString strText);
	virtual void MeasureSubItem(CSize &mis);
	virtual void DrawSubItem(const DrawItemSubStruct &dis);
	virtual BOOL ShowDefaultItem () const;
	virtual int	GetColumns () const;
	virtual int	GetRows () const;
};