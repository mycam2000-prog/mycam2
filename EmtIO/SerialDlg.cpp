// SerialDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "SerialDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "settingsdlg.h"

// CSerialDlg dialog.

IMPLEMENT_DYNAMIC(CSerialDlg, CDialogEx)

CSerialDlg::CSerialDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CSerialDlg::IDD), m_pParent(pParent)
{
//	m_ShellTree = NULL;
	m_pComm = NULL;
}

CSerialDlg::~CSerialDlg()
{
}

void CSerialDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PORT_LIST, m_ListPort);
	DDX_Control(pDX, IDC_SEND_DATA, m_SendData);
	DDX_Control(pDX, IDC_STATUS_PROGRESS, m_progress);
	DDX_Control(pDX, IDC_STATUS_LOG, m_log);
	DDX_Control(pDX, IDC_FILE_LIST, m_ListFile);
	DDX_Control(pDX, IDC_LIST_SEND, m_ListSend);
	DDX_Control(pDX, IDC_TREE_FINDPATH, m_FindPathTree);
}


BEGIN_MESSAGE_MAP(CSerialDlg, CDialogEx)
	ON_BN_CLICKED(IDC_SETTING, &CSerialDlg::OnClickedSetting)
	ON_BN_CLICKED(IDC_BNT_SEND, &CSerialDlg::OnClickedBntSend)
	ON_MESSAGE(WM_USER_SENDFILE, OnSendMsg)
	ON_BN_CLICKED(IDC_BNT_RECV, &CSerialDlg::OnClickedBntRecv)
	ON_BN_CLICKED(IDC_BNT_STOP, &CSerialDlg::OnClickedBntStop)
	ON_CBN_SELCHANGE(IDC_PORT_LIST, &CSerialDlg::OnSelchangePortList)
	ON_NOTIFY(TVN_SELCHANGED, IDC_TREE_FINDPATH, &CSerialDlg::OnSelchangedTreeFindpath)
	ON_LBN_DBLCLK(IDC_FILE_LIST, &CSerialDlg::OnDblclkFileList)
	ON_LBN_DBLCLK(IDC_LIST_SEND, &CSerialDlg::OnDblclkListSend)
END_MESSAGE_MAP()


// CSerialDlg message handlers.


BOOL CSerialDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
//	CMainFrame* pFrame = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
//	ASSERT_VALID(pFrame);
	m_progress.SetPos(0);
	BOOL rt = m_machines.Initialize(m_pParent);
	if(rt == TRUE)
	{
		CDNCComm* pComm;
		int cnt = m_machines.GetSize();
		for(int i =0; i<cnt; i++)
		{
			pComm = m_machines[i];
			pComm->m_files.RemoveAll();
			m_ListPort.AddString(pComm->GetName());
		}
		m_ListPort.SetCurSel(0);
		m_pComm = m_machines[0];
		m_pComm->SetMessageOwner(GetSafeHwnd());
	}
	else
	{
		return FALSE;
	}

	m_FindPathTree.AddHidFolder(CSIDL_BITBUCKET);
	m_FindPathTree.AddHidFolder(CSIDL_CONTROLS); 
	m_FindPathTree.DisplayTree();
	CString str;
	str = _T("c:\\user");
//	m_ShellTree = new CShellTree();
//	m_ShellTree->Create(IDC_TREE_FINDPATH);
//	m_FindPathTree.TunnelTree(str);
	
	//add test port
/*	CString str;
	HTREEITEM hroot,hitem,hsub;

	hroot = m_FindPathTree.GetRootItem();
	hitem = m_FindPathTree.GetChildItem(hroot);
	str = m_FindPathTree.GetItemText(hitem);
	while(hitem)
	{
		m_FindPathTree.SetCheck(hitem,FALSE);
		if(m_FindPathTree.ItemHasChildren(hitem))
		{
		}
		hitem = m_FindPathTree.GetNextItem(hitem,TVGN_NEXT);
	}

	str = m_FindPathTree.GetItemText(hitem);
	hsub = m_FindPathTree.GetChildItem(hitem);
	str = m_FindPathTree.GetItemText(hsub);
	hitem = m_FindPathTree.GetNextVisibleItem(hitem);
	str = m_FindPathTree.GetItemText(hitem);
*/
	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


void CSerialDlg::OnClickedSetting()
{
	// TODO: Add your control notification handler code here.
	CSettingsDlg dlg(m_machines);
	if(dlg.DoModal() == IDOK)
	{
	}
}


void CSerialDlg::OnClickedBntSend()
{
	// TODO: Add your control notification handler code here.
		CWinApp *pApp = AfxGetApp();
//			CString ext = pApp->GetProfileString(_T("DIRECTORY"), _T("EXTENTION"), _T(".nc?"));
		CString ext = _T(".nc");
		CString str,s1,s2,s3,s4;
		s1 = _T("NC Files(*")+ext+_T(")|*");
		s2 = _T("|NC files(*.ncM)|*.ncM|NC files(*.ncF)|*.ncF|NC files(*.nc?)|*.nc?|Agie files(*.geo)|*.geo|Job files(*.job)|*.job|Drill files(*.drl)|*.drl|ISO files(Charmill)(*.iso)|*.iso|command files(Charmill)(*.cmd)|*.cmd|post files(*.pst)|*.pst|header files(*.hed)|*.hed|Lib. files(*.lib)|*.lib|All files(*.*)|*.*||");
		str.Format(_T("%s%s%s"),s1,ext,s2);
		CString strFile = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
		CString strDir = pApp->GetProfileString(_T("DIRECTORY"), _T("CURRENTDIR_NC"), _T("c:\\"));

		CFileDialog dlg(TRUE, ext, strDir+strFile,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
		if(dlg.DoModal()==IDOK)
		{
			int cnt = m_ListPort.GetCurSel();
			m_pComm = m_machines[cnt];
			m_pComm->SetMessageOwner(GetSafeHwnd());
			m_pComm->SendFile(dlg.GetPathName().GetBuffer());
		}
}

void CSerialDlg::AddLog(LPCTSTR pchData)
{
	CString str;

	int len = m_log.GetWindowTextLength();
	if (len >= 16384)
	{
		m_log.GetWindowText(str);
		m_log.SetWindowText(str.GetBuffer(len)+4097);
		len -= 4097;
	}
	str = pchData;
	m_log.SetSel(len, len);
	m_log.ReplaceSel(str);
}


LRESULT CSerialDlg::OnSendMsg(WPARAM wParam, LPARAM lParam)
{
CDNCComm* pComm = reinterpret_cast<CDNCComm*>(lParam);
	ASSERT(::AfxIsValidAddress(pComm, sizeof(CDNCComm), FALSE));
	CString buf;
//	CString str;
//	str.Format(_T("%s"), (LPCTSTR)lParam);

	switch (wParam)
	{
		case CDNCComm::MSG_LINE:
		{
			if (pComm == m_pComm)
			{
/*				CString str;
				if(pComm->GetLine().IsEmpty() == FALSE)
				{
					str.Format(_T("%s"), pComm->GetLine());
					SetDlgItemText(IDC_SEND_DATA, str);
				}
*/			}
		}break;
		case CDNCComm::MSG_START:
		{
			if (pComm == m_pComm)
			{
			int cnt = pComm->m_files.GetSize();
				SetDlgItemText(IDC_STATUS_FILENAME, pComm->GetFileName(pComm->m_path));
//				AdjustControls();
			}
//			pComm->m_startTime = CTime::GetCurrentTime();
		
			// log
			buf.Format(_T("%s: Sending... %s [%d ����Ʈ]\r\n"), pComm->GetName(), pComm->m_path, pComm->m_nFileSize);
			AddLog(buf);

			// LED
//			m_LEDPanel.UpdateState(pComm->GetCommPort()-1, CLEDPanel::sending);

		}break;
		case CDNCComm::MSG_STATUS:
		{
			if (pComm != m_pComm)
				break;
		
			m_progress.SetRange(0, (int)max(1,pComm->m_nFileSize));
			m_progress.SetPos(pComm->m_nProgress);
		
			// update the percent control
	//		buf.Format(_T("%d%% "), (pComm->m_nFileSize == 0) ? 100 : 100 * pComm->m_nProgress / pComm->m_nFileSize);
	//		SetDlgItemText(IDC_STATUS_PERCENT, buf);
		
			// update the elapsed time control
		}break;
		case CDNCComm::MSG_WAIT:
		{
			if (pComm == m_pComm)
			{
//				SetDlgItemText(IDC_STATUS_FILENAME, pComm->GetFileName(pComm->m_path));
//				AdjustControls();
			}
//			pComm->m_startTime = CTime::GetCurrentTime();
		
			// log
			buf.Format(_T("%s : Waiting... \r\n"), pComm->GetName());
			AddLog(buf);

			// LED
			//m_LEDPanel.UpdateState(pComm->GetCommPort()-1, CLEDPanel::sending);
		}break;
	case CDNCComm::MSG_DONE:
		pComm->SaveCanceledFileInfo(_T(""), 0);
		pComm->SaveSendLine(_T(""), 0);

		// log
		buf.Format(_T("%s: finished[%d��]\r\n"), pComm->GetName(), pComm->m_nCurrentLine);
		AddLog(buf);

		if(!pComm->m_bRemote)
		{
			// remove the file
			if(pComm->m_files.GetSize() > 0)
			{
				pComm->m_files.RemoveAt(0);
				if (pComm == m_pComm)
				{
//					m_list.DeleteString(0);
				}
			}
		}

		// send the next file if available
		if (!pComm->m_bRemote && pComm->m_files.GetSize() > 0)
		{
			if(pComm->IsFinishWait())
				pComm->SetXOFF();
			pComm->SendFile(pComm->m_files[0]);
		}
		else
		{
//			if (pComm == m_pComm)
//				AdjustControls();
			// LED
	//		m_LEDPanel.UpdateState(pComm->GetCommPort()-1, CLEDPanel::online);
		}
		break;
		case CDNCComm::MSG_CANCELED:
			pComm->SaveCanceledFileInfo(pComm->m_path, pComm->m_nCurrentLine);

			// log
			buf.Format(_T("%s : Canceld... [%d��]\r\n"), pComm->GetName(),pComm->m_nCurrentLine);
			AddLog(buf);
		
//			if (pComm == m_pComm)
//				AdjustControls();
			// LED
//			m_LEDPanel.UpdateState(pComm->GetCommPort()-1, CLEDPanel::online);
			break;
		case CDNCComm::MSG_ERROR:
			// log
			//buf.Format(_T("%s fine not found... %s [%s]\r\n"), pComm->GetName(), pComm->m_path, GetElapsedTime(pComm->m_startTime));
			//AddLog(buf);
			buf.Format(_T("      %s\r\n"), pComm->m_message);
			AddLog(buf);
		
//			if (pComm == m_pComm)
//				AdjustControls();
			// LED
//			m_LEDPanel.UpdateState(pComm->GetCommPort()-1, CLEDPanel::online);
			break;
	}
	return FALSE;
}



void CSerialDlg::OnClickedBntRecv()
{
	// TODO: Add your control notification handler code here.
}


void CSerialDlg::OnClickedBntStop()
{
	// TODO: Add your control notification handler code here.
	TRACE("CSerialDlg::OnStatusStop()\n");
	ASSERT(m_pComm);
	if(m_pComm->IsBusy())
		m_pComm->StopSendFile();
}


void CSerialDlg::OnSelchangePortList()
{
	// TODO: Add your control notification handler code here.
	int cnt = m_ListPort.GetCurSel();
	m_pComm = m_machines[cnt];

	m_progress.SetRange(0, max(1,(int)m_pComm->m_nFileSize));
	m_progress.SetPos(m_pComm->m_nProgress);
	SetDlgItemText(IDC_STATUS_FILENAME, m_pComm->GetFileName(m_pComm->m_path));
	m_ListSend.ResetContent();
	int size = m_pComm->m_files.GetSize();
	for(int i=0; i < size; i++)
	{
		m_ListSend.AddString(m_pComm->m_files.GetAt(i));
	}
	m_ListSend.RedrawWindow();
}

void  CSerialDlg::FindFile(CString strFolderPath)
{
	CFileFind finder;
	BOOL working = finder.FindFile(strFolderPath + "\\*.nc");

	while (working)
	{
		working = finder.FindNextFile();

		if (!finder.IsDirectory())
		{
			CString curfile = finder.GetFileName();
			m_ListFile.AddString(curfile);
		}
	}

	finder.Close();
}


void CSerialDlg::OnSelchangedTreeFindpath(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here.
	m_ListFile.ResetContent();

	HTREEITEM hItem = m_FindPathTree.GetSelectedItem();

	m_nameFolder = m_FindPathTree.GetInfo(hItem);

	UpdateData(FALSE);

	FindFile(m_nameFolder);

	*pResult = 0;
}


void CSerialDlg::OnDblclkFileList()
{
	// TODO: Add your control notification handler code here.
	CString szText;
	int nList = 0;

	nList = m_ListFile.GetCurSel();      
	if(nList >= 0)
	{
		m_ListFile.GetText(nList, szText);
		m_ListSend.AddString(szText);
		m_pComm->m_files.Add(szText);
	}
	m_ListSend.RedrawWindow();
}


void CSerialDlg::OnDblclkListSend()
{
	// TODO: Add your control notification handler code here.
	int cnt = m_ListSend.GetCurSel();
	if(cnt >= 0)
	{
		m_ListSend.DeleteString(cnt);
		m_pComm->m_files.RemoveAt(cnt);
	}
}
