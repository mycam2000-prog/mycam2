#pragma once

#include "WireColorGridCtrl.h"

//#include "../mydraw/global_draw.h"
// CWireColorCnd ��ȭ �����Դϴ�.
//#include "../Interface/VC/globalarr.h"
#include "DefaultColourPickerwire.h"
#include "colorbtn.h"

#include "resource.h"
#include "LangManager.h"
#define NO_CUT_COLORS 10

class CPickerDefaultColourWire;
class WIRE_EXPORT CWireColorCnd : public CDialog
{
	DECLARE_DYNAMIC(CWireColorCnd)

public:
	CWireColorCnd(WIRE_COLOR_DATA * pData,double * pArr,CWnd* pParent = NULL);   // ǥ�� �������Դϴ�.
	virtual ~CWireColorCnd();

// ��ȭ ���� �������Դϴ�.
	enum { IDD = IDD_WIRECOLORDLG };

private:
	CComboBox	m_nComboMach;
	UINT m_Col;
	int m_color;
	CWireColorGridCtrl m_gridCnd;
	WIRE_COLOR_DATA * m_pCndData;
	CPickerDefaultColourWire m_ColorButton;
	CColorButton m_ArrColor[NO_CUT_COLORS];
	int m_nocol[NO_CUT_COLORS];
	double * m_pIni;
	int m_noMach;
	BOOL m_bSave;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV �����Դϴ�.

	DECLARE_MESSAGE_MAP()
public:
	void CWireColorCnd::SetComboMachineData();
	CString  FilterMachineName(int no,CString str);

	CPickerDefaultColourWire * GetColorButton(){return & m_ColorButton;}

	virtual BOOL OnInitDialog();
	void OnSetColor();
	afx_msg void OnChangeColorEdt();
	afx_msg void OnClickedColorDef(UINT ID);
	afx_msg void OnSelchangeComboWireinfoMach();
	afx_msg void OnBnClickedOk();
	afx_msg void OnDestroy();
};
