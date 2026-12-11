// FlyoutGridDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "FlyoutGridDlg.h"
#include "afxdialogex.h"

#define BTN_SIZE  24   // 버튼 크기
// CFlyoutGridDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CFlyoutGridDlg, CDialogEx)

CFlyoutGridDlg::CFlyoutGridDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CFlyoutGridDlg::IDD, pParent)
{

}

CFlyoutGridDlg::~CFlyoutGridDlg()
{
}

void CFlyoutGridDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CFlyoutGridDlg, CDialogEx)
END_MESSAGE_MAP()

// CFlyoutGridDlg 메시지 처리기입니다.

void CFlyoutGridDlg::SetButtons(UINT* pIds, int nCount,
                                 CImageList* pImgList, int nCols)
{
    memcpy(m_ids, pIds, sizeof(UINT) * nCount);
    m_nCount  = nCount;
    m_pImgList = pImgList;
    m_nCols   = nCols;
}

BOOL CFlyoutGridDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    // 다이얼로그 크기를 버튼 수에 맞게 자동 조정
    int nRows = (m_nCount + m_nCols - 1) / m_nCols;
    int w = m_nCols * BTN_SIZE + 4;
    int h = nRows  * BTN_SIZE + 4;

    SetWindowPos(NULL, 0, 0, w, h,
                 SWP_NOMOVE | SWP_NOZORDER);
    return TRUE;
}

void CFlyoutGridDlg::OnPaint()
{
    CPaintDC dc(this);
    for (int i = 0; i < m_nCount; i++)
    {
        int col = i % m_nCols;
        int row = i / m_nCols;
        CRect rc(col*BTN_SIZE+2, row*BTN_SIZE+2,
                 col*BTN_SIZE+2+BTN_SIZE,
                 row*BTN_SIZE+2+BTN_SIZE);
        DrawButton(&dc, i, rc, i == m_nHover);
    }
}
void CFlyoutGridDlg::DrawButton(CDC* dc, int idx, 
                                  CRect rc, bool bHover)
{
    // 호버 배경
    if (bHover)
    {
        dc->FillSolidRect(rc, RGB(180, 210, 255));
        dc->Draw3dRect(rc, RGB(0,80,200), RGB(0,80,200));
    }
    else
    {
        dc->FillSolidRect(rc, ::GetSysColor(COLOR_BTNFACE));
    }

    // 아이콘 그리기
    if (m_pImgList)
    {
        int imgIdx = 4/* m_ids[idx]에 해당하는 이미지 인덱스 */;
        m_pImgList->Draw(dc, imgIdx,
                         CPoint(rc.left+4, rc.top+4), ILD_NORMAL);
    }
}

int CFlyoutGridDlg::HitTest(CPoint pt)
{
    for (int i = 0; i < m_nCount; i++)
    {
        int col = i % m_nCols;
        int row = i / m_nCols;
        CRect rc(col*BTN_SIZE+2, row*BTN_SIZE+2,
                 col*BTN_SIZE+2+BTN_SIZE,
                 row*BTN_SIZE+2+BTN_SIZE);
        if (rc.PtInRect(pt)) return i;
    }
    return -1;
}

void CFlyoutGridDlg::OnMouseMove(UINT nFlags, CPoint point)
{
    int nHit = HitTest(point);
    if (nHit != m_nHover)
    {
        m_nHover = nHit;
        Invalidate(FALSE);
    }
}

void CFlyoutGridDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    int nHit = HitTest(point);
    if (nHit >= 0)
    {
        // 부모에게 커맨드 전송
        GetParent()->PostMessage(WM_COMMAND, m_ids[nHit], 0);
    }
    EndDialog(IDOK);
}

void CFlyoutGridDlg::OnKillFocus(CWnd* pNewWnd)
{
    // 포커스 잃으면 자동 닫기
    EndDialog(IDCANCEL);
}
