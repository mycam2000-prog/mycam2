#pragma once
#include "afx.h"
#include "ClLinkList.h"
#include "Cl_Group.h"
#include "Cl_Ele.h"

#define NO_MAX_OFFSET 1000
class CClLinkList;
class CCl_Ele;
class DRAW_EXPORT CClArray :	public CObject
{
public:
	CClArray(void);
	virtual ~CClArray(void);

private:
  CClLinkList * m_pHeadLinkList;
	double * m_offset_arr;

public:
	BOOL Add(CClLinkList * pLink);
	CClLinkList * GetAt(int no);
	UINT GetSize();
	//void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	CClLinkList * GetAt(UINT cnt);
	void RemoveAll();
	BOOL RemoveAt(unsigned int cnt);
	BOOL RemoveAt(CClLinkList * pCl);
	CClLinkList * FindItem(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp);
	void Serialize(CArchive& ar);
	DECLARE_SERIAL(CClArray)

};

