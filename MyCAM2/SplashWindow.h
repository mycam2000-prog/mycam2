#pragma once

class CSplashWindow : public CWnd
{
public:
    static void ShowSplashScreen(CWnd* pParentWnd = NULL,
                                 LPCTSTR statusMessage = NULL,
                                 int millisecondsToDisplay = 0);
    static BOOL PreTranslateAppMessage(MSG* pMsg);
    static void HideSplashScreen();
    static void SetStatusMessage(LPCTSTR msg);  // update progress message
    static void ShowUpdateBox(LPCTSTR msg);     // call only when newer version confirmed

    static CString m_statusMessage;   // update notification message
    static CString m_loadingMessage;   // bottom loading status message
    static CString m_versionString;

protected:
    static CSplashWindow* m_pSplashWindow;
    static int  m_millisecondsToDisplay;
    static int  m_nProgWidth;
    static int  m_nProgDir;
    static int  m_nBlinkState;
    static BOOL m_bShowUpdateBox;

    BOOL Create(CWnd* pParentWnd);
    void PostNcDestroy();
    void GetVersionString();

    afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnPaint();
    afx_msg void OnTimer(UINT nIDEvent);

    DECLARE_MESSAGE_MAP()
};
