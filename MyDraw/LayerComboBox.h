#pragma once
#include "afxwin.h"
class CLayerComboBox :	public CComboBox
{
public:
	CLayerComboBox(void);
	~CLayerComboBox(void);

public:
	CImageList* GetImageList() { return m_pImageList; }
	void SetImageList(CImageList* pImageList) { m_pImageList = pImageList; }

protected:
	CImageList* m_pImageList;

public:
	virtual void DrawItem(LPDRAWITEMSTRUCT /*lpDrawItemStruct*/);
};

