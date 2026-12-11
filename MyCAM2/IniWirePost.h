#pragma once

#include "../Interface/VC/globalarr.h"
// CIniWirePost 대화 상자입니다.

class CIniWirePost : public CDialogEx
{
	DECLARE_DYNAMIC(CIniWirePost)

public:
	CIniWirePost(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CIniWirePost();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_INI_POST };

protected:
	void SavePostName(UINT id,CString strFile);
	void SaveDirectory(UINT id,CString strFile);
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	afx_msg void OnLoadPostName(UINT nID);

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	int m_iExt;
	void UpDate(double * pdoubleArr,BOOL bSave = FALSE);
	afx_msg void OnDestroy();
	CString m_name[NO_MACHINE_NO];
	CString m_name_5,m_szconcaveTxt,m_szconcaveRad,m_szconvexTxt,m_szconvexRad;
	double m_dWireDia;
	double m_lngshort; //g_GetLength_Short();
};
