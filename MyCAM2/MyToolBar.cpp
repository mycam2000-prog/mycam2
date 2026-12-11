// MyToolBar.cpp : implementation file.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "MyToolBar.h"
#include "LangManager.h"
#include "LangApply.h"


// CMyToolBar

IMPLEMENT_DYNAMIC(CMyToolBar, CMFCToolBar)

CMyToolBar::CMyToolBar()
{

}

CMyToolBar::~CMyToolBar()
{
}


BEGIN_MESSAGE_MAP(CMyToolBar, CMFCToolBar)
	ON_WM_RBUTTONDOWN()
	ON_WM_HELPINFO()
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTW, 0, 0xFFFF, &CMyToolBar::OnToolTipText)
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTA, 0, 0xFFFF, &CMyToolBar::OnToolTipText)
END_MESSAGE_MAP()



// CMyToolBar message handlers.




void CMyToolBar::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call the base class.
	return;
	CMFCToolBar::OnRButtonDown(nFlags, point);
}


BOOL CMyToolBar::OnHelpInfo(HELPINFO* pHelpInfo)
{
	return CMFCToolBar::OnHelpInfo(pHelpInfo);
}

BOOL CMyToolBar::OnToolTipText(UINT, NMHDR* pNMHDR, LRESULT* pResult)
{
	ASSERT(pNMHDR->idFrom > 0);
	TOOLTIPTEXTA* pTTTA = (TOOLTIPTEXTA*)pNMHDR;
	TOOLTIPTEXTW* pTTTW = (TOOLTIPTEXTW*)pNMHDR;
	UINT_PTR nIDFrom = pNMHDR->idFrom - 1;
TRACE(_T("OnToolTipText pNMHDR->idFrom = %d\n"),pNMHDR->idFrom);
	if ((pNMHDR->code == TTN_NEEDTEXTA && (pTTTA->uFlags & TTF_IDISHWND)) ||
		(pNMHDR->code == TTN_NEEDTEXTW && (pTTTW->uFlags & TTF_IDISHWND)))
	{
		return FALSE;
	}

	UINT nCmdID = 0;
	int nCount = GetCount();
	if ((int)nIDFrom >= 0 && (int)nIDFrom < nCount)
	{
		CMFCToolBarButton* pBtn = GetButton((int)nIDFrom);
		if (pBtn) nCmdID = pBtn->m_nID;
	}
	else
	{
		nCmdID = (UINT)nIDFrom;
	}

	if (nCmdID == 0) return FALSE;

	m_strTooltip.Empty();

	CLangManager* pLM = CLangManager::GetInstance();
	if (pLM && pLM->GetLanguage() != LANG_KOREAN && pLM->HasCommandStrings())
	{
		LPCTSTR szSym = FindSymbolByCmd(nCmdID);
		if (szSym)
		{
			CString strStatus  = pLM->GetCommandString(szSym, false);
			CString strTooltip = pLM->GetCommandString(szSym, true);
			if (!strStatus.IsEmpty() || !strTooltip.IsEmpty())
				m_strTooltip = strTooltip + _T("\n") + strStatus;
		}
	}

	if (m_strTooltip.IsEmpty())
	{
		CString strFull;
		strFull.LoadString(nCmdID);
		int nIdx = strFull.Find(_T('\n'));
		if (nIdx >= 0)
			m_strTooltip = strFull.Mid(nIdx + 1) + _T("\n") + strFull.Left(nIdx);
		else
			m_strTooltip = strFull;
	}

	if (m_strTooltip.IsEmpty()) return FALSE;

	// Split "title\ndescription" and set description separately
	// so CMFCToolTipCtrl draws the title in bold (m_bBoldLabel)
	CString strTitle = m_strTooltip;
	CString strDesc;
	int nNL = m_strTooltip.Find(_T('\n'));
	if (nNL >= 0)
	{
		strTitle = m_strTooltip.Left(nNL);
		strDesc  = m_strTooltip.Mid(nNL + 1);
	}
	CMFCToolTipCtrl* pTip = DYNAMIC_DOWNCAST(CMFCToolTipCtrl, CWnd::FromHandle(pNMHDR->hwndFrom));
	if (pTip && !strDesc.IsEmpty())
		pTip->SetDescription(strDesc);

	if (pNMHDR->code == TTN_NEEDTEXTW)
	{
		lstrcpyn(pTTTW->szText, strTitle, _countof(pTTTW->szText));
		pTTTW->lpszText = pTTTW->szText;
	}
	else
	{
		WideCharToMultiByte(CP_ACP, 0, strTitle, -1, pTTTA->szText, _countof(pTTTA->szText), NULL, NULL);
		pTTTA->lpszText = pTTTA->szText;
	}

	*pResult = 0;
	return TRUE;
}

INT_PTR CMyToolBar::OnToolHitTest(CPoint point, TOOLINFO* pTI) const
{
	INT_PTR nHit = CMFCToolBar::OnToolHitTest(point, pTI);
	if (nHit < 0 || pTI == nullptr) return nHit;

	CLangManager* pLM = CLangManager::GetInstance();
	if (!pLM || pLM->GetLanguage() == LANG_KOREAN || !pLM->HasCommandStrings())
		return nHit;

	CMFCToolBarButton* pBtn = GetButton((int)nHit);
	if (!pBtn || pBtn->m_nID == 0) return nHit;

	LPCTSTR szSym = FindSymbolByCmd(pBtn->m_nID);
	if (!szSym) return nHit;

	m_strTooltip = pLM->GetCommandString(szSym, true);
	if (m_strTooltip.IsEmpty()) return nHit;

	pTI->lpszText = const_cast<LPTSTR>(m_strTooltip.GetString());

	return nHit;
}
