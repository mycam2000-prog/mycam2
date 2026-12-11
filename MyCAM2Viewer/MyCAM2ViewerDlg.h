#pragma once
#include "resource.h"
#include "RemoteClient.h"

class CMyCAM2ViewerDlg : public CDialogEx
{
public:
    CMyCAM2ViewerDlg(CWnd* pParent = NULL);
    enum { IDD = IDD_MYCAM2VIEWER_DIALOG };

protected:
    HICON m_hIcon;
    bool  m_captured;

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    virtual void OnOK();

    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnDestroy();
    afx_msg void OnBnClickedIssue();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnBnClickedConnect();
    afx_msg void OnBnClickedDisconnect();
    afx_msg void OnBnClickedSendFile();
    afx_msg void OnBnClickedOpenFolder();
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
    afx_msg LRESULT OnViewerNotify(WPARAM wParam, LPARAM lParam);
    DECLARE_MESSAGE_MAP()

private:
    void GetScreenRect(CRect& rc);
    bool MapPoint(CPoint pt, bool clamp, LONG& nx, LONG& ny);
    void SendMouseFlag(CPoint pt, DWORD flag);
    void UpdateButtons();
    void StopPolling();

    CRemoteClient m_client;

    // Code-issue / auto-connect state (matching-server polling).
    CFont   m_codeFont;    // large font for the issued code display
    CString m_issueCode;   // 6-digit code currently being polled ("" = idle)
    UINT    m_pollTicks;   // number of 3s poll ticks elapsed
};
