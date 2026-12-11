// SettingsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SettingsDlg.h"
#include "global.h"
#include "LangApply.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//static const char *strParity[] = { "Even", "Mark","None", "Odd", "Space" };

/////////////////////////////////////////////////////////////////////////////
// CSettingsDlg dialog


CSettingsDlg::CSettingsDlg(CMachineArray& machines, CWnd* pParent /*=NULL*/)
	: m_machines(machines), CDialog(CSettingsDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSettingsDlg)
	m_bWait = FALSE;
	m_nStartCode = 0;
	m_nDelay = 0;
	m_nEOT = 0;
	m_nParity = -1;
	m_nStopBits = -1;
	m_nDataBits = -1;
	m_nFlowControl = -1;
	m_ext = _T("");
	m_name = _T("");
	m_bRepeat = FALSE;
	m_bFinishWait = FALSE;
	m_grid.RegisterWindowClass(g_hInstanceEmt);
	//}}AFX_DATA_INIT
}


void CSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSettingsDlg)
	DDX_Control(pDX, IDC_SETTINGS_BUFFERSIZE, m_bufferSize);
	DDX_Control(pDX, IDC_SETTINGS_BAUDRATE, m_baudrate);
	DDX_Check(pDX, IDC_SETTINGS_WAIT, m_bWait);
	DDX_Text(pDX, IDC_SETTINGS_START, m_nStartCode);
	DDV_MinMaxInt(pDX, m_nStartCode, 1, 127);
	DDX_Text(pDX, IDC_SETTINGS_DELAY, m_nDelay);
	DDV_MinMaxInt(pDX, m_nDelay, 0, 5000);
	DDX_Text(pDX, IDC_SETTINGS_EOT, m_nEOT);
	DDV_MinMaxInt(pDX, m_nEOT, 0, 127);
	DDX_CBIndex(pDX, IDC_SETTINGS_PARITY, m_nParity);
	DDX_CBIndex(pDX, IDC_SETTINGS_STOPBITS, m_nStopBits);
	DDX_CBIndex(pDX, IDC_SETTINGS_DATABITS, m_nDataBits);
	DDX_CBIndex(pDX, IDC_SETTINGS_FLOWCONTROL, m_nFlowControl);
	DDX_Text(pDX, IDC_SETTINGS_EXT, m_ext);
	DDX_Text(pDX, IDC_SETTINGS_NAME, m_name);
	DDX_Check(pDX, IDC_SETTINGS_REPEAT, m_bRepeat);
	DDX_Check(pDX, IDC_SETTINGS_FINISHWAIT, m_bFinishWait);
	//}}AFX_DATA_MAP
	DDX_GridControl(pDX, IDC_SETTINGS_GRID, m_grid);
	DDX_Check(pDX, IDC_SETTINGS_PARITY_ON, m_bParityon);
}


BEGIN_MESSAGE_MAP(CSettingsDlg, CDialog)
	//{{AFX_MSG_MAP(CSettingsDlg)
	ON_BN_CLICKED(IDC_SETTINGS_APPLY, OnSettingsApply)
	//}}AFX_MSG_MAP
	ON_NOTIFY(GVN_SELCHANGED, IDC_SETTINGS_GRID, OnItemChangedGrid)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSettingsDlg message handlers

BOOL CSettingsDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	const int NCOLS = 9;

	m_grid.SetEditable(FALSE);
	m_grid.SetListMode(TRUE);
	m_grid.EnableDragAndDrop(FALSE);
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));

	try
	{
		m_grid.SetRowCount(m_machines.GetSize() + 1);
		m_grid.SetColumnCount(NCOLS);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(0);
	}
	catch(CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	// fill rows/cols with text
	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	const TCHAR *headers[NCOLS] = { _T("��Ʈ"), _T("�̸�"), _T("�ӵ�"), _T("�и�Ƽ"), _T("����Ÿ"), _T("����"), _T("�帧����"), _T("����") ,_T("�ݺ�")};
	for (int i = 0; i < NCOLS; i++)
	{
		item.col = i;
		item.strText.Format(_T("%s"), headers[i]);
		m_grid.SetItem(&item);
	}

	for (int i = 0; i < m_machines.GetSize(); i++)
	{
		UpdateGridItem(i+1, *m_machines[i]);
	}

	m_grid.AutoSize();
	m_grid.SetColumnWidth(1, m_grid.GetColumnWidth(1) + 50);

	m_grid.SetSelectedRange(1, 0, 1, 6, TRUE);
	UpdateControls(1);

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSettingsDlg::UpdateGridItem(int nRow, CDNCComm& comm)
{
	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT | GVIF_PARAM;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.row = nRow;
	item.col = 0;
	item.lParam = (LPARAM)&comm;
	item.strText.Format(_T("%d"), comm.GetCommPort());
	m_grid.SetItem(&item);

	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.col = 1;
	item.strText = comm.GetName();
	m_grid.SetItem(&item);

//	char buf[128];
//	strcpy(buf, comm.GetSettings());
//	const char* del = ",";

	int nBaudRate, nParity, nDataBits, nStopBits, nFlowControl, nBufferSize;
	comm.GetSettings(nBaudRate, nParity, nDataBits, nStopBits, nFlowControl, nBufferSize);

	item.col = 2;
	item.strText.Format(_T("%d"), nBaudRate);
	m_grid.SetItem(&item);

	static const TCHAR *parity = _T("NOEMS");
	ASSERT(0 <= nParity && nParity <= 4);
	item.col = 3;
	item.strText.Format(_T("%c"), parity[nParity]);
	m_grid.SetItem(&item);

	item.col = 4;
	item.strText.Format(_T("%d"), nDataBits);
	m_grid.SetItem(&item);

	static const TCHAR *stopbits[] = { _T("1"), _T("1.5"), _T("2") };
	ASSERT(0 <= nStopBits && nStopBits <= 2);
	item.col = 5;
	item.strText.Format(_T("%s"), stopbits[nStopBits]);
	m_grid.SetItem(&item);

	static const TCHAR *flowcontrol[] = { _T("None"), _T("CTS/RTS"), _T("CTS/DTR"), _T("DSR/RTS"), _T("DSR/DTR"), _T("Xon/Xoff") };
	ASSERT(0 <= nFlowControl && nFlowControl <= 5);
	item.col = 6;
	item.strText.Format(_T("%s"), flowcontrol[nFlowControl]);
	m_grid.SetItem(&item);

	item.col = 7;
	item.strText.Format(_T("%d"), nBufferSize);
	m_grid.SetItem(&item);

	item.col = 8;
	item.strText.Format(_T("%d"), comm.IsRepeat());
	m_grid.SetItem(&item);

	m_grid.RedrawRow(nRow);
}

void CSettingsDlg::OnItemChangedGrid(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_GRIDVIEW* pNMGridView = (NM_GRIDVIEW*)pNMHDR;

	const int nRow = pNMGridView->iRow;
	const int nCol = pNMGridView->iColumn;
	*pResult = 0;
	TRACE("row,col = %d,%d\n", nRow, nCol);
	CDNCComm* pComm = (CDNCComm*)m_grid.GetItemData(nRow, 0);
	ASSERT(pComm);
	if (pComm == NULL)
		return;
	UpdateControls(nRow);
}

void CSettingsDlg::UpdateControls(int nRow)
{
	//SetDlgItemText(IDC_SETTINGS_NAME, m_grid.GetItemText(nRow, 1));
	m_name = m_grid.GetItemText(nRow, 1);
	m_baudrate.SelectString(-1, m_grid.GetItemText(nRow, 2));
//	m_parity.SelectString(-1, m_grid.GetItemText(nRow, 3));
//	m_databits.SelectString(-1, m_grid.GetItemText(nRow, 4));
//	m_stopbits.SelectString(-1, m_grid.GetItemText(nRow, 5));
	CDNCComm* pComm = (CDNCComm*)m_grid.GetItemData(nRow, 0);
	ASSERT(pComm);

	m_ext = pComm->GetExt();
	
	int nBaudRate, nParity, nDataBits, nStopBits, nFlowControl, nBufferSize;
	pComm->GetSettings(nBaudRate, nParity, nDataBits, nStopBits, nFlowControl, nBufferSize);

	m_nParity = nParity;
	m_nDataBits = nDataBits - 4;
	m_nStopBits = nStopBits;
	m_nFlowControl = nFlowControl;

	m_bufferSize.SelectString(-1, m_grid.GetItemText(nRow, 7));
	// wait start delay
	m_bWait = pComm->GetWait();
	m_bParityon = pComm->GetParityOn();
	m_bRepeat = pComm->m_bRepeat;
	m_bFinishWait = pComm->m_bFinishWait;
	m_nStartCode = pComm->m_nStartCode;
	m_nDelay = pComm->m_nDelay;
	m_nEOT = pComm->m_nEOT;

	UpdateData(FALSE);
	TRACE("m_grid.GetSelectedCount() = %d\n", m_grid.GetSelectedCount());
}

void CSettingsDlg::OnSettingsApply() 
{
	if (!UpdateData())
		return;

	if (m_grid.GetSelectedCount() == 0)
		return;

	CString baudrate, parity, databits, stopbits;

	m_baudrate.GetWindowText(baudrate);
	//m_parity.GetWindowText(parity);
	//m_databits.GetWindowText(databits);
	//m_stopbits.GetWindowText(stopbits);

//	CString settings;
//	settings.Format("%s,%c,%s,%s", baudrate, parity[0], databits, stopbits);
//	TRACE1("settings = %s\n", settings);

//	int nHandshaking = m_flowcontrol.GetCurSel();
//	nHandshaking = max(0, nHandshaking);

	CString buf;
	m_bufferSize.GetWindowText(buf);
	int nBufferSize = _ttoi(buf);
	if (nBufferSize <= 0)
		nBufferSize = 1024;

	for (int nRow = 1; nRow <= m_machines.GetSize(); nRow++)
	{
		if ((m_grid.GetItemState(nRow, 0) & GVIS_SELECTED) == 0)
			continue;

		// update comm
		CDNCComm* pComm = (CDNCComm*)m_grid.GetItemData(nRow, 0);
		ASSERT(pComm);
		pComm->SetExt(m_ext);
		pComm->SetName(m_name);
		pComm->SetWait(m_bWait);
		pComm->SetParityOn(m_bParityon);
		
		pComm->m_nStartCode = m_nStartCode;
		pComm->m_nDelay = m_nDelay;
		pComm->m_nEOT = m_nEOT;
		pComm->m_bRepeat = m_bRepeat;
		pComm->m_bFinishWait = m_bFinishWait;
		//
		try
		{
			pComm->SetSettings(_ttoi(baudrate), m_nParity, m_nDataBits+4, m_nStopBits, m_nFlowControl, nBufferSize);
			//pComm->SetBufferSize(nBufferSize);
		}
		catch (CSerialException* e)
		{
			e->ReportError();
			e->Delete();
			break;
		}
		//
		pComm->SaveOptions();

		// update grid
		UpdateGridItem(nRow, *pComm);

		// update bar
//		((CMainFrame*)AfxGetMainWnd())->UpdateBar(pComm);
		//((CMainFrame*)AfxGetMainWnd())->GetMainView()->GetDocument()->UpdateAllViews(NULL, 0, pComm);
	}
}
