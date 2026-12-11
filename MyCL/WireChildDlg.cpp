// WireChildDlg.cpp :           ?? .
//

#include "stdafx.h"
#include "WireChildDlg.h"
#include "afxdialogex.h"

#include "../mydraw/global_draw.h"
//#include "WireSetDlg.h"

// CWireChildDlg   ?      ?? .

IMPLEMENT_DYNAMIC(CWireChildDlg, CDialogEx)

CWireChildDlg::CWireChildDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CWireChildDlg::IDD, pParent)
{
	m_ncombo = 0;
	m_bCopy = false;
}

CWireChildDlg::~CWireChildDlg()
{
}

void CWireChildDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_NAME, m_ListEditable);
	DDX_Control(pDX, IDC_INW_FILELIST, m_ListInw);
	DDX_Control(pDX, IDC_CND_COPY, m_btn_Copy);
}


BEGIN_MESSAGE_MAP(CWireChildDlg, CDialogEx)
//	ON_WM_CHANGECBCHAIN()
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_WINDOWPOSCHANGED()
	ON_CBN_SELCHANGE(IDC_INW_FILELIST, OnSelchangeList)
	ON_MESSAGE(WM_APP_LB_ITEM_EDITED, OnListBoxItemEdited)
	ON_MESSAGE(WM_APP_CHANGE_ITEM, OnChangeItem)
	ON_MESSAGE(WM_APP_LBUTTON_DBCLICK, OnLButtonDbClick)
	ON_BN_CLICKED(IDC_CND_COPY, &CWireChildDlg::OnClickedCndCopy)
	ON_BN_CLICKED(IDC_WSETCHD_SAVEAS, &CWireChildDlg::OnClickedWsetchdSaveas)
	ON_BN_CLICKED(IDC_WSETCHD_SAVE, &CWireChildDlg::OnClickedWsetchdSave)
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_CND_PASTE, &CWireChildDlg::OnClickedCndPaste)
	ON_WM_CLOSE()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CWireChildDlg 

BOOL CWireChildDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:     ?  ?   ? ?  ?     ?  ?? .
	GetWindowRect(&m_rect);	

	CFont* font;
	HFONT hNewFont;
	hNewFont = CreateFont( 16,0,0,0,0,0,0,0,HANGEUL_CHARSET,3,2,1,
																	 VARIABLE_PITCH | FF_MODERN,_T("    "));
	font = CFont::FromHandle(hNewFont);
	m_ListEditable.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

 GetDlgItem(IDC_STATIC_CNT)->SetFont(font);

	CString filePath,filename,szDef;
	TCHAR exeFolder[1024];
	GetModuleFileName(NULL,exeFolder,MAX_PATH);

	filePath.Format(_T("%s"),exeFolder);
	filePath = filePath.Left(filePath.ReverseFind('\\'));
	filePath = filePath + _T("\\post\\*.wi2");

	szDef = g_GetArrCharName(NO_INW_FILENAME);
	m_ListInw.ResetContent();
 	CFileFind finder;
	BOOL bRes;
	bRes = finder.FindFile(filePath);
	int i=0;
	while(bRes)
	{
		bRes = finder.FindNextFile();
		if(!finder.IsDirectory())
		{
			filename = finder.GetFileName();
			int cnt = filename.Find('.');
			filename = filename.Left(cnt);
			cnt = szDef.CompareNoCase(filename);
			if(cnt == 0)
				m_ncombo = i;
			m_ListInw.AddString(filename);
			i++;
		}
	}
	m_ListInw.SetCurSel(m_ncombo);
	GetDlgItem(IDC_CND_PASTE)->EnableWindow(FALSE);

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	//     : OCX  ?           FALSE     ? ?   ?? .
}

void CWireChildDlg::PostNcDestroy()
{
	// TODO:    ? ?  ?    ??  ?    / ?   ? ?       ?   ?? .
	delete this;

	CDialogEx::PostNcDestroy();
}


#if 0
void CWireChildDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialogEx::OnWindowPosChanging(lpwndpos);

	// TODO:    ?  ?    o      ??  ?  ?? .
	// еш           ?     ?          ве 
	CRect rect;
	((CWireSetDlg*)GetParent())->GetWindowRect(&rect);

//	TRACE("Child_1_ing MAIN left:%d  top:%d  right:%d  bottom:%d\n", rect.left, rect.top, rect.right, rect.bottom);
//	TRACE("Child_1_ing      x:%d  y:%d  cx:%d  cy:%d\n", lpwndpos->x, lpwndpos->y, lpwndpos->cx, lpwndpos->cy);


	// x, y, cx, cy   0 ?         ? 
	if(!(lpwndpos->x == 0 && lpwndpos->y == 0 && lpwndpos->cx == 0 && lpwndpos->cy == 0)) {
		//TRACE("FALSE\n");
		m_nMagnetType = MAIN_NULL;
	}

/*
	// еш    X        ?   ?? 
	if((lpwndpos->x >= rect.left && lpwndpos->x <= rect.right) || 
		(lpwndpos->x + m_rect.Width() >= rect.left && lpwndpos->x + m_rect.Width() <= rect.right) ||
		(lpwndpos->x < rect.left && lpwndpos->x + m_rect.Width() > rect.right)) {

		//TRACE("Child_1_ing      x:%d  y:%d  cx:%d  cy:%d\n", lpwndpos->x, lpwndpos->y, lpwndpos->cx, lpwndpos->cy);
		
		if((lpwndpos->y + m_rect.Height() >= rect.top - 10) && (lpwndpos->y  + m_rect.Height() <= rect.top + 10)) {
			// еш  Top  ? ?  
			m_nMagnetType = MAIN_TOP;
			lpwndpos->y = rect.top - m_rect.Height();
		}
		else if(lpwndpos->y >= rect.bottom - 10 && lpwndpos->y <= rect.bottom + 10) {
			// еш  Bottom  ? ?  
			m_nMagnetType = MAIN_BOTTOM;			
			lpwndpos->y = rect.bottom;  
		}
	}		
	// еш    Y        ?   ?? 
	if((lpwndpos->y >= rect.top && lpwndpos->y <= rect.bottom) || 
		(lpwndpos->y + m_rect.Height() >= rect.top && lpwndpos->y + m_rect.Height() <= rect.bottom) ||
		(lpwndpos->y < rect.top && lpwndpos->y + m_rect.Height() > rect.bottom)) {  

		if((lpwndpos->x >= rect.right - 10) && (lpwndpos->x <= rect.right + 10)) {
			// еш  Right  ? ?  
			m_nMagnetType = MAIN_RIGHT;
			lpwndpos->x = rect.right;
		}
		else if((lpwndpos->x + m_rect.Width() >= rect.left - 10) && (lpwndpos->x + m_rect.Width()<= rect.left + 10)) {
			// еш  Left  ? ?  
			m_nMagnetType = MAIN_LEFT;
			lpwndpos->x = rect.left - m_rect.Width();
		}
	}
*/
			m_nMagnetType = MAIN_RIGHT;
			lpwndpos->x = rect.right;
}

void CWireChildDlg::OnWindowPosChanged(WINDOWPOS* lpwndpos)
{
	CDialogEx::OnWindowPosChanged(lpwndpos);

	// TODO:    ?  ?    o      ??  ?  ?? .
}
#endif

LRESULT CWireChildDlg::OnListBoxItemEdited(WPARAM wParam, LPARAM lParam)
{
	CString cs, csNewItem;

	// Index number of edited item
	cs.Format( _T("%d"), (int)wParam );
	m_ListEditable.GetText( m_ListEditable.GetCurSel(), csNewItem );
	int cnt = m_ListEditable.GetCurSel();
	int lng = csNewItem.GetLength()+1;
	_tcscpy_s(m_pCutName[m_noRepeat-1][cnt], lng, csNewItem);
		cs.Format(_T("%s"),m_pCutName[m_noRepeat-1][cnt]);
	return FALSE;
}
void CWireChildDlg::SetSelectItem(int noCut,int noMat,int noThk,BOOL balways)
{
	if((m_noRepeat != noCut) || (balways == TRUE))
	{
		m_noRepeat = noCut;
		m_ListEditable.ResetContent();
		SetListBox(m_noRepeat);
		CString cs;
		cs.Format(_T("%d"),m_noRepeat);
		GetDlgItem(IDC_STATIC_CNT)->SetWindowText(cs);
	}
	int cnt = (noMat * MAX_SUB_THICKE_NO) + noThk;
	m_ListEditable.SetCurSel(cnt);
}

void CWireChildDlg::SetListBox(int no)
{
	if (no <= 0) return;
	CString cs;
	m_noRepeat = no;
	no--;
	cs.Format(_T("%d"),m_noRepeat);
	GetDlgItem(IDC_STATIC_CNT)->SetWindowText(cs);
	int cnt = MAX_SUB_MATRIAL_NO*MAX_SUB_THICKE_NO;
	for(int i = 0; i < cnt; i++ )
	{
		cs.Format(_T("%s"),m_pCutName[no][i]);
		m_ListEditable.Add( cs );
	}
	m_ListEditable.SetColumnLng();
}



BOOL CWireChildDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO:    ? ?  ?    ??  ?    / ?   ? ?       ?   ?? .
   //?      ?         o  esc ??  return     ? 
   //             ? .
   if(pMsg->message == WM_KEYDOWN)
   {
      switch(pMsg->wParam)
      {
				case 'c':
				case 'C':
				{
					 if (GetKeyState(VK_CONTROL) & 0x80000000)
					 {
//							int cnt = m_ListEditable.GetCurSel();
//							GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)COPY_CND, (LPARAM)cnt );
						 m_bCopy = true;
						 OnClickedCndCopy();
							return TRUE;
					 }
				} break;
				case 'v':
				case 'V':
				 if (GetKeyState(VK_CONTROL) & 0x80000000)
				 {
						int cnt = m_ListEditable.GetCurSel();
						GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)PASTE_CND, (LPARAM)cnt );
					 return TRUE;
				 }
				 break;
				case VK_ESCAPE:
				case VK_RETURN:
						return TRUE;
				default:
						break;
       }
    }
   // ?  
   /*
       if(pMsg->wParam == VK_ESCAPE)  return TRUE;
       if(pMsg->wParam == VK_RETURN)  return TRUE;
   */
	return CDialogEx::PreTranslateMessage(pMsg);
}

LRESULT CWireChildDlg::OnChangeItem(WPARAM wParam, LPARAM lParam)
{
	int cnt = (int)wParam;
	GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)CHANGE_THICK, (LPARAM)cnt );
	return FALSE;
}

LRESULT CWireChildDlg::OnLButtonDbClick(WPARAM wParam, LPARAM lParam)
{
	int cnt = (int)wParam;
	GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)LBUTTON_DLCLICK, (LPARAM)cnt );
	return FALSE;
}
/*
void CWireChildDlg::OnOK() 
{
	GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)SAVE_CND, (LPARAM)NULL );
}
*/

CString CWireChildDlg::GetNameGroup()
{
	int cnt = m_ListInw.GetCurSel();
	CString str;
	m_ListInw.GetLBText(cnt,str);
	return str;
}

CString CWireChildDlg::GetNameCondition()
{
//;
//	int cnt = m_ListEditable.GetCurSel();
	CString str;
	int cnt;
	cnt = m_ListInw.GetCurSel();
	m_ListInw.GetLBText(cnt,str);
	return str;
}

void CWireChildDlg::SetCchangeList(CString str)
{
	int no;
	int size = m_ListInw.GetCount();
	CString szname;
	for(int i=0; i < size; i++)
	{
		m_ListInw.GetLBText(i,szname);
		no = str.CompareNoCase(szname);
		if(no == 0)
		{
			m_ListInw.SetCurSel(i);
			GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)OVERWRITE_CND, (LPARAM)&str );
		}
	}
}

void CWireChildDlg::OnSelchangeList()
{
	UpdateData(FALSE);
	m_ncombo = m_ListInw.GetCurSel();
	CString str;
	m_ListInw.GetLBText(m_ncombo,str);
	GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)CHANGE_CND, (LPARAM)&str );
}

void CWireChildDlg::OnClickedCndCopy()
{
	// TODO:    ?   ?    ?  o      ??  ?  ?? .
	CString str;
	int cnt = m_ListEditable.GetCurSel();
	GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)COPY_CND, (LPARAM)cnt );
	m_bCopy = true;
	GetDlgItem(IDC_CND_PASTE)->EnableWindow(TRUE);
	UpdateData(FALSE);

/*
	CString str;
	int cnt = m_ListEditable.GetCurSel();
	if(m_bCopy)
		GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)COPY_CND, (LPARAM)cnt );
	else
		GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)PASTE_CND, (LPARAM)cnt );

	m_bCopy ^= 1;

	if(m_bCopy)
		str.LoadString(IDS_MESSAGE_CL_1009);
	else
		str.LoadString(IDS_MESSAGE_CL_1010);

	m_btn_Copy.SetWindowText(str);
	UpdateData(FALSE);
*/
}


void CWireChildDlg::OnClickedWsetchdSaveas()
{
	// TODO:    ?   ?    ?  o      ??  ?  ?? .
	CString str = g_GetArrCharName(NO_INW_FILENAME);
	GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)SAVEAS_CND, (LPARAM)&str );
}


void CWireChildDlg::OnClickedWsetchdSave()
{
	// TODO:    ?   ?    ?  o      ??  ?  ?? .
	int cnt = m_ListInw.GetCurSel();

	CString str;
	m_ListInw.GetLBText(cnt,str);
	GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)SAVE_CND, (LPARAM)&str);
}


void CWireChildDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO:    ?  ?    o      ??  ?    / ?   ?     ?   ?? .

	CDialogEx::OnLButtonDblClk(nFlags, point);
}


void CWireChildDlg::OnClickedCndPaste()
{
	// TODO:    ?   ?    ?  o      ??  ?  ?? .
	if(m_bCopy)
	{
		int cnt = m_ListEditable.GetCurSel();
		GetParent()->SendMessage( WM_APP_SET_CUT_MODE, (WPARAM)PASTE_CND, (LPARAM)cnt );
	}
}


void CWireChildDlg::OnClose()
{
	// TODO:    ?  ?    o      ??  ?    / ?   ?     ?   ?? .

	CDialogEx::OnClose();
}

void CWireChildDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	CLangManager::DestroyInstance();
}
