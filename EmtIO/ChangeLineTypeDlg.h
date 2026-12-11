#pragma once
#include "resource.h"


// CChangeLineTypeDlg 대화 상자입니다.

class CChangeLineTypeDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CChangeLineTypeDlg)

public:
	CChangeLineTypeDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CChangeLineTypeDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_CHANGE_LINETYPE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	int m_nLType,m_nLWidth;
};
