#pragma once


// CIniWaterRegisDlg 대화 상자입니다.
#include "../mydraw/wiresetinfor.h"

class CWireSetInfor;
class CIniWaterRegisDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CIniWaterRegisDlg)

public:
	CIniWaterRegisDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
//	CIniWaterRegisDlg(CWireSetInfor * pOrigin,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CIniWaterRegisDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_INISET_WATERJET1 };

public:
	CWireSetInfor * m_pWInfor;
	void UpDate(BOOL bSave = FALSE);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CString m_0;
	CString m_1;
	CString m_2;
	CString m_3;
	CString m_4;
	CString m_5;
	CString m_6;
	CString m_7;
	CString m_8;
	CString m_9;
	virtual BOOL OnInitDialog();
};
