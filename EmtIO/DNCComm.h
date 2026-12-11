// DNCComm.h: interface for the CDNCComm class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DNCCOMM_H__37449BDA_9332_11D3_B2F9_00001CD3E917__INCLUDED_)
#define AFX_DNCCOMM_H__37449BDA_9332_11D3_B2F9_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPort.h"

#define WM_USER_SENDFILE	(WM_APP + 20)
#define WM_USER_READFILE	(WM_APP + 21)
#define WM_USER_ADDLOG		(WM_APP + 22)
#define WM_USER_ADDNCLIST		(WM_APP + 23)
#define WM_USER_SENDMSG		(WM_APP + 24)


class CDNCComm : public CSerialPort
{
protected:
	//DECLARE_DYNCREATE(CDNCComm)
public:
	CDNCComm();
	virtual ~CDNCComm();

	enum { MSG_WAIT, MSG_START, MSG_STATUS, MSG_DONE, MSG_CANCELED, MSG_ERROR ,MSG_LINE}; // message type
protected:
	unsigned int m_bWait;
public:
	BOOL m_bRepeat,m_bFinishWait;
	int m_nStartCode;
	int m_nDelay; // in milliseconds
	int m_nEOT;
	CStringArray m_files;
	////CArray<int, int> m_lines; // starting lines
	CTime m_startTime;
	BOOL m_bCommand;
//	const CString GetSettings();
//	void SetFlowControl(int nFlowControl);
//	void SetSettings(int nBaudRate, int nParity, int nDataBits, int nStopBits, int nFlowControl);
//	void GetSettings(int& nBaudRate, int& nParity, int& nDataBits, int& nStopBits, int& nFlowControl);
//	int GetInBufferSize() { return 1024; }
	////void WriteToPort(const char* buffer) { ASSERT(0); }
	BOOL IsRepeat(){return m_bRepeat;}
//	int GetBufferSize() const { return m_nBufferSize; }
//	void SetBufferSize(int nBufferSize);
	void LoadOptions();
	void SaveOptions();
	void SetName(const CString name) { m_name = name; }
	const CString& GetName() const { return m_name; }
	void SetWait(unsigned int bWait);
	void SetParityOn(unsigned int bParity);
	BOOL GetWait();
	BOOL GetParityOn();
	//void SetExt(const CString ext) { m_ext = ext; }
	void SetExt(const CString ext);
	bool FindExt(LPCTSTR ext) const;
	const CString& GetExt() const { return m_ext; }
	void SetFolder(LPCTSTR lpszFolder) { _tcscpy(m_folder, lpszFolder); }
	LPCTSTR GetFolder() const { return m_folder; }
	//LPCTSTR GetFileType() const { return m_fileType; }
////	void SetMessageOwner(HWND hWnd) { m_threadInfo.hWnd = hWnd; }
	
	void SetMessageOwner(HWND hWnd) { m_hOwner = hWnd; }
	const CString GetFileName(LPCTSTR path) const;

	CString GetLine(){return m_sLine;}
	BOOL InitPort(int nPort,HWND hwnd);
	BOOL RunCommand(LPCTSTR pCmdLine);
	bool IsBusy(bool bShowMsg=false);
	static UINT SendFileProc(LPVOID pParam);
	//static UINT ReceiveFileProc(LPVOID pParam);
	BOOL ReceiveFileStart(LPCTSTR path);
	void ReceiveFileEnd();
	void SendFile(LPCTSTR path, BOOL bRemote=FALSE);
	void StopSendFile();
	//void StartSendFile();
	//void SendString(const CString& string);
	//virtual void ProcessInput(unsigned char c);
	virtual void ProcessInput(TCHAR* buf, DWORD length);
	void SaveCanceledFileInfo(LPCTSTR path, int nLine);
	int LoadCanceledFileInfo();
	void SaveSendLine(LPCTSTR path, int nLine);
	int GetEOTCode(){return m_nEOT;}
	BOOL IsFinishWait(){return m_bFinishWait;}
	BOOL IsWait(){return m_bWait;}
//	void SendLine(const char* line);
public: // THREADINFO
	CWinThread* m_pTransferThread;
	//m_pThread	CWinThread* pThread;
	//m_hOwner	HWND m_hWnd;
	//HANDLE hEventStop;
	//HANDLE hEventCanceled;
	// used by worker thread and/or message target (CWnd-derived class)
	//CDNCComm* pComm;
	//BOOL bSending;
	//BOOL bRemote; // TRUE if we send a file as a response to "get file" command
	TCHAR m_path[MAX_PATH];
	TCHAR m_message[1024];
	ULONGLONG m_nFileSize; // size of the file
	int m_nProgress; // number of bytes sent so far
	int m_nCurrentLine;
	//
	bool m_bReceiving;
	bool m_bSending;
	BOOL m_bRemote;
	HANDLE m_hTransferAbortEvent;
protected:
	CString m_name;
	TCHAR m_folder[MAX_PATH];
	CString m_ext;
	CStringArray m_extArray;
	CString m_sLine;
	//CString m_fileType;
//	THREADINFO m_threadInfo;
	CString m_input;

//	int m_nFlowControl;
//	int m_nBufferSize;
};

#endif // !defined(AFX_DNCCOMM_H__37449BDA_9332_11D3_B2F9_00001CD3E917__INCLUDED_)
