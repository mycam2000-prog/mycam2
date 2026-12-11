// CustomButton.cpp : implementation file
//

#include "stdafx.h"
//#include "CustButtonDemo.h"
#include "CustomButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCustomButton

CCustomButton::CCustomButton()
{
	//  Load the DLL we resently created...
	m_hModule = LoadLibrary(_T("CustButton.dll"));
	ASSERT(m_hModule);
}


CCustomButton::~CCustomButton()
{
	BOOL bSuccess;

	bSuccess = FreeLibrary(m_hModule);
	ASSERT(bSuccess);
}


BEGIN_MESSAGE_MAP(CCustomButton, CWnd)
	//{{AFX_MSG_MAP(CCustomButton)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CCustomButton message handlers
