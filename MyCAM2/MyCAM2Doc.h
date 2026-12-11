
// MyCAM2Doc.h : CMyCAM2Doc 클래스의 인터페이스
//


#pragma once

#include "..\MyDraw\DrawLinkArray.h"
#include "..\MyDraw\cllinklist.h"


class CMyCAM2View;
class CMyCAM2Doc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	CMyCAM2Doc();
	DECLARE_DYNCREATE(CMyCAM2Doc)

public:
	virtual ~CMyCAM2Doc();

// 특성입니다.
public:
//	CMainFrame * m_pFrame;
// 작업입니다.
public:
	HWND m_hWndView;
	CMyCAM2View * m_pView;
	BOOL m_bCrashSave;

// 재정의입니다.
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// 구현입니다.
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
public:
	void AddLineType();

protected:
	CDrawLinkArray * m_pEmtArray;
// 생성된 메시지 맵 함수
public:
	CMyCAM2View * GetView(){return m_pView;}
	CDrawLinkArray * GetEntityArray(){return m_pEmtArray;}
	void GetLayerNameArray(CStringArray* pLayerName);
	int GetLayerNumber(){return m_pEmtArray->GetLayer();}
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// 검색 처리기에 대한 검색 콘텐츠를 설정하는 도우미 함수
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
public:
	afx_msg void OnFileOpen_DXF();
	afx_msg void OnFileOpen();
	void LoadOpenFile(const CString& strPath, int nFilterIndex,int nUVType = 0);
	void LoadOpenFileDXF(const CString& strPath, int nFilterIndex);
	CMyCAM2Doc* GetOpenTargetDoc();
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	BOOL FileSearch(LPCTSTR lpszPathName);
	afx_msg void OnFileSave();
	afx_msg void OnFileSaveAs();
	void OnFileSaveAll();
	virtual void OnCloseDocument();
	bool FindChildWindow( CString strDocName );
	void InitLoadSet();
//	void StoreAutoRecoveryInformation(CString path);
};
