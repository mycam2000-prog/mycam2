// LangManager.h : Multi-language support for MyCL dialogs
// Mirrors the MyCAM2 LangManager pattern: the [MENU_ITEM] section of
// <exe dir>\Lang\<lang>.lng maps "Korean source text" -> "translated text".
// ApplyDialogLabels(this) replaces every child control's text (and the
// dialog caption) using that map. If the current language is Korean, or
// no translation file/entry exists, the original text is left untouched.
#pragma once
#include <map>
#include <string>

#ifndef LANG_KOREAN
#define LANG_KOREAN   0
#endif
#ifndef LANG_ENGLISH
#define LANG_ENGLISH  1
#endif
#ifndef LANG_CHINESE
#define LANG_CHINESE  2
#endif
#ifndef LANG_JAPANESE
#define LANG_JAPANESE 3
#endif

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
