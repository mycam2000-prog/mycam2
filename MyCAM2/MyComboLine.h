#pragma once


/////////////////////////////////////////////////////////////
// CMyComboLine
/////////////////////////////////////////////////////////////
class CMyComboLine : public CComboBox
{
	DECLARE_DYNAMIC(CMyComboLine)

public:
	CMyComboLine();
	virtual ~CMyComboLine();

protected:
	void			InitImgList();

protected:
	DECLARE_MESSAGE_MAP()

public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);

protected:
	CImageList		m_ilCombo;
};


/////////////////////////////////////////////////////////////
// CMyComboLineWidth
/////////////////////////////////////////////////////////////
class CMyComboLineWidth : public CComboBox
{
	DECLARE_DYNAMIC(CMyComboLineWidth)

public:
	CMyComboLineWidth();
	virtual ~CMyComboLineWidth();

protected:
	void			InitImgList();

protected:
	DECLARE_MESSAGE_MAP()

public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);

protected:
	CImageList		m_ilCombo;
};


/////////////////////////////////////////////////////////////
// CMyComboColor
/////////////////////////////////////////////////////////////
class CMyComboColor : public CComboBox
{
	DECLARE_DYNAMIC(CMyComboColor)

public:
	CMyComboColor();
	virtual ~CMyComboColor();

protected:
	void			InitImgList();

protected:
	DECLARE_MESSAGE_MAP()

public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);

protected:
	CImageList		m_ilCombo;
};


/////////////////////////////////////////////////////////////
// CMyComboLayer
/////////////////////////////////////////////////////////////
class CMyComboLayer : public CComboBox
{
	DECLARE_DYNAMIC(CMyComboLayer)

public:
	CMyComboLayer();
	virtual ~CMyComboLayer();

protected:
	void			InitImgList();

protected:
	DECLARE_MESSAGE_MAP()

public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);

protected:
	CImageList		m_ilCombo;
};

