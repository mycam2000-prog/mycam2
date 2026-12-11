#pragma once
class EMTIO_EXPORT CClInsertPunchLead : public CToolModify
{
public:
	CClInsertPunchLead(void);
	CClInsertPunchLead(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CClInsertPunchLead(void);

protected:
	CDPoint m_pt1,m_pt2,m_ptInt1,m_ptInt2;
	CCl_Ele * m_pEle1st,* m_pEle2nd;
	CCl_Ele * m_pArr2nd[NO_SEL_MAX];
	BOOL m_bApply,m_b2ndCnd,m_nRetract,m_bFirst,m_bClickMouse;
	double m_dOfflng,m_dJoinLng,m_dPauselng;
	int m_n1st_1,m_n1st_2,m_n2nd_1,m_n2nd_2,m_nSqcNo,m_nNoLink;
	double m_dlng_remain,m_dlng_remainNor,m_dlng_normal,m_radHole,m_dlng_bridge;
	BOOL m_bLeave,m_bSameApp,m_bStartPoint;
	CString m_sApp2nd,m_slngApp2nd,m_slngApp3rd;
	CString m_sApp3rd;
	CString m_sUserSqr;
protected:
	void InitSetCreateMessage();
	void Done(CCl_Group * pGroup);
	void Done_4Axis(CCl_Group * pGroup);
	CCl_Ele * MakeNewBridge(CCl_Group * pGroup,CDPoint pt1,CDPoint pt2,CCl_Ele * p1st,CCl_Ele * p2nd,double lngoff,double lngjoin);
	CCl_Ele * MakeNewBridge_4Axis(CCl_Group * pGroup,CDPoint pt1,CDPoint pt2,CCl_Ele * p1st,CCl_Ele * p2nd,double lngoff,double lngjoin);
	bool Escape(int mode=RT_ESC);
	void SetCutSequence(CCl_Group * pGroup);
	void AddPauseEle(CCl_Group * pGroup,CCl_Ele * pPause,int no,double lngPause,BOOL bStart);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	BOOL CalculateEndPoint_Bridge(CCl_Group * pGroup,double lngbrg/*,double tol*/);
	BOOL LoadDlg(CClLinkList * pList);
	BOOL Do(double lngBrg);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);

};

