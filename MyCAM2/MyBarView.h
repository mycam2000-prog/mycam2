#pragma once

#include "resource.h"
#include "Mylogdlg.h"


// CMyBarView

class CMyBarView : public CDockablePane
{
	DECLARE_DYNAMIC(CMyBarView)

public:
	CMyBarView();
	virtual ~CMyBarView();

	void AdjustLayout();
	
protected:
public:
	CMyLogDlg		m_ctrlMyBar;

protected:
	DECLARE_MESSAGE_MAP()
public:
	CMyLogDlg * GetMsgDialogBox(){return &m_ctrlMyBar;}
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


