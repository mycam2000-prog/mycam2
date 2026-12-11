// InputTextDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "InputTextDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "global.h"

// CInputTextDlg dialog.

IMPLEMENT_DYNAMIC(CInputTextDlg, CDialogEx)

CInputTextDlg::CInputTextDlg(CMyText * ptext,double ht,double ang,CPoint pt,CWnd* pParent /*=NULL*/)
	: CDialogEx(CInputTextDlg::IDD, pParent),m_pText(ptext),m_ht(ht),m_ang(ang),m_ptPos(pt),m_pView(pParent)
{

	m_szText = _T("");
	m_ht = ROUNDING(m_ht,2);
	m_ang = ROUNDING(m_ang,2);
	m_Align = 0;
}

CInputTextDlg::~CInputTextDlg()
{
}

void CInputTextDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_TEXT_INPUT, m_szText);
	DDX_Text(pDX, IDC_TXT_HT, m_ht);
	DDX_Text(pDX, IDC_TXT_ANG, m_ang);
	DDX_Control(pDX, IDC_TEXT_INPUT, m_ctrText);
	DDX_Radio(pDX, IDC_ALIGN_0, m_Align);
}


BEGIN_MESSAGE_MAP(CInputTextDlg, CDialogEx)
	ON_EN_CHANGE(IDC_TEXT_INPUT, &CInputTextDlg::OnChangeTextInput)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CInputTextDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CInputTextDlg message handlers.


BOOL CInputTextDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	m_hWnd = this->GetSafeHwnd();

/*
	typedef BOOL(WINAPI* SLWA)(HWND,COLORREF,BYTE,DWORD);
	SLWA pSetLayeredWindowAttributes = NULL;
	HINSTANCE hmodule32=LoadLibrary(_T("USER32.DLL"));

	pSetLayeredWindowAttributes = 
		(SLWA)GetProcAddress(hmodule32,"pSetLayeredWindowAttributes");
	SetWindowLong(m_hWnd,GWL_EXSTYLE,
		GetWindowLong(m_hWnd,GWL_EXSTYLE) | WS_EX_LAYERED);
	BYTE byAlpha = 00;
	COLORREF cr = GetSysColor(COLOR_BTNFACE);
	SetLayeredWindowAttributes(cr,byAlpha,LWA_COLORKEY);
*/
	HWND hwndBox = ::GetDlgItem(this->m_hWnd, IDC_TEXT_INPUT);
	CRect rect,rc1,r1,r2,rc2;

	UINT		nFlags = SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW;
  GetWindowRect(rect);
  CWnd* pParent = GetParent();
	m_pView->ClientToScreen(&m_ptPos);
	SetWindowPos(pParent,m_ptPos.x , m_ptPos.y , 0, 0, nFlags);
/*
	GetClientRect(&rc1);
   CWnd* pParent = GetParent();
	ScreenToClient(r1);
	GetClientRect(r2);

	MoveWindow(rect.left + m_ptPos.x,rect.top + m_ptPos.y,
		rect.Width(),rect.Height(),TRUE);
*/
//	::GetClientRect(m_hWnd, &r1);
//	::GetClientRect(hwndBox, &rc2);
	// TODO:  Add extra initialization here.
	if(m_pText)
	{
		m_szText = m_pText->GetText();
		UpdateData(FALSE);
	}
	GetDlgItem(IDC_TEXT_INPUT)->SetFocus();

	ApplyDialogLabels(this);
	return FALSE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


void CInputTextDlg::OnChangeTextInput()
{
	// TODO:  RICHEDIT If the control is a rich edit control, the owner
	// CDialogEx::OnInitDialog() in the function 
	//call CRichEditCtrl().SetEventMask() with the ENM_CHANGE notification mask you want, then
	// delete this example to ignore it.

	// TODO:  Add your control notification handler code here.
    CRect rc;
    CWnd* pWnd = GetDlgItem(IDC_TEXT_INPUT);
    pWnd->GetWindowRect(rc);
    ScreenToClient(rc);
    InvalidateRect(rc);
//    Invalidate(FALSE);
}


BOOL CInputTextDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class.
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
    {      
        if (GetDlgItem(IDC_TEXT_INPUT) == GetFocus())
        {
					if(m_pText == NULL)
					{
            CEdit* edit = (CEdit*)GetDlgItem(IDC_TEXT_INPUT);
            int nLen = edit->GetWindowTextLength();
            edit->SetSel( nLen, nLen );
            edit->ReplaceSel( _T("\r\n") );
//						::TranslateMessage(pMsg);
//						::DispatchMessage(pMsg);
						return TRUE;
					}
        }
    }
/*    if(::GetDlgCtrlID(pMsg->hwnd) == IDC_TEXT_INPUT)
    {
        // get the input text from edit control IDC_EDIT1 and
        // grow the edit control by that much and redraw.
        switch(pMsg->message)
        {
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_KILLFOCUS:
          {
              CRect rc;
              CWnd* pWnd = GetDlgItem(IDC_TEXT_INPUT);
              pWnd->GetWindowRect(rc);
              ScreenToClient(rc);
              InvalidateRect(rc);
          }
        }
    }
*/
	return CDialogEx::PreTranslateMessage(pMsg);
}


HBRUSH CInputTextDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  specify DC attributes here.
   
    switch(nCtlColor)
    {
	    case CTLCOLOR_EDIT:
      {
          if(pWnd->GetDlgCtrlID() == IDC_TEXT_INPUT)
          {
              pDC->SetTextColor(RGB(255, 0, 0));
              pDC->SetBkMode(TRANSPARENT);
              pDC->SelectStockObject(NULL_BRUSH);
              return NULL;
          }
      }break;
			case CTLCOLOR_STATIC:
					{
							if(pWnd->GetDlgCtrlID() == IDC_TEXT_INPUT)
							{
									pDC->SetTextColor(RGB(255, 0, 0));
									pDC->SetBkMode(TRANSPARENT);
									return (HBRUSH)GetStockObject(NULL_BRUSH);;
							}
					}break;
			}
    
    // TODO: Return a different brush if the default is not desired
    return hbr;

	// TODO:  return a different brush if the default is not desired.
	return hbr;
}


void CInputTextDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	CDialogEx::OnOK();
}
