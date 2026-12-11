#pragma once
#include "../GridCtrl_src/GridCtrl.h"
class CLayerGridCtrl :	public CGridCtrl
{
public:
	CLayerGridCtrl(void);
	~CLayerGridCtrl(void);

	int m_nClickRow;

	DECLARE_MESSAGE_MAP()
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};

