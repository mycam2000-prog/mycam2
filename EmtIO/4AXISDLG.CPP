// 4axisDlg.cpp : implementation file
//

#include "stdafx.h"
#include "dib.h"
#include "dibpal.h"
#include "4axisDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// C4axisDlg dialog


C4axisDlg::C4axisDlg(double dAbove,double dBelow,double dMatrial,double dTol,CWnd* pParent /*=NULL*/)
	: CDialog(C4axisDlg::IDD, pParent),m_dAbove(dAbove),m_dBelow(dBelow),m_dThick(dMatrial),m_dTol(dTol)
{
	//{{AFX_DATA_INIT(C4axisDlg)
	m_dAbove = 0.0;
	m_dBelow = 0.0;
	m_dCompens = 0.0;
	m_dThick = 0.0;
	m_dTol = 0.0;
	m_dCompens = 0.0;
	m_bCom = FALSE;
	//}}AFX_DATA_INIT
	m_dAbove = dAbove;
	m_dBelow = dBelow;
	m_dThick = dMatrial;
	m_dTol = dTol;
	m_bSamePt = TRUE;
}


void C4axisDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(C4axisDlg)
	DDX_Text(pDX, IDC_ABOVE, m_dAbove);
	DDX_Text(pDX, IDC_BELOW, m_dBelow);
	DDX_Text(pDX, IDC_COM, m_dCompens);
	DDX_Text(pDX, IDC_THICK, m_dThick);
	DDX_Text(pDX, IDC_TOL, m_dTol);
	DDX_Check(pDX, IDC_COMPENOK, m_bCom);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_JOIN_ST, m_bSamePt);
}


BEGIN_MESSAGE_MAP(C4axisDlg, CDialog)
	//{{AFX_MSG_MAP(C4axisDlg)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// C4axisDlg message handlers

void C4axisDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	CDIB dib;
	CDIBPal pal;

	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);

	CFile file;
	if(file.Open(strPath+"bmp\\4axis.rle", CFile::modeRead))
	{
		file.Close();
		CFile file(strPath+"bmp\\4axis.rle", CFile::modeRead);
		dib.Load(&file);
		pal.Create(&dib);
		dc.SelectPalette(&pal, FALSE);
		dc.RealizePalette();
	  dib.Draw(&dc, 20, 19);
	}
	else
		AfxMessageBox(_T("File not found") + strPath+"bmp\\4axis.rle");

	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL C4axisDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	
/*
	m_dAbove = 10.0;
	m_dBelow = 10.0;
	m_dCompens = 0.0;
	m_dThick = 50.0;
	m_dTol = 0.01;
*/
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
