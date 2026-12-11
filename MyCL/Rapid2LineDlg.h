#pragma once


// CRapid2LineDlg dialog.

#include "resource.h"
class CRapid2LineDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CRapid2LineDlg)

public:
	CRapid2LineDlg(CWnd* pParent = NULL);   // standard constructor.
	virtual ~CRapid2LineDlg();

// Dialog Data.
	enum { IDD = IDD_RAPDI2LINE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CString m_sz1stCode;
	CString m_szCode2nd;
	CString m_szCode3rd;
	CString m_szLng2nd;
	CString m_szLng3rd;
	int m_nAxis;
};
