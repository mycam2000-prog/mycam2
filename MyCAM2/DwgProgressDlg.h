// DwgProgressDlg.h - Circular progress dialog for DWG conversion
// MyCAM2 / VS2010 / ASCII only

#pragma once
#include <afxwin.h>

// WM_DWG_PROGRESS: posted by worker to update progress
// wParam = angle (0~359)
#define WM_DWG_PROGRESS  (WM_USER + 211)

class CDwgProgressDlg : public CDialog
{
public:
    CDwgProgressDlg(CWnd* pParent = NULL);
    virtual ~CDwgProgressDlg();

    // Show modeless, start animation timer
    void    Start();
    // Stop animation, close dialog
    void    Stop();

protected:
    virtual BOOL OnInitDialog();
    virtual void DoDataExchange(CDataExchange* pDX);

    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    DECLARE_MESSAGE_MAP()

private:
    int     m_angle;        // current rotation angle (0~359)
    UINT_PTR m_nTimerID;

    void    DrawCircularProgress(CDC* pDC, CRect rc);
};
