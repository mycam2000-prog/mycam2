#pragma once
#include <map>
#include <string>

#define LANG_KOREAN   0
#define LANG_ENGLISH  1
#define LANG_CHINESE  2
#define LANG_JAPANESE 3

class CLangManager
{
public:
	static CLangManager* GetInstance();
	static void DestroyInstance();

	int     GetLanguage() const { return m_nCurrentLang; }
	CString GetMenuItemString(LPCTSTR szText) const;
	bool    HasMenuItems() const { return !m_menuItemMap.empty(); }

private:
	CLangManager();
	void Refresh();
	bool LoadMenuItems(const CString& strPath);

	static CLangManager* m_pInstance;
	int  m_nCurrentLang;
	bool m_bLoaded;
	std::map<std::wstring, std::wstring> m_menuItemMap;
};

void ApplyDialogLabels(CWnd* pDlg);
