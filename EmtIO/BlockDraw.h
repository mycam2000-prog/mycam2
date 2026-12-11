#pragma once
#include "afxwin.h"
class CDrawLinkProperty;
class CBlockDraw :	public CStatic
{
public:
	CBlockDraw(void);
	~CBlockDraw(void);

	CDrawLinkProperty * m_pBlock;

	void SetBlock(CDrawLinkProperty * pBlock);
	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
};

