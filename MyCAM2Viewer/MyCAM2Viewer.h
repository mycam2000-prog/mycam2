#pragma once
#ifndef __AFXWIN_H__
    #error "include 'stdafx.h' before including this file for PCH"
#endif
#include "resource.h"

class CMyCAM2ViewerApp : public CWinApp
{
public:
    CMyCAM2ViewerApp();
    virtual BOOL InitInstance();
    virtual int  ExitInstance();
    DECLARE_MESSAGE_MAP()
private:
    ULONG_PTR m_gdiplusToken;
};

extern CMyCAM2ViewerApp theApp;
