// DNCComm.cpp: implementation of the CDNCComm class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DNCComm.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//IMPLEMENT_DYNCREATE(CDNCComm, CSerialPort)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDNCComm::CDNCComm()
{
	m_nStartCode = 17;
	SetExt(_T("*.*"));
	m_bWait = 0;
	m_pTransferThread = NULL;
	m_path[0] = '\0';
	m_bSending = false;
	m_bReceiving = false;
	m_hTransferAbortEvent = NULL;
	m_bCommand = FALSE;

}

CDNCComm::~CDNCComm()
{
	if (m_bReceiving || m_bSending)
	{
		TRACE("CDNCComm::~CDNCComm... aborting transfer\n");
		SetEvent(m_hTransferAbortEvent);
		Sleep(500);
	}
}

void CDNCComm::SetWait(unsigned int bWait)
{
	unsigned int bit = 0xfffffffe;
	m_bWait &= bit;
	m_bWait = bWait; 
}
void CDNCComm::SetParityOn(unsigned int bParity)
{
	unsigned int bit = 0xfffffffd;
	bParity <<= 1;
	m_bWait &= bit;
	m_bWait |= bParity; 
}
BOOL CDNCComm::GetWait()
{
	return m_bWait & 1;
}
BOOL CDNCComm::GetParityOn()
{
	unsigned int pariity = m_bWait >> 1;
	return pariity & 1;
}

const CString CDNCComm::GetFileName(LPCTSTR path) const
{
	ASSERT(path != NULL);
//	CCJShell shell(path);

	// shell.GetRoot() always appends '\'
	CString folder(m_folder);
	if (folder == _T(""))
		folder = _T("C:\\");
	const int pos = max(0, folder.GetLength()-1);
	if (folder.GetAt(pos) != TCHAR('\\'))
		folder += TCHAR('\\');

//	if (shell.GetRoot() == folder)
//		return shell.GetFileName();
	return path;
}

void CDNCComm::LoadOptions()
{
	ASSERT(IsOpen());
	CWinApp *pApp = AfxGetApp();

	int nPort = GetCommPort();
	ASSERT(nPort >= 1);
	CString defaultName;
	defaultName.Format(_T("기계 %d"), nPort);
	CString section;
	section.Format(_T("COM%d"), nPort);
	SetName(pApp->GetProfileString(section, _T("Name"), defaultName));
	SetExt(pApp->GetProfileString(section, _T("Ext"), _T("*.nc")));
	_tcscpy(m_folder, pApp->GetProfileString(section, _T("Folder"), _T("C:\\")));
	unsigned int bit = pApp->GetProfileInt(section, _T("Wait"), 0);
	SetWait(bit);
	SetParityOn(bit);
	SetParityOn(pApp->GetProfileInt(section, _T("Wait"), 0));
	m_nStartCode = pApp->GetProfileInt(section, _T("Start Code"), 17);
	m_nDelay = pApp->GetProfileInt(section, _T("Delay"), 0);
	m_nEOT = pApp->GetProfileInt(section, _T("EOT"), 4);
	m_bRepeat = pApp->GetProfileInt(section, _T("Repeat"), 0);
	m_bFinishWait = pApp->GetProfileInt(section, _T("FinishWait"), 0);

	SetSettings(
		pApp->GetProfileInt(section, _T("Baud Rate"), 4800),
		pApp->GetProfileInt(section, _T("Parity"), 2),
		pApp->GetProfileInt(section, _T("Data Bits"), 7),
		pApp->GetProfileInt(section, _T("Stop Bits"), 0),
		pApp->GetProfileInt(section, _T("Flow Control"), XonXoffFlowControl),
		pApp->GetProfileInt(section,_T( "Buffer Size"), 1024));

	// 취소된 화일이 있으면 복원
	CString file = pApp->GetProfileString(section, _T("Canceled File"), _T(""));
	if (!file.IsEmpty())
	{
		m_files.Add(file);
		pApp->GetProfileInt(section, _T("Canceled Line"), 1); //later...
	}
}

void CDNCComm::SaveOptions()
{
	ASSERT(IsOpen());
	int nPort = GetCommPort();
	ASSERT(nPort >= 1);
	CString section;
	CWinApp *pApp = AfxGetApp();
	section.Format(_T("COM%d"), nPort);
	pApp->WriteProfileString(section, _T("Name"), GetName());
	pApp->WriteProfileString(section, _T("Ext"), GetExt());
	pApp->WriteProfileString(section, _T("Folder"), m_folder);

	int nBaudRate, nParity, nDataBits, nStopBits, nFlowControl, nBufferSize;
	GetSettings(nBaudRate, nParity, nDataBits, nStopBits, nFlowControl, nBufferSize);
	pApp->WriteProfileInt(section, _T("Baud Rate"), nBaudRate);
	pApp->WriteProfileInt(section, _T("Parity"), nParity);
	pApp->WriteProfileInt(section, _T("Data Bits"), nDataBits);
	pApp->WriteProfileInt(section, _T("Stop Bits"), nStopBits);
	pApp->WriteProfileInt(section, _T("Flow Control"), nFlowControl);
	pApp->WriteProfileInt(section, _T("Buffer Size"), nBufferSize);

	pApp->WriteProfileInt(section, _T("Wait"), m_bWait);
	pApp->WriteProfileInt(section, _T("Start Code"), m_nStartCode);
	pApp->WriteProfileInt(section, _T("Delay"), m_nDelay);
	pApp->WriteProfileInt(section, _T("EOT"), m_nEOT);
	pApp->WriteProfileInt(section, _T("Repeat"), m_bRepeat);
	pApp->WriteProfileInt(section, _T("FinishWait"), m_bFinishWait);
}

// nPort is 1-based
BOOL CDNCComm::InitPort(int nPort,HWND hwnd)
{
	ASSERT(nPort >= 1);
	
	try
	{
		CSerialPort::InitPort(hwnd, nPort, 4800, 'E', 7, 1, EV_RXCHAR, 2048);
		if (!IsOpen())
			return FALSE;
		LoadOptions();
//		StartMonitoring();
	}
	catch (CException* e)
	{
//		e->ReportError();
		e->Delete();
		return FALSE;
	}
	return TRUE;
}


BOOL CDNCComm::RunCommand(LPCTSTR pCmdLine)
{
	CString cmd(pCmdLine); //
	cmd.TrimLeft();
	cmd.TrimRight();
	if (cmd.IsEmpty())
	{
		// Null command
		return TRUE;
	}

	CString arg; //
	arg = cmd.Mid(1);
	arg.TrimLeft();
	arg.TrimRight();
	if(arg.Find('.') < 0)
		arg += _T(".nc");
	arg = _T("\\") + arg;
	cmd = cmd.Left(1);
	cmd.MakeLower();

	TRACE("cmd=[%s] arg=[%s]\n", (LPCTSTR)cmd, (LPCTSTR)arg);

	if (cmd == "cd")
	{
		::SetCurrentDirectory(GetFolder());
		if (!arg.IsEmpty())
		{
			::SetCurrentDirectory(arg);
		}

		TCHAR pwd[MAX_PATH];
		::GetCurrentDirectory(sizeof(pwd), pwd);
		SetFolder(pwd);
		_tcscat(pwd, _T("\r\n"));
		WriteString(pwd);
	}
	else if (cmd == "dir")
	{
		::SetCurrentDirectory(GetFolder());
		if (arg.IsEmpty())
			arg = "*.*";
		//
		CString list("\r\n");
		CString str;
		WIN32_FIND_DATA data;
		//findData.dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_NORMAL;
		HANDLE h = ::FindFirstFile(arg, &data);
		if (h == INVALID_HANDLE_VALUE)
			return FALSE;
		do
		{
			if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				str = "    <DIR>    ";
			else
			{
				str.Format(_T("%8d KB  "), ((data.nFileSizeHigh * MAXDWORD) + data.nFileSizeLow + 1023) / 1024);
			}
			list += str + data.cFileName + _T("\r\n");
		} while (::FindNextFile(h, &data));
		list += "\r\n";
		WriteString(list);
	}
	else if (cmd == "p")
	{
#ifndef _DEBUG
//		CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
//		if(pFrame->FindLock() == 0)
//			 return FALSE;
#endif
		if (IsBusy())
			return FALSE;
		if (arg.IsEmpty() || IsBusy())
			return FALSE;
		SetName(GetFolder() + arg);
		ReceiveFileStart(GetFolder() + arg);
	}
	else if (cmd == "end")
	{
		ReceiveFileEnd();
	}
	else if (cmd == "g")
	{
#ifndef _DEBUG
//		CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
//		 if(pFrame->FindLock() == 0)
//			 return FALSE;
#endif
		_stprintf(m_message, _T("%s%s"), GetFolder(), (LPCTSTR)arg);
		m_files.Add(m_message);
		CString str;
		str.Format(_T("%s 에서 %s"),GetName(),m_message);
		::PostMessage(m_hOwner, WM_USER_ADDNCLIST, 0, (LPARAM)(LPCTSTR)str);
		if(!IsBusy())
			SendFile(m_files[0]);
	}
	else if (cmd == "help")
	{
		static const TCHAR* help = _T("\r\n\
=== Help ===\r\n\
cd [dir]\r\n\
dir [*.*]\r\n\
get file\r\n\
put file\r\n\r\n");
		WriteString(help);
	}
	else if(cmd == "esc")
	{
		StopSendFile();
	}
	return TRUE;
}

BOOL CDNCComm::ReceiveFileStart(LPCTSTR path)
{
	if (path == NULL || path[0] == '\0')
		return FALSE;
	if (IsBusy())
		return FALSE;

	//m_recvFile.Close();

	try
	{
		m_recvFile.Open(path, CFile::modeWrite | CFile::modeCreate | CFile::shareDenyWrite);
		::PostMessage(m_hOwner, WM_USER_READFILE, CDNCComm::MSG_START, (LPARAM)this);
		m_bReceiving = true;
	}
	catch (CException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}
	return TRUE;
}


void CDNCComm::ReceiveFileEnd()
{
	m_recvFile.Close();
	::PostMessage(m_hOwner, WM_USER_READFILE, CDNCComm::MSG_DONE, (LPARAM)this);
	m_bReceiving = false;
}


bool CDNCComm::IsBusy(bool bShowMsg/*=false*/)
{
	if (m_bSending || m_bReceiving)
	{
		if (bShowMsg)
		{
			// Sending or receiving a file
			CString msg;
			msg.Format(_T("%s:에 파일를 %s 중입니다."),
				GetName(), m_path, m_bSending ? _T("보내는") : _T("받는"));
			AfxMessageBox(msg);
		}
		return TRUE;
	}
	return FALSE;
}


void CDNCComm::SendFile(LPCTSTR path, BOOL bRemote/*=FALSE*/)
{
	if (IsBusy(true))
		return;
#ifndef _DEBUG
//	CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
//	if(pFrame->FindLock() == 0)
//		return;
#endif
	_tcscpy(m_path, path);
	m_bRemote = bRemote;

//	if(m_bWait && !m_bRemote)
	if(GetWait())
	{
		::PostMessage(m_hOwner, WM_USER_SENDFILE, MSG_WAIT, (LPARAM)this);
		if (m_nStartCode == 0x11) // wait for Xon
		{
/*			for(int i=0; i < 50; i++)
			{
				Sleep(10);
				SetXOFF();
			}
*/
				SetXOFF();
				Sleep(300);
		}
//		else if(m_nStartCode == 0x01)
//			ClearDTR();
//		else if(m_nStartCode == 0x02)
//			ClearRTS();
//		::Sleep(3000);
		//ThreadResume();
	}
	else
	{
		// no need to wait m_nStartCode
		//2000. 02. 10. lsj
		//::PostMessage(m_threadInfo.hWnd, WM_USER_SENDFILE, MSG_START, (LPARAM)&m_threadInfo);
		//ThreadResume();
	}

	m_hTransferAbortEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	ASSERT(m_hTransferAbortEvent);

	m_pTransferThread = AfxBeginThread(SendFileProc, this);
	ASSERT(m_pTransferThread);

	TRACE("...waiting\n");
	if(GetWait())
	{
//		::PostMessage(m_hOwner, WM_USER_SENDFILE, MSG_WAIT, (LPARAM)this);
/*
			for(int i=0; i < 50; i++)
			{
				Sleep(10);
				SetXOFF();
			}
*/
		if (m_nStartCode == 0x11) // wait for Xon
			SetXOFF();
	}
	m_bSending = true;
}


void CDNCComm::StopSendFile()
{
	TRACE("CDNCComm::StopSendFile\n");
	SetXON();

	if(m_bSending)
	{
		SetEvent(m_hTransferAbortEvent);
		Sleep(500);
	}
	else if(m_bReceiving)
	{
		if(m_recvFile)
			m_recvFile.Close();
	}

	CloseHandle(m_hTransferAbortEvent);
	m_bSending = false;
}


// sends a file line by line
UINT CDNCComm::SendFileProc(LPVOID pParam)
{
	CDNCComm* pComm = (CDNCComm*)pParam;
	ASSERT(pComm);
	
	try
	{
		CStdioFile file(pComm->m_path, CFile::modeRead | CFile::shareDenyWrite);

		ULONGLONG nFileSize = file.GetLength();

		pComm->m_nFileSize = nFileSize;
		pComm->m_nProgress = 0;
		pComm->m_nCurrentLine = 0;
		pComm->m_bSending = true;
    pComm->m_nCurrentLine = pComm->LoadCanceledFileInfo();
//		theApp.GetProfileInt(section, "Canceled Line", 1); //later...

//		CString line;
		int nBlocks = 0;
		BOOL bStart = FALSE;
		int ii;
/*		for(ii = 0; ii < pComm->m_nCurrentLine; ii++)
		{
			file.ReadString(pComm->m_sLine);
			pComm->m_nProgress += pComm->m_sLine.GetLength();
		}
		pComm->m_nCurrentLine = ii;
*/
		while (true)
		{
			/*
			if (::WaitForSingleObject(pComm->m_hTransferAbortEvent, 0) == WAIT_OBJECT_0)
			{
				if (pComm->m_nEOT)
				{
					////pComm->TransmitChar(pComm->m_nEOT);
				}
				file.Close();
				pComm->m_bSending = false;
				::PostMessage(pComm->m_hOwner, WM_USER_SENDFILE, CDNCComm::MSG_CANCELED, (LPARAM)pComm);
				TRACE("SendFile Canceled.\n");
				return 0;
			}
			*/

			if (!file.ReadString(pComm->m_sLine))
				break;
			::PostMessage(pComm->m_hOwner, WM_USER_SENDFILE, CDNCComm::MSG_LINE,  (LPARAM)pComm);
//			::PostMessage(pComm->m_hOwner, WM_USER_SENDMSG, 0, (LPARAM)(LPCTSTR)line);
//			m_line.SetWindowText(str);
/*
			if(pComm->m_sLine.Find(_T("G00")) >= 0)
			{
				pComm->SaveSendLine(pComm->m_path,pComm->m_nCurrentLine);
				TRACE("SaveSendLine = %s , %d\n",pComm->m_path,pComm->m_nCurrentLine);
			}
*/
			if(pComm->GetParityOn() == TRUE)
			{
				ii = pComm->m_sLine.GetLength();
				if((ii & 1) == 1)
					pComm->m_sLine += " ";
			}
			pComm->m_sLine += "\r\n";

			if (pComm->m_nDelay != 0)
				::Sleep(pComm->m_nDelay);

			EnterCriticalSection(&pComm->m_csWriteBuffer);
			_tcscpy(pComm->m_writeBuffer, pComm->m_sLine);
			LeaveCriticalSection(&pComm->m_csWriteBuffer);
			SetEvent(pComm->m_hWriterEvent);
			//WaitForSingleObject(pComm->m_hTransferCompleteEvent, INFINITE);
			//pComm->WriteString(line);

			HANDLE hArray[2];
			hArray[0] = pComm->m_hTransferAbortEvent;
			hArray[1] = pComm->m_hTransferCompleteEvent;
			DWORD dwRes = WaitForMultipleObjects(2, hArray, FALSE, INFINITE);
			switch (dwRes)
			{
				case WAIT_OBJECT_0:
				{
					if (pComm->m_nEOT)
					{
						////pComm->TransmitChar(pComm->m_nEOT);
					}
					file.Close();
					pComm->m_bSending = false;
					::PostMessage(pComm->m_hOwner, WM_USER_SENDFILE, CDNCComm::MSG_CANCELED, (LPARAM)pComm);
					TRACE("SendFile Canceled.\n");
					return 0;
				}break;
			case WAIT_OBJECT_0 + 1:
				break;
			default:
				break;
			}

			pComm->m_nProgress += pComm->m_sLine.GetLength();
			pComm->m_nCurrentLine++;
//			TRACE("sent line %d: %s", pComm->m_nCurrentLine, line);

			if(!bStart)
			{
				::PostMessage(pComm->m_hOwner, WM_USER_SENDFILE, CDNCComm::MSG_START, (LPARAM)pComm);
				bStart = TRUE;
			}
			if (pComm->m_nProgress / 256 > nBlocks)
			{
				nBlocks = pComm->m_nProgress / 256;
				::PostMessage(pComm->m_hOwner, WM_USER_SENDFILE, CDNCComm::MSG_STATUS, (LPARAM)pComm);
			}
		}  // while
		file.Close();
		pComm->m_bSending = false;

		pComm->m_nProgress = pComm->m_nFileSize;
		::PostMessage(pComm->m_hOwner, WM_USER_SENDFILE, CDNCComm::MSG_STATUS, (LPARAM)pComm);
		::PostMessage(pComm->m_hOwner, WM_USER_SENDFILE, CDNCComm::MSG_DONE, (LPARAM)pComm);
	}
	catch (CException* e)
	{
		//e->ReportError();
		e->GetErrorMessage(pComm->m_message, sizeof(pComm->m_message));
		::PostMessage(pComm->m_hOwner, WM_USER_SENDFILE, CDNCComm::MSG_ERROR, (LPARAM)pComm);
		e->Delete();
	}

	TRACE("...exiting SendFileProc\n");
	pComm->m_bSending = false;

	return 0;
}
/*
	if(c == ')')
	{
//		TransmitChar(13);
//		TransmitChar(10);
		TRACE("Com%d:%s\n", GetCommPort(), (LPCTSTR)m_input);
		// show the command
		sprintf(m_threadInfo.message, _T("%s: 명령어 받음[%s]\r\n"), GetName(), (LPCTSTR)m_input);
		::PostMessage(m_threadInfo.hWnd, WM_USER_ADDLOG, 0, (LPARAM)(LPCTSTR)m_threadInfo.message);
		
		if (IsBusy())
		{
			sprintf(m_threadInfo.message, _T("%s: 파일 전송중이므로 위 명령어 무시\r\n"));
			::PostMessage(m_threadInfo.hWnd, WM_USER_ADDLOG, 0, (LPARAM)(LPCTSTR)m_threadInfo.message);
		}
		else
		{
			// process command
			RunCommand(m_input);
		}
		
		//
		m_bCommand = FALSE;
		m_input = _T("");
	}
	else if ((int)c == m_nStartCode)
	{
		if (m_threadInfo.pThread != NULL)
		{
			m_threadInfo.pThread->ResumeThread();
			TRACE("CDNCComm::ProcessInput... Com%d: resuming the send thread\n", GetCommPort());
		}
	}
	else if (c == '(')
		m_bCommand = TRUE;
	else if(m_bCommand && (c != '('))
	{
		m_input += c;
	}
*/
/*
void CDNCComm::ProcessInput(char* buf, DWORD length)
{
	if (length == 0)
		return;
	buf[length] = '\0';

	TRACE("CDNCComm::ProcessInput... buf = %s\n", buf);

	if(m_bReceiving)
	{
		try
		{
			m_recvFile.Write(buf, length);
		}
		catch (CFileException* e)
		{
			e->ReportError();
			e->Delete();
		}

		// update transfer progress bar
		// PostMessage()
	}
	else
	{
		WriteString(buf); // echo

		CString frag = buf;
		int pos = frag.FindOneOf("\r\n");
		if (pos == -1)
		{
			m_input += frag;
		}
		else
		{
			frag.SetAt(pos, '\0');
			m_input += frag;
			TRACE("Com%d:%s\n", GetCommPort(), (LPCTSTR)m_input);
			// show the command
			sprintf(m_message, "%s: Command: %s\r\n", GetName(), (LPCTSTR)m_input);
			::PostMessage(m_hOwner, WM_USER_ADDLOG, 0, (LPARAM)(LPCTSTR)m_message);
			
			if (IsBusy())
			{
				sprintf(m_message, "%s: 파일 전송중이므로 위 명령어 무시\r\n", GetName());
				::PostMessage(m_hOwner, WM_USER_ADDLOG, 0, (LPARAM)(LPCTSTR)m_message);
			}
			else
			{
				// process command
				RunCommand(m_input);
			}
			
			//
			m_input = _T("");
		}
	}
}
*/

void CDNCComm::ProcessInput(TCHAR* buf, DWORD length)
{
	if (length == 0)
		return;
	buf[length] = '\0';

//	TRACE("CDNCComm::ProcessInput... buf = %s\n", buf);

	if(m_bReceiving)
	{
		try
		{
			m_recvFile.Write(buf, length);
		}
		catch (CFileException* e)
		{
			e->ReportError();
			e->Delete();
		}

		// update transfer progress bar
		// PostMessage()
	}
	else
	{
//		WriteString(buf); // echo

		CString frag = buf;
//		int pos = frag.FindOneOf(")");
		if(length > 1)
		{
			CString strinput;
			frag.TrimLeft();
			frag.TrimRight();
			int ii,jj;
			TRACE("FRAG : %s length %d\n",frag,length);
			while(frag.GetLength() > 0)
			{
				strinput.Empty();
				ii = frag.FindOneOf(_T("("));
				jj = frag.FindOneOf(_T(")"));
				if((ii < 0) || (jj < 0))
				  break;
				strinput = frag.Mid(ii+1,jj-ii-1);
				TRACE("Com%d:%s\n", GetCommPort(), (LPCTSTR)strinput);
				// show the command
//				sprintf(m_message, "%s: Command: %s\r\n", GetName(), (LPCTSTR)strinput);
//				::PostMessage(m_hOwner, WM_USER_ADDLOG, 0, (LPARAM)(LPCTSTR)m_message);
				RunCommand(strinput);
				Sleep(1000);
				frag = frag.Mid(jj+1);
			}
		}
		else
		{
			if((frag != "(") && (frag != ")") && m_bCommand)
			{
				m_input += frag;
			}
			else if(frag == "(")
					m_bCommand = TRUE;
			else if(frag == ")")
			{
	//			frag.SetAt(pos, '\0');
	//			m_input += frag;
				m_bCommand = FALSE;
				TRACE("Com%d:%s\n", GetCommPort(), (LPCTSTR)m_input);
				// show the command
				_stprintf(m_message, _T("%s: Command: %s\r\n"), GetName(), (LPCTSTR)m_input);
				::PostMessage(m_hOwner, WM_USER_ADDLOG, 0, (LPARAM)(LPCTSTR)m_message);
				
				if (IsBusy())
				{
					_stprintf(m_message, _T("%s: 파일 전송중이므로 위 명령어 무시\r\n"), GetName());
					::PostMessage(m_hOwner, WM_USER_ADDLOG, 0, (LPARAM)(LPCTSTR)m_message);
				}
				else
				{
					// process command
					RunCommand(m_input);
				}
				
				//
				m_input = _T("");
			}
		}
	}
}
// 최근에 보낸 화일명과 라인 수를 여기에서 저장하고
// LoadOptions에서 복원함.
void CDNCComm::SaveCanceledFileInfo(LPCTSTR path, int nLine)
{
	int nPort = GetCommPort();
	CWinApp *pApp = AfxGetApp();
	ASSERT(nPort >= 1);
	CString section;
	section.Format(_T("COM%d"), nPort);
	pApp->WriteProfileString(section, _T("Canceled File"), path);
//	theApp.WriteProfileInt(section, "Canceled Line", nLine);
}

void CDNCComm::SaveSendLine(LPCTSTR path, int nLine)
{
	CWinApp *pApp = AfxGetApp();
	int nPort = GetCommPort();
	ASSERT(nPort >= 1);
	CString section;
	section.Format(_T("COM%d"), nPort);
	pApp->WriteProfileString(section, _T("Canceled File"), path);
	pApp->WriteProfileInt(section, _T("Canceled Line"), nLine);
}
// 최근에 보낸 화일명과 라인 수를 여기에서 저장하고
// LoadOptions에서 복원함.
int CDNCComm::LoadCanceledFileInfo()
{
	CWinApp *pApp = AfxGetApp();
	int nLine;
	int nPort = GetCommPort();
	ASSERT(nPort >= 1);
	CString section;
	section.Format(_T("COM%d"), nPort);
	nLine = pApp->GetProfileInt(section, _T("Canceled Line"), 0);
	return nLine;
}

void CDNCComm::SetExt(const CString ext)
{
	m_ext = ext;
	m_ext.MakeLower();

	m_extArray.RemoveAll();

	TCHAR tokens[1024];
	const TCHAR* delimiters = _T(";, "); // semicolon, comma, blank
	_tcscpy(tokens, m_ext);
	TCHAR* p = _tcstok(tokens, delimiters);
	while (p != NULL)
	{
		m_extArray.Add(CString(p));
		p = _tcstok(NULL, delimiters);
	}
#ifdef _DEBUG
	TRACE("CDNCComm::SetExt... Extentions follow...\n");
	for (int i = 0; i < m_extArray.GetSize(); i++)
	{
		TRACE("\t%d %s\n", i, m_extArray[i]);
	}
#endif
}

bool CDNCComm::FindExt(LPCTSTR ext) const
{
	//TRACE("CDNCComm::FindExt(%s)   m_extArray.GetSize() = %d\n", ext, m_extArray.GetSize());

	if (m_extArray.GetSize() == 0)
		return true;

	CString e(ext);
	e.MakeLower();
	if (e.IsEmpty())
		return false;

	for (int i = 0; i < m_extArray.GetSize(); i++)
	{
		if (e == m_extArray[i] || m_extArray[i] == "*.*")
			return true;
	}
	return false;
}
