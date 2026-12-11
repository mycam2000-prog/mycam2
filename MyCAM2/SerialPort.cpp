// SerialPort.cpp: implementation of the CSerialPort class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPort.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPort::CSerialPort()
{
	::ZeroMemory(&m_dcb, sizeof(DCB));
	m_dcb.DCBlength = sizeof(DCB);
	m_dcb.fBinary = 1;
	m_dcb.fParity = 1;
	m_dcb.fErrorChar = 1;
	m_dcb.XonChar = 0x11;
	m_dcb.XoffChar = 0x13;
	m_dcb.ErrorChar = '?';
	m_dcb.EofChar = 26;

	m_pReaderThread = NULL;
	m_pWriterThread = NULL;
	m_hStatusMessageEvent = NULL;
	m_hThreadExitEvent = NULL;
	m_hWriterEvent = NULL;
	m_hTransferCompleteEvent = NULL;
	InitializeCriticalSection(&m_csWriteBuffer);

	m_bNoReading = FALSE;
	m_bNoWriting = FALSE;
	m_bNoEvents = FALSE;
	m_bNoStatus = FALSE;
	m_bShowTimeouts = TRUE;
	m_dwEventFlags = EV_RXCHAR;

	SetCommPort(0); // initally illegal port number

	SetSettings(4800, EVENPARITY, 7, ONESTOPBIT, XonXoffFlowControl, 1024);
}

CSerialPort::~CSerialPort()
{
	TRACE("begin CSerialPort::~CSerialPort\n");
	SetEvent(m_hThreadExitEvent);
	::Sleep(100); // need more elaborate mechanism... 2000/03/07 LSJ

	CloseHandle(m_hStatusMessageEvent);
	CloseHandle(m_hThreadExitEvent);
	DeleteCriticalSection(&m_csWriteBuffer);
	TRACE("end   CSerialPort::~CSerialPort\n");
}

/*
typedef struct _DCB { // dcb 
    DWORD DCBlength;           // sizeof(DCB) 
    DWORD BaudRate;            // current baud rate 
    DWORD fBinary: 1;          // binary mode, no EOF check 
    DWORD fParity: 1;          // enable parity checking 
    DWORD fOutxCtsFlow:1;      // CTS output flow control 
    DWORD fOutxDsrFlow:1;      // DSR output flow control 
    DWORD fDtrControl:2;       // DTR flow control type 
    DWORD fDsrSensitivity:1;   // DSR sensitivity 
    DWORD fTXContinueOnXoff:1; // XOFF continues Tx 
    DWORD fOutX: 1;            // XON/XOFF out flow control 
    DWORD fInX: 1;             // XON/XOFF in flow control 
    DWORD fErrorChar: 1;       // enable error replacement 
    DWORD fNull: 1;            // enable null stripping 
    DWORD fRtsControl:2;       // RTS flow control 
    DWORD fAbortOnError:1;     // abort reads/writes on error 
    DWORD fDummy2:17;          // reserved 
    WORD wReserved;            // not currently used 
    WORD XonLim;               // transmit XON threshold 
    WORD XoffLim;              // transmit XOFF threshold 
    BYTE ByteSize;             // number of bits/byte, 4-8 
    BYTE Parity;               // 0-4=no,odd,even,mark,space 
    BYTE StopBits;             // 0,1,2 = 1, 1.5, 2 
    char XonChar;              // Tx and Rx XON character 
    char XoffChar;             // Tx and Rx XOFF character 
    char ErrorChar;            // error replacement character 
    char EofChar;              // end of input character 
    char EvtChar;              // received event character 
    WORD wReserved1;           // reserved; do not use 
} DCB; 
*/

void CSerialPort::SetBufferSize(int nBufferSize)
{
	m_nBufferSize = nBufferSize;
	if (IsOpen())
		Setup(nBufferSize, nBufferSize);
}

void CSerialPort::SetFlowControl(int nFlowControl)
{
	m_nFlowControl = nFlowControl;

	m_dcb.fDsrSensitivity = FALSE;
	switch (m_nFlowControl)
	{
    case NoFlowControl:
		m_dcb.fOutxCtsFlow = FALSE;
		m_dcb.fOutxDsrFlow = FALSE;
		m_dcb.fOutX = FALSE;
		m_dcb.fInX = FALSE;
		break;
    case CtsRtsFlowControl:
		m_dcb.fOutxCtsFlow = TRUE;
		m_dcb.fOutxDsrFlow = FALSE;
		m_dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
		m_dcb.fOutX = FALSE;
		m_dcb.fInX = FALSE;
		break;
    case CtsDtrFlowControl:
		m_dcb.fOutxCtsFlow = TRUE;
		m_dcb.fOutxDsrFlow = FALSE;
		m_dcb.fDtrControl = DTR_CONTROL_HANDSHAKE;
		m_dcb.fOutX = FALSE;
		m_dcb.fInX = FALSE;
		break;
    case DsrRtsFlowControl:
		m_dcb.fOutxCtsFlow = FALSE;
		m_dcb.fOutxDsrFlow = TRUE;
		m_dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
		m_dcb.fOutX = FALSE;
		m_dcb.fInX = FALSE;
		break;
    case DsrDtrFlowControl:
		m_dcb.fOutxCtsFlow = FALSE;
		m_dcb.fOutxDsrFlow = TRUE;
		m_dcb.fDtrControl = DTR_CONTROL_HANDSHAKE;
		m_dcb.fOutX = FALSE;
		m_dcb.fInX = FALSE;
		break;
    case XonXoffFlowControl:
		m_dcb.fOutxCtsFlow = FALSE;
		m_dcb.fOutxDsrFlow = FALSE;
		m_dcb.fOutX = TRUE;
		m_dcb.fInX = TRUE;
		m_dcb.XonChar = 0x11;
		m_dcb.XoffChar = 0x13;
		m_dcb.XoffLim = 100;
		m_dcb.XonLim = 100;
		break;
    default:
		ASSERT(FALSE);
		break;
	}
}

const CString CSerialPort::GetSettings()
{
	static char *parity[] = { "None", "Odd", "Even", "Mark", "Space" };
	static char *stopbits[] = { "1", "1.5", "2" };

	CString buf;
	buf.Format(_T("%d,%c,%d,%s"), m_dcb.BaudRate, parity[m_dcb.Parity][0], (int)m_dcb.ByteSize, stopbits[m_dcb.StopBits]);
	return buf;
}

void CSerialPort::GetSettings(int& nBaudRate, int& nParity, int& nDataBits, int& nStopBits, int& nFlowControl, int& nBufferSize) const
{
	nBaudRate = m_dcb.BaudRate;
	nParity = m_dcb.Parity;
	nDataBits = m_dcb.ByteSize;
	nStopBits = m_dcb.StopBits;
	nFlowControl = m_nFlowControl;
	nBufferSize = m_nBufferSize;
}


// baudrate etc..
// flow control
// input/output buffer sizes
void CSerialPort::SetSettings(int nBaudRate, int nParity, int nDataBits, int nStopBits, int nFlowControl, int nBufferSize)
{
	m_dcb.BaudRate = nBaudRate;
	m_dcb.Parity = nParity;
	m_dcb.ByteSize = nDataBits;
	m_dcb.StopBits = nStopBits;

	m_nBufferSize = nBufferSize;

	SetFlowControl(nFlowControl);

	if (IsOpen())
	{
		SetState(m_dcb);
		Setup(nBufferSize, nBufferSize);
	}
	SetBufferSize(nBufferSize);
}

void CSerialPort::InitPort(HWND hPortOwner, UINT portNumber, UINT baud, char parity, UINT databits, UINT stopsbits, DWORD dwCommEvents, UINT nBufferSize)
{
	ASSERT(hPortOwner);
	m_hOwner = hPortOwner;
	
	ASSERT(1 <= portNumber);
	SetCommPort(portNumber);

	//
	// get tty settings from settings dialog
	//
	///UpdateTTYInfo();
	
	CString port;
	port.Format(_T("\\\\.\\COM%d"), portNumber);
	
	//
	// open communication port handle
	//
	m_hComm = CreateFile(port,
		GENERIC_READ | GENERIC_WRITE,
		0,
		0,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED,
		0);
	
	if (m_hComm == INVALID_HANDLE_VALUE) {
		TRACE("CreateFile failed: %s.", port);
		//return FALSE;
		AfxThrowSerialException();
	}
	
	// Save original comm timeouts and set new ones
	//if (!GetCommTimeouts( COMDEV(TTYInfo), &(TIMEOUTSORIG(TTYInfo))))
	//    ErrorReporter("GetCommTimeouts");
	COMMTIMEOUTS timeouts;
	timeouts.ReadIntervalTimeout = MAXDWORD;
	timeouts.ReadTotalTimeoutMultiplier = MAXDWORD;
	timeouts.ReadTotalTimeoutConstant = MAXDWORD - 1000;
	timeouts.WriteTotalTimeoutMultiplier = 0;
	timeouts.WriteTotalTimeoutConstant = MAXDWORD;
	SetTimeouts(timeouts);
	
	//
	// Set port state
	//
	//UpdateConnection();

	// caller(CDNCComm) reads parameters from registry and sets them.
	//SetSettings(baud, parity, databits, stopbits, nBufferSize);
	
	// set comm buffer sizes
	//SetupComm(COMDEV(TTYInfo), MAX_READ_BUFFER, MAX_WRITE_BUFFER);
	
	// raise DTR
	SetDTR();
	
	// status message event
	m_hStatusMessageEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	if (m_hStatusMessageEvent == NULL)
		AfxThrowSerialException();
		//ErrorReporter("CreateEvent (Status message event)");
	
	// thread exit event
	m_hThreadExitEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (m_hThreadExitEvent == NULL)
		AfxThrowSerialException();
		//ErrorReporter("CreateEvent (Thread exit event)");        
	
	// start threads and set initial thread state to not done
	StartThreads();
	
	// set overall connect flag
	//CONNECTED( TTYInfo ) = TRUE ;
	
	//return COMDEV(TTYInfo);
	
	//return TRUE;
}

// returns TRUE on success
void CSerialPort::StartThreads()
{
//	DWORD dwReadId;
//	DWORD dwWriterId;
	
//	m_pReaderThread = CreateThread( NULL, 
//		0,
//		//(LPTHREAD_START_ROUTINE)
//		ReaderProc,
//		this, 
//		0, 
//		&dwReadId);
	
	m_pReaderThread = AfxBeginThread(ReaderProc, this);
	if (m_pReaderThread == NULL)
	{
		TRACE("CreateThread(Reader/Status)");
		AfxThrowSerialException();
	}

//	m_pWriterThread = CreateThread( NULL, 
//		0, 
//		//(LPTHREAD_START_ROUTINE)
//		WriterProc,
//		this, 
//		0, 
//		&dwWriterId);
	m_pWriterThread = AfxBeginThread(WriterProc, this);
	if (m_pWriterThread == NULL)
	{
		TRACE("CreateThread (Writer)");
		AfxThrowSerialException();
	}
}





DWORD CSerialPort::ErrorExtender(DWORD dwError, TCHAR ** szBuffer)
{
    DWORD dwRes = 0;

    dwRes = FormatMessage( FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_ALLOCATE_BUFFER | 80 ,
                          NULL, dwError,
                          MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US),
                          (LPTSTR) szBuffer, 0, NULL);

    if (dwRes == 0) {
        *szBuffer = (TCHAR*)LocalAlloc(LPTR, 1);
        return 1;
    }

    return dwRes;
}


void CSerialPort::ErrorReporter(TCHAR * szMessage)
{
    TCHAR * szFormat = _T("Error %d: %s.\n\r%s\r\n");    // format for wsprintf
    TCHAR * szExtended;      // error string translated from error code
    TCHAR * szFinal;         // final string to report
    DWORD dwExtSize;
    DWORD dwErr;

    dwErr = GetLastError();

    /*
        Get error string from system
    */
    dwExtSize = ErrorExtender(dwErr, &szExtended);
    
    /*
        allocate buffer for error string from system, passed in string
        and extra stuff from the szFormat string
    */
    szFinal = (TCHAR*)LocalAlloc(LPTR, _tcslen(szMessage) + dwExtSize + 30);

    if (szFinal == NULL)	// if no final buffer, then can't format error
        AfxMessageBox(_T("Cannot properly report error."));
    else {	
        wsprintf(szFinal, szFormat, dwErr, szMessage, szExtended);

        //OutputDebugString(szFinal);

        //if (DISPLAYERRORS(TTYInfo))
            AfxMessageBox(szFinal);

        LocalFree(szFinal);                  // free final buffer
    }

    /*
        free extended string buffer
    */
    LocalFree(szExtended);

    return;
}



#define AMOUNT_TO_READ          512
#define NUM_READSTAT_HANDLES    4

UINT CSerialPort::ReaderProc(LPVOID lpParam)
{
	OVERLAPPED osReader = {0};  // overlapped structure for read operations
	OVERLAPPED osStatus = {0};  // overlapped structure for status operations
	HANDLE     hArray[NUM_READSTAT_HANDLES];
	DWORD      dwStoredFlags = 0xFFFFFFFF;      // local copy of event flags
	DWORD      dwCommEvent;     // result from WaitCommEvent
	DWORD      dwOvRes;         // result from GetOverlappedResult
	DWORD 	   dwRead;          // bytes actually read
	DWORD      dwRes;           // result from WaitForSingleObject
	BOOL       fWaitingOnRead = FALSE;
	BOOL       fWaitingOnStat = FALSE;
	BOOL       fThreadDone = FALSE;
	//char   	   lpBuf[AMOUNT_TO_READ];
	TCHAR   	   lpBuf[AMOUNT_TO_READ + 32]; // +32 is important
	//HWND  	   hTTY;
	
	//hTTY = (HANDLE) lpV;
	ASSERT(lpParam);
	CSerialPort* pPort = (CSerialPort*)lpParam;

	//
	// create two overlapped structures, one for read events
	// and another for status events
	//
	osReader.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (osReader.hEvent == NULL)
	{
		pPort->ErrorInComm(_T("CreateEvent (Reader Event)"));
	}
	
	osStatus.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (osStatus.hEvent == NULL)
	{
		pPort->ErrorInComm(_T("CreateEvent (Status Event)"));
	}
	
	//
	// We want to detect the following events:
	//   Read events (from ReadFile)
	//   Status events (from WaitCommEvent)
	//   Status message events (from our UpdateStatus)
	//   Thread exit evetns (from our shutdown functions)
	//
	hArray[0] = osReader.hEvent;
	hArray[1] = osStatus.hEvent;
	hArray[2] = pPort->m_hStatusMessageEvent;
	hArray[3] = pPort->m_hThreadExitEvent;
	
	//
	// initial check, forces updates
	//
	pPort->CheckModemStatus(TRUE);
	pPort->CheckComStat(TRUE);
	
	while ( !fThreadDone )
	{
		//
		// If no reading is allowed, then set flag to
		// make it look like a read is already outstanding.
		//
		if (NOREADING( pPort ))
			fWaitingOnRead = TRUE;
		
		//
		// if no read is outstanding, then issue another one
		//
		if (!fWaitingOnRead)
		{
			if (!ReadFile(COMDEV(pPort), lpBuf, AMOUNT_TO_READ, &dwRead, &osReader))
			{
				if (GetLastError() != ERROR_IO_PENDING)	  // read not delayed?
				{
					pPort->ErrorInComm(_T("ReadFile in ReaderProc"));
				}
				
				fWaitingOnRead = TRUE;
			}
			else
			{    // read completed immediately
				//if ((dwRead != (DWORD)pPort->GetBufferSize()) && SHOWTIMEOUTS(pPort))
				if ((dwRead != AMOUNT_TO_READ) && SHOWTIMEOUTS(pPort))
				{
					//pPort->UpdateStatus("Read timed out immediately.");
					TRACE("Read timed out immediately. dwRead = %d\n", dwRead);
				}
				
				if (dwRead)
				{
					//OutputABuffer(hTTY, lpBuf, dwRead);
					pPort->ProcessInput(lpBuf, dwRead);
				}
			}
		}
		
		//
		// If status flags have changed, then reset comm mask.
		// This will cause a pending WaitCommEvent to complete
		// and the resultant event flag will be NULL.
		//
		if (dwStoredFlags != EVENTFLAGS(pPort))
		{
			dwStoredFlags = EVENTFLAGS(pPort);
			if (!SetCommMask(COMDEV(pPort), dwStoredFlags))
			{
				pPort->ErrorReporter(_T("SetCommMask"));
			}
		}
		
		//
		// If event checks are not allowed, then make it look
		// like an event check operation is outstanding
		//
		if (NOEVENTS(pPort))
			fWaitingOnStat = TRUE;
		//
		// if no status check is outstanding, then issue another one
		//
		if (!fWaitingOnStat)
		{
			if (NOEVENTS(pPort))
				fWaitingOnStat = TRUE;
			else
			{
				if (!WaitCommEvent(COMDEV(pPort), &dwCommEvent, &osStatus))
				{
					if (GetLastError() != ERROR_IO_PENDING)	  // Wait not delayed?
					{
						pPort->ErrorReporter(_T("WaitCommEvent"));
						//AfxThrowSerialException();
					}
					else
						fWaitingOnStat = TRUE;
				}
				else
					// WaitCommEvent returned immediately
					pPort->ReportStatusEvent(dwCommEvent);
			}
		}
		
		//
		// wait for pending operations to complete
		//
		if ( fWaitingOnStat && fWaitingOnRead )
		{
			dwRes = WaitForMultipleObjects(NUM_READSTAT_HANDLES, hArray, FALSE, STATUS_CHECK_TIMEOUT);
			switch(dwRes)
			{
				//
				// read completed
				//
			case WAIT_OBJECT_0:
				if (!::GetOverlappedResult(COMDEV(pPort), &osReader, &dwRead, FALSE))
				{
					if (GetLastError() == ERROR_OPERATION_ABORTED)
						pPort->UpdateStatus(_T("Read aborted\r\n"));
					else
					{
						pPort->ErrorInComm(_T("GetOverlappedResult (in Reader)"));
					}
				}
				else
				{      // read completed successfully
					//if ((dwRead != (DWORD)pPort->GetBufferSize()) && SHOWTIMEOUTS(pPort))
					if ((dwRead != AMOUNT_TO_READ) && SHOWTIMEOUTS(pPort))
					{
						//pPort->UpdateStatus("Read timed out overlapped.");
						TRACE(_T("Read timed out overlapped. dwRead = %d\n"), dwRead);
					}
					
					if (dwRead)
					{
						//OutputABuffer(hTTY, lpBuf, dwRead);
						pPort->ProcessInput(lpBuf, dwRead);
					}
				}
				
				fWaitingOnRead = FALSE;
				break;
				
				//
				// status completed
				//
			case WAIT_OBJECT_0 + 1: 
				if (!::GetOverlappedResult(COMDEV(pPort), &osStatus, &dwOvRes, FALSE))
				{
					if (GetLastError() == ERROR_OPERATION_ABORTED)
						pPort->UpdateStatus(_T("WaitCommEvent aborted\r\n"));
					else
					{
						pPort->ErrorInComm(_T("GetOverlappedResult (in Reader)"));
					}
				}
				else       // status check completed successfully
					pPort->ReportStatusEvent(dwCommEvent);
				
				fWaitingOnStat = FALSE;
				break;
				
				//
				// status message event
				//
			case WAIT_OBJECT_0 + 2:
				pPort->StatusMessage();
				break;
				
				//
				// thread exit event
				//
			case WAIT_OBJECT_0 + 3:
				fThreadDone = TRUE;
				break;
				
			case WAIT_TIMEOUT:
				//
				// timeouts are not reported because they happen too often
				// OutputDebugString("Timeout in Reader & Status checking\n\r");
				//
				
				//
				// if status checks are not allowed, then don't issue the
				// modem status check nor the com stat check
				//
				if (!NOSTATUS(pPort))
				{
					pPort->CheckModemStatus(FALSE);    // take this opportunity to do
					pPort->CheckComStat(FALSE);        //   a modem status check and
					//   a comm status check
				}
				
				break;                       
				
			default:
				// WAIT_FAILED
				pPort->ErrorReporter(_T("WaitForMultipleObjects(Reader & Status handles)"));
				//TRACE("WaitForMultipleObjects(Reader & Status handles). dwRes = %d, error = %d\n", dwRes, GetLastError());
				break;
			}
		}
	}
	
	//
	// close event handles
	//
	CloseHandle(osReader.hEvent);
	CloseHandle(osStatus.hEvent);
	
	TRACE(_T("COM%d: Exiting ReaderProc\n"), pPort->GetCommPort());

	return 1;
}

UINT CSerialPort::WriterProc(LPVOID lpParam)
{
//	SYSTEM_INFO sysInfo;
	HANDLE hArray[2];
	DWORD dwRes;
//	DWORD dwSize;
	BOOL fDone = FALSE;
	
	CSerialPort* pPort = (CSerialPort*)lpParam;
	ASSERT(pPort);
	
	/*
	//
	// create a heap for WRITE_REQUEST packets
	//
	::GetSystemInfo(&sysInfo);
	pPort->m_hWriterHeap = ::HeapCreate(0, sysInfo.dwPageSize*2, sysInfo.dwPageSize*4);
	if (pPort->m_hWriterHeap == NULL)
	{
	TRACE("HeapCreate (write request heap)\n");
	AfxThrowSerialException();
	}
	*/
	//
	// create synchronization events for write requests and file transfers
	//
	pPort->m_hWriterEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	if (pPort->m_hWriterEvent == NULL)
	{
		TRACE(_T("CreateEvent(writ request event)\n"));
		AfxThrowSerialException();
	}
	
	pPort->m_hTransferCompleteEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	if (pPort->m_hTransferCompleteEvent == NULL)
	{
		TRACE(_T("CreateEvent(transfer complete event)\n"));
		AfxThrowSerialException();
	}
	/*
	//
	// initialize write request linked list
	//
	dwSize = sizeof(WRITEREQUEST);
	gpWriterHead = ::HeapAlloc(pPort->m_hWriterHeap, HEAP_ZERO_MEMORY, dwSize);
	gpWriterTail = ::HeapAlloc(pPort->m_hWriterHeap, HEAP_ZERO_MEMORY, dwSize);
	gpWriterHead->pNext = gpWriterTail;
	gpWriterTail->pPrev = gpWriterHead;
	*/
	hArray[0] = pPort->m_hWriterEvent;
	hArray[1] = pPort->m_hThreadExitEvent;
	
	while ( !fDone ) {
		dwRes = WaitForMultipleObjects(2, hArray, FALSE, WRITE_CHECK_TIMEOUT);
		switch(dwRes)
		{
		case WAIT_TIMEOUT:
			break;
			
		case WAIT_FAILED:
			//ErrorReporter("WaitForMultipleObjects( writer proc )");
			TRACE("WaitForMultipleObjects( writer proc )\n");
			AfxThrowSerialException();
			break;
			
			//
			// write request event
			//
		case WAIT_OBJECT_0:
			////pPort->HandleWriteRequests();
			pPort->WriterGeneric();
			break;
			//
			// thread exit event
			//
		case WAIT_OBJECT_0 + 1:
			fDone = TRUE;
			break;
		}
	}
	
	::CloseHandle(pPort->m_hTransferCompleteEvent);
	::CloseHandle(pPort->m_hWriterEvent);
	/*
	//
	// Destroy WRITE_REQUEST heap
	//
	::HeapDestroy(pPort->m_hWriterHeap);
	*/
	TRACE("COM%d: Exiting WriterProc\n", pPort->GetCommPort());
	
	return 1;
}


//void CSerialPort::WriterGeneric(char* lpBuf, DWORD dwToWrite)
void CSerialPort::WriterGeneric()
{
	OVERLAPPED osWrite = {0};
	HANDLE hArray[2];
	DWORD dwWritten;
	DWORD dwRes;
	
	ASSERT(this);
	//TRACE("CSerialPort::WriterGeneric... %s\n", m_writeBuffer);

	DWORD dwToWrite = _tcslen(m_writeBuffer);
	if (dwToWrite == 0)
		return;
	
	//
	// If no writing is allowed, then just return
	//
	//if (NOWRITING(TTYInfo))
	//    return ;

ResetEvent(this->m_hTransferCompleteEvent);

	//
	// create this writes overlapped structure hEvent
	//
	osWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	////if (osWrite.hEvent == NULL)
	////    ErrorInComm("CreateEvent (overlapped write hEvent)");
	
	hArray[0] = osWrite.hEvent;
	hArray[1] = this->m_hThreadExitEvent;
	
	//
	// issue write
	//
	if (!WriteFile(m_hComm, m_writeBuffer, dwToWrite, &dwWritten, &osWrite))
	{
		DWORD dwLastError = GetLastError();
		if (dwLastError == ERROR_IO_PENDING)
		{
			//
			// write is delayed
			//
			dwRes = WaitForMultipleObjects(2, hArray, FALSE, INFINITE);
			switch(dwRes)
			{
				//
				// write event set
				//
			case WAIT_OBJECT_0:
				SetLastError(ERROR_SUCCESS);
				if (!::GetOverlappedResult(m_hComm, &osWrite, &dwWritten, FALSE)) {
					if (GetLastError() == ERROR_OPERATION_ABORTED)
					{
						this->UpdateStatus(_T("Write aborted\r\n"));
					}
					else
					{
						TRACE(_T("GetOverlappedResult(in Writer)\n"));
					}
				}
				
				if (dwWritten != dwToWrite) {
					if ((GetLastError() == ERROR_SUCCESS) && SHOWTIMEOUTS(this))
					{
						this->UpdateStatus(_T("Write timed out. (overlapped)\r\n"));
					}
					else
					{
						TRACE(_T("Error writing data to port (overlapped)\n"));
					}
				}
				break;
				
				//
				// thread exit event set
				//
			case WAIT_OBJECT_0 + 1:
				break;
				
				//                
				// wait timed out
				//
			case WAIT_TIMEOUT:
				this->UpdateStatus(_T("Wait Timeout in WriterGeneric.\r\n"));
				break;
				
			case WAIT_FAILED:
			default:
				TRACE("WaitForMultipleObjects (WriterGeneric)\n");
				break;
			}
		}
		else
		{
			//
			// writefile failed, but it isn't delayed
			//
			TRACE("WriteFile failed (in Writer)... Last Error = %d\n", dwLastError);
			SetLastError(dwLastError);
			ErrorReporter(_T("WriteFile failed (in Writer)"));
		}
	}
	else {
		//
		// writefile returned immediately
		//
		if (dwWritten != dwToWrite)
			this->UpdateStatus(_T("Write timed out. (immediate)\r\n"));
	}
	
	CloseHandle(osWrite.hEvent);
	
SetEvent(this->m_hTransferCompleteEvent);

	return;
}

// write string and wait until it is complete or aborted
void CSerialPort::WriteString(const TCHAR* lpszString)
{
	EnterCriticalSection(&m_csWriteBuffer);
	_tcscpy(m_writeBuffer, lpszString);
	LeaveCriticalSection(&m_csWriteBuffer);

	ResetEvent(m_hTransferCompleteEvent);
	SetEvent(m_hWriterEvent);
	WaitForSingleObject(m_hTransferCompleteEvent, INFINITE);
}

BOOL CSerialPort::BreakDownCommPort()
{
	if (!CONNECTED(this))
		return FALSE;
	
	//CONNECTED( this ) = FALSE;
	
	//
	// wait for the threads for a small period
	//
	//if (WaitForThreads(20000) != WAIT_OBJECT_0)
	//    /*
	//        if threads haven't exited, then they will
	//        interfere with a new connection.  I must abort
	//        the entire program.
	//    */
	//    ErrorHandler("Error closing port.");
	
	//
	// lower DTR
	//
	if (!EscapeCommFunction(m_hComm, CLRDTR))
		ErrorReporter(_T("EscapeCommFunction(CLRDTR)"));
	
	//
	// restore original comm timeouts
	//
	//if (!SetCommTimeouts(COMDEV(TTYInfo),  &(TIMEOUTSORIG(TTYInfo))))
	//    ErrorReporter("SetCommTimeouts (Restoration to original)");
	
	//
	// Purge reads/writes, input buffer and output buffer
	//
	if (!PurgeComm(m_hComm, PURGE_FLAGS))
		ErrorReporter(_T("PurgeComm"));
	
	CloseHandle(m_hComm);
	m_hComm = INVALID_HANDLE_VALUE;
	////CloseHandle(m_hReaderProc);
	////CloseHandle(m_hWriterProc);
	
	return TRUE;
}

void CSerialPort::ErrorInComm(TCHAR* szMessage)
{
    ErrorReporter(szMessage);
    BreakDownCommPort();
    ExitProcess(0);
}
