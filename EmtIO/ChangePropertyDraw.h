#pragma once


// CChangePropertyDraw 대화 상자입니다.

class CChangePropertyDraw : public CDialogEx
{
	DECLARE_DYNAMIC(CChangePropertyDraw)

public:
	CChangePropertyDraw(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CChangePropertyDraw();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_CHANGE_DRAW_PROPERTY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
};
