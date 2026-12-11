#pragma once
#include "Resource.h"
#include "LangManager.h"


// CWireChangeBreak dialog.

class CWireChangeBreak : public CDialogEx
{
	DECLARE_DYNAMIC(CWireChangeBreak)

public:
	CWireChangeBreak(CWnd* pParent = NULL);   // standard constructor.
	virtual ~CWireChangeBreak();

// Dialog Data.
	enum { IDD = IDD_WIRE_CHANGE_BREAK };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	BOOL m_nType;
	BOOL m_bAll;
	afx_msg void OnDestroy();
};
