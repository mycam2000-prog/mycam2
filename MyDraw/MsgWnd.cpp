#include "StdAfx.h"
#include "MsgWnd.h"


BEGIN_MESSAGE_MAP(CMsgWnd, CWnd)
    //{{AFX_MSG_MAP(CMsgWnd)
    //}}AFX_MSG_MAP
    ON_MESSAGE(WM_MSGWND, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMsgWnd)
END_MESSAGE_MAP()
CMsgWnd::CMsgWnd(void)
{
#ifdef _DEBUG
	m_hEmtIOMod = LoadLibrary(_T("emtiod.dll"));
#else
	m_hEmtIOMod = LoadLibrary(_T("emtio.dll"));
#endif
}


CMsgWnd::~CMsgWnd(void)
{
}

LRESULT CMsgWnd::OnMsgWnd(WPARAM wParam, LPARAM lParam)
{
    TRACE ("===> OnTESTMsg %d | %d\n", wParam, lParam);
    return 0;
}

void CMsgWnd::Initial(void)
{
	BOOL rt;
	rt = CreateEx(0, AfxRegisterWndClass(CS_GLOBALCLASS), _T(""), 0, 0, 0, 0, 0, 0, 0);
//	UINT nrtn = BDLL_SetHandle (GetSafeHwnd(), WM_AICMSG);
}
