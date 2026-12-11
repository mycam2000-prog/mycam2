
// MyCAM2.h : MyCAM2 응용 프로그램에 대한 주 헤더 파일
//
#pragma once

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "resource.h"       // 주 기호입니다.
#include "ImageSelMfcBar.h"
#include "EnumPrinters.h"

//#define WM_USER_RUNCOMMAND	(WM_APP+1)
//#define WM_USER_INPUTDATA	(WM_APP+2)

// CMyCAM2App:
// 이 클래스의 구현에 대해서는 MyCAM2.cpp을 참조하십시오.
//

class CMyCAM2App : public CWinAppEx
{
public:
	CMyCAM2App();


// 재정의입니다.
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// 구현입니다.
	UINT  m_nAppLook;
	BOOL  m_bHiColorIcons;

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();

	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()

public:
//	CEnumPrinters	m_PrinterControl ;
//	void			SetPrintOrientation(int mode) ;
//	CString			GetDefaultPrinter() ;
//	bool			SetNewPrinter(int index) ;


	CImageSelBar& GetImageSelBar() { return m_imageSelBar; }
private:
	CImageSelBar m_imageSelBar;
    BOOL CheckDllVersions();
    CString GetDllVersion(LPCTSTR lpszPath);
//	virtual BOOL OnIdle(LONG lCount);
};

extern CMyCAM2App theApp;
