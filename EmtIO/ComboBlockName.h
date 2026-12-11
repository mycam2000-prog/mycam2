#pragma once


// CComboBlockName

class CComboBlockName : public CComboBox
{
	DECLARE_DYNAMIC(CComboBlockName)

public:
	CComboBlockName();
	virtual ~CComboBlockName();

protected:
	DECLARE_MESSAGE_MAP()
public:
//	virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
};


