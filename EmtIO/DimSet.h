#pragma once

// CDimSet 대화 상자입니다.
#include "resource.h"
#include "../mydraw/drawlinkProperty.h"
class EMTIO_EXPORT CDimSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDimSetDlg)

public:
	CDimSetDlg(CDrawLinkProperty * pArray,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDimSetDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIM_SET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CDrawLinkProperty * m_pArray;
	double m_dHgt;
	double m_dScale;
	virtual BOOL OnInitDialog();
};
