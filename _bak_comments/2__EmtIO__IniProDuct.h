#pragma once

#include "resource.h"

// CIniProDuct ��ȭ �����Դϴ�.

class CIniProduct : public CDialogEx
{
	DECLARE_DYNAMIC(CIniProduct)

public:
	CIniProduct(CWnd* pParent = NULL);   // ǥ�� �������Դϴ�.
	virtual ~CIniProduct();

// ��ȭ ���� �������Դϴ�.
	enum { IDD = IDD_INIT_PRODUCT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV �����Դϴ�.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	double m_TaperHt;
	double m_ProductHt;
	double m_WireDia;
};
