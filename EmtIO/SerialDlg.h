#pragma once


// CSerialDlg 대화 상자입니다.

class CDNCComm;

#include "MachineArray.h"
#include "TextProgressCtrl.h"
#include "FileTreeCtrl.h"
#include "shellTree.h"
#include "resource.h"

class EMTIO_EXPORT CSerialDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSerialDlg)

public:
	CSerialDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSerialDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SERIALDLG };
	CMachineArray m_machines;
	CWnd* m_pParent;
	CDNCComm* m_pComm;
	CListBox m_ListFile;
	CListBox m_ListSend;
	CFileTreeCtrl m_FindPathTree;
//	CShellTree * m_ShellTree;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	void AddLog(LPCTSTR pchData);
	void  FindFile(CString strFolderPath);

	virtual BOOL OnInitDialog();
	CComboBox m_ListPort;
	CEdit m_SendData;
	CEdit m_RcvList;
	CTextProgressCtrl m_progress;
	CEdit m_log;
	CString m_nameFolder;

	afx_msg void OnClickedSetting();
	afx_msg void OnClickedBntRecv();
	afx_msg void OnClickedBntStop();
	afx_msg void OnSelchangePortList();
	afx_msg void OnSelchangedTreeFindpath(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnClickedBntSend();
	afx_msg LRESULT OnSendMsg(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDblclkFileList();
	afx_msg void OnDblclkListSend();
};
