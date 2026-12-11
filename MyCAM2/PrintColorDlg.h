// PrintColorDlg.h : 인쇄 색상 지정 다이얼로그
//
// 색 선택은 CPickerDefaultColour (AutoCAD 256색 드롭다운 피커) 를 사용한다.
//
#pragma once

#include "../mydraw/PrintColor.h"
#include "DefaultColourPicker.h"

class CPrintColorDlg : public CDialog
{
	DECLARE_DYNAMIC(CPrintColorDlg)

public:
	CPrintColorDlg(CWnd* pParent = NULL);
	virtual ~CPrintColorDlg();

	enum { IDD = IDD_PRINT_COLOR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();        // 취소 / ESC / 창 닫기 -> 원상 복구

	// CGenericPicker 는 NotifyParent() 로 WM_COMMAND 알림을 보낸다.
	// 알림 코드가 헤더에 공개되어 있지 않으므로 OnCommand 에서 일괄 처리한다.
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	// 오너 드로우 리스트박스는 부모가 WM_DRAWITEM / WM_MEASUREITEM 을 받는다
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDIS);
	afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMIS);

	afx_msg void OnLbnSelchangeList();
	afx_msg void OnLbnDblclkList();
	afx_msg void OnBnClickedAuto();
	afx_msg void OnBnClickedDefault();
	afx_msg void OnBnClickedMono();
	afx_msg void OnEnChangeLuma();

	DECLARE_MESSAGE_MAP()

private:
	void FillList();
	void UpdateEnableState();
	void SyncPickerToSelection();       // 리스트 선택 -> 두 피커 위치
	void ApplyScreenPicker();           // 화면색 피커 선택 -> 테이블 반영
	void ApplyPrintPicker();            // 인쇄색 피커 선택 -> 테이블 반영
	void DrawSwatch(CDC* pDC, CRect rc, COLORREF cr);
	int  GetSelectedIndex();            // 리스트에서 고른 색 항목 번호

	CListBox             m_wndList;
	CPickerDefaultColour m_wndScreenPicker;   // 화면 색 지정 (드롭다운 팔레트)
	CPickerDefaultColour m_wndPicker;         // 인쇄 색 지정 (드롭다운 팔레트)

	BOOL m_bMono;
	int  m_nLuma;
	BOOL m_bInPickerSync;               // SetColour 로 인한 알림 재진입 방지

	// 다이얼로그를 열 때의 상태. 취소하면 이 값으로 되돌린다.
	PRINT_COLOR_SAVE m_backup;
};

// COLORREF -> AutoCAD 색 인덱스 (없으면 -1)
int ColorRefToDefaultIndex(COLORREF cr);
