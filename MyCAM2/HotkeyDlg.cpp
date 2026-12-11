// HotkeyDlg.cpp : 초기설정 창의 [단축키] 탭
//
//  예전 방식은 그리드 행 번호와 hotkey.dat 줄 번호를 1:1 로 맞추는 구조라
//  명령이 하나만 추가돼도 기존 파일의 단축키가 전부 밀렸습니다.
//  이제 이름표(g_CmdNameTable) 하나로 그리드와 파일이 함께 만들어지고,
//  파일에는 "단축키 = 명령ID" 로 저장되므로 행 순서가 바뀌어도 안전합니다.

#include "stdafx.h"
#include "MyCAM2.h"
#include "HotkeyDlg.h"
#include "afxdialogex.h"
#include "resource.h"
#include "LangApply.h"
#include "LangManager.h"

#define COL_DESC    0       // 명령 이름 (읽기전용)
#define COL_KEY     1       // 단축키   (편집)
#define COL_ID      2       // 명령 ID  (읽기전용)
#define MAX_COL     3

IMPLEMENT_DYNAMIC(CHotkeyDlg, CDialogEx)

CHotkeyDlg::CHotkeyDlg(CWnd* pParent /*=NULL*/)
    : CDialogEx(CHotkeyDlg::IDD, pParent)
{
    m_grid.RegisterWindowClass();
}

CHotkeyDlg::~CHotkeyDlg()
{
}

void CHotkeyDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_GridControl(pDX, IDC_HOTKEY_GRID, m_grid);
}

BEGIN_MESSAGE_MAP(CHotkeyDlg, CDialogEx)
END_MESSAGE_MAP()


BOOL CHotkeyDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    BuildGrid();
    UpDate(FALSE);              // 파일 읽어 채우기

    ApplyDialogLabels(this);
    return TRUE;
}

// ---------------------------------------------------------------------
//  이름표 순서대로 행 구성 (명령 / 단축키 / 명령ID)
// ---------------------------------------------------------------------
void CHotkeyDlg::BuildGrid()
{
    const int nEntry = GetCmdNameCount();
    const int nRow   = nEntry + 1;              // + 머리행

    m_grid.SetEditable(TRUE);
    m_grid.SetListMode(FALSE);
    m_grid.EnableDragAndDrop(FALSE);            // 행 순서는 이름표가 정하므로 끔
    m_grid.SetSingleRowSelection(TRUE);
    m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));

    try
    {
        m_grid.SetRowCount(nRow);
        m_grid.SetColumnCount(MAX_COL);
        m_grid.SetFixedRowCount(1);
        m_grid.SetFixedColumnCount(0);
    }
    catch (CMemoryException* e)
    {
        e->ReportError();
        e->Delete();
        return;
    }

    m_grid.SetItemText(0, COL_DESC, _T("command"));
    m_grid.SetItemText(0, COL_KEY,  _T("Hotkey"));
    m_grid.SetItemText(0, COL_ID,   _T("ID"));

    m_vecRowEntry.assign(nRow, -1);

    for (int i = 0; i < nEntry; i++)
    {
        const CMD_NAME_ENTRY& e = GetCmdNameEntry(i);
        const int row = i + 1;

        if (e.nID == 0)                         // 섹션 구분행
        {
            m_grid.MergeCells(row, 0, row, MAX_COL - 1);
            m_grid.SetItemBkColour(row, 0, RGB(128, 128, 128));
            m_grid.SetItemFgColour(row, 0, RGB(255, 255, 255));
            m_grid.SetItemText(row, 0, GetCmdDisplayDesc(i));
            m_grid.SetItemState(row, 0, m_grid.GetItemState(row, 0) | GVIS_READONLY);
            continue;
        }

        m_vecRowEntry[row] = i;

        m_grid.SetItemText(row, COL_DESC, GetCmdDisplayDesc(i));
        m_grid.SetItemText(row, COL_ID,   e.pszName);

        // 단축키 칸만 편집 가능
        m_grid.SetItemState(row, COL_DESC, m_grid.GetItemState(row, COL_DESC) | GVIS_READONLY);
        m_grid.SetItemState(row, COL_ID,   m_grid.GetItemState(row, COL_ID)   | GVIS_READONLY);
        m_grid.SetItemFormat(row, COL_KEY, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }

    m_grid.AutoSizeColumns();
    if (m_grid.GetColumnWidth(COL_KEY) < 90)
        m_grid.SetColumnWidth(COL_KEY, 90);
}

// ---------------------------------------------------------------------
//  부모(CInitSetDlg)에서 호출
// ---------------------------------------------------------------------
BOOL CHotkeyDlg::UpDate(BOOL bSave)
{
    if (m_strFile.IsEmpty())
        m_strFile = GetCmdAliasFilePath();

    if (bSave == FALSE)
    {
        // 파일이 있으면 그 내용이 전부. 기본값과 섞으면 사용자가 바꾼 단축키 옆에
        // 예전 기본 단축키가 그대로 살아남습니다.
        if (!LoadCommandMap(m_strFile, m_mapCommand, TRUE))
            InitDefaultCommandMap(m_mapCommand);

        FillGrid();
        return TRUE;
    }
		m_grid.UpdateData();
    CMD_MAP mapNew;
    if (!CollectGrid(mapNew))
        return FALSE;                                       // 메시지는 CollectGrid 에서 표시

    BackupCommandMapFile(m_strFile);                        // 이전 내용은 .bak 으로
    if (!SaveCommandMap(m_strFile, mapNew))
    {
        CString strMsg;
        strMsg.Format(_T("File not found.\n\n%s"), (LPCTSTR)m_strFile);
        AfxMessageBox(strMsg, MB_ICONSTOP);
        return FALSE;
    }

    m_mapCommand = mapNew;
    return TRUE;
}

// ---------------------------------------------------------------------
//  m_mapCommand -> 그리드
//  한 명령에는 단축키 하나만 표시합니다.
//  파일에 여러 개가 남아 있으면 영문으로 시작하는 짧은 것 하나만 쓰고
//  나머지는 버립니다. ([확인] 을 누르면 정리된 내용으로 저장됩니다.)
// ---------------------------------------------------------------------
static BOOL IsBetterKey(const CString& strNew, const CString& strOld)
{
    if (strOld.IsEmpty())
        return TRUE;

    const BOOL bNewAlpha = _istalpha(strNew[0]) ? TRUE : FALSE;
    const BOOL bOldAlpha = _istalpha(strOld[0]) ? TRUE : FALSE;

    if (bNewAlpha != bOldAlpha)
        return bNewAlpha;                       // 영문으로 시작하는 쪽 우선

    if (strNew.GetLength() != strOld.GetLength())
        return (strNew.GetLength() < strOld.GetLength());   // 짧은 쪽 우선

    return (strNew.Compare(strOld) < 0);
}

void CHotkeyDlg::FillGrid()
{
    if (m_grid.GetSafeHwnd() == NULL)
        return;

    for (int row = 1; row < (int)m_vecRowEntry.size(); row++)
    {
        if (m_vecRowEntry[row] < 0)
            continue;

        const CMD_NAME_ENTRY& e = GetCmdNameEntry(m_vecRowEntry[row]);
        const TCHAR* pszDisp = GetCmdDisplayDesc(m_vecRowEntry[row]);

        CString strKey;
        for (CMD_MAP::const_iterator it = m_mapCommand.begin(); it != m_mapCommand.end(); ++it)
        {
            if (it->second == e.nID && IsBetterKey(it->first, strKey))
                strKey = it->first;
        }
        m_grid.SetItemText(row, COL_KEY, strKey);
    }
    m_grid.Invalidate();
}

// ---------------------------------------------------------------------
//  그리드 -> 맵 (형식/중복 검사)
//  문제가 있으면 메시지를 띄우고 해당 칸으로 이동한 뒤 FALSE 반환
// ---------------------------------------------------------------------
BOOL CHotkeyDlg::CollectGrid(CMD_MAP& mapOut)
{
    mapOut.clear();

    if (m_grid.GetSafeHwnd() == NULL)
        return FALSE;

    std::map<CString, int> mapUsedRow;       // 키 -> 이미 쓰인 행
    CString strMsg;

    for (int row = 1; row < (int)m_vecRowEntry.size(); row++)
    {
        if (m_vecRowEntry[row] < 0)
            continue;

        const CMD_NAME_ENTRY& e = GetCmdNameEntry(m_vecRowEntry[row]);
        const TCHAR* pszDisp = GetCmdDisplayDesc(m_vecRowEntry[row]);

        CString strKey = m_grid.GetItemText(row, COL_KEY);
        strKey.Trim();
        strKey.MakeUpper();

        if (strKey.IsEmpty())
            continue;                            // 단축키 없음

        // 한 명령에 하나만
        if (strKey.FindOneOf(_T(", ;\t")) >= 0)
        {
            strMsg.Format(_T("[%s] 단축키는 하나만 입력하세요: %s"), pszDisp, (LPCTSTR)strKey);
            AfxMessageBox(strMsg, MB_ICONWARNING);
            m_grid.SetFocusCell(row, COL_KEY);
            m_grid.EnsureVisible(row, COL_KEY);
            return FALSE;
        }

        // 영문/숫자만 허용
        if (strKey.SpanIncluding(_T("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789")) != strKey)
        {
            strMsg.Format(_T("[%s] 단축키에 쓸 수 없는 문자가 있습니다: %s\n")
                          _T("영문과 숫자만 사용하세요."), pszDisp, (LPCTSTR)strKey);
            AfxMessageBox(strMsg, MB_ICONWARNING);
            m_grid.SetFocusCell(row, COL_KEY);
            m_grid.EnsureVisible(row, COL_KEY);
            return FALSE;
        }

        std::map<CString, int>::const_iterator itDup = mapUsedRow.find(strKey);
        if (itDup != mapUsedRow.end())
        {
            const CMD_NAME_ENTRY& ePrev = GetCmdNameEntry(m_vecRowEntry[itDup->second]);
            strMsg.Format(_T("단축키 [%s] 가 중복됩니다.\n\n  %s\n  %s"),
                          (LPCTSTR)strKey, GetCmdDisplayDesc(m_vecRowEntry[itDup->second]), pszDisp);
            AfxMessageBox(strMsg, MB_ICONWARNING);
            m_grid.SetFocusCell(row, COL_KEY);
            m_grid.EnsureVisible(row, COL_KEY);
            return FALSE;
        }

        mapUsedRow[strKey] = row;
        mapOut[strKey]     = e.nID;
    }
    return TRUE;
}