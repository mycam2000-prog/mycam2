// WireColorGridCtrl.cpp : implementation file
//


#include "stdafx.h"
#include "WireColorGridCtrl.h"
#include "global_wire.h"
#include "resource.h"
#include "LangManager.h"

#define COLOR_DISABLE RGB(120,120,120)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLayerGridCtrl
BEGIN_MESSAGE_MAP(CWireColorGridCtrl, CGridCtrl)
	//{{AFX_MSG_MAP(CWireGridCtrl)
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

CWireColorGridCtrl::CWireColorGridCtrl()
{
	m_nCurrentRow = -1;
	m_nClickRow = -1;
	CString str,str1;

//row name
	str.LoadString(IDS_MESSAGE_CL_189);
	{ CString strTrans = CLangManager::GetInstance()->GetMenuItemString(str); if (!strTrans.IsEmpty()) str = strTrans; }
	str1 = str.Left(str.Find(','));
	m_aszName.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aszName.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aszName.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aszName.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aszName.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aszName.Add(str1);

	str = str.Mid(str.Find(',')+1);
	m_aszName.Add(str);

	//taper
	str.LoadString(IDS_MESSAGE_CL_120);
	{ CString strTrans = CLangManager::GetInstance()->GetMenuItemString(str); if (!strTrans.IsEmpty()) str = strTrans; }
	str1 = str.Left(str.Find(','));
	m_aTaper.Add(str1);

	str = str.Mid(str.Find(',')+1);
	m_aTaper.Add(str);

//	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);

}

CWireColorGridCtrl::~CWireColorGridCtrl()
{
	m_aTaper.RemoveAll();
	m_aszName.RemoveAll();

//	m_toolbar->DestroyWindow();
//	delete m_toolbar;
}

BOOL CWireColorGridCtrl::Initial(int nomach)
{
	SetEditable(TRUE);
	SetListMode(FALSE);
	EnableDragAndDrop(TRUE);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	SetFont(&font);
//	m_grid.SetTextBkColor(G_arrRGB[15]);
	SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	SetSingleRowSelection(FALSE);
	try {
		SetRowCount(MAX_WIRE_COLOR_DATA_ROW+1);
		SetColumnCount(MAX_WIRE_COLOR_DATA_COL + 1);
		SetFixedRowCount(1);
		SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;// | GVIS_EDITABLE;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(_T("No"));
	SetItem(&item);

	for(int row=1; row <= MAX_WIRE_COLOR_DATA_ROW; row++)
	{
		item.col = 0;
		item.row = row;
		item.strText = m_aszName.GetAt(row-1);
		SetItem(&item);
	}
	for(int col=1; col <= MAX_WIRE_COLOR_DATA_COL; col++)
	{
		item.row = 0;
		item.col = col;
		item.strText.Format(_T(" %d "),col);
		SetItem(&item);
	}
	m_pCurData = &m_pArrCndData[COLOR_WHITE];
	DrawGridData(nomach);
	return TRUE;
}

void CWireColorGridCtrl::DrawGridData(int nomach)
{
	m_noMach = nomach;
	SetCell(nomach,m_pCurData);
	AutoSize();
}

void CWireColorGridCtrl::SetCell(int nomach,WIRE_COLOR_DATA * pData)
{
	CString str;
	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;// | GVIS_EDITABLE;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	double val;
	for(int nCol = 0; nCol < MAX_WIRE_COLOR_DATA_COL; nCol++)
	{
		for(int nRow = 0; nRow < MAX_WIRE_COLOR_DATA_ROW; nRow++)
		{
			item.row = nRow + 1;
			item.col = nCol + 1;
			val = pData->data[nCol][nRow][nomach];
			switch(nRow)
			{
				case 0:
					str.Format(_T("%d"),(int)val);
					break;
				case 3:
				{
					if(int(val) == 0)
						str.Format(_T("%s"),m_aTaper.GetAt(0));
					else
						str.Format(_T("%s"),m_aTaper.GetAt(1));
				}break;
				default:
					g_Double2Str(3,val,&str);
					break;
				}
				item.strText.Format(str);
				SetItem(&item);
			}
		}
}

void CWireColorGridCtrl::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
	str.Trim();
	double val;
	val = _tstof(str);
	switch(m_nClickRow)
	{
		case ROW_ESCAPE:
		case ROW_ANGLE:
		{
			for(int mach = 0; mach < MAX_MACHINE_NO; mach++)
				m_pCurData->data[nCol-1][nRow-1][mach] = val;
		}break;
		default:
		{
			if(g_isAutoChangeDiaTaper() == TRUE)
			{
				for(int mach = 0; mach < MAX_MACHINE_NO; mach++)
					m_pCurData->data[nCol-1][nRow-1][mach] = val;	
			}
			else
				m_pCurData->data[nCol-1][nRow-1][m_noMach] = val;	
		}break;
	}
	AutoSize();
}

void CWireColorGridCtrl::OnRButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	if(IsValid(cell))// && nFlags == MK_RBUTTON)
	{
		GV_ITEM item;
		item.mask = GVIF_TEXT | GVIF_FORMAT;
		item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		m_nClickRow = cell.row;
		m_nClickColumn = cell.col;
		double val = m_pCurData->data[cell.col-1][cell.row-1][m_noMach];
		switch(m_nClickRow)
		{
			case ROW_ELE:
			case ROW_COM_ADD:
			{
				for(int x = m_nClickColumn+1; x <= MAX_WIRE_COLOR_DATA_COL; x++)
				{
					item.row = m_nClickRow;

					item.col = x;
					//g_Double2Str(3,val,&item.strText);
					val += 1;
					if(g_isAutoChangeDiaTaper() == TRUE)
					{
						for(int mach = 0; mach < MAX_MACHINE_NO; mach++)
							m_pCurData->data[x-1][cell.row-1][mach] = val;
					}
					else
						m_pCurData->data[x-1][cell.row-1][m_noMach] = val;

					item.strText.Format(_T("%d"),(int)val);
					SetItem(&item);
				}
			}break;
			case ROW_ESCAPE:
			{
				for(int x = m_nClickColumn+1; x <= MAX_WIRE_COLOR_DATA_COL; x++)
				{
					item.row = m_nClickRow;
					item.col = x;
					for(int mach = 0; mach < MAX_MACHINE_NO; mach++)
					{
						g_Double2Str(3,val,&item.strText);
						m_pCurData->data[x-1][cell.row-1][mach] = val;
					}
					SetItem(&item);
				}
			}break;
			case ROW_ANGLE:
			{
				for(int x = m_nClickColumn+1; x <= MAX_WIRE_COLOR_DATA_COL; x++)
				{
					item.row = m_nClickRow;
					item.col = x;
					for(int mach = 0; mach < MAX_MACHINE_NO; mach++)
					{
						if((nFlags & MK_CONTROL) > 0)
							val = 0 - val;
						g_Double2Str(3,val,&item.strText);
						m_pCurData->data[x-1][cell.row-1][mach] = val;
					}
					SetItem(&item);
				}
			}break;
			case ROW_TAPER:
			{
				for(int x = m_nClickColumn+1; x <= MAX_WIRE_COLOR_DATA_COL; x++)
				{
					for(int mach = 0; mach < MAX_MACHINE_NO; mach++)
						SetTaperMode(x,(int)val ^ 1,mach);
				}
			}break;
		}
		AutoSize();
		m_nClickRow = cell.row;
	}
	else
	{
		if(cell.col == -1)
		{
			int org = m_pCurData->nFlag;
			int nBit = (cell.row -1);
			nBit = 1 << nBit;
			org ^= nBit;
			int rt = org & nBit;
			m_pCurData->nFlag = org;
			SetDisableColor(rt,cell.row);
		}
	}
}

void CWireColorGridCtrl::SetTaperMode(int col,int dir,int mach)
{
		GV_ITEM item;
		item.mask = GVIF_TEXT | GVIF_FORMAT;
		item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		item.row = ROW_TAPER;
		item.col = col;
		if(dir == 1)
		{
			item.strText = m_aTaper.GetAt(0);
			m_pCurData->data[item.col-1][item.row-1][mach] = 0;
		}
		else
		{
			item.strText = m_aTaper.GetAt(1);
			m_pCurData->data[item.col-1][item.row-1][mach] = 1.;
		}
		SetItem(&item);
}

void CWireColorGridCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	// �ٸ� ��ư�̳� Ű�� ���� ������ �ʰ� �ܵ����� ������ ��쿡��?����
	if(cell.col <= 0)
		return;
	if(IsValid(cell) && nFlags == MK_LBUTTON)
	{
		GV_ITEM item;
		item.mask = GVIF_TEXT | GVIF_FORMAT;
		item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		m_nClickRow = cell.row;
		switch(m_nClickRow)
		{
			case ROW_TAPER:
			{
				int col,row;
				double btp;
				col =  cell.col - 1;
				row =  cell.row - 1;
				item.row = ROW_TAPER;
				item.col = cell.col;
				btp = m_pCurData->data[col][row][0];
				for(int mach = 0; mach < MAX_MACHINE_NO; mach++)
					SetTaperMode(item.col,(int)btp,mach);
			}break;
			default:
			{
				CGridCtrl::OnLButtonDown(nFlags, point);
			}break;
		}
	}
	AutoSize();

//	CGridCtrl::OnLButtonDown(nFlags, point);
	return;
}

void CWireColorGridCtrl::SetInitialCnd()
{
	int mode;
	for(int row = 1; row <= MAX_WIRE_COLOR_DATA_ROW; row++)
	{
		mode = 1 << (row-1);
		mode = m_pCurData->nFlag & mode;
		SetDisableColor(mode,row);
	}
}

void CWireColorGridCtrl::SetDisableColor(int mode,int nRow)
{
	for(int col=1; col <= MAX_WIRE_COLOR_DATA_COL; col++)
	{
		if(mode == 0)
			SetItemBkColour(nRow,col,COLOR_DISABLE);
		else
			SetItemBkColour(nRow,col,CLR_DEFAULT);
	}
	Invalidate();
}
void CWireColorGridCtrl::CreateInPlaceEditControl(CRect& rect, DWORD dwStyle, UINT nID,
                                              int nRow, int nCol,
                                              LPCTSTR szText, int nChar)
{
		CGridCtrl::CreateInPlaceEditControl(rect, dwStyle, nID, nRow, nCol, szText, nChar);
}

void CWireColorGridCtrl::Redraw()
{
#if 0
	double val;
	int i,j;
	CString str;
	str = "     ";
	GV_ITEM item;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	int cnt;
	cnt = m_pWireInfor->GetCutNoGrid();
	SetColumnCount(cnt+1);
	for(i = 1; i < cnt+1; i++)
		SetCell(0,i,i);
	for(i = 0; i < cnt; i++)
	{
		for(j = 0; j < MAX_ROW_GRID; j++)
		{
			if(cnt > i)
			{
				val = m_pWireInfor->GetGridData(i,j);
				if(j == WIRE_GRID_APP_TYPE-1)
						SetItemImage(WIRE_GRID_APP_TYPE,i+1,int(val));
				else
					SetCell(j+1,i+1,val);
			}
			else
				SetCell(j+1,i+1,str);
		}
	}

	for(i = 0; i < cnt; i++)
	{
		for(j = 0; j < MAX_ROW_GRID_2; j++)
		{
			if(cnt > i)
			{
				switch(j)
				{
					case WIRE_GRID_RETRACT_TYPE-1-MAX_ROW_GRID:
					{
						val = m_pWireInfor->GetGridValue_2(i,j);
						SetItemImage(j+1+MAX_ROW_GRID,i+1,int(val+NO_MAX_APP_TYPE));
						break;
					}
					case WIRE_GRID_INCONER_TYPE-1-MAX_ROW_GRID:
					{
						val = m_pWireInfor->GetGridValue_2(i,j);
						SetItemImage(j+1+MAX_ROW_GRID,i+1,int(val+NO_MAX_APP_TYPE+NO_MAX_RCT_TYPE));
						break;
					}
					case WIRE_GRID_OUTCONER_TYPE-1-MAX_ROW_GRID:
					{
						val = m_pWireInfor->GetGridValue_2(i,j);
						SetItemImage(j+1+MAX_ROW_GRID,i+1,int(val+NO_MAX_APP_TYPE+NO_MAX_RCT_TYPE+NO_MAX_INCONER_TYPE));
						break;
					}
					default:
					{
						SetCell(j+1+MAX_ROW_GRID,i+1,m_pWireInfor->GetGridData_2(i,j));
						break;
					}
				}
			}
			else
				SetCell(j+1+MAX_ROW_GRID,i+1,str);
		}
	}
//	for(i = 0; i < MAX_ROW_GRID; i++)
//	{
//		RedrawRow(i);
//	}
	SetDisableColor(m_pWireInfor->GetCutNoGrid());
#endif
}


CString CWireColorGridCtrl::GetCellText(int nRow, int nCol)
{
  CGridCellBase * pCell = GetCell(nRow,nCol);
	return pCell->GetText();
}

void CWireColorGridCtrl::SetCellColor(int nRow, int nCol, int i)
{
#if 0
	CGridCellBase * pCell = GetCell(nRow,nCol);

	if(nCol == WIRE_GRID_OFFSET)
	{
		pCell->SetTextClr((i == OFFSET_RIGHT) ? RGB(255,0,0) : RGB(0,0,0));	
	}
	else if(nCol == WIRE_GRID_TAPER)
	{
		pCell->SetTextClr((i == EJECT_TAPER) ? RGB(255,0,0) : RGB(0,0,0));	
	}
#endif
}


void CWireColorGridCtrl::SetItemTextInt(int nRow,int nCol,int value)
{
	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(_T("%d"),value);
	SetItem(&item);
	return;
}


CString CWireColorGridCtrl::SetItemDouble(int nRow,int nCol,double value)
{
	CString str;
	str.Format(_T("%.8f"),value);
	CString strNew = str;
	int nFind = str.Find('.');
	if(nFind > 0)
	{
		CString strleft = str.Left(nFind+1);
		CString strright = str.Mid(nFind+1);
		do
		{
			nFind = strright.GetLength();
			if(strright.GetAt(--nFind) == '0')
				strright = strright.Left(nFind);
			else
				break;
		}while(strright.GetLength() > 0);
		if(strright.GetLength() > 0)
			strNew = strleft + strright;
		else
			strNew = strleft.Left(strleft.GetLength()-1);
	}
	return strNew;
}

void CWireColorGridCtrl::OnDestroy() 
{
	CLangManager::DestroyInstance();
	CGridCtrl::OnDestroy();
}



void CWireColorGridCtrl::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: ���⿡ �޽��� ó���� �ڵ带 �߰� ��/�Ǵ� �⺻���� ȣ���մϴ�.

	CGridCtrl::OnMouseMove(nFlags, point);
}

void CWireColorGridCtrl::SetColor(int col)
{
	if(col == 0)
		col = COLOR_WHITE;
	m_pCurData = &m_pArrCndData[col];
	DrawGridData(m_noMach);
	SetInitialCnd();
}
