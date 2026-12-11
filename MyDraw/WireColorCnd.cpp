// WireColorCnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "WireColorCnd.h"
#include "afxdialogex.h"


// CWireColorCnd 대화 상자입니다.

IMPLEMENT_DYNAMIC(CWireColorCnd, CDialog)

CWireColorCnd::CWireColorCnd(WIRE_COLOR_DATA * pData,CWnd* pParent /*=NULL*/)
	: CDialog(CWireColorCnd::IDD, pParent),m_pCndData(pData)
{
	m_gridCnd.RegisterWindowClass(g_hInstance);

	//  m_col = 0;
	m_Col = 7;
	m_Col = 0;
}

CWireColorCnd::~CWireColorCnd()
{
}

void CWireColorCnd::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_GridControl(pDX, IDC_COLOR_GRID, m_gridCnd);
	//  DDX_Text(pDX, IDC_COLOR_EDT, m_col);
	//  DDX_Control(pDX, IDC_COLOR_EDT, m_CtrCol);
	//  DDX_Text(pDX, IDC_COLOR_EDT, m_Col);
	DDX_Text(pDX, IDC_COLOR_EDT, m_Col);
	DDV_MinMaxUInt(pDX, m_Col, 1, 255);
}


BEGIN_MESSAGE_MAP(CWireColorCnd, CDialog)
	ON_BN_CLICKED(IDC_SAVE, &CWireColorCnd::OnClickedSave)
	ON_CBN_SELCHANGE(IDC_COLOR_CHK_BTN, OnSetColor)
	ON_EN_CHANGE(IDC_COLOR_EDT, &CWireColorCnd::OnChangeColorEdt)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_COLOR_DEF_0, IDC_COLOR_DEF_9, OnClickedColorDef)
END_MESSAGE_MAP()


// CWireColorCnd 메시지 처리기입니다.


BOOL CWireColorCnd::OnInitDialog()
{
	ASSERT(m_pCndData);
	CDialog::OnInitDialog();
	CString str;
	m_nocol[0] = 15;
	m_nocol[1] = 33;
	m_nocol[2] = 40;
	m_nocol[3] = 53;
	m_nocol[4] = 63;
	m_nocol[5] = 100;
	m_nocol[6] = 130;
	m_nocol[7] = 137;
	m_nocol[8] = 150;
	m_nocol[9] = 201;

	for(int i =0; i < 10; i++)
	{
		VERIFY(m_ArrColor[i].Attach(IDC_COLOR_DEF_0+i, this, CadColor[m_nocol[i]], RGB(0,0,0), RGB(0,128,0)));
		str.Format(_T("%d"),m_nocol[i]);
		m_ArrColor[i].SetWindowText(str.GetBuffer());
	}

	m_ColorButton.SubclassDlgItem (IDC_COLOR_CHK_BTN, this);
	GetColorButton()->SetColour(COLOR_WHITE);
	m_gridCnd.SetCndData(m_pCndData);
	m_gridCnd.Initial();
	OnSetColor();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CWireColorCnd::OnSetColor()
{
	m_color = GetColorButton()->GetColour();
	CString str;
	str.Format(_T("%d"),m_color);
	GetColorButton()->SetWindowText(str);
	m_gridCnd.SetColor(m_color);
	m_Col = m_color;
	UpdateData(FALSE);
}


void CWireColorCnd::OnClickedSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	g_WriteColorCndData();
}


void CWireColorCnd::OnChangeColorEdt()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	m_color = m_Col ;
	GetColorButton()->SetColour(m_color);
	OnSetColor();
}


void CWireColorCnd::OnClickedColorDef(UINT ID)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
