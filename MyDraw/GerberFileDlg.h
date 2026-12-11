#ifndef __CGerberFileDlg__
#define __CGerberFileDlg__
// GerberFileDlg.h : header file
//
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CGerberFileDlg dialog
#include "resource.h"

class CGerberFileDlg : public CFileDialog
{
	DECLARE_DYNAMIC(CGerberFileDlg)

public:
	CGerberFileDlg(BOOL bOpenFileDialog, // TRUE for FileOpen, FALSE for FileSaveAs
		LPCTSTR lpszDefExt = NULL,
		LPCTSTR lpszFileName = NULL,
		DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		LPCTSTR lpszFilter = NULL,
		CWnd* pParentWnd = NULL);

// Dialog Data
	//{{AFX_DATA(CGearDlg)
	enum { IDD = IDD_FILEOPENGERBER };
	double	m_dTol;
	//}}AFX_DATA

public:
  BOOL m_bMetric;
	double m_dCircleTol;
	BOOL m_nDecimalNo3;
	BOOL m_bNoVector;
protected:
	//{{AFX_MSG(CGerberFileDlg)
	afx_msg void OnMetric();
	afx_msg void OnDecimal();
	virtual BOOL OnInitDialog();
	afx_msg void OnNovector();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
#endif
