#pragma once
#include "resource.h"
#include "ComboBlockName.h"
#include "blockdraw.h"


// CBlockDlg 대화 상자입니다.
class CDrawLinkArray;
class CBlockDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CBlockDlg)

public:
	CBlockDlg(CDrawLinkArray * pArr,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CBlockDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLGBLOCK };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

protected:
//	CComboBlockName m_ComboBlock;
//	CBlockDraw m_DIBStaticCtrl;
	CDrawLinkArray * m_pArr;
public:
	virtual BOOL OnInitDialog();
	double m_x,m_y,m_z;
	BOOL m_radio;
};
