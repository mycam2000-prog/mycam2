// LangManager.cpp : Multi-language support for MyDraw dialogs
#include "stdafx.h"
#include "LangManager.h"
#include <vector>
#include <sstream>

CLangManager* CLangManager::m_pInstance = NULL;

CLangManager* CLangManager::GetInstance()
{
	if (!m_pInstance) m_pInstance = new CLangManager();
	m_pInstance->Refresh();
	return m_pInstance;
}

void CLangManager::DestroyInstance()
{
	delete m_pInstance;
	m_pInstance = NULL;
}

CLangManager::CLangManager() : m_nCurrentLang(LANG_KOREAN), m_bLoaded(false)
{
}

void CLangManager::Refresh()
{
	int nLang = LANG_KOREAN;
	CWinApp* pApp = AfxGetApp();
	if (pApp) nLang = pApp->GetProfileInt(_T("Settings"), _T("Language"), LANG_KOREAN);

	if (m_bLoaded && nLang == m_nCurrentLang) return;

	m_menuItemMap.clear();
	m_nCurrentLang = nLang;
	m_bLoaded = true;

	if (nLang == LANG_KOREAN) return;

	LPCTSTR szFile = NULL;
	switch (nLang)
	{
	case LANG_ENGLISH:   szFile = _T("en.lng"); break;
	case LANG_CHINESE:   szFile = _T("zh.lng"); break;
	case LANG_JAPANESE:  szFile = _T("ja.lng"); break;
	default: return;
	}

	TCHAR szExe[MAX_PATH] = { 0 };
	::GetModuleFileName(NULL, szExe, MAX_PATH);
	CString strDir = szExe;
	int n = strDir.ReverseFind(_T('\\'));
	if (n >= 0) strDir = strDir.Left(n);

	LoadMenuItems(strDir + _T("\\Lang\\") + szFile);
}

bool CLangManager::LoadMenuItems(const CString& strPath)
{
	FILE* fp = NULL;
	if (_tfopen_s(&fp, strPath, _T("rb")) != 0 || !fp)
		return false;

	fseek(fp, 0, SEEK_END);
	long nBytes = ftell(fp);
	fseek(fp, 0, SEEK_SET);

	std::vector<char> buf(nBytes + 2, 0);
	fread(&buf[0], 1, nBytes, fp);
	fclose(fp);

	unsigned char* pb = (unsigned char*)&buf[0];
	const wchar_t* pData;
	size_t nChars;
	if (nBytes >= 2 && pb[0] == 0xFF && pb[1] == 0xFE)
	{
		pData = (const wchar_t*)(pb + 2);
		nChars = (nBytes - 2) / 2;
	}
	else
	{
		pData = (const wchar_t*)pb;
		nChars = nBytes / 2;
	}

	std::wstring content(pData, nChars);
	std::wistringstream ss(content);
	std::wstring line;
	enum { SEC_NONE, SEC_MENU_ITEM, SEC_EMTIO_STRINGTABLE, SEC_MYCL_STRINGTABLE } nSection = SEC_NONE;

	while (std::getline(ss, line))
	{
		if (!line.empty() && line[line.size() - 1] == L'\r') line.erase(line.size() - 1);
		if (line.empty()) continue;
		if (line[0] == L';' || line[0] == L'#') continue;

		if (line[0] == L'[')
		{
			if (line.find(L"[MENU_ITEM]") != std::wstring::npos) nSection = SEC_MENU_ITEM;
			else if (line.find(L"[EMTIO_STRINGTABLE]") != std::wstring::npos) nSection = SEC_EMTIO_STRINGTABLE;
			else if (line.find(L"[MYCL_STRINGTABLE]") != std::wstring::npos) nSection = SEC_MYCL_STRINGTABLE;
			else nSection = SEC_NONE;
			continue;
		}
		if (nSection == SEC_NONE) continue;

		size_t pos = line.find(nSection == SEC_MENU_ITEM ? L'=' : L'\t');
		if (pos == std::wstring::npos) continue;

		std::wstring key = line.substr(0, pos);
		std::wstring val = line.substr(pos + 1);

		std::wstring result;
		result.reserve(val.size());
		for (size_t i = 0; i < val.size(); ++i)
		{
			if (val[i] == L'\\' && i + 1 < val.size())
			{
				if (val[i + 1] == L't') { result += L'\t'; ++i; continue; }
				if (val[i + 1] == L'n') { result += L'\n'; ++i; continue; }
			}
			result += val[i];
		}
		m_menuItemMap[key] = result;
	}
	return !m_menuItemMap.empty();
}

CString CLangManager::GetMenuItemString(LPCTSTR szText) const
{
	std::map<std::wstring, std::wstring>::const_iterator it = m_menuItemMap.find(szText);
	if (it != m_menuItemMap.end()) return CString(it->second.c_str());

	CString strText(szText);
	int nLen = strText.GetLength();
	int nEnd = nLen;
	if (nEnd > 0 && strText[nEnd - 1] == _T(':')) --nEnd;
	int nTrim = nEnd;
	while (nTrim > 0 && strText[nTrim - 1] == _T(' ')) --nTrim;

	if (nTrim > 0 && nTrim < nLen)
	{
		it = m_menuItemMap.find((LPCTSTR)strText.Left(nTrim));
		if (it != m_menuItemMap.end())
			return CString(it->second.c_str()) + strText.Mid(nTrim);
	}

	return CString();
}

void ApplyDialogLabels(CWnd* pDlg)
{
	if (!pDlg) return;
	CLangManager* pLM = CLangManager::GetInstance();
	if (!pLM->HasMenuItems()) return;

	CString cap;
	pDlg->GetWindowText(cap);
	if (!cap.IsEmpty())
	{
		CString tr = pLM->GetMenuItemString(cap);
		if (!tr.IsEmpty()) pDlg->SetWindowText(tr);
	}

	CWnd* pChild = pDlg->GetWindow(GW_CHILD);
	while (pChild)
	{
		CString text;
		pChild->GetWindowText(text);
		if (!text.IsEmpty())
		{
			CString tr = pLM->GetMenuItemString(text);
			if (!tr.IsEmpty()) pChild->SetWindowText(tr);
		}
		pChild = pChild->GetNextWindow();
	}
}
