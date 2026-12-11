#pragma once

#include "resource.h"
#include "LangManager.h"
// CPropertyRapid dialog.
class CCl_Ele;
class CPropertyRapidDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPropertyRapidDlg)

public:
	CPropertyRapidDlg(int mode,CCl_Ele ** pEle,CWnd* pParent = NULL);   // standard constructor.
	virtual ~CPropertyRapidDlg();

// Dialog Data.
	enum { IDD = IDD_RAPIDINSERT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support.
	CCl_Ele ** m_pEle;
	int m_mode;
	DECLARE_MESSAGE_MAP()
public:
	int m_nBreak,m_nPauseCode;
	BOOL m_nGCode;
	CString m_szMisc;
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDestroy();
};
