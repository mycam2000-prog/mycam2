#pragma once
#include "createselect.h"
class EMTIO_EXPORT CChangeProperty_Entity :	public CCreateSelect
{
public:
	CChangeProperty_Entity(void);
	CChangeProperty_Entity(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	virtual ~CChangeProperty_Entity(void);

protected:
	void Initial();
//	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void ChangeProperty();
	void Do();

	BOOL m_bDone,m_bColor,m_bChain;
	int m_nColor;
public:
	void LoadDlg();
};

