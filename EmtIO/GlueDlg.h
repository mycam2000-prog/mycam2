#pragma once

#include "resource.h"
// CGlueDlg 대화 상자입니다.

class  EMTIO_EXPORT CGlueDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CGlueDlg)

public:
	CGlueDlg(int feed=0,CString stlng=_T(""),CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CGlueDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_GLUESET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	int m_feed;
	double m_length;
	virtual BOOL OnInitDialog();
	afx_msg void OnEnChangeGlueLength();
//	CString m_stOn;
	double m_dAxisX;
	double m_dAxisY;
	CString m_stGlueOn;
	CString m_stGlueOff;
	afx_msg void OnBnClickedOk();
};
