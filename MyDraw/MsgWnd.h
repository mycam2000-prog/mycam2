#pragma once
#include "afxwin.h"

#define WM_MSGWND WM_USER+2130

class DRAW_EXPORT CMsgWnd :	public CWnd
{
public:
	CMsgWnd(void);
	virtual ~CMsgWnd(void);

	HMODULE m_hEmtIOMod;
protected:
	void Initial(void);
  LRESULT OnMsgWnd(WPARAM wParam, LPARAM lParam);
  DECLARE_MESSAGE_MAP()
};

