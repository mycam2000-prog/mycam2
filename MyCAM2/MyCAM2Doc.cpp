
// MyCAM2Doc.cpp : CMyCAM2Doc 클래스의 구현
//

#include "stdafx.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "MyCAM2.h"
#endif

#include "MainFrm.h"
#include "MyCAM2View.h"

#include "MyCAM2Doc.h"
#include "../mydraw/GlobalSet_Draw.h"
#include "../mydraw/cad_io.h"
#include "../mydraw/readncdata.h"

#include "dwgconvert.h"
#include "LangManager.h"
#include "DxfLoadThread.h"

#include "dib2.h"
#include "dib.h"
#include "dibstatic.h"
#include "previewfiledlg.h"

#include "locale.h"
#include "resource.h"

#define NO_FILTER_INDEX_EMT 1
#define NO_FILTER_INDEX_DXF 2
#define NO_FILTER_INDEX_DWG 3
#define NO_FILTER_INDEX_NC  4


#include <propkey.h>
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMyCAM2Doc

IMPLEMENT_DYNCREATE(CMyCAM2Doc, CDocument)

BEGIN_MESSAGE_MAP(CMyCAM2Doc, CDocument)
	ON_COMMAND(ID_FILE_OPEN, &CMyCAM2Doc::OnFileOpen)
	ON_COMMAND(ID_FILE_OPEN_DXF, &CMyCAM2Doc::OnFileOpen_DXF)
	ON_COMMAND(ID_FILE_SAVE, &CMyCAM2Doc::OnFileSave)
	ON_COMMAND(ID_FILE_SAVE_AS, &CMyCAM2Doc::OnFileSaveAs)
END_MESSAGE_MAP()


// CMyCAM2Doc 생성/소멸

CMyCAM2Doc::CMyCAM2Doc()
{
	// TODO: 여기에 일회성 생성 코드를 추가합니다.
	CGlobalSet_Draw CreatedrawSet;
	m_pEmtArray = CreatedrawSet.CreateDrawLinkArray(this);
//	CString str1;
//	str1.Format(_T("**Err_CMyCAM2Doc::CMyCAM2Doc() = %p"),m_pEmtArray);
//	g_SendMessageCommand(MSG_COMMAND_STR,1,(PVOID)&str1);
	int size = 4;
	m_pEmtArray->AddCount(size);
	SetModifiedFlag();
	m_bCrashSave = FALSE;
}

CMyCAM2Doc::~CMyCAM2Doc()
{
}


void CMyCAM2Doc::OnCloseDocument()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
/*	CString strfile;
	CString ext = _T("emt");
	strfile = CDocument::GetTitle();
	int n = strfile.Find('.');
	if(n < 0)
	{
		if(m_pEmtArray->GetSizeElement() > 0)
			OnFileSaveAs();
	}
*/
//	m_pView->RemoveView();
/*	if(m_pEmtArray)
	{
		delete m_pEmtArray;
		m_pEmtArray = NULL;
	}
*/
	CDocument::OnCloseDocument();
}



BOOL CMyCAM2Doc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 재초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}

////////////////////////////////////////////////////////////////
// ver=620 text format 바꿈 ployline 삭제

// CMyCAM2Doc serialization

void CMyCAM2Doc::Serialize(CArchive& ar)
{
	const CString sVersion = _T("620");  // 2026/8/14
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
		char chVer[8];
		chVer[0] = 'M';
		chVer[1] = 'y';
		chVer[2] = 'C';
		chVer[3] = 'A';
		chVer[4] = 'M';
		chVer[5] = (char)sVersion[0];
		chVer[6] = (char)sVersion[1];
		chVer[7] = (char)sVersion[2]; 
		for(int i = 0 ; i < 8; i++)
			ar << chVer[i];
		ar.Flush();

		CFile *file = ar.GetFile();

// bmp save
	m_pEmtArray->WritePreviewBitmap(m_pView,file,228,154);

		int cnt;
		cnt = m_pEmtArray->GetSize();
		m_pEmtArray->ReStoreWorkArea();
		m_pEmtArray->Serialize(ar);

		ar << m_pView->GetViewProperty()->LineTypeScale;
		ar << m_pView->GetViewProperty()->Origin_X << m_pView->GetViewProperty()->Origin_Y;
		ar << m_pView->GetViewProperty()->Pi << m_pView->GetViewProperty()->Theta;
		ar << m_pView->GetViewProperty()->color << m_pView->GetViewProperty()->layer;
		ar << m_pView->GetViewProperty()->snap << m_pView->GetViewProperty()->linetype;
		ar << m_pView->GetViewProperty()->linewidth;

	}
	else
	{  // load
		// TODO: 여기에 로딩 코드를 추가합니다.
		CFile * file = ar.GetFile();
		char chVer[8];
		file->Read(chVer, 8);
		CString str,str1;
		DWORD dwFileStart;
		str1.Empty();
		for(int i = 0; i < 5; i++)
			str1 += chVer[i];
		if(str1 != "MyCAM")
		{
			AfxMessageBox(_T("Invalid data format"));
			return;
		}

		str = chVer[5];
		str += chVer[6];
		str += chVer[7];
		str1 = str1 + str;
		g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str1);
		int nVer = _ttoi(str);
		int curVer = _ttoi(sVersion);
		if(nVer > curVer)
    {
      str = file->GetFilePath();
      str += "\n Invalid data format(high version)";
			AfxMessageBox(str);
			return;
    }

//		m_pView->GetGL_View()->SendMessageCommand(MSG_COMMAND_STR,1,(PVOID)&str);

//////
//	CString str1;
		dwFileStart = file->GetPosition();
//		delete m_pEmtArray;
//		m_pEmtArray = NULL;
//		ar >> m_pEmtArray;

		CGlobalSet_Draw CreatedrawSet;
//		CreatedrawSet.RemoveDrawLinkArray();
//		m_pEmtArray = NULL;
//		m_pEmtArray = CreatedrawSet.CreateDrawLinkArray(this);
		
		m_pEmtArray->DeleteData();
		m_pEmtArray->InitArray();
		m_pEmtArray->SetVersion(_ttoi(str));
		CreatedrawSet.SetDrawLinkArray(m_pEmtArray);
		CreatedrawSet.SetVersion(nVer);
//	str1.Format(_T("**Err_CMyCAM2Doc::Serialize = %p"),m_pEmtArray);
//	g_SendMessageCommand(MSG_COMMAND_STR,1,(PVOID)&str1);
		if(nVer < 460)
		{
		}
		else if(nVer < 600)
		{
			CDIB dib;
			dib.Load(file);
			m_pEmtArray->Serialize_Old(ar);
			m_pEmtArray->AddArrowBlock();
		}
		else
		{
//  bmp load

			CDIB dib;
			dib.Load(file);
			m_pEmtArray->Serialize(ar);
		}

		if(m_pEmtArray->GetVersion() >= curVer)
		{
			ar >> m_pView->GetViewProperty()->LineTypeScale;
			ar >> m_pView->GetViewProperty()->Origin_X >> m_pView->GetViewProperty()->Origin_Y;
			ar >> m_pView->GetViewProperty()->Pi >> m_pView->GetViewProperty()->Theta;
			ar >> m_pView->GetViewProperty()->color >> m_pView->GetViewProperty()->layer;
			ar >> m_pView->GetViewProperty()->snap >> m_pView->GetViewProperty()->linetype;
			ar >> m_pView->GetViewProperty()->linewidth;
		}
		m_pEmtArray->SetViewProperty(m_pView->GetViewProperty());
	}
}

#ifdef SHARED_HANDLERS

// 축소판 그림을 지원합니다.
void CMyCAM2Doc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// 문서의 데이터를 그리려면 이 코드를 수정하십시오.
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// 검색 처리기를 지원합니다.
void CMyCAM2Doc::InitializeSearchContent()
{
	CString strSearchContent;
	// 문서의 데이터에서 검색 콘텐츠를 설정합니다.
	// 콘텐츠 부분은 ";"로 구분되어야 합니다.

	// 예: strSearchContent = _T("point;rectangle;circle;ole object;");
	SetSearchContent(strSearchContent);
}

void CMyCAM2Doc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = NULL;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != NULL)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// CMyCAM2Doc 진단

#ifdef _DEBUG
void CMyCAM2Doc::AssertValid() const
{
	CDocument::AssertValid();
}

void CMyCAM2Doc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


bool CMyCAM2Doc::FindChildWindow( CString strDocName )
{
	bool rt = true;
   CMDIFrameWnd* pFrame;
   CMDIChildWnd* pChild;

   int id;
   CString str;

 pFrame = DYNAMIC_DOWNCAST( CMDIFrameWnd, AfxGetMainWnd() );

 CWnd* pClient = CWnd::FromHandle( pFrame->m_hWndMDIClient );
                 
	for ( int i = 0 ; i < 255 ; i++ )
	{
	id = AFX_IDM_FIRST_MDICHILD + i;
	pChild = DYNAMIC_DOWNCAST( CMDIChildWnd, pClient->GetDlgItem( id ));

	if ( !pChild ) continue;

    pChild->GetWindowText( str );
    if ( str == strDocName )
      {
         pChild->MDIActivate();

				 rt = false;
         break;
      }
   }
	return rt;
}

void CMyCAM2Doc::OnFileOpen_DXF()
{
	::SendMessage(m_hWndView, WM_USER_RULER, EMT_DONE_BREAK, NULL);
	CString str =_T("dxf files(*.dxf)|*.dxf|dwg files(*.dwg)|*.dwg||");
	CString ext = _T(".dxf");
//	CString strfile = theApp.GetProfileString("POST", "RECENTNAME", "UnNamed.emt");
	CString strfile;
	strfile = ::AfxGetApp()->GetProfileString(_T("DIRECTORY"), _T("DIR_EMT"), _T(""));
	CPreviewFileDlg dlg(TRUE,ext,strfile,OFN_READONLY | OFN_EXPLORER |OFN_ENABLESIZING,str, NULL);
	dlg.m_ofn.lpstrTitle = TEXT("DXF 파일 열기");	
	dlg.m_ofn.nFilterIndex = 	::AfxGetApp()->GetProfileInt(_T("DIRECTORY"), _T("MODE_DXF"), 1);
	if (dlg.DoModal() == IDOK)
	{
		CMyCAM2Doc* pDoc = GetOpenTargetDoc();
		if (pDoc == NULL)
			return;
		pDoc->LoadOpenFileDXF(dlg.GetPathName(), dlg.m_ofn.nFilterIndex);
	}
}

void CMyCAM2Doc::LoadOpenFileDXF(const CString& strPath, int nFilterIndex)
{
	if(nFilterIndex == 1)
	{
		CCAD_IO cadio;
		if(cadio.LoadDXF(strPath,GetEntityArray()) == FALSE)
		{
			CString szErr;
			szErr.LoadString(IDS_DXF_ERROR);
			szErr = strPath + szErr;
			MessageBeep((WORD)-1);
			::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)szErr.GetBuffer());
			szErr.ReleaseBuffer();
		}
		else
		{
			CDocument::SetPathName(strPath);
			CDocument::SetTitle(strPath);
			InitLoadSet();
			StartDxfGenListThread(this, m_hWndView, m_pView->GetglView());
			::SendMessage(m_hWndView,WM_USER_CTRL,0,(LPARAM)NULL);
		}
	}
	else if(nFilterIndex == 2)
	{
		HWND hView = m_pView->GetSafeHwnd();
		TRACE(L"DwgStartConvert hView=%p, m_pView=%p\n", hView, m_pView);
		DwgStartConvert(strPath, hView);
	}
	::AfxGetApp()->WriteProfileInt(_T("DIRECTORY"), _T("MODE_DXF"), nFilterIndex);
	::AfxGetApp()->WriteProfileString(_T("DIRECTORY"), _T("DIR_EMT"), strPath);
}

// open target: this document if empty, otherwise a new window
CMyCAM2Doc* CMyCAM2Doc::GetOpenTargetDoc()
{
	if (GetPathName().IsEmpty() && GetEntityArray()->GetSizeElement() == 0)
		return this;
	return (CMyCAM2Doc*)GetDocTemplate()->OpenDocumentFile(NULL);
}
// CMyCAM2Doc 명령
void CMyCAM2Doc::OnFileOpen()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	::SendMessage(m_hWndView, WM_USER_RULER, EMT_DONE_BREAK, NULL);

	CString str =_T("MyCAM files(*.emt)|*.emt|dxf files(*.dxf)|*.dxf|dwg files(*.dwg)|*.dwg|NC files(*.nc;*.nc?)|*.nc;*.nc?||");
	CString ext = _T(".emt");
//	CString strfile = theApp.GetProfileString("POST", "RECENTNAME", "UnNamed.emt");
	CString strfile;
	strfile = ::AfxGetApp()->GetProfileString(_T("DIRECTORY"), _T("DIR_EMT"), _T(""));
//	::AfxGetApp()->OnOpenRecentFile(0);
	CPreviewFileDlg dlg(TRUE,ext,strfile,OFN_READONLY | OFN_EXPLORER |OFN_ENABLESIZING,str, NULL);
	dlg.m_ofn.nFilterIndex = 		::AfxGetApp()->GetProfileInt(_T("DIRECTORY"), _T("MODE_EMT"), 1);
	dlg.m_ofn.lpstrTitle = TEXT("EMT File Open");	
//	CFileDialog dlg(TRUE,ext,strfile,OFN_READONLY  | OFN_EXPLORER,str, NULL);
//	CFileDialog dlg(TRUE,NULL,NULL,OFN_READONLY  | OFN_EXPLORER,str, NULL);
	if (dlg.DoModal() == IDOK)
	{
		if (dlg.m_ofn.nFilterIndex == NO_FILTER_INDEX_EMT && !FindChildWindow(dlg.GetPathName()))
			return;	// already open -> activated
		CMyCAM2Doc* pDoc = GetOpenTargetDoc();
		if (pDoc == NULL)
			return;
		pDoc->LoadOpenFile(dlg.GetPathName(), dlg.m_ofn.nFilterIndex,dlg.m_bLaySplit<<1|dlg.m_bAllView);
	}
}

void CMyCAM2Doc::LoadOpenFile(const CString& strPath, int nFilterIndex,int nUVType)
{
	::SendMessage(m_hWndView, WM_USER_RULER, EMT_DONE_BREAK, NULL);
	CString strPathName = strPath;
	::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)_T("FileLoad"));
	::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)strPathName.GetBuffer());
	strPathName.ReleaseBuffer();
	if(nFilterIndex == NO_FILTER_INDEX_EMT)
	{
		if(OnOpenDocument(strPath) == FALSE)
			return;
	}
	else if(nFilterIndex == NO_FILTER_INDEX_NC)
	{
		CReadNCData readnc;
		readnc.Load2EMT(strPath,GetEntityArray(),GetEntityArray()->GetLayer(),0,nUVType);
	}
	else if(nFilterIndex == NO_FILTER_INDEX_DXF)
	{
		CCAD_IO cadio;
		if(cadio.LoadDXF(strPath,GetEntityArray()) == FALSE)
			return;
	}
	else if(nFilterIndex == NO_FILTER_INDEX_DWG)
	{
		HWND hView = m_pView->GetSafeHwnd();
		TRACE(L"DwgStartConvert hView=%p, m_pView=%p\n", hView, m_pView);
		DwgStartConvert(strPath, hView);
	}

	CDocument::SetPathName(strPath);
	CDocument::SetTitle(strPath);
	::AfxGetApp()->WriteProfileInt(_T("DIRECTORY"), _T("MODE_EMT"), nFilterIndex);
	::AfxGetApp()->WriteProfileString(_T("DIRECTORY"), _T("DIR_EMT"), strPath);
	InitLoadSet();
	::SendMessage(m_hWndView, WM_USER_RULER, EMT_ZOOM_EXT, NULL);
	::SendMessage(m_hWndView,WM_USER_CTRL,0,(LPARAM)NULL);
}

void CMyCAM2Doc::InitLoadSet()
{
	GetEntityArray()->SetView(m_pView,m_pView->GetViewProperty());
	int no = GetEntityArray()->GetLayer();
	m_pView->m_pFrame->OnChangeLayerCombo(no);
//	::SendMessage(m_hWndView,WM_ZOOM_WINDOW,EMT_ZOOM_EXT,(LPARAM)NULL);
	m_pView->GetglView()->ZoomExtend();
	m_pView->m_pFrame->ResetLayer();
	m_pView->m_pFrame->GetColorButton()->SetColour(GetEntityArray()->GetColor());
}
void CMyCAM2Doc::GetLayerNameArray(CStringArray* pLayerName)
{
	GetEntityArray()->GetLayerNameArray(pLayerName);
}

BOOL CMyCAM2Doc::FileSearch(LPCTSTR lpszPathName)
{
	BOOL rt;
	CFileFind fileFind;

	CString Path;
	Path = lpszPathName;

	rt = fileFind.FindFile(Path);                                      // 있으면 TRUE, 없으면 FALSE
	return rt;

	CString strFilePath;
	while(rt)
	{
			rt = fileFind.FindNextFile();
			strFilePath = fileFind.GetFilePath();  // 확장자가 exe 인 파일의 전체경로를 받아온다.
	}

	fileFind.Close();
	return rt;
}
BOOL CMyCAM2Doc::OnOpenDocument(LPCTSTR lpszPathName)
{
	if(!FindChildWindow(lpszPathName))
		return FALSE;

//	SetActiveWindow();
	CString ext;
	CString fName = lpszPathName;
	int cnt = fName.ReverseFind('.');
	if(cnt > 0)
	{
		ext = fName.Right(fName.GetLength()-(cnt+1));
		if((ext == "DXF") || (ext == "dxf"))
		{
			CCAD_IO cadio;
			if(cadio.LoadDXF(lpszPathName,GetEntityArray()) == FALSE)
				return FALSE;
			CDocument::SetTitle(lpszPathName);
//			m_pFrame->m_pView->RedrawWindow(NULL, NULL,RDW_INVALIDATE );
		}
		else if((ext == "EMT") || (ext == "emt"))
		{
//			delete m_pEmtArray;
//			CGlobalSet_Draw CreatedrawSet;
//			m_pEmtArray = CreatedrawSet.CreateDrawLinkArray(this);
			if(FileSearch(lpszPathName) == FALSE)
			{
				AfxMessageBox(lpszPathName, MB_ICONSTOP);
				return FALSE;
			}

			if (!CDocument::OnOpenDocument(lpszPathName))
				return FALSE;
		}
		else
		{
			if (!CDocument::OnOpenDocument(lpszPathName))
				return FALSE;
		}
	}
	else
	{
		if (!CDocument::OnOpenDocument(lpszPathName))
			return FALSE;
	}
	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
 
//		m_pEmtArray->SetCommandHWND(m_pFrame->GetMessageHandleWnd());
//		m_pEmtArray->SetView(m_pFrame->m_pView,m_pFrame->m_pView->GetViewProperty());
//		m_pEmtArray->SetHdc(m_pFrame->m_pView->GetDC()->GetSafeHdc());
//		AddLineType();

	CWinApp *pApp = AfxGetApp();
	CString str = lpszPathName;
	str = str.Left(str.ReverseFind('\\')+1);
	pApp->WriteProfileString(_T("DIRECTORY"), _T("CURRENTDIR"), str);

	return TRUE;
}


BOOL CMyCAM2Doc::OnSaveDocument(LPCTSTR lpszPathName)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if(m_pEmtArray->GetElementSize() > 0)
	{
		CDocument::OnSaveDocument(lpszPathName);
//#ifdef _DEBUG
//		::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)_T("AutoSave"));
		CString str1 = lpszPathName;
		CString str;
		 CTime cTime = CTime::GetCurrentTime(); 
		 CString stTime;
		 stTime.Format(_T("%02d시 %02d분 %02d초"), cTime.GetHour(), // 현재 시간 반환
           cTime.GetMinute(), // 현재 분 반환
           cTime.GetSecond()); // 현재 초 반환
		 str = stTime + str1;
		 if (!m_bCrashSave) ::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)str.GetBuffer());
//#endif
	}
	return TRUE; //CDocument::OnSaveDocument(lpszPathName);
}


void CMyCAM2Doc::OnFileSave()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString strfile,szMsg;
	CString ext = _T(".emt");
	strfile = CDocument::GetTitle();
	int n = strfile.ReverseFind('.');
	if(n > 0)
	{
		strfile = strfile.Left(n);
		strfile += ext;
		::AfxGetApp()->WriteProfileString(_T("DIRECTORY"), _T("DIR_EMT"), strfile);
		::SendMessage(m_hWndView,WM_USER_CTRL,0,(LPARAM)NULL);
//		m_pView->m_glView->RemoveCreateDraw();
		::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)(LPCTSTR)strfile);
		OnSaveDocument(strfile);
		szMsg = _T("File save completed successfully");
		::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)(LPCTSTR)szMsg);
		::AfxGetApp()->WriteProfileInt(_T("DIRECTORY"), _T("MODE_EMT"), 1);
	  CDocument::SetTitle(strfile);
	}
	else
	{
/*		CString szPath;
		szPath =  ::AfxGetApp()->GetProfileString(_T("DIRECTORY"), _T("DIR_EMT"), _T(""));
		int n = szPath.ReverseFind('\\');
		if(n > 0)
			szPath = szPath.Left(n+1);
		szPath += strfile;
//		::AfxGetApp()->WriteProfileString(_T("DIRECTORY"), _T("DIR_EMT"), szPath);
*/
		OnFileSaveAs();
	}
}

static void TranslateListViewHeaders(HWND hLV)
{
    if (!hLV) return;
    HWND hHdr = ListView_GetHeader(hLV);
    if (!hHdr) return;
    int n = Header_GetItemCount(hHdr);
    for (int i = 0; i < n; i++)
    {
        HDITEM hdi = {0}; TCHAR szT[256] = {0};
        hdi.mask = HDI_TEXT; hdi.pszText = szT; hdi.cchTextMax = 255;
        Header_GetItem(hHdr, i, &hdi);
        CString sCol(szT); CString sNew;
        if      (sCol == _T("이름"))        sNew = _T("Name");
        else if (sCol == _T("수정한 날짜"))  sNew = _T("Date modified");
        else if (sCol == _T("유형"))        sNew = _T("Type");
        else if (sCol == _T("크기"))        sNew = _T("Size");
        if (!sNew.IsEmpty()) { hdi.pszText = (LPTSTR)(LPCTSTR)sNew; Header_SetItem(hHdr, i, &hdi); }
    }
}

static BOOL CALLBACK EnglishifySaveAsDlgEnum(HWND hwnd, LPARAM)
{
    char szClass[64] = {0};
    ::GetClassNameA(hwnd, szClass, 63);
    if (_stricmp(szClass, "SysListView32") == 0)
    {
        TranslateListViewHeaders(hwnd);
        return TRUE;
    }
    TCHAR sz[512] = {0};
    ::GetWindowText(hwnd, sz, 511);
    CString s(sz);
    if (s.IsEmpty()) return TRUE;
    if      (s.Find(_T("파일 형식")) >= 0)       ::SetWindowText(hwnd, _T("Files of type(&T):"));
    else if (s == _T("취소"))                    ::SetWindowText(hwnd, _T("Cancel"));
    else if (s.Find(_T("\ud30c\uc77c \uc774\ub984")) >= 0)      ::SetWindowText(hwnd, _T("File name(&N):"));
    else if (s.Find(_T("\uc800\uc7a5")) >= 0 && s.Find(_T("\ub2e4\ub978")) < 0)  ::SetWindowText(hwnd, _T("Save"));
    else if (s.Find(_T("폴더 숨기기")) >= 0)     ::SetWindowText(hwnd, _T("Hide Folders"));
    else if (s.Find(_T("폴더 보이기")) >= 0)     ::SetWindowText(hwnd, _T("Browse Folders"));
    else if (s == _T("구성"))                    ::SetWindowText(hwnd, _T("Organize"));
    else if (s == _T("새 폴더"))                 ::SetWindowText(hwnd, _T("New folder"));
    return TRUE;
}

class CSaveAsDlgEng : public CFileDialog
{
public:
    CSaveAsDlgEng(BOOL bOpen, LPCTSTR ext, LPCTSTR file, DWORD flags, LPCTSTR filter)
        : CFileDialog(bOpen, ext, file, flags, filter, NULL, 0, FALSE)
    {
        m_bVistaStyle = FALSE;
    }
    virtual void OnInitDone()
    {
        CFileDialog::OnInitDone();
        CLangManager* pLM = CLangManager::GetInstance();
        if (pLM && pLM->GetLanguage() != LANG_KOREAN)
        {
            CWnd* pParent = GetParent();
            if (pParent)
            {
                pParent->SetDlgItemText(IDOK,     _T("Save"));
                pParent->SetDlgItemText(IDCANCEL, _T("Cancel"));
            }
            SetTimer(1, 300, NULL);
        }
    }
protected:
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
    {
        if (message == WM_DESTROY)
            KillTimer(1);
        if (message == WM_TIMER && wParam == 1)
        {
            KillTimer(1);
            CWnd* pParent = GetParent();
            if (pParent)
            {
                pParent->SetWindowText(_T("Save As"));
                pParent->SetDlgItemText(IDOK,     _T("Save"));
                pParent->SetDlgItemText(IDCANCEL, _T("Cancel"));
                ::EnumChildWindows(pParent->GetSafeHwnd(), EnglishifySaveAsDlgEnum, 0);
            }
            return 0;
        }
        return CFileDialog::WindowProc(message, wParam, lParam);
    }
};


void CMyCAM2Doc::OnFileSaveAs()
{

	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString str =_T("MyCAM files(*.emt)|*.emt|dxf files(*.dxf)|*.dxf||");
	CString ext = _T(".emt");
	CString strfile;
/*
	strfile = CDocument::GetTitle();
	int n = strfile.Find('.');
	if(n > 0)
		strfile = strfile.Left(n);
*/
//	strfile = ::AfxGetApp()->GetProfileString(_T("DIRECTORY"), _T("DIR_EMT"), _T(""));
	strfile = CDocument::GetTitle();
	int n = strfile.ReverseFind('.');
	if(n > 0)
		strfile = strfile.Left(n);
	CSaveAsDlgEng dlg(FALSE, ext, strfile, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_ENABLESIZING, str);
	{
		CLangManager* pLM = CLangManager::GetInstance();
		if (pLM && pLM->GetLanguage() != LANG_KOREAN)
			dlg.m_ofn.lpstrTitle = _T("Save As");
	}
	if(dlg.DoModal() == IDOK)
	{
		m_pView->m_glView->RemoveCreateDraw();
		if(dlg.m_ofn.nFilterIndex == 1)
		{
			::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)(LPCTSTR)dlg.GetPathName());
			OnSaveDocument(dlg.GetPathName());
			CString szMsg = _T("File Saved  as");
			::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)(LPCTSTR)szMsg);
			::AfxGetApp()->WriteProfileString(_T("DIRECTORY"), _T("DIR_EMT"), dlg.GetPathName());
		}
		else if(dlg.m_ofn.nFilterIndex == 2)
		{
#ifndef _DEBUG
	if(Checklock() == FALSE)
	{
		AfxMessageBox(_T("Lock not found. Check your USB port."));
		return;
	}
#endif
			CCAD_IO cadio;
			if(cadio.SaveDXFAC1014(dlg.GetPathName(),GetEntityArray()) == FALSE)
				return;
			::SendMessage(m_pView->m_pFrame->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)(LPCTSTR)dlg.GetPathName());
		}
	  CDocument::SetTitle(dlg.GetPathName());
//	theApp.WriteProfileString("POST", "RECENTNAME", GetTitle());
//		::AfxGetApp()->WriteProfileInt(_T("DIRECTORY"), _T("MODE_EMT"), dlg.m_ofn.nFilterIndex);
	}
}


void CMyCAM2Doc::OnFileSaveAll()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
   // TODO: Add extra initialization here
  CMyCAM2App* app = (CMyCAM2App*)AfxGetApp();
 
  POSITION pos = app->GetFirstDocTemplatePosition();
  while (pos != NULL)
  {
    CDocTemplate* pTemplate = app->GetNextDocTemplate(pos);
    CString str; 
		pTemplate->GetDocString(str,CDocTemplate::docName);
 }
}

/*
void CMyCAM2Doc::StoreAutoRecoveryInformation(CString path)
{
    CFile f;
    if(f.Open(path,CFile::modeWrite | CFile::modeCreate)!=0)
    {
        CArchive ar(&f,CArchive::store);
        ar.WriteString(path);
        try
        { 
            Serialize(ar);
        }
        catch(CException *e)
        {
            //write error occured, process here
        }
        ar.Close();
        f.Close();
    }
    else
    {
        //open error occured, process here
    }
}
*/
