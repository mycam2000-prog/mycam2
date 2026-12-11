// SerialPort.h: interface for the CSerialPort class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORT_H__3F2E3853_F25D_11D3_805D_005004BC969F__INCLUDED_)
#define AFX_SERIALPORT_H__3F2E3853_F25D_11D3_805D_005004BC969F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "serialport_wrapper.h"

#define WM_COMM_BREAK_DETECTED		WM_APP+1	// A break was detected on input.
#define WM_COMM_CTS_DETECTED		WM_APP+2	// The CTS (clear-to-send) signal changed state. 
#define WM_COMM_DSR_DETECTED		WM_APP+3	// The DSR (data-set-ready) signal changed state. 
#define WM_COMM_ERR_DETECTED		WM_APP+4	// A line-status error occurred. Line-status errors are CE_FRAME, CE_OVERRUN, and CE_RXPARITY. 
#define WM_COMM_RING_DETECTED		WM_APP+5	// A ring indicator was detected. 
#define WM_COMM_RLSD_DETECTED		WM_APP+6	// The RLSD (receive-line-signal-detect) signal changed state. 
#define WM_COMM_RXCHAR				WM_APP+7	// A character was received and placed in the input buffer. 
#define WM_COMM_RXFLAG_DETECTED		WM_APP+8	// The event character was received and placed in the input buffer.  
#define WM_COMM_TXEMPTY_DETECTED	WM_APP+9	// The last character in the output buffer was sent. 

#define COMDEV( x )         (x->m_hComm)
#define NOREADING( x )      (x->m_bNoReading)
#define NOWRITING( x )      (x->m_bNoWriting)
#define NOEVENTS( x )       (x->m_bNoEvents)
#define NOSTATUS( x )       (x->m_bNoStatus)
#define SHOWTIMEOUTS( x )   (x->m_bShowTimeouts)
#define EVENTFLAGS( x )     (x->m_dwEventFlags)
#define CONNECTED(x)        (x->IsOpen())
#define READ_TIMEOUT            500
#define STATUS_CHECK_TIMEOUT    500
#define WRITE_CHECK_TIMEOUT     500
#define PURGE_FLAGS             PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR 
#define EVENTFLAGS_DEFAULT      EV_BREAK | EV_CTS | EV_DSR | EV_ERR | EV_RING | EV_RLSD
#define FLAGCHAR_DEFAULT        '\n'

class CSerialPort : public CSerialPortWrapper  
{
public:
	CSerialPort();
	virtual ~CSerialPort();

// Attributes
public:
	int GetBufferSize() const { return m_nBufferSize; }
	void SetBufferSize(int nBufferSize);

//	int GetPortNumber() const { return m_nPortNumber; }
//	void SetPortNumber(int nPortNumber) { m_nPortNumber = nPortNumber; }
	int GetCommPort() const { return m_nPortNumber; }
	void SetCommPort(int nPortNumber) { m_nPortNumber = nPortNumber; }

	void SetFlowControl(int nFlowControl);
	void SetSettings(int nBaudRate, int nParity, int nDataBits, int nStopBits, int nFlowControl, int nBufferSize);
	void GetSettings(int& nBaudRate, int& nParity, int& nDataBits, int& nStopBits, int& nFlowControl, int& nBufferSize) const;
	const CString GetSettings();

// Implementation
public:
	void InitPort(HWND hPortOwner, UINT portNumber, UINT baud, char parity, UINT databits, UINT stopsbits, DWORD dwCommEvents, UINT nBufferSize);
	//static DWORD WINAPI ReaderProc(LPVOID lpParam);
	//static DWORD WINAPI WriterProc(LPVOID lpParam);
	static UINT ReaderProc(LPVOID lpParam);
	static UINT WriterProc(LPVOID lpParam);
	//void WriterGeneric(char* lpBuf, DWORD dwToWrite);
	void WriterGeneric();
	void WriteString(const TCHAR* lpszString);
	virtual void ProcessInput(TCHAR* buf, DWORD length) = 0;
protected:
	void StartThreads();
	DWORD ErrorExtender(DWORD dwError, TCHAR ** szBuffer);
	void ErrorReporter(TCHAR * szMessage);

// Data

private:
	CWinThread* m_pReaderThread;
	CWinThread* m_pWriterThread;
public:
	HANDLE m_hStatusMessageEvent;
	HANDLE m_hThreadExitEvent;
	HANDLE m_hWriterEvent;
	HANDLE m_hTransferCompleteEvent;
	TCHAR m_writeBuffer[16384+4];
protected:
	BOOL m_bNoReading;
	BOOL m_bNoWriting;
	BOOL m_bNoEvents;
	BOOL m_bNoStatus;
	BOOL m_bShowTimeouts;
	DWORD m_dwEventFlags;
	CRITICAL_SECTION m_csWriteBuffer;
protected:
	HWND m_hOwner;
	int m_nPortNumber;		// port number (1, 2, 3, ...)
	int m_nBufferSize;		// input & output buffer size
	int m_nFlowControl;
	CFile m_recvFile;
//public:
	DCB m_dcb;
// not implemented...
public:
	void StatusMessage() { TRACE("StatusMessage: not implemented\n"); }
	void ReportStatusEvent(DWORD dwStatus) { TRACE("ReportStatusEvent(%d): not implemented.\n", dwStatus); }
	void UpdateStatus(TCHAR *szText) { TRACE("UpdateStatus('%s'): not implemented.\n", szText); }
	void CheckModemStatus(BOOL bUpdateNow) { }
	void CheckComStat(BOOL bUpdateNow)
	{
		COMSTAT ComStatNew;
		DWORD dwErrors;
		ClearCommError(COMDEV(this), &dwErrors, &ComStatNew);
	}
	BOOL BreakDownCommPort();
	void ErrorInComm(TCHAR* szMessage);
};

#endif // !defined(AFX_SERIALPORT_H__3F2E3853_F25D_11D3_805D_005004BC969F__INCLUDED_)
