#pragma once


// CBlockInsertDlg 대화 상자입니다.
#include "resource.h"
#include "ComboBlockName.h"
#include "blockdraw.h"

class CDrawLinkArray;
class CBlockInsertDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CBlockInsertDlg)

public:
	CBlockInsertDlg(CDrawLinkArray * pArr,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CBlockInsertDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLGINSERT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
protected:
	CDrawLinkArray * m_pArr;
	CBitmap m_bitmap;             // The background bitmap
	CSize m_sizeImage;            // Cache the image size;
	CDrawLinkProperty * m_pBlock;

public:
	virtual BOOL OnInitDialog();
	BOOL m_bBasePt,m_bScale,m_bRotate;
	double m_dPosiX;
	double m_dPosiY;
	double m_dPosiZ;
	CButton m_CtrlRotate;
	CButton m_CtrlScale;
	CButton m_CtrlBase;
	double m_dRotate;
	double m_dScaleX;
	double m_dScaleY;
	double m_dScaleZ;

	BOOL m_bExplode;
	CComboBlockName m_ComboBlock;
	CBlockDraw m_DIBStaticCtrl;

	CDrawLinkProperty * GetBlock(){return m_pBlock;}
	afx_msg void OnClickedChkBlkRotate();
	afx_msg void OnClickedChkBlkScale();
	afx_msg void OnSelchangeCmbList();
	afx_msg void OnClickedChkBlkBasept();
	afx_msg void OnDestroy();
};
