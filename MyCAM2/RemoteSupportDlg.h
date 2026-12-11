#pragma once
// -----------------------------------------------------------------------------
// CRemoteSupportDlg - modeless host-side popup for the remote support feature.
// Owns a CRemoteHost and reflects its state (connection code / log / status).
// Modeless is required so the main MyCAM2 window stays enabled for the viewer's
// injected remote control.
// -----------------------------------------------------------------------------
#include "resource.h"
#include "RemoteHost.h"

class CRemoteSupportDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CRemoteSupportDlg)

public:
    CRemoteSupportDlg(CWnd* pParent = NULL);
    virtual ~CRemoteSupportDlg();

    enum { IDD = IDD_REMOTE_SUPPORT };

    // Address of the owner's pointer slot; cleared when this dialog is destroyed.
    void SetOwnerSlot(CRemoteSupportDlg** ppSlot) { m_ppOwnerSlot = ppSlot; }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void PostNcDestroy();
    virtual void OnOK();      // ignore Enter (modeless)
    virtual void OnCancel();  // Esc closes the popup

    afx_msg void OnBnClickedStart();
    afx_msg void OnBnClickedStop();
    afx_msg void OnBnClickedCopy();
    afx_msg void OnBnClickedAllow();
    afx_msg void OnBnClickedSendFile();
    afx_msg void OnBnClickedClose();
    afx_msg void OnClose();
    afx_msg LRESULT OnRemoteNotify(WPARAM wParam, LPARAM lParam);

    DECLARE_MESSAGE_MAP()

private:
    void UpdateButtons();

    CRemoteHost           m_host;
    CRemoteSupportDlg**   m_ppOwnerSlot;
};
