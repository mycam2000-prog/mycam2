#pragma once

#include "resource.h"
#include "../interface/customradio/CRadioGroup.h"
#include "../interface/customradio/CCustomIconButton.h"
// CKMT_Dlg 대화 상자입니다.
#include "KMDGeneralDlg.h"
#include "KMDSpecial_1.h"
#include "KMDSpecial_2.h"

#define		WM_APP_KMT			( WM_APP + 04120 )

#define MODE_NORMAL 0
#define MODE_SPECIAL_1 1
#define MODE_SPECIAL_2 2

class CKMDGeneralDlg;
class CKMT_Dlg : public CDialogEx
{
	DECLARE_DYNAMIC(CKMT_Dlg)

public:
	CKMT_Dlg(double * pData,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CKMT_Dlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_KMD_DLG };

	CRadioGroup m_Group_0,m_Group_1;
	CCustomIconButton m_Radio_0;
	CCustomIconButton m_Radio_1;

	CCustomIconButton m_Radio_2;
	CCustomIconButton m_Radio_3;
	CCustomIconButton m_Radio_4;
	CCustomIconButton m_Radio_5;

	int m_type_0,m_type_1,m_type_2,m_type_3;
	double * m_pData;
protected:

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

#define ARR_0 0   // type
#define ARR_0_S ARR_0+1

#define ARR_0_A ARR_0+1   // 윤곽
#define ARR_0_B ARR_0+2   // 윤곽
#define ARR_0_C ARR_0+3   // 윤곽
#define ARR_0_D ARR_0+4   // 윤곽

#define ARR_0_SHARE_A 5   // 공용
#define ARR_0_SHARE_B ARR_0_SHARE_A + 1   // 공용
#define ARR_0_SHARE_C ARR_0_SHARE_A + 2   // 공용
#define ARR_0_SHARE_D ARR_0_SHARE_A + 3   // 공용
#define ARR_0_MAX 10 // type
#define ARR_0_ORG ARR_0_MAX-1 // type

#define  ARR_1 ARR_0_MAX
#define ARR_1_HT ARR_1+1
#define ARR_1_ANG ARR_1+2
#define ARR_1_WD ARR_1+3
#define ARR_1_FIL ARR_1+4

#define ARR_2 20  // type
#define ARR_2_HEIGHT ARR_2+1  // share 1 높이
#define ARR_2_GUIDE_RAD ARR_2+2  // share 1 높이
#define ARR_2_TAP_LNG ARR_2+3  // share 1 높이
#define ARR_2_TAP_ANG ARR_2+4  // share 1 높이
#define ARR_2_1 ARR_2 + 5

#define TAB_MODE_0 0
#define TAB_MODE_1 1
#define TAB_MODE_2 2

#define TAB_MODE_2_7 7

#define POSI_PRESS 1
#define POSI_SHARE 7
#define POSI_TERMINAL POSI_SHARE + 6
#define POSI_FORM POSI_TERMINAL + 5



	CKMDGeneralDlg m_GeneralDlg;
	CKMDSpecial_1 m_SpecialDlg_1;
	CKMDSpecial_2 m_SpecialDlg_2;

	DECLARE_MESSAGE_MAP()
public:
	void SavePress(int nTab);
	void SavePressSpecial(int nTab);
	void SavePressSpecial2(int nTab);

	afx_msg void OnGroup_0();
	afx_msg void OnGroup_1();
	afx_msg LRESULT OnSetMode(WPARAM wParam, LPARAM lParam);
	bool GetFolder(CString & folderpath, const wchar_t* szCaption = NULL, HWND hOwner = NULL);
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	double m_1_0,m_1_1,m_1_2,m_1_3,m_1_4,m_t1_0,m_t1_1,m_t1_2,m_Org;
	double m_2_0,m_2_1,m_2_2,m_2_3,m_t2_0,m_t2_1,m_t2_2,m_t2_3,m_t2_4;
	double m_3_0,m_3_1,m_3_2,m_3_3,m_3_10,m_3_11,m_3_12,m_3_13;
	int m_nNoTab;
	CString IncreaseFileName(CString strFile);

	afx_msg void OnBnClickedOk();
	afx_msg void OnPaint();
	CString m_sFolder_f,m_sFolder_m;
	afx_msg void OnClickedBtnFolderF();
	afx_msg void OnClickedBtnFolderF2();
	CString m_szFilename;
	afx_msg void OnClickedLoadDataKmt();
	CString RemoveSlash(CString strOrg);
	CTabCtrl m_Tab;
	afx_msg void OnSelchangeTabKmd(NMHDR *pNMHDR, LRESULT *pResult);
};
