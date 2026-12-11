#pragma once

typedef struct tag_CUTNO_DATA {
	unsigned short noCutGrid;
	unsigned short noCut;
	unsigned short Matrial;
	unsigned short Thick;
	unsigned short Mach;
}NO_CUT_DATA;


#include "resource.h"
#include "EditableListBox.h"
#include "DefaultColourPicker.h"
// CWaterJetCondDlg 대화 상자입니다.
#include "cl_group.h"
//#include "WireSetInfor.h"
#define NO_MACH_WATER 0

#define PRECISION_PRESS 0
#define MIDDLE_PRESS 1
#define MARKING_PRESS 2
#define HIGH_PRESS 3
#define COSTOM_PRESS 4

class CWireSetInfor;
class DRAW_EXPORT CWaterJetCondDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CWaterJetCondDlg)

public:
	CWaterJetCondDlg(CWireSetInfor * pOrigin, CWireData * pData,CString sName, int iMode, int nClose ,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CWaterJetCondDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WATERJET };
	CEditableListBox m_ListEditable;
//	CComboBox	m_nComboThick;
//	CComboBox	m_nComboMach;
//	CComboBox m_nComboMatrial;

protected:
	CPickerDefaultColour * GetColorButton(){return & m_ColorButton;}
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	// Generated message map functions
	//{{AFX_MSG(CWireSetDlg)
	void HeadUpdate();
	afx_msg void OnSetColor();
	afx_msg LRESULT OnChangeItem(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedOk();
	afx_msg LRESULT OnListBoxItemEdited(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPath(UINT ID);
	afx_msg void OnMatrial(UINT ID);
	afx_msg void OnMode(UINT ID);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	NO_CUT_DATA m_noCutData;

	CWireSetInfor * m_pInforOrg;
	CWireData * m_pWireData;//,* m_pBackup;
	int m_iMode,m_nClose,m_color; // 0=close,1=open,2=eidt
	
	int m_nCom,m_noOldCut,m_noCut;
	int m_nTurn;
	double m_dFeed,m_dExt_Start,m_dExt_End,m_dNor_Start,m_dNor_End;
	int		m_noMode,m_noMatrial,m_noThick;
	CPickerDefaultColour m_ColorButton;
	CString m_sName,m_inwFileName;

	CString  FilterMachineName(int no,CString str);
	void OnElectronic();
	void SetSelectItem(int noMach,int noMat);
	void SetComboThickData();
	void SetComboMachineData();
	void SetComboMatrialData();
	virtual BOOL OnInitDialog();
	BOOL InitSet();
	BOOL AddList();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	double m_costom_ele;
};
