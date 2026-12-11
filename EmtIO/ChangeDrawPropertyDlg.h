#pragma once

#include "../MyDraw/DrawLinkArray.h"
#include "../interface/customradio/CRadioGroup.h"
#include "../interface/customradio/CCustomIconButton.h"
#include "DefaultColourPicker.h"
#include "colorbtn.h"
#define NO_CUT_COLORS 37  //색버튼 수

#include "resource.h"
// CChangeDrawProperty 대화 상자입니다.
class CDraw;
//class CDrawLinkArray;
enum PROPERTY_TYPE {_PRT_COLOR,_PRT_LTYPE,_PRT_LAYER,_CIR_RAD,_CIR_COL};
class CChangeDrawPropertyDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CChangeDrawPropertyDlg)

public:
	CChangeDrawPropertyDlg(CDrawLinkArray * pArr,double * pArrIni,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CChangeDrawPropertyDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_CHANGE_DRAW_PROPERTY };

	CPickerDefaultColour m_ColorButton;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	int m_nColor;
	BOOL m_bChain;
	double * m_pIni;
protected:
	CColorButton m_ArrColor[NO_CUT_COLORS];
	int m_nocol[NO_CUT_COLORS];

	CDraw * m_pDraw;
	
	CDrawLinkArray * m_pArr;

	UINT m_Col;

public:
	CPickerDefaultColour * GetColorButton(){return & m_ColorButton;}

	virtual BOOL OnInitDialog();
	void SetElement(CDraw * pDraw);
	afx_msg void OnGroup();
	afx_msg void OnSetColor();
	afx_msg void OnChangeColorChgdraw();
	afx_msg void OnClickedColorDef(UINT ID);
};
