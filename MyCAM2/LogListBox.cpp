// LogEdit.cpp : implementation file
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "LogListBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#define NO_MAXLINE 1000
/////////////////////////////////////////////////////////////////////////////
// CLogListBox
void LogFile( char* szMessage )
{
 FILE* pFile = NULL;
 fopen_s( &pFile, "d:\\log\\LogFile.txt", "a+" );
 fseek( pFile, 0, SEEK_SET );

/*
int nLine = 1;
 while( !feof( pFile ) )
 {
  if ( fgetc( pFile ) == 10 ) // 라인 끝에 도착 Line 증가
  {
   nLine++;
  }
 }
*/
// char szTime[128] = { 0, };
// GetTime( szTime, _countof( szTime ) );

// fprintf( pFile, "qqqqqqqqZZZZZZZZZ\n");

 fclose(pFile);
}

void GetTime( char* szTime, int nSize )
{
 time_t timeNow = time( NULL ); // 현재 시각을 초 단위로 얻기
 tm time = { 0, };
 localtime_s( &time, &timeNow );

 sprintf_s ( szTime, nSize,
  "%d-%02d-%02d / %02d:%02d:%02d:",
  time.tm_year+1900, time.tm_mon+1, time.tm_mday,
  time.tm_hour,    time.tm_min,   time.tm_sec );
}



CString GetFolderPath(CString path)
{
	if(path.Right(1) == _T('\\'))
	{
		return path;
	}
	else
	{
		CString strFolderPath;
		strFolderPath = path.Left(path.ReverseFind(_T('\\'))+1);
		return strFolderPath;
	}
}

void DeleteLogfiles()
{
	CTime CurTime = CTime::GetCurrentTime();
	CTime Day5Time;
	Day5Time = CurTime - CTimeSpan(5,0,0,0);
	CString filePath,filename;
	TCHAR exeFolder[1024];
	GetModuleFileName(NULL,exeFolder,MAX_PATH);


	filePath.Format(_T("%s"),exeFolder);
	filePath = filePath.Left(filePath.ReverseFind('\\'));
	filePath = filePath + _T("\\*.log");
 	filename.Format(_T("%s%s.log"), CurTime.Format(_T("\\%Y%m%d")),_T("-MyCAM2"));

	CFileFind finder;
	BOOL bRes;
	bRes = finder.FindFile(filePath);
	while(bRes)
	{
		bRes = finder.FindNextFile();
		if(!finder.IsDirectory())
		{
			bool bDelete = false;
			filename = finder.GetFileName();
			filePath = GetFolderPath(filePath) + filename;
			CString strLogData;
			strLogData = filename.Left(8);
			if(strLogData.GetLength() == 8)// && IsStringDigit(strLogData))
			{
				int nLogYear = _ttoi(strLogData.Left(4));
				int nLogMonth = _ttoi(strLogData.Mid(4,2));
				int nLogDay = _ttoi(strLogData.Right(2));
				CTime LogTime(nLogYear,nLogMonth,nLogDay,0,0,0,0);
				if(LogTime < Day5Time)
					bDelete = true;
			}
			else
				bDelete = true;
			if(bDelete)
				DeleteFile(filePath);
		}
	}
}

void LogWrite(CString type, CString msg)
{
// HFILE hf;        // 파일 핸들
 CStdioFile fp;
 CFileException e;
CWinApp *pApp = AfxGetApp();
//LogFile("zzz");
 COleDateTime date;
 date = COleDateTime::GetCurrentTime(); // 현재 시간 date에 저장
 CString filename,filePath,bw;
 CString file = date.Format(_T("%y%m%d"));
 CString str = date.Format(_T("%H:%M:%S"));
 CString strType;
 strType.Format(_T("  [%s]"),str);

//	bw = pApp->GetProfileString(_T("PRODUCT"),_T("BROWSE"),_T("c:"));
//	filePath.Format(bw+"\\\\LOG\\\\mycam2\\\\"); 
//	::CreateDirectory(filePath, NULL);
	TCHAR exeFolder[1024];
	GetModuleFileName(NULL,exeFolder,MAX_PATH);
	filePath.Format(_T("%s"),exeFolder);
	filePath = filePath.Left(filePath.ReverseFind('\\'));
 	filename.Format(_T("%s%s.log"), date.Format(_T("\\%Y%m%d")),_T("-MyCAM2"));


	CString fileFull = filePath + filename;
	errno_t err;
	FILE* pFile = NULL;

	try
	{
		USES_CONVERSION;
		if((err = fopen_s( &pFile, (LPCSTR)T2A(fileFull), "a+" )) != 0)
		{
			CString str;
			str.Format(_T("File open error!\n %s"),(LPCSTR)T2A(fileFull));
				AfxMessageBox(str);
				return;
		}
 
		::CreateDirectory(filePath, NULL);
	}
	catch(int exception)
	{
		::CreateDirectory(filePath, NULL);
	}

	fseek( pFile, 0, SEEK_END );
	int zz;
	zz = ftell(pFile);
	if(zz < 1e5)
	{
		fprintf( pFile, strType + msg + "\n");
		fclose(pFile);
	}
	else
	{
		fclose(pFile);
		DeleteFile(fileFull);
		fopen_s( &pFile, (LPSTR)(LPCTSTR)fileFull, "a+" );
		fseek( pFile, 0, SEEK_END );
		fprintf( pFile, strType + msg + "\n");
		fclose(pFile);
	}

/*	if(fopen_s( &pFile, (LPSTR)(LPCTSTR)fileFull, "a+" ) == NULL)
	{
	}
	else
	{
		fseek( pFile, 0, SEEK_END );
		int zz;
		zz = ftell(pFile);
		if(zz < 1e5)
		{
			fprintf( pFile, strType + msg + "\n");
			fclose(pFile);
		}
		else
		{
			fclose(pFile);
			DeleteFile(fileFull);
			fopen_s( &pFile, (LPSTR)(LPCTSTR)fileFull, "a+" );
			fseek( pFile, 0, SEEK_END );
			fprintf( pFile, strType + msg + "\n");
			fclose(pFile);
		}
	}
*/
}


CLogListBox::CLogListBox()
{
}

CLogListBox::~CLogListBox()
{
	DeleteLogfiles();
}


BEGIN_MESSAGE_MAP(CLogListBox, CListBox)
	//{{AFX_MSG_MAP(CLogListBox)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER_LOG, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageLogCommand)
	ON_WM_DRAWITEM_REFLECT()
	ON_WM_MEASUREITEM_REFLECT()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLogListBox message handlers


void CLogListBox::AppendString(LPCSTR lpszText, COLORREF fgColor, COLORREF bgColor)
{
/*	LISTBOX_COLOR* pInfo = new LISTBOX_COLOR;

	pInfo->strText.Format(_T("%s"), lpszText);
	pInfo->fgColor = fgColor; 
	pInfo->bgColor = bgColor;

	SetItemDataPtr(AddString(pInfo->strText), pInfo);
*/
}


void CLogListBox::AddLine(int no)
{
	CString str;
	str.LoadString(no);
	AddLine(str);
}

void CLogListBox::AddLog(LPCTSTR lpszLine)
{
#ifdef _LOG_WRITE_
		LogWrite(_T(""),lpszLine);
#endif
}

void CLogListBox::AddLine(LPCTSTR lpszLine,BOOL rt)
{
	CString str = lpszLine;
#ifdef _LOG_WRITE_
	if(rt == TRUE)
		LogWrite(_T(""),lpszLine);
#endif
	CString stTemp;
	int cnt;
	cnt = str.Find(_T("\r\n"));
	while(cnt >= 0)
	{
		stTemp = str.Left(cnt);
		AddString(stTemp);
		int n = GetCount();
		if(n > NO_MAXLINE)
			DeleteString(0);
		SetTopIndex(n-3);
		str = str.Mid(cnt+2);
		cnt = str.Find(_T("\r\n"));
	}
		int nitem = AddString(str);
//		if (nitem >= 0)
//		SetItemData(nitem, RGB(255,0,0));

		int n = GetCount();
		if(n > NO_MAXLINE)
			DeleteString(0);
		SetTopIndex(n-3);

//	str = _T("zzz");
//	AppendString((LPCSTR)str.GetBuffer(),RGB(255,0,0),RGB(128,128,128));

//	Invalidate();
	/*
	CString str = lpszLine;
	if (str.GetLength() <= 0)
	{
		ReplaceSel(_T("\r\n"));
		return;
	}
	CString temp;
	int cnt;
	cnt = str.Find(_T("\n"));
	while(cnt > 0)
	{
		temp = str.Left(cnt-1);
		ReplaceSel(temp);
		ReplaceSel(_T("\r\n"));
		str.Delete(0,cnt+1);
		cnt = str.Find(_T("\n"));
	}
	if (str.GetLength() > 0)
	{
		ReplaceSel(str);
		ReplaceSel(_T("\r\n"));
	}
*/
	
/*
	int nLen = GetWindowTextLength();
	SetSel(nLen, nLen);
	if (nLen > 0)
		ReplaceSel(_T("\r\n"));
	ReplaceSel(lpszLine);

	// scroll the text into view
	nLen = GetWindowTextLength();
	CPoint point = PosFromChar(nLen);
	CRect rect;
	GetClientRect(&rect);

	// scroll the bottom into view
	bool bScrolled = false;
	while (point.y > rect.bottom)
	{
		LineScroll(1);
		point = PosFromChar(nLen);
		bScrolled = true;
	}
*/
	/*
	if (bScrolled)
	{
		this->EnableScrollBar(SB_VERT);
//		ShowScrollBar(SB_VERT, TRUE);
//		Invalidate();
	}
	else
	{
//		ShowScrollBar(SB_VERT, FALSE);
	}
	*/


}

/*
BOOL CLogListBox::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	cs.style |= WS_CHILD | WS_BORDER | WS_VSCROLL | ES_AUTOVSCROLL | ES_MULTILINE | ES_READONLY;
	return CListBox::PreCreateWindow(cs);
}
*/
void CLogListBox::OnMessageLogCommand(WPARAM wParam, LPARAM lParam) 
{
	LPCTSTR strMsg = (LPCTSTR)lParam;
	switch((int)wParam)
	{
		case 0:AddLog(strMsg);break;
		case 1:AddLine(strMsg);break;
	}
	
}


void CLogListBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	ASSERT(lpDrawItemStruct->CtlType == ODT_LISTBOX);

	LISTBOX_COLOR* pListBox = (LISTBOX_COLOR*)GetItemDataPtr(lpDrawItemStruct->itemID);
	ASSERT(NULL != pListBox);

	CDC dc;
	
	dc.Attach(lpDrawItemStruct->hDC);
	
	// Save these value to restore them when done drawing.
	COLORREF crOldTextColor = dc.GetTextColor();
	COLORREF crOldBkColor = dc.GetBkColor();
	
	// If this item is selected, set the background color 
	// and the text color to appropriate values. Also, erase
	// rect by filling it with the background color.
	if ((lpDrawItemStruct->itemAction | ODA_SELECT) &&
		(lpDrawItemStruct->itemState & ODS_SELECTED))
	{
		dc.SetTextColor(pListBox->bgColor);
		dc.SetBkColor(pListBox->fgColor);
		dc.FillSolidRect(&lpDrawItemStruct->rcItem, pListBox->fgColor);
	}
	else
	{
		dc.SetTextColor(pListBox->fgColor);
		dc.SetBkColor(pListBox->bgColor);
		dc.FillSolidRect(&lpDrawItemStruct->rcItem, pListBox->bgColor);
	}
	
	lpDrawItemStruct->rcItem.left += 5;
	// Draw the text.
	
	dc.DrawText(pListBox->strText, pListBox->strText.GetLength(), &lpDrawItemStruct->rcItem, DT_WORDBREAK);
	
	// Reset the background color and the text color back to their
	// original values.
	dc.SetTextColor(crOldTextColor);
	dc.SetBkColor(crOldBkColor);
	
	dc.Detach();	
}


void CLogListBox::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	ASSERT(lpMeasureItemStruct->CtlType == ODT_LISTBOX);
	
	CString strText(_T(""));
	GetText(lpMeasureItemStruct->itemID, strText);
	ASSERT(TRUE != strText.IsEmpty());

	CRect rect;
	GetItemRect(lpMeasureItemStruct->itemID, &rect);
	
	CDC* pDC = GetDC(); 
	lpMeasureItemStruct->itemHeight = pDC->DrawText(strText, -1, rect, DT_WORDBREAK | DT_CALCRECT); 
	ReleaseDC(pDC);
}


void CLogListBox::OnDestroy()
{
	CListBox::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
/*	int nCount = GetCount();
	for(int i=0; i<nCount; i++)
	{
		LISTBOX_COLOR* pList = (LISTBOX_COLOR*)GetItemDataPtr(i);
		delete pList;
		pList = NULL;
	}
*/
}
