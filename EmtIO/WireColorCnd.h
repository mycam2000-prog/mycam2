#pragma once

#include "WireColorGridCtrl.h"
#include "resource.h"
#include "../mydraw/global_draw.h"
// CWireColorCnd 대화 상자입니다.
#include "DefaultColourPicker.h"
#include "colorbtn.h"

class CPickerDefaultColour;
class CWireColorCnd : public CDialog
{
	DECLARE_DYNAMIC(CWireColorCnd)

public:
	CWireColorCnd(WIRE_COLOR_DATA * pData,double * pArr,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CWireColorCnd();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WIRECOLORDLG };

private:
	CComboBox	m_nComboMach;
	UINT m_Col;
	int m_color;
	CWireColorGridCtrl m_gridCnd;
	WIRE_COLOR_DATA * m_pCndData;
	CPickerDefaultColour m_ColorButton;
	CColorButton m_ArrColor[NO_CUT_COLORS];
	int m_nocol[NO_CUT_COLORS];
	double * m_pIni;
	int m_noMach;
	BOOL m_bSave;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	void CWireColorCnd::SetComboMachineData();
	CString  FilterMachineName(int no,CString str);

	CPickerDefaultColour * GetColorButton(){return & m_ColorButton;}

	virtual BOOL OnInitDialog();
	void OnSetColor();
	afx_msg void OnChangeColorEdt();
	afx_msg void OnClickedColorDef(UINT ID);
	afx_msg void OnSelchangeComboWireinfoMach();
	afx_msg void OnBnClickedOk();
};
