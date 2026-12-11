// NC2DXF.cpp : implementation file.
//

#include "stdafx.h"
#include "NC2DXF.h"

#include "resource.h"
#include "LangApply.h"

// CNC2DXF

IMPLEMENT_DYNAMIC(CNC2DXF, CFileDialog)

CNC2DXF::CNC2DXF(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName,
		DWORD dwFlags, LPCTSTR lpszFilter, CWnd* pParentWnd) :
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
	m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_NC2DXF);

}

CNC2DXF::~CNC2DXF()
{
}


BEGIN_MESSAGE_MAP(CNC2DXF, CFileDialog)
END_MESSAGE_MAP()



// CNC2DXF message handlers.




BOOL CNC2DXF::OnInitDialog()
{
	CFileDialog::OnInitDialog();

	// TODO:  Add extra initialization here.

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}
