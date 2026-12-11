#pragma once

#include "resource.h"

// CIniProDuct dialog.

class CIniProduct : public CDialogEx
{
	DECLARE_DYNAMIC(CIniProduct)

public:
	CIniProduct(CWnd* pParent = NULL);   // standard constructor.
	virtual ~CIniProduct();

// Dialog Data.
	enum { IDD = IDD_INIT_PRODUCT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	double m_TaperHt;
	double m_ProductHt;
	double m_WireDia;
};
