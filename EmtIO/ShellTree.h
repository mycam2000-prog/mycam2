#pragma once
#include <shlobj.h>
#include "afxcmn.h"
class CShellTree :	public CTreeCtrl
{
public:
	CShellTree(void);
	~CShellTree(void);
    typedef struct tagLVID 
    { 
        LPSHELLFOLDER lpsfParent; 
        LPITEMIDLIST  lpi; 
        ULONG         ulAttribs; 
    } LVITEMDATA, *LPLVITEMDATA; 
  
    typedef struct tagID 
    { 
        LPSHELLFOLDER lpsfParent; 
        LPITEMIDLIST  lpi; 
        LPITEMIDLIST  lpifq; 
    } TVITEMDATA, *LPTVITEMDATA; 
  
    enum FindAttribs{type_drive,type_folder}; 
  
    void TunnelTree(CString szFindPath); 
    CString GetLastPath(void); 
    
protected: 
    CString  m_lastpath; 
    bool SearchTree(HTREEITEM treeNode,CString szSearchName,FindAttribs attr); 
    BOOL OnFolderSelected(NMHDR* pNMHDR, LRESULT* pResult, CString &szFolderPath); 
    void OnDeleteShellItem(NMHDR* pNMHDR, LRESULT* pResult); 
    void FillTreeView(LPSHELLFOLDER lpsf, LPITEMIDLIST lpifq, HTREEITEM hParent); 
    BOOL GetName(LPSHELLFOLDER lpsf, LPITEMIDLIST lpi, DWORD dwFlags,TCHAR *lpFriendlyName); 
    LPITEMIDLIST ConcatPidls(LPCITEMIDLIST pidl1, LPCITEMIDLIST pidl2); 
    LPSHELLFOLDER SerchFolder(LPSHELLFOLDER lpsf,CString Name); 
    LPITEMIDLIST CreatePidl(UINT cbSize); 
    UINT GetSize(LPCITEMIDLIST pidl); 
    void ProceedSelItem(void); 
  
    afx_msg void OnItemexpanding(NMHDR* pNMHDR, LRESULT* pResult); 
    afx_msg void OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult); 
    afx_msg void OnDeleteitem(NMHDR* pNMHDR, LRESULT* pResult); 
    afx_msg void OnSize(UINT nType, int cx, int cy); 
    afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message); 
    afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos); 
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct); 
    DECLARE_MESSAGE_MAP() 

};

