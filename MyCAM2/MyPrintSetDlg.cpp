// MyPrintSet.cpp : implementation file
//

#include "stdafx.h"
#include "mycam2.h"
#include "MyPrintSetDlg.h"

#include "PrintColorDlg.h"
#include "../mydraw/global_draw.h"
#include "LangApply.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMyPrintSetDlg dialog


CMyPrintSetDlg::CMyPrintSetDlg(UINT * pColorNo,CPrintInfo * pInfor,LPDEVMODE * pdevmode,CWnd* pParent /*=NULL*/)
	: CDialogEx(CMyPrintSetDlg::IDD, pParent),m_pColorNo(pColorNo)
{
	//{{AFX_DATA_INIT(CMyPrintSetDlg)
	m_bCmt = FALSE;
	m_iOrient = -1;
	m_iEntity = -1;
	m_bCutLng = FALSE;
	m_iColor = -1;
	m_dPrtScale = 0.0;
	m_bPrtArrow = FALSE;
	m_bRapidDraw = FALSE;
	m_bRapirNumber = FALSE;
	m_bStart = FALSE;
	m_iArea = -1;
	m_strlessRad = "";
	m_bDiaNo = FALSE;
	//}}AFX_DATA_INIT
	//	m_pInfor = pInfor;
	//	m_pdevmode = pdevmode[0];
	m_nGroupInfo = 0;
}


void CMyPrintSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMyPrintSetDlg)
	DDX_Check(pDX, IDC_COMMENT, m_bCmt);
	DDX_Radio(pDX, IDC_ORIENT_P, m_iOrient);
	DDX_Radio(pDX, IDC_ENTITY, m_iEntity);
	DDX_Check(pDX, IDC_CUTLNG, m_bCutLng);
	DDX_Radio(pDX, IDC_PRINTER_COLOR, m_iColor);
	DDX_Text(pDX, IDC_PRT_SCALE, m_dPrtScale);
	DDX_Check(pDX, IDC_PRTARROW, m_bPrtArrow);
	DDX_Check(pDX, IDC_RPDDRAW, m_bRapidDraw);
	DDX_Check(pDX, IDC_RPDNUM, m_bRapirNumber);
	DDX_Check(pDX, IDC_START, m_bStart);
	DDX_Radio(pDX, IDC_PRINT_AREA_WINDOW, m_iArea);
	DDX_Text(pDX, IDC_PRT_SMALL_RAD, m_strlessRad);
	DDX_Text(pDX, IDC_NAME_COM, m_strComInfo[0]);
	DDX_Text(pDX, IDC_NAME_COM2, m_strComInfo[1]);
	DDX_Text(pDX, IDC_NAME_COM3, m_strComInfo[2]);
	DDX_Text(pDX, IDC_NAME_COM4, m_strComInfo[3]);
	DDX_Check(pDX, IDC_DIA_NO, m_bDiaNo);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_PRINT_LIST, m_wndComboPrinters);
	DDX_Check(pDX, IDC_NEXTPAGE, m_bNextPage);
	DDX_Check(pDX, IDC_CHK_PRT_0, m_InfoArr[0]);
	DDX_Check(pDX, IDC_CHK_PRT_1, m_InfoArr[1]);
	DDX_Check(pDX, IDC_CHK_PRT_2, m_InfoArr[2]);
	DDX_Check(pDX, IDC_CHK_PRT_3, m_InfoArr[3]);
	DDX_Check(pDX, IDC_CHK_PRT_4, m_InfoArr[4]);
	DDX_Check(pDX, IDC_CHK_PRT_5, m_InfoArr[5]);
	DDX_Check(pDX, IDC_CHK_PRT_6, m_InfoArr[6]);
	DDX_Check(pDX, IDC_CHK_PRT_7, m_InfoArr[7]);
	DDX_Check(pDX, IDC_CHK_PRT_8, m_InfoArr[8]);
	DDX_Check(pDX, IDC_CHK_PRT_9, m_InfoArr[9]);
	DDX_Check(pDX, IDC_CHK_PRT_10, m_InfoArr[10]);

	DDX_Radio(pDX, IDC_GRO_0, m_nGroupInfo);
	DDX_Control(pDX, IDC_PRT_NAME_CMP, m_NameList);
	DDX_Check(pDX, IDC_OUTLINE, m_bOutLine);
}


BEGIN_MESSAGE_MAP(CMyPrintSetDlg, CDialog)
	//{{AFX_MSG_MAP(CMyPrintSetDlg)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
	ON_CBN_SELCHANGE(IDC_PRINT_LIST, &CMyPrintSetDlg::OnSelchangePrintList)
	ON_CBN_SELCHANGE(IDC_PRT_NAME_CMP, &CMyPrintSetDlg::OnSelchangePrtNameCmp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMyPrintSetDlg message handlers

BOOL CMyPrintSetDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CWinApp *pApp = AfxGetApp();
/*
		CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->m_pMainWnd;
		// Get the active MDI child window.
		CMDIChildWnd *pChild = (CMDIChildWnd *) pFrame->GetActiveFrame();
		// Get the active view attached to the active MDI child window.
		CMyprintView *pView = (CMyprintView *) pChild->GetActiveView();
*/

/*
m_wndComboPrinters.ResetContent() ;
	CMyCAM2App *pOurApp = static_cast<CMyCAM2App*>(pApp) ;
	ASSERT(pOurApp) ;
	for (int i = 0 ; i < pOurApp->m_PrinterControl.GetPrinterCount() ; i++)
	{
		m_PrinterList.AddString(pOurApp->m_PrinterControl.GetPrinterName(i)) ;
	}

	// select the current default printer
	CString	current ;
	current = pOurApp->GetDefaultPrinter() ;
	m_PrinterList.SetCurSel(m_PrinterList.FindString(0, current)) ;
*/

	CCompanyList * pcmplist =  g_GetCompanyList();

	CString str;
	m_NameList.ResetContent();
	int cnt = pcmplist->m_arrAdd.GetSize();
	for(int i =0; i < cnt; i++)
	{
		str=pcmplist->GetNameCompany(i);
		m_NameList.AddString(str);
	}
	m_nIDCmp = 0;
	m_NameList.SetCurSel(m_nIDCmp);

	DisplayPrinter();
	int nBit;
	m_bCmt = pApp->GetProfileInt(_T("PRINT"), _T("COMMENT"), 0);
	m_iOrient = pApp->GetProfileInt(_T("PRINT"), _T("ORIENT"), 1);;
	m_iEntity = pApp->GetProfileInt(_T("PRINT"), _T("ENTITY"), 0);
	m_bCutLng = pApp->GetProfileInt(_T("PRINT"), _T("ISLESS"), 1);
	nBit = pApp->GetProfileInt(_T("PRINT"), _T("SYMBOL_MODE"), 0);
	m_bNextPage = nBit  & 1;
	m_InfoArr[0] = nBit >> 1 & 1;
	m_InfoArr[1] = nBit >> 2 & 1;
	m_InfoArr[2] = nBit >> 3 & 1;
	m_InfoArr[3] = nBit >> 4 & 1;
	m_InfoArr[4] = nBit >> 5 & 1;
	m_InfoArr[5] = nBit >> 6 & 1;
	m_InfoArr[6] = nBit >> 7 & 1;
	m_InfoArr[7] = nBit >> 8 & 1;
	m_InfoArr[8] = nBit >> 9 & 1;
	m_InfoArr[9] = nBit >> 10 & 1;
	m_InfoArr[10] = nBit >> 11 & 1;

	m_nGroupInfo = pApp->GetProfileInt(_T("PRINT"), _T("GROUP_INFO"), 0);
	m_dPrtScale = 1.;
	m_bPrtArrow = pApp->GetProfileInt(_T("PRINT"), _T("ARROW"), 0);


	m_bRapidDraw = pApp->GetProfileInt(_T("PRINT"), _T("RAPID_DRAW"), 0);
	m_bRapirNumber = pApp->GetProfileInt(_T("PRINT"), _T("RAPID_NUM"), 1);
	m_bStart = pApp->GetProfileInt(_T("PRINT"), _T("START"), 0);
	m_iArea = pApp->GetProfileInt(_T("PRINT"), _T("AREABT"), 0);
	
	g_DoubleToStr(1,g_GetLength_Short(),&m_strlessRad);
//  m_strlessRad = pApp->GetProfileString(_T("PRINT"), _T("LESSRAD"), _T("2"));
  m_bDiaNo = pApp->GetProfileInt(_T("PRINT"), _T("DIANO"), 0);
	m_bOutLine = pApp->GetProfileInt(_T("PRINT"), _T("OUTLINE"), 1);
	m_strComInfo[0] = pApp->GetProfileString(_T("EMT_INFO"), _T("COMPANY"), _T(""));
	m_strComInfo[1] = pApp->GetProfileString(_T("EMT_INFO"), _T("NAME_PRODUCT"), _T(""));
	str = pApp->GetProfileString(_T("DIRECTORY"), _T("DIR_EMT"), _T(""));
	cnt = str.ReverseFind(_T('\\'));
	str = str.Mid(cnt+1);
	cnt = str.Find(_T('.'));
	str = str.Left(cnt);
	m_strComInfo[2] = str;
//	m_strComInfo[2] = pApp->GetProfileString(_T("EMT_INFO"), _T("NAME_DRAW"), _T(""));
	m_strComInfo[3] = pApp->GetProfileString(_T("EMT_INFO"), _T("THICK"), _T(""));
	
//	m_pList = g_pCompanyList;
	/*
CString str;
		str.Format("%d",pApp->GetProfileInt("PRINT", "LESSRAD", 2));
//m_dPrtScale = pApp->GetProfileString();
		GetDlgItem(IDC_PRT_SCALE)->SetWindowText(pView->GetPrintScaleStr());
		GetDlgItem(IDC_POSI_X)->SetWindowText(pView->GetPrtInfoPosi_X());
		GetDlgItem(IDC_POSI_Y)->SetWindowText(pView->GetPrtInfoPosi_Y());
		GetDlgItem(IDC_PRT_SMALL_RAD)->SetWindowText(str);

		GetDlgItem(IDC_DRAW_WIDTH)->SetWindowText(pView->int2str(pView->GetPrintEntityWidth()));
		GetDlgItem(IDC_DIM_WIDTH)->SetWindowText(pView->int2str(pView->GetPrinttextWidth()));
		GetDlgItem(IDC_TEXT_HEIGHT)->SetWindowText(pView->int2str(pView->GetPrinttextHeight()));
		GetDlgItem(IDC_PRINT_SYMBOL_SCALE)->SetWindowText(pView->int2str(pView->GetPrintSymbolHeight()));

		((CButton*)GetDlgItem(IDC_ENTITY+pView->GetPrintEntity()))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_PRINT_AREA_WINDOW+pView->GetDlgPrintArea()))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_START))->SetCheck(pView->bIsPrintStartPoint());
		((CButton*)GetDlgItem(IDC_PRTARROW))->SetCheck(pView->bIsPrintArrow());
		((CButton*)GetDlgItem(IDC_COMMENT))->SetCheck(pView->bIsPrintComment());
		((CButton*)GetDlgItem(IDC_CUTLNG))->SetCheck(pView->bIsPrintCutLength());
		((CButton*)GetDlgItem(IDC_RPDDRAW))->SetCheck(pView->bIsPrintRapidPath());
		((CButton*)GetDlgItem(IDC_RPDNUM))->SetCheck(pView->bIsPrintRapidNumber());
		((CButton*)GetDlgItem(IDC_RPDNUM))->SetCheck(pView->bIsLessthenRadius());
		((CButton*)GetDlgItem(IDC_PRINT_SYMBOL))->SetCheck(pView->bIsPrintPoint2Symbol());
	

		((CButton*)GetDlgItem(IDC_PRINTER_COLOR+pView->GetPrintColorMode()))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_ORIENT_P+m_pInfor->m_pPD->GetDevMode()->dmOrientation-1))->SetCheck(1);

*/
//			pView->SetPaperSize(dw,dh);

//		m_pInfor->m_pPD->GetDevMode()->dmOrientation;
	
	UpdateData(FALSE);
	ApplyCommonButtons(this);
	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMyPrintSetDlg::DisplayPrinter()
{
	BOOL bSuccess;
	DWORD cbRequired, cbBuffer, nEntries;
	PRINTER_INFO_1 *lpBuffer = NULL;

	m_wndComboPrinters.ResetContent();

	EnumPrinters(PRINTER_ENUM_CONNECTIONS | PRINTER_ENUM_LOCAL, NULL, 1, (unsigned char *)lpBuffer, 0, &cbRequired, &nEntries);
	cbBuffer = cbRequired;

	lpBuffer = (PRINTER_INFO_1 *)malloc(cbBuffer);

	bSuccess = EnumPrinters(PRINTER_ENUM_CONNECTIONS | PRINTER_ENUM_LOCAL, NULL, 1, (unsigned char *)lpBuffer, cbRequired, &cbRequired, &nEntries);

	if(bSuccess == FALSE)
	{
		free(lpBuffer);
		return;
	}

	for(unsigned int i = 0; i < nEntries; i++)
	{
		m_wndComboPrinters.AddString(lpBuffer[i].pName);
	}

	free(lpBuffer);	

	CString strDefault = _T("");
	GetDefault(strDefault);

	if(strDefault.IsEmpty())
		m_wndComboPrinters.SetCurSel(0);
	else
	{
			CWinApp *pApp = AfxGetApp();
		int nFind = pApp->GetProfileInt(_T("PRINT"), _T("NO_NAME_LIST"), -1);
		if(nFind == -1)
			nFind = m_wndComboPrinters.FindString(-1, strDefault);
		m_wndComboPrinters.SetCurSel(nFind);

		if(IsColorPrinter(strDefault.GetBuffer()))
		{
			UpdateData();
			GetDlgItem(IDC_PRINTER_COLOR)->EnableWindow(TRUE);
			GetDlgItem(IDC_PRINTER_MONO)->EnableWindow(TRUE);
			m_iColor = pApp->GetProfileInt(_T("PRINT"), _T("COLOR_MODE"), 1);
			UpdateData(FALSE);
		}
		else
		{
			UpdateData();
			m_iColor = 1;
			GetDlgItem(IDC_PRINTER_COLOR)->EnableWindow(FALSE);
			GetDlgItem(IDC_PRINTER_MONO)->EnableWindow(TRUE);
			UpdateData(FALSE);
		}
	}
}

BOOL CMyPrintSetDlg::IsColorPrinter(LPTSTR szPrinter)
{
	HANDLE hPrinter;
	PRINTER_INFO_2 *lpBuffer = NULL;
	DWORD dwNeeded = 0;
	BOOL 	bcolor = FALSE;
	if(OpenPrinter(szPrinter, &hPrinter, NULL))
	{
		GetPrinter(hPrinter, 2, (unsigned char *)lpBuffer, 0, &dwNeeded);
		lpBuffer = (PRINTER_INFO_2 *)malloc(dwNeeded);

		if(GetPrinter(hPrinter, 2, (unsigned char *)lpBuffer, dwNeeded, &dwNeeded))
		{
//			if(lpBuffer->pDevMode->dmColor & DMCOLOR_COLOR)
			if(lpBuffer->pDevMode->dmFields & DM_COLOR)
				bcolor = TRUE;
		}

		free(lpBuffer);
		ClosePrinter(hPrinter);
	}

	return bcolor;
}



BOOL CMyPrintSetDlg::GetDefault(CString& strDefault)
{
	BOOL bSuccess;
	DWORD cbRequired = MAX_PATH;
	TCHAR szBuffer[MAX_PATH];

	bSuccess = GetDefaultPrinter(szBuffer, &cbRequired);
	if(bSuccess == FALSE)
	{
		return FALSE;
	}

	strDefault = szBuffer;
	return TRUE;
}



int CMyPrintSetDlg::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
	
	return 0;
}

void CMyPrintSetDlg::SetPaperSize(double &dW,double &dH)
{
	return;
	LPDEVMODE lpDevMode;
	lpDevMode = m_pInfor->m_pPD->GetDevMode();
//		pd = m_printInfo.m_pPD->m_pd;
//    AfxGetApp()->GetPrinterDeviceDefaults(&pd);
//	lpDevMode = (LPDEVMODE)::GlobalLock(m_pInfor->m_pPD->m_pd.hDevMode);
	if(m_pdevmode != NULL)
	{
		dW = lpDevMode->dmPaperWidth / 10.;
		dH = lpDevMode->dmPaperLength / 10.;

		if((dW*dH) == 0.)
		{
			switch(lpDevMode->dmPaperSize)
			{
				case DMPAPER_NOTE:
				case DMPAPER_LETTERSMALL:
				case DMPAPER_LETTER :
							dW = 8.5 * 22.5;dH = 11*22.5;
							break;
				case DMPAPER_LEGAL:
							dW = 8.5 * 22.5;dH = 14*22.5;
							break;
				case DMPAPER_A4:
				case DMPAPER_A4SMALL:
							dW = 210;dH = 297;
							break;
				case DMPAPER_CSHEET:
					dW = 17 * 22.5; dH = 22*22.5;
					break;
				case DMPAPER_DSHEET:
					dW = 22 * 22.5; dH = 34*22.5;
					break;
				case DMPAPER_ESHEET:
					dW = 34 * 22.5; dH = 44*22.5;
					break;
				case DMPAPER_TABLOID:
				case DMPAPER_LEDGER:
				case DMPAPER_11X17:
					dW = 11 * 22.5; dH = 17*22.5;
					break;
				case DMPAPER_STATEMENT:
					dW = 5.5 * 22.5; dH = 8.5*22.5;
					break;
				case DMPAPER_EXECUTIVE:
					dW = 7.25 * 22.5; dH = 10.5*22.5;
					break;
				case DMPAPER_A3:
							dW = 297;dH = 420;
							break;
				case DMPAPER_A5:
							dW = 148;dH = 210;
							break;
				case DMPAPER_B4:
							dW = 250;dH = 354;
							break;
				case DMPAPER_B5:
							dW = 182;dH = 257;
							break;
				case DMPAPER_FOLIO:
							dW = 8.5 * 22.5;dH = 13 * 22.5;
							break;
				case DMPAPER_QUARTO:
							dW = 215.;dH = 275.;
							break;
				case DMPAPER_A2:
							dW = 420.;dH = 594.;
							break;
				default:
						dW = 210;dH = 297;
						break;
			}
		}
//		if(lpDevMode->dmOrientation == 2)    DM_PAPERSIZE
		if(m_iOrient == 1)
		{
			double dT;
			dT = dW;
			dW = dH;
			dH = dT;
			lpDevMode->dmOrientation = 2;
		}
		else
			lpDevMode->dmOrientation = 1;
	}
}

void CMyPrintSetDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
	CWinApp *pApp = AfxGetApp();
//	LPDEVMODE lpDevMode;
//	lpDevMode = m_pInfor->m_pPD->GetDevMode();
//		pd = m_printInfo.m_pPD->m_pd;
//    AfxGetApp()->GetPrinterDeviceDefaults(&pd);
//	lpDevMode = (LPDEVMODE)::GlobalLock(m_pInfor->m_pPD->m_pd.hDevMode);
//	if(m_pdevmode != NULL)
//	{
//		m_pdevmode->dmOrientation = m_iOrient + 1;
//	}

	int nSel = m_wndComboPrinters.GetCurSel();
	m_wndComboPrinters.GetLBText(nSel, m_strPrinterName);

//	double dw,dh;
//	SetPaperSize(dw,dh);
//	pView->SetPaperSize(dw,dh);
	int nBit = m_bNextPage;
	nBit |= m_InfoArr[0] << 1;
	nBit |= m_InfoArr[1] << 2;
	nBit |= m_InfoArr[2] << 3;
	nBit |= m_InfoArr[3] << 4;
	nBit |= m_InfoArr[4] << 5;
	nBit |= m_InfoArr[5] << 6;
	nBit |= m_InfoArr[6] << 7;
	nBit |= m_InfoArr[7] << 8;
	nBit |= m_InfoArr[8] << 9;
	nBit |= m_InfoArr[9] << 10;
	nBit |= m_InfoArr[10] << 11;
	CString str;
	pApp->WriteProfileInt(_T("PRINT"), _T("COMMENT"), m_bCmt);
	pApp->WriteProfileInt(_T("PRINT"), _T("ORIENT"), m_iOrient);;
	pApp->WriteProfileInt(_T("PRINT"), _T("ENTITY"), m_iEntity);
	pApp->WriteProfileInt(_T("PRINT"), _T("ISLESS"), m_bCutLng);
	pApp->WriteProfileInt(_T("PRINT"), _T("SYMBOL_MODE"), nBit);
	pApp->WriteProfileInt(_T("PRINT"), _T("GROUP_INFO"), m_nGroupInfo);
	pApp->WriteProfileInt(_T("PRINT"), _T("COLOR_MODE"), m_iColor);
	pApp->WriteProfileInt(_T("PRINT"), _T("ARROW"), m_bPrtArrow);
	pApp->WriteProfileInt(_T("PRINT"), _T("RAPID_DRAW"), m_bRapidDraw);
	pApp->WriteProfileInt(_T("PRINT"), _T("RAPID_NUM"), m_bRapirNumber);
	pApp->WriteProfileInt(_T("PRINT"), _T("START"), m_bStart);
	pApp->WriteProfileInt(_T("PRINT"), _T("AREABT"), m_iArea);
	pApp->WriteProfileInt(_T("PRINT"), _T("OUTLINE"), m_bOutLine);
	pApp->WriteProfileString(_T("PRINT"), _T("LESSRAD"), m_strlessRad);
	pApp->WriteProfileInt(_T("PRINT"), _T("DIANO"), m_bDiaNo);
	
	pApp->WriteProfileString(_T("EMT_INFO"), _T("COMPANY"), m_strComInfo[0]);
	pApp->WriteProfileString(_T("EMT_INFO"), _T("NAME_PRODUCT"), m_strComInfo[1]);
	pApp->WriteProfileString(_T("EMT_INFO"), _T("NAME_DRAW"), m_strComInfo[2]);
	pApp->WriteProfileString(_T("EMT_INFO"), _T("THICK"), m_strComInfo[3]);

	int nFind = m_wndComboPrinters.GetCurSel();
	pApp->WriteProfileInt(_T("PRINT"), _T("NO_NAME_LIST"), nFind);

	/*	CMyCAM2App *pOurApp = static_cast<CMyCAM2App*>(pApp) ;
	ASSERT(pOurApp) ;
	int		sel = m_PrinterList.GetCurSel() ;
	if (sel != CB_ERR)
	{
		pOurApp->SetNewPrinter(sel) ;
	}
*/
	CDialog::OnOK();
}

void CMyPrintSetDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}



void CMyPrintSetDlg::OnSelchangePrintList()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nSel = m_wndComboPrinters.GetCurSel();
	CString strSelect = _T("");
	m_wndComboPrinters.GetLBText(nSel, strSelect);

	if(IsColorPrinter(strSelect.GetBuffer()))
	{
		UpdateData();
		m_iColor = 0;
		GetDlgItem(IDC_PRINTER_COLOR)->EnableWindow(TRUE);
		GetDlgItem(IDC_PRINTER_MONO)->EnableWindow(TRUE);
		UpdateData(FALSE);
	}
	else
	{
		UpdateData();
		m_iColor = 1;
		GetDlgItem(IDC_PRINTER_COLOR)->EnableWindow(FALSE);
		GetDlgItem(IDC_PRINTER_MONO)->EnableWindow(TRUE);
		UpdateData(FALSE);
	}
}


void CMyPrintSetDlg::OnSelchangePrtNameCmp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nIDCmp = m_NameList.GetCurSel();
	CString str;
	m_NameList.GetLBText(m_nIDCmp, str);
	m_strComInfo[0] = str;
//	GetDlgItem(IDC_NAME_COM)->SetWindowText(str);
	UpdateData(FALSE);
}
