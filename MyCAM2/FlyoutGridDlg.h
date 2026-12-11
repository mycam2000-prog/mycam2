#pragma once


// CFlyoutGridDlg 대화 상자입니다.

class CFlyoutGridDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CFlyoutGridDlg)

public:
	CFlyoutGridDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CFlyoutGridDlg();
  void SetButtons(UINT* pIds, int nCount, 
                    CImageList* pImgList, int nColCount = 5);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_FLYOUTGRIDDLG };
private:
    UINT     m_ids[14];
    int      m_nCount;
    int      m_nCols;       // 열 수 (5 고정 추천)
    CImageList* m_pImgList;
    int      m_nHover;      // 마우스 오버 인덱스

    int  HitTest(CPoint pt);
    void DrawButton(CDC* dc, int idx, CRect rc, bool bHover);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
  virtual BOOL OnInitDialog();
  afx_msg void OnPaint();
  afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
  afx_msg void OnMouseMove(UINT nFlags, CPoint point);
  afx_msg void OnKillFocus(CWnd* pNewWnd);
	DECLARE_MESSAGE_MAP()
};
