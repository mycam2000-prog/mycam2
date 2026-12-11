#include "StdAfx.h"

#include "DrawLinkArray.h"
#include "Cl_Group.h"
#include "Cl_Ele.h"
#include "ClLinkList.h"
#include "circle.h"
#include "mymtext.h"

#include "globalset_draw.h"
#include "../emtio/global.h"

IMPLEMENT_SERIAL(CClLinkList,CObject,1)
CClLinkList::CClLinkList(void)
{
	m_bIsDraw = TRUE;
	m_pHeadCl = NULL;
	m_pPre = NULL;
	m_pNext = NULL;
	m_pArrRapidPoint = new CPtrArray();
	m_ptOrigin.x = 0;
	m_ptOrigin.y = 0;
	m_ptLinkStart.x = 0;
	m_ptLinkStart.y = 0;
	m_ngenList	= 0;
	m_Rect.top = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;
	m_Rect.left = DBL_MAX;
	m_Rect.right = -DBL_MAX;
	m_dGuideAbove=m_dGuideBelow=m_dMatrial=m_dTol=m_TaperHt=0;
	m_dWireDia=m_dClerance=m_dProductThick=0;
	m_pSimulate = m_pTail = NULL;
	m_pOriginText = NULL;
	memset(m_offValue,0,sizeof(double)*MAXARRAYHEAD_SUB*MAXARRAYHEAD);
	//	m_pPre = NULL;
}


CClLinkList::~CClLinkList(void)
{
/*	if(m_pHeadCl)
		delete m_pHeadCl;
	if(m_pNext)
		delete m_pNext;
*/
	if(m_ngenList != 0)
	{
	  glDeleteLists(m_ngenList,1);
		m_ngenList = 0;
	}


	CCl_Group * pCl;
	while(m_pHeadCl)
	{
		pCl = m_pHeadCl;
		m_pHeadCl = m_pHeadCl->m_pNext;
		pCl->m_pNext = pCl->m_pReverse = NULL;
		delete pCl;
	}
	RemoveRapidAll();
	delete m_pArrRapidPoint;
	if(m_pOriginText)
	{
		delete m_pOriginText;
		m_pOriginText = NULL;
	}


//	if(m_pNext)
//		delete m_pNext;
	delete m_pSimulate;
	m_pHeadCl = NULL;
}

void CClLinkList::RemoveRapidAll()
{
	int n = m_pArrRapidPoint->GetSize();
	for (int i=0; i<n; i++)
	{
		delete (CCl_Ele *)m_pArrRapidPoint->GetAt(i);
	}
	m_pArrRapidPoint->RemoveAll();
}

BOOL CClLinkList::RemoveAt(unsigned int cnt)
{
	CCl_Group * pG = GetAt(cnt);
	return RemoveAt(pG);
}

void CClLinkList::SetCheckTail()
{
	CCl_Group * pPre;
	pPre = m_pHeadCl;
	if(pPre->m_pNext == NULL)
	{
		m_pTailCl = m_pHeadCl;
	}
	else
	{
		while(pPre->m_pNext)
		{
			pPre = pPre->m_pNext;
		}
		m_pTailCl = pPre;
	}
}

BOOL CClLinkList::ExtractAt(CCl_Group * pCl)
{
	ASSERT(pCl);
	BOOL rt  = FALSE;
	CCl_Group * pPre;

	pPre = m_pHeadCl;
	while(pPre)
	{
		if(pPre == pCl)
		{
			rt = TRUE;
			break;
		}
		pPre = pPre->m_pNext;
	}
	if(rt == FALSE) return FALSE;

	pPre = pCl->m_pReverse;
	if(pPre == NULL)
	{
		m_pHeadCl = m_pHeadCl->m_pNext;
		if(m_pHeadCl)
			m_pHeadCl->m_pReverse = NULL;
		else
			m_pTailCl = NULL;
	}
	else
	{
		pPre->m_pNext = pCl->m_pNext ;
		if(pCl->m_pNext)
			pCl->m_pNext->m_pReverse = pPre;
		else
			m_pTailCl = pPre;
	}
	
	pCl->m_pNext = NULL;
	pCl->m_pReverse = NULL;
	return rt;
}

void CClLinkList::ReCallNumber(CCl_Group * pCl)
{
	CCl_Group * pGrp;
	pGrp = pCl;
	while(pGrp)
	{
		glDeleteLists(pGrp->m_ngenNo,1);
		pGrp->m_ngenNo = 0;
		pGrp=pGrp->m_pNext;
	}
}

BOOL CClLinkList::RemoveAt(CCl_Group * pCl)
{
	BOOL rt;
	rt = ExtractAt(pCl);
	if(rt == TRUE)
	{
		delete pCl;
		pCl = NULL;
	}
	return rt;
}

BOOL CClLinkList::InsertBefore(CCl_Group * pSrc,CCl_Group * pTgt)
{
	ASSERT(pSrc);
	ASSERT(pTgt);
	BOOL rt = TRUE;
	if(pSrc->m_pReverse == NULL)
	{
		CCl_Group * pTemp;
		pTemp = pSrc;
		m_pHeadCl = pTgt;
		m_pHeadCl->m_pNext = pTemp;
		pTemp->m_pReverse = m_pHeadCl;
		return TRUE;
	}
	else
	{
		CCl_Group * pPre;
		pPre = pSrc->m_pReverse;
		pTgt->m_pReverse = pPre;
		pTgt->m_pNext = pSrc;
		pSrc->m_pReverse = pTgt;
		pPre->m_pNext = pTgt;
		return TRUE;
	}
	return rt;
}

BOOL CClLinkList::InsertAfter(CCl_Group * pSrc,CCl_Group * pTgt)
{
	ASSERT(pSrc);
	ASSERT(pTgt);
	BOOL rt = TRUE;
	CCl_Group * pNext;
	pNext = pSrc->m_pNext;

	pTgt->m_pReverse = pSrc;
	pTgt->m_pNext = pNext;
	pSrc->m_pNext = pTgt;

	if(pTgt->m_pNext == NULL)
	{
		m_pTailCl = pTgt;
	}
	return rt;
}

BOOL CClLinkList::PushGroup_Arrange(CClLinkList * pLink)
{
	pLink->m_pHeadCl = m_pHeadCl;
	pLink->m_pTailCl = m_pTailCl;
	m_pHeadCl = m_pTailCl = NULL;
	return TRUE;
}

BOOL CClLinkList::PopGroup_Arrange(CClLinkList * pLink)
{
	ASSERT(pLink);
	m_pHeadCl = pLink->m_pHeadCl;
	m_pTailCl = pLink->m_pTailCl;
	pLink->m_pHeadCl = pLink->m_pTailCl = NULL;
	return TRUE;
}

BOOL CClLinkList::Add(CCl_Group * pGrp,int mode)
{
	ASSERT(pGrp);
	if(m_pHeadCl == NULL)
	{
		m_pHeadCl = pGrp;
		m_pHeadCl->m_pReverse = NULL;
//		SetLinkHomeStartPoint(pGrp->GetHomeStartPoint());
		m_pTailCl = pGrp;
	}
	else
	{
		switch(mode)
		{
			case AUTOCUT_LARGE:
			{
				double lng,lngNext;
				lng = pGrp->GetLength();
				CCl_Group * pEleTmp;
				pEleTmp = m_pHeadCl;
				while(pEleTmp != NULL) 
				{
					lngNext = pEleTmp->GetLength();
					if(lng > (lngNext+0.1))
					{
						if(InsertBefore(pEleTmp,pGrp) == TRUE)
							return TRUE;
					}
					pEleTmp = pEleTmp->m_pNext;   
				}
				m_pTailCl->m_pNext = pGrp;
				pGrp->m_pReverse = m_pTailCl;
				m_pTailCl = pGrp;
			}break;
			case AUTOCUT_SHORT:
			{
				double lng,lngNext;
				lng = pGrp->GetLength();
				CCl_Group * pEleTmp;
				pEleTmp = m_pHeadCl;
				while(pEleTmp != NULL) 
				{
					lngNext = pEleTmp->GetLength();
					if(lng < (lngNext-0.1))
					{
						if(InsertBefore(pEleTmp,pGrp) == TRUE)
							return TRUE;
					}
					pEleTmp = pEleTmp->m_pNext;   
				}
				m_pTailCl->m_pNext = pGrp;
				pGrp->m_pReverse = m_pTailCl;
				m_pTailCl = pGrp;
			}break;
			default:
			{
				m_pTailCl->m_pNext = pGrp;
				pGrp->m_pReverse = m_pTailCl;
				m_pTailCl = pGrp;
			}break;
		}
	}
	return TRUE;
}

///////////////////////////
// 피어싱 or 블랭킹 결정
void CClLinkList::ChangeProperty()
{
	CCl_Group * pGrpBlk;
	pGrpBlk = CheckBlanking();
	if(pGrpBlk)
	{
		pGrpBlk->SetBlanking();
		CheckBlank_Include_Grp(pGrpBlk);
//		pGrpBlk->IsRectInStartPoint();
	}
}
BOOL CClLinkList::ChangeSequence()
{
	CCl_Group * pEleTmp;
	if(GetSize() < 2) return FALSE;
	else if(GetSize() == 2)
	{
		pEleTmp = m_pHeadCl;
		if(pEleTmp->GetCondition()->GetWaterPiercing() == SHEARING_BLANKING)
		{
			m_pHeadCl = m_pHeadCl->m_pNext;
			m_pHeadCl->m_pNext = pEleTmp;
			m_pHeadCl->m_pReverse = NULL;
			pEleTmp->m_pReverse = m_pHeadCl;
			pEleTmp->m_pNext = NULL;
			m_pTailCl = pEleTmp;
		}
		return TRUE;
	}
	pEleTmp = m_pHeadCl;
	while(pEleTmp->m_pNext)
	{
		if(pEleTmp->GetCondition()->GetWaterPiercing() == SHEARING_BLANKING)
		{
			CCl_Group * pPre,* pNext;
			if(pEleTmp == m_pHeadCl)
			{
				m_pHeadCl = m_pHeadCl->m_pNext;
				m_pHeadCl->m_pReverse = NULL;
			}
			else
			{
				pPre = pEleTmp->m_pReverse;
				pNext = pEleTmp->m_pNext;
				pPre->m_pNext = pNext;
				pNext->m_pReverse = pPre;

				pEleTmp->m_pReverse = NULL;
				pEleTmp->m_pNext = NULL;
			}
			pEleTmp->m_pNext = NULL;
			m_pTailCl->m_pNext = pEleTmp;
			pEleTmp->m_pReverse = m_pTailCl;
			m_pTailCl = pEleTmp;
			return TRUE;
		}
		pEleTmp = pEleTmp->m_pNext;
	}
	return TRUE;
}


void CClLinkList::GetLargeAndBlanking(double doff)
{
	CCl_Group * pEleTmp,* pLarge;
	pEleTmp = m_pHeadCl;
	CDPoint ptCen;
	double tarea,area;
	tarea = -0.1;
	pLarge = NULL;
	double lng = doff;
	while(pEleTmp)
	{
		lng = doff;
		if(pEleTmp->GetCondition()->GetWaterPiercing() == SHEARING_BLANKING)
		{
			if(pEleTmp->GetProductOffsetPoly() == NULL)
			{
				pEleTmp->m_pOffsetPoly = new CPolyLine();
				pEleTmp->OffsetCut(pEleTmp->m_pOffsetPoly,FALSE,1,lng,lng,0,0);
			}
			else
			{
				if(pEleTmp->GetOffset_Margin() != lng)
				{
					pEleTmp->m_pOffsetPoly->RemoveAll();
					pEleTmp->OffsetCut(pEleTmp->m_pOffsetPoly,FALSE,1,lng,lng,0,0);
				}
			}
		}
		pEleTmp = pEleTmp->m_pNext;
	}
}

CCl_Group * CClLinkList::CheckBlanking()
{
	double maxarea,area;
	maxarea = 0;
	CDPoint ptCen;
	CCl_Group * pEleTmp,* pGrpBlk;
	pGrpBlk = NULL;
	pEleTmp = m_pHeadCl;
	while(pEleTmp)
	{
		switch(pEleTmp->GetCondition()->GetWaterPiercing())
		{
			case SHEARING_PIERCING:
			{
				area = pEleTmp->GetArea(ptCen);
				if(area > maxarea)
				{
					maxarea = area;
					pGrpBlk = pEleTmp;
				}
			}break;
		}
		pEleTmp = pEleTmp->m_pNext;
	}
	return pGrpBlk;
}

BOOL CClLinkList::CheckBlank_Include_Grp(CCl_Group * pGrpTar)
{
	BOOL rt = FALSE;
	CCl_Group * pEleTmp;
	pEleTmp = m_pHeadCl;
	while(pEleTmp)
	{
		if(pEleTmp != pGrpTar)
		{
			switch(pEleTmp->GetCondition()->GetWaterPiercing())
			{
				case SHEARING_MARKING:
				case SHEARING_PIERCING:
				{
					rt = pGrpTar->IsRectInStartPoint(pEleTmp);
				}break;
			}
		}
		pEleTmp = pEleTmp->m_pNext;
	}
	return rt;
}

BOOL CClLinkList::AddList(CPtrList * pList)
{
	CCl_Group * pEleTmp;
	POSITION pos;
	pos = pList->GetHeadPosition();
	while (pos != NULL)
	{
		pEleTmp = (CCl_Group*)pList->GetNext(pos);
		Add(pEleTmp);
	}
	if(GetSize() > 0)
		SetRect();
	return TRUE;
}

BOOL CClLinkList::AddLinkList(CClLinkList * pList)
{
	CCl_Group * pHead,* pTail;
	pHead = pList->GetHead();
	if(pHead == NULL) return FALSE;
	pTail = pList->GetTail();
	pList->m_pHeadCl = NULL;
	pList->m_pTailCl = NULL;

	if(m_pHeadCl == NULL)
	{
		m_pHeadCl = pHead;
		m_pHeadCl->m_pReverse = NULL;
//		SetLinkHomeStartPoint(pGrp->GetHomeStartPoint());
		m_pTailCl = pTail;
	}
	else
	{
		m_pTailCl->m_pNext = pHead;
		pHead->m_pReverse = m_pTailCl;
		m_pTailCl = pTail;
	}
	return TRUE;
}


BOOL CClLinkList::AddHead(CCl_Group * pGrp)
{
	if(m_pHeadCl == NULL)
	{
		m_pHeadCl = pGrp;
		m_pHeadCl->m_pReverse = NULL;
		m_pTailCl = pGrp;
//		SetLinkHomeStartPoint(pGrp->GetHomeStartPoint());
	}
	else
	{
		pGrp->m_pNext = m_pHeadCl;
		m_pHeadCl->m_pReverse = pGrp;
		m_pHeadCl = pGrp;
	}
	return TRUE;
}
BOOL CClLinkList::Add(CDrawLinkProperty * pGroup)
{
	CCl_Group * pGrp;
	pGrp = new CCl_Group(pGroup,NULL);
	return Add(pGrp);
}


void CClLinkList::AddRapid(int no,CCl_Ele * pEle)
{
	int size = m_pArrRapidPoint->GetSize();
	if(size == 0)
	{
		m_pArrRapidPoint->InsertAt(no,pEle);
	}
	else
	{
		if(no < size)
		{
			CCl_Ele * pPre;
			pPre = (CCl_Ele*)m_pArrRapidPoint->GetAt(no);
			pPre->SetXYPoint(pEle->GetXYPoint(),FALSE);
		}
		m_pArrRapidPoint->InsertAt(no,pEle);
	}
	m_Rect.left = __min(m_Rect.left, pEle->GetElement()->GetRect()->left);
	m_Rect.bottom = __min(m_Rect.bottom, pEle->GetElement()->GetRect()->bottom);
	m_Rect.right = __max(m_Rect.right, pEle->GetElement()->GetRect()->right);
	m_Rect.top = __max(m_Rect.top, pEle->GetElement()->GetRect()->top);
}

void CClLinkList::RemoveAll()
{
	if(m_pHeadCl)
		delete m_pHeadCl;

	m_pHeadCl = NULL;
}

double CClLinkList::GetLinkLength1st(int mode)
{
	CCl_Group * p = GetAt(0);
	double lng = 0;
	double lg;
	while(p)
	{
		if(mode == LNG_CL)
			lg = p->GetLengthIndi(1,0);
		else if(mode == LNG_DRAW)
			lg = p->GetLength();
		lng += lg;
		p = p->m_pNext;
	}
	return lng;
}
double CClLinkList::GetLinkLengthOfCut(int mode)
{
	CCl_Group * p = m_pHeadCl;
	double lng = 0;
	double lg;
	while (p != NULL)
	{
//		if(mode == -1)
			lg = p->GetTotalLength(mode,0);
//		else
//			lg = p->GetTotalLengthAt(1,mode);
		lng += lg;
		p = p->m_pNext;
	}
	return lng;
}


/*
void CClLinkList::RemoveAllSelected(bool bDel)
{
	CCl_Group * p = m_pHeadCl;
	if(p == NULL)
		return;
	while(p->m_pNext->m_pNext)
	{
		if(p->m_pNext->GetSelected())
		{
			CCl_Group * pDel;
			pDel = p->m_pNext;
			p->m_pNext = p->m_pNext->m_pNext;
			p->m_pNext->m_pReverse = p;
			pDel->m_pNext = NULL;
			pDel->m_pReverse = NULL;
			if(bDel)
				delete pDel;
		}
		else
			p = p->m_pNext;
	}
}
*/

CCl_Ele * CClLinkList::GetAtRapid(int cnt)
{
	return (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt);
}

BOOL CClLinkList::RemoveAtRapid(unsigned int cnt,CDPoint ptPick)
{
	BOOL rt = TRUE;
	int n = m_pArrRapidPoint->GetSize();
	if(n == 0)
		return FALSE;
	CCl_Ele * pEle,*pPre;
	if(cnt == 0)
	{
		pEle = GetAtRapid(cnt);
		if((n - cnt) > 1)
		{
			CCl_Ele * pNext;
			pNext = (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt+1);
			pNext->SetXYPoint(pEle->GetXYPoint(FALSE),FALSE);
		}
		delete pEle;
		m_pArrRapidPoint->RemoveAt(cnt);
	}
	else if(cnt == n)
	{
		pPre = GetAtRapid(cnt-1);
		delete pPre;
		m_pArrRapidPoint->RemoveAt(cnt-1);
	}
	else
	{
		pPre = GetAtRapid(cnt-1);
		pEle = GetAtRapid(cnt);
		if((n - cnt) > 1)
		{
			CCl_Ele * pNext;
			pNext = GetAtRapid(cnt+1);
			pNext->SetXYPoint(pPre->GetXYPoint(),FALSE);
		}
		delete pEle;
		m_pArrRapidPoint->RemoveAt(cnt);
	}
//	SetRectRapid();
	return rt;
}

void CClLinkList::MoveLinkHomeStartPoint(CDPoint pt)
{
	int size = m_pArrRapidPoint->GetSize();
	m_ptLinkStart = pt;
	if(size > 0)
	{
		CCl_Ele * pEle;
		pEle = (CCl_Ele*)m_pArrRapidPoint->GetAt(0);
		pEle->SetXYPoint(pt,FALSE);
	}
}

CCl_Group * CClLinkList::FindRapidPoint(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,int & no)
{
	int i;
	double lng;
	CLine line;
	no = -1;
	int size = m_pArrRapidPoint->GetSize();
	CDPoint pt,ptOld;
	CCl_Group * pCl=NULL;
	ptOld = GetLinkHomeStartPoint();
	for(i=0;i< size; i++)
	{
		CCl_Ele * pEle;
		pEle = (CCl_Ele*)m_pArrRapidPoint->GetAt(i);
		lng = pEle->GetElement()->FindItem(SnapM,pView,FIND_RADIUS,point,ptPick,MAX_TOL,NULL);
		if(lng == 1)
		{
			no = i;
			return NULL;
		}
		ptOld = pEle->GetXYPoint();
	}
	pCl = GetAt(0);
	if(pCl)
	{
		pt = pCl->GetStartPoint_Indi(0);
		line.SetPoint(ptOld);
		line.SetPoint(pt,FALSE);
		lng = line.FindItem(SnapM,pView,FIND_RADIUS,point,ptPick,MAX_TOL,NULL);
		if(lng == 1)
		{
			no = i;
			return NULL;
		}
	}

	CCl_Ele *pEleArr[50];
	memset(pEleArr,NULL,4*50);
	while(pCl)
	{
		no = pCl->FindRapidPoint(SnapM,ItemM,pView,point,GetLinkHomeStartPoint(),pEleArr);
		if(no >= 0)
			return pCl;
		pCl = pCl->m_pNext;
	}
	return pCl;
}

bool CClLinkList::IsPostProcessFinished()
{
	bool rt=true;
	CCl_Group * p = m_pHeadCl;
	while(p)
	{
		if(p->IsDone() == false)
		{
			rt = false;
			break;
		}
		p = p->m_pNext;
	}
	return rt;
}

int CClLinkList::FindGroupRect(UINT pitemmask,VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr)
{
	CCl_Group * p = m_pHeadCl;
	bool bflag = false;
	if((nFlags & MK_SHIFT) > 0)
			bflag = true;
	int i,no;
	no=i=0;
	while(p)
	{
		if(p->IsSelected() == bflag)
		{
			if(p->FindRect(ptMin,ptMax,nFlags) == TRUE)
			{
				p->SetSelected(true);
				pArr->AddTail(p);
				no++;
			}
		}
		p = p->m_pNext;
	}
	return no;	
}

CCl_Group * CClLinkList::FindGroup(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick)
{
	CCl_Ele * pEle;
	CCl_Group * p = m_pHeadCl;
	int i,no;
	no=i=0;
	while(p)
	{
		pEle = p->FindCLElement(SnapM,pView,FIND_RADIUS,point,ptPick,MAX_TOL);
		{
			return p;
		}
		p = p->m_pNext;
		i++;
	}
	return NULL;	
}

CCl_Ele * CClLinkList::FindSimulator(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick)
{
	double mintol = 1e5;
	double tol;
	CCl_Ele * pEle,* pSel;
	CDPoint ptOld;
	pEle = m_pSimulate;
	while(pEle)
	{
		tol = pEle->FindItem(SnapM,pView,FIND_RADIUS,point,ptOld,MAX_TOL,NULL);
		{
			if(tol == 1)
			{
				pSel = pEle;
				ptPick = ptOld;
				mintol = 1;
				break;
			}
			else if((tol > 1) && (tol < mintol))
			{
				pSel = pEle;
				mintol = tol;
				ptPick = ptOld;
			}
		}
	  pEle = pEle->m_pNext;
	}
	return pEle;
}


 unsigned int CClLinkList::GetAtNo(CCl_Group * pSel)
{
	unsigned int cnt=0;
	CCl_Group * pCl;
	pCl = m_pHeadCl;
	while(pCl)
	{
		if(pCl == pSel)
		{
			return cnt;
		}
		pCl = pCl->m_pNext;
		cnt++;
	}
	return -1;
}

void CClLinkList::SetHeaderStr(int i, CString str)
{
	if(str.GetLength() == 0)
		m_strHead[i].Empty();
	else
	  m_strHead[i] = str;
}


int CClLinkList::GetHeadOffsetAddress(int no) 
{
	int add = (int)m_offValue[no][0];
	return add;
}
double CClLinkList::GetHeadOffsetValue(int no)
{
	return m_offValue[no][1];
}
int CClLinkList::GetHeadEleValue(int no) 
{
	return (int)m_offValue[no][2];
}
double CClLinkList::GetHeadFeedValue(int no) 
{
	return m_offValue[no][3];
}
double CClLinkList::GetHeadAngleTaper(int no)
{
	return m_offValue[no][4];
}


void CClLinkList::SearchCondition(CPtrList & list)
{
	int rt=0;

	CCl_Group * pGroup;
	pGroup = GetAt(0);
	CString  pSzorg,pName;
	bool bsame;
	memset(m_offValue,0,sizeof(double)*MAXARRAYHEAD_SUB*MAXARRAYHEAD);
	while(pGroup != NULL)
	{
//		pSzorg = pGroup->GetCondition()->GetFineName();
		bsame = false;
		POSITION pos = list.GetHeadPosition();
		while (pos != NULL)
		{
			CWireData* pData = (CWireData*)list.GetNext(pos);
//			pName = pData->GetFineName();
//			if(pName.CompareNoCase(pSzorg) == 0)
			if(pGroup->GetCondition()->Compare(pData) == true)
			{
				bsame = true;
				break;
			}
//				list.AddTail(pSzorg);
		}
		if(bsame == false)
		{
			list.AddTail(pGroup->GetCondition());
			int size = pGroup->GetCondition()->GetCutNoGrid();
			for(int i =0; i < size; i++)
			{
				pGroup->GetCondition()->SetApproachCondition(i); // 조건 설정

				m_offValue[rt][0] = pGroup->GetCondition()->GetOffsetAddress(i);
				m_offValue[rt][1] = pGroup->GetCondition()->GetOffClearance(i);
				m_offValue[rt][2] = pGroup->GetCondition()->GetElectronic(i);
				m_offValue[rt][3] = pGroup->GetCondition()->GetFeedrate(i);
				m_offValue[rt][4] = pGroup->GetCondition()->GetTaperAngle(i,TRUE);
				rt++;
			}
		}
		pGroup = pGroup->m_pNext;
	}
}

void CClLinkList::PreDefineDiaCom(int nmach,CPtrList & list)
{
	BOOL badd;
	CDPoint * pt, *ptAdd;
	CCl_Group * pGroup;
	pGroup = GetAt(0);
	POSITION pospre;
	int size;
	double noAdd,cle;
	while(pGroup != NULL)
	{
		size = pGroup->GetCondition()->GetCutNoGrid();
		for(int i=0; i < size; i++)
		{
			noAdd = pGroup->GetCondition()->GetOffsetAddressMach(i,nmach,TRUE);
			cle = pGroup->GetCondition()->GetOffClearanceMach(i,nmach);
			POSITION pos = list.GetHeadPosition();
			if(pos == NULL)
			{
				pt = new CDPoint(noAdd,cle);
				list.AddHead(pt);
			}
			else
			{
				badd = FALSE;
				while (pos != NULL)
				{
					pospre = pos;
					pt = (CDPoint*)list.GetNext(pos);
					if((int)noAdd == (int)pt->x)
					{
						if(cle != pt->y)
						{
							ptAdd = new CDPoint(noAdd,cle);
							list.InsertAfter(pospre,ptAdd);
							badd = TRUE;
							break;
						}
						else
						{
							badd = TRUE;
							break;
						}
					}
					else if((int)noAdd < (int)pt->x)
					{
						ptAdd = new CDPoint(noAdd,cle);
						list.InsertBefore(pospre,ptAdd);
						badd = TRUE;
						break;
					}
				}
				if(badd == FALSE)
				{
					ptAdd = new CDPoint(noAdd,cle);
					list.AddTail(ptAdd);
				}
			}
		}
		pGroup = pGroup->m_pNext;
	}
}

int CClLinkList::SetUsedCompensation(int nID,BOOL bApply)
{  
	int rt=0;
	CCl_Group * pGroup = GetAt(0);
	int i,j;
	memset(m_offValue,0,sizeof(double)*MAXARRAYHEAD_SUB*MAXARRAYHEAD);
	while(pGroup != NULL)
	{
//		if(bApply)
//			pGroup->GetCondition()->SetPostprocessDefineID(nID);
		j = pGroup->GetCondition()->GetCutNoGrid();
		if(rt == 0)
		{
			for(i=0; i < j; i++)
			{
				m_offValue[i][0] = pGroup->GetCondition()->GetOffsetAddressMach(i,nID,bApply);
				m_offValue[i][1] = pGroup->GetCondition()->GetOffClearanceMach(i,nID);
				m_offValue[i][2] = pGroup->GetCondition()->GetElectronic(i);
				m_offValue[i][3] = pGroup->GetCondition()->GetFeedrate(i);
				m_offValue[i][4] = pGroup->GetCondition()->GetTaperAngle(i,TRUE);
			}
			rt = i;
		}
		else
		{
			for(i=0; i < j; i++)
			{
				bool bb = false;
				for(int n=0; n < rt; n++)
				{
					if((m_offValue[n][0] == pGroup->GetCondition()->GetOffsetAddress(i)) &&
							(m_offValue[n][1] == pGroup->GetCondition()->GetOffClearance(i)) &&
							(m_offValue[n][2] == pGroup->GetCondition()->GetElectronic(i)) &&
							(m_offValue[n][3] == pGroup->GetCondition()->GetFeedrate(i)))
					{
						bb = true;
						break;
					}
				}
				if(bb == false)
				{
					m_offValue[rt][0] = pGroup->GetCondition()->GetOffsetAddress(i);
					m_offValue[rt][1] = pGroup->GetCondition()->GetOffClearance(i);
					m_offValue[rt][2] = pGroup->GetCondition()->GetElectronic(i);
					m_offValue[rt][3] = pGroup->GetCondition()->GetFeedrate(i);
					rt++;
				}
			}
		}
		pGroup = pGroup->m_pNext;
	}
	return rt;
}

void CClLinkList::SetPostBusy()
{
	CCl_Group * p = m_pHeadCl;
	while(p)
	{
		p->SetPostCount(0);
		p = p->m_pNext;
	}
	return;
}


void CClLinkList::SetHeadStringEmpty()
{
	for(int i = 0; i < MAXSTRHEAD; i++)
		m_strHead[i].Empty();
}

CCl_Group * CClLinkList::GetAt(unsigned int cnt)
{
	unsigned int i = 0;
	CCl_Group * pEle = m_pHeadCl;
	BOOL Flag = FALSE;
	while(pEle)
	{
		if(i++ == cnt)
		{
			Flag = TRUE;
			break;
		}
		pEle = pEle->m_pNext;
	}
	
	if(Flag == FALSE) pEle = NULL;
	
	return pEle;
}

int CClLinkList::GetWaterAmount()
{
	int cnt = (int)m_TaperHt & 0x0000ffff;
	return (int)cnt;
}
void CClLinkList::SetWaterAmount(int no)
{
	int cnt = (int)m_TaperHt;
	cnt = cnt & 0xffff0000;
	cnt |= no;
	m_TaperHt = (double)cnt;
}

void CClLinkList::IncreaseWaterAmount()
{
	m_TaperHt += 1.;
}

void CClLinkList::DecreaseWaterAmount()
{
	m_TaperHt -= 1.;
}

int CClLinkList::GetWaterTotalAmount()
{
	int cnt = (int)m_TaperHt & 0xffff0000;
	cnt = cnt >> 16;
	return cnt;
}
void CClLinkList::SetWaterTotalAmount(int no)
{
	int cnt = (int)m_TaperHt;
	cnt = cnt & 0x0000ffff;
	no = no << 16;
	cnt |= no;
	m_TaperHt = (double)cnt;
}


unsigned int CClLinkList::GetSize()
{
	CCl_Group * pEle = m_pHeadCl;
	unsigned int i = 0;
	while(pEle)
	{
		i++;
		pEle = pEle->m_pNext;	
	}
  return i;
}

void CClLinkList::RedefineOldVer()
{
	CCl_Group * pGrp = m_pHeadCl;
	while(pGrp)
	{
		pGrp->RedefineOldVer();
		pGrp = pGrp->m_pNext;	
	}
}


void CClLinkList::SetInitProduct(double pd,double tp,double dia)
{
	m_dProductThick = pd;
	m_TaperHt = tp;
	m_dWireDia = dia;
}

void CClLinkList::GetInitProduct(double & pd,double & tp,double & dia)
{
	pd = m_dProductThick;
	tp = m_TaperHt;
	dia = m_dWireDia;
}

BOOL CClLinkList::IsInitProduct()
{
	BOOL rt = TRUE;
	if(m_dProductThick != 0)
	{
		rt = FALSE;
	}
	return rt;
}

void CClLinkList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << m_dGuideAbove << m_dGuideBelow << m_dMatrial << m_dTol;
		ar << m_dWireDia << m_dClerance << m_dProductThick << m_TaperHt;
		ar << m_bIsDraw << m_bSplit;
		ar << m_ptOrigin.x << m_ptOrigin.y << m_ptOrigin.z;
		ar << m_ptLinkStart.x << m_ptLinkStart.y << m_ptLinkStart.z;
		UINT size;
		size = m_pArrRapidPoint->GetSize();
		ar << size;
		for(UINT i=0; i<size; i++)
		{
			ar << (CCl_Ele *)m_pArrRapidPoint->GetAt(i);
		}

		size = GetSize();
		ar << size;
		CCl_Group * pCl = m_pHeadCl;		
		while(pCl)
		{
			pCl->Serialize(ar);
			pCl = pCl->m_pNext;
		}
	}
	else
	{	// loading code
		ar >> m_dGuideAbove >> m_dGuideBelow >> m_dMatrial >> m_dTol;
		ar >> m_dWireDia >> m_dClerance >> m_dProductThick >> m_TaperHt;
		ar >> m_bIsDraw >> m_bSplit;
		ar >> m_ptOrigin.x >> m_ptOrigin.y >> m_ptOrigin.z;
		ar >> m_ptLinkStart.x >> m_ptLinkStart.y >> m_ptLinkStart.z;
		CDPoint ptTemp = m_ptLinkStart;
		UINT size;
		ar >> size;
		CCl_Ele * tempEle;
		for(UINT i=0; i< size; i++)
		{
			ar >> tempEle;
			m_pArrRapidPoint->Add(tempEle);
		}


		ar >> size;
		CCl_Group * pCl;
		for(UINT i = 0 ; i < size ; i++)	
		{
			pCl = new CCl_Group();
			pCl->Serialize(ar);
			if(g_EMT_VERSION < 620)
				pCl->GetCondition()->SetColorCnd_Apply(TRUE);
			Add(pCl);
		}
		m_ptLinkStart = ptTemp;
		SetRect();
	}
}


void CClLinkList::DisplayOriginPoint(VIEW * pView, COLORREF rgbcolor, int no,double x, double y)
{
	glPushMatrix();
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));

	double rad = 8;
	rad /= pView->ZoomLevel;
	CDPoint ptCen,new_pt;
	ptCen = GetLinkHomeStartPoint();

	double	angInc = 0.1;

	double sa,angEnd;

	sa =  0;
	angEnd = PI + PI;
	glBegin(GL_POLYGON);		//LINE_STRIP So that it will be common for Open and Closed Curves
		while (sa <= angEnd)
		{
			new_pt = ptCen.Rotate(sa,rad);
			glVertex3d(new_pt.x, new_pt.y, new_pt.z);
			sa += angInc;
		}
		new_pt = ptCen.Rotate(angEnd,rad);
		glVertex3d(new_pt.x, new_pt.y, new_pt.z);
	glEnd();
	glPopMatrix();
	glDisable(GL_LINE_STIPPLE);

	CString str;
	str.Format(_T("(%0.3f,%0.3f)"),ptCen.x - pView->Origin_X ,ptCen.y - pView->Origin_Y);

	// Build the label geometry (FreeType outline tessellation) only once, on the
	// first render of this list; afterwards just reuse the cached CMyText.
	CMyText  text;
	text.SetHeight(10);
	text.SetRotationAngle(0);
	text.SetWidthFactor(0.8);
	text.SetOriginPoint(ptCen);
	text.SetSecondAlignmentPoint(ptCen);
	text.SetJustification(TJ_BOTTOMCENTER);
	text.SetColor(COLOR_RED);
	text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
	double scale = 1. / g_pDrawView->ZoomLevel;


	glPushMatrix();
	glTranslated(ptCen.x,ptCen.y,0);
	glScaled(scale,scale,1.0f);
	glTranslated(-ptCen.x,-ptCen.y,0);
	text.DisplaySub(pView,RGB(0,128,0),1);
	glPopMatrix();

}

void CClLinkList::SetRepleaceRapidData(CCl_Ele * pData)
{
	int size = m_pArrRapidPoint->GetSize();
	CCl_Ele * pTemp,* pAdd;
	CDPoint ptOld,ptLast;
	ptOld = GetLinkHomeStartPoint();
// 링크 시작과 그룹 연결
	if(size == 0)
	{
		if(GetSize() > 0)
		{
			ptLast = GetAt(0)->GetHomeStartPoint();
			pAdd = new CCl_Ele(ptOld,ptLast);
			pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
			m_pArrRapidPoint->Add(pAdd);
		}
	}
	else
	{
		for(int ii = 0; ii < size; ii++)
		{
			pTemp = (CCl_Ele *)m_pArrRapidPoint->GetAt(ii);
			pTemp->SetMoveCode(MOVE_LINE);
			pTemp->GetElement()->SetLineType(LINETYPE_CONTINUOS);
			pTemp->SetDiaCompensation(CODE_DIR_COM_CANCEL);
			memset(pTemp->GetProperty()->strMisc,0,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
		}
		ptOld = pTemp->GetXYPoint();
		ptLast = GetAt(0)->GetStartPoint();
		if(ptOld.Length(ptLast) > 0.01)
		{
			pAdd = new CCl_Ele(ptOld,ptLast);
			pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
			pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
			m_pArrRapidPoint->Add(pAdd);
		}
	}
	pTemp = (CCl_Ele *)m_pArrRapidPoint->GetAt(0);
	memcpy(pTemp->GetProperty()->strMisc,pData->GetProperty()->strMisc,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
	memcpy(pTemp->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
	memcpy(pTemp->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);

	// 그룹 연결
	CCl_Group * pGrp;
	pGrp = GetHead();
	while(pGrp)
	{
		pGrp->SetRepleaceRapidData(pData);
		pGrp = pGrp->m_pNext;
	}
// 그룹 마지막과 링크 연결
	pGrp = GetTail();
	size = pGrp->m_pArrRapidPoint->GetSize();
	if(size == 0)
	{
		size = pGrp->GetCondition()->GetCutNoGrid();
		pTemp = pGrp->GetAtIndi(size-1,-1);
		ptOld = pTemp->GetXYPoint();
	}
	else
	{
		for(int ii = 0; ii < size; ii++)
		{
			pTemp = (CCl_Ele *)pGrp->m_pArrRapidPoint->GetAt(ii);
			pTemp->SetMoveCode(MOVE_LINE);
			pTemp->GetElement()->SetLineType(LINETYPE_CONTINUOS);
			pTemp->SetDiaCompensation(CODE_DIR_COM_CANCEL);
			memset(pTemp->GetProperty()->strMisc,0,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
			memcpy(pTemp->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
			memcpy(pTemp->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
		}
		pTemp = (CCl_Ele*)pGrp->m_pArrRapidPoint->GetAt(size-1);
		pTemp->SetPause(STR_WIRE_BREAK);
		ptOld = pTemp->GetXYPoint();
	}
	ptLast = GetLinkHomeStartPoint();
/*	if(ptOld.Length(ptLast) > 0.01)
	{
		pAdd = new CCl_Ele(ptOld,ptLast);
		pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
		pAdd->SetDirTaper(CODE_DIR_TAPER_OFF);
		pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
		pGrp->m_pArrRapidPoint->Add(pAdd);
	}
*/
}

void CClLinkList::SetRepleaceRapidData(CCl_Ele * pData,CCl_Group * pFirst,CCl_Group * pEnd,CDPoint * ptStart)
{
	CCl_Ele * pTemp,* pAdd;
	CDPoint ptOld,ptLast;
	CCl_Group * pPre;
	pPre = pFirst->m_pReverse;
	CPtrArray * pArr;
	if(pPre == NULL)
		pArr = m_pArrRapidPoint;
	else
		pArr = pPre->m_pArrRapidPoint;

	int size =pArr->GetSize();

	ptOld = GetLinkHomeStartPoint();
// 링크 시작과 그룹 연결
	if(size == 0)
	{
		if(pPre)
		{
			int cnt	= pPre->GetCutSizeReal();
			CCl_Ele * pEnd;
			pEnd = pPre->GetAtIndi(cnt-1,-1);
			ptOld = pEnd->GetXYPoint();
			pAdd = new CCl_Ele(ptOld,*ptStart);
			pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
			pPre->m_pArrRapidPoint->Add(pAdd);
		}
		else
		{
			ptLast = GetAt(0)->GetHomeStartPoint();
			pAdd = new CCl_Ele(ptOld,ptLast);
			pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
			pArr->Add(pAdd);
		}
	}
	else
	{
		if(pPre)
		{
			pTemp = (CCl_Ele *)pArr->GetAt(size-1);
			ptOld = pTemp->GetXYPoint();
	//		ptLast = pFirst->GetAtIndi(0,0);
			if(ptStart->Length(ptOld) > 0.01)
			{
				// 마지막 급속이송점에서 시작점으로 급속이송
				pAdd = new CCl_Ele(ptOld,*ptStart);
				pAdd->SetMoveCode(MOVE_LINE_RAPID);
				pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
				pArr->Add(pAdd);
	//  시작점으로 그룹으로 이송
				ptOld = pFirst->GetAtIndi(0,0)->GetXYPoint(FALSE);
				pAdd = new CCl_Ele(*ptStart,ptOld);
				pAdd->SetMoveCode(MOVE_LINE);
				pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
				pAdd->SetPause(STR_WIRE_THREAD);
				memcpy(pAdd->GetProperty()->strMisc,pData->GetProperty()->strMisc,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
				memcpy(pAdd->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
				memcpy(pAdd->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
				pAdd->SetPauseFront(true);
				pArr->Add(pAdd);
			}
		}
		else
		{ // 처음 요소 선택
			pTemp = (CCl_Ele *)pArr->GetAt(0);
			memcpy(pTemp->GetProperty()->strMisc,pData->GetProperty()->strMisc,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
			memcpy(pTemp->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
			memcpy(pTemp->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
			for(int ii = 0; ii < size; ii++)
			{
				pTemp = (CCl_Ele *)pArr->GetAt(ii);
				pTemp->SetMoveCode(MOVE_LINE);
				pTemp->GetElement()->SetLineType(LINETYPE_CONTINUOS);
				pTemp->SetDiaCompensation(CODE_DIR_COM_CANCEL);
				if(ii != 0)
				{
					memset(pTemp->GetProperty()->strMisc,0,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
				}
			}
			ptOld = pTemp->GetXYPoint();
			ptLast = GetAt(0)->GetStartPoint();
			if(ptOld.Length(ptLast) > 0.01)
			{
				pAdd = new CCl_Ele(ptOld,ptLast);
				pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
				pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
				pArr->Add(pAdd);
			}
		}
	}
	// 그룹 연결
	CCl_Group * pGrp;
	pGrp = pFirst;
	while(pGrp)
	{
		pGrp->SetRepleaceRapidData(pData);
		if(pGrp == pEnd)
			break;
		pGrp = pGrp->m_pNext;
	}
// 그룹 마지막과 링크 연결
	pGrp = pEnd;
	size = pGrp->m_pArrRapidPoint->GetSize();
	if(size == 0)
	{
		size = pGrp->GetCondition()->GetCutNoGrid();
		pTemp = pGrp->GetAtIndi(size-1,-1);
		ptOld = pTemp->GetXYPoint();
	}
	else
	{
		if(pGrp->m_pNext)
		{
			pTemp = (CCl_Ele*)pGrp->m_pArrRapidPoint->GetAt(size-1);
			pGrp->m_pArrRapidPoint->RemoveAt(size-1);
			delete pTemp;
			size = pGrp->m_pArrRapidPoint->GetSize();
		}
		pTemp = (CCl_Ele*)pGrp->m_pArrRapidPoint->GetAt(size-1);
		pTemp->SetPause(STR_WIRE_BREAK);
		ptOld = pTemp->GetXYPoint();
	}
}

void CClLinkList::PlotRapidLine(VIEW * pView, HDC hdc, COLORREF rgbcolor, CPtrArray * pArr,CDPoint pt1,CDPoint pt2)
{
	CDPoint ptLast = pt1;
	CCl_Ele * pTemp;
	CLine line;
	CDPoint ptRpd;
	line.PreSetData(9,0,LINETYPE_DASHDOT2,1);
	for(int ii = 0; ii < pArr->GetSize(); ii++)
	{
		pTemp = (CCl_Ele *)pArr->GetAt(ii);
		ptRpd = pTemp->GetXYPoint();
		line.SetOriginPoint(ptLast);
		line.SetEndPoint(ptRpd);
		line.PlotEntity(pView,hdc,rgbcolor);
		ptLast = ptRpd;
		if(pTemp->GetMiscString().GetLength() > 0)
		{
//			pFrame->m_pView->OnTextDraw(ptRpd,pTemp->GetString());
		}
	}
	
	ptRpd = pt2;
	line.SetOriginPoint(ptLast);
	line.SetEndPoint(ptRpd);
	line.PlotEntity(pView,hdc,RGB(128,128,128));
}

void CClLinkList::ReGenerate(VIEW * pView)
{
		CCl_Group * pCl = GetAt(0);
		while(pCl)
		{
			pCl->SetDisplayDirty();
			pCl->Display(pView,pCl->GetColorRGB());
			pCl = pCl->m_pNext;
		}
}

#if 0
void CClLinkList::DisplayOffset(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_BACK);

	if(m_ngenList != 0)
	{
	  glDeleteLists(m_ngenList,1);
		m_ngenList = 0;
	}

	m_ngenList = glGenLists(1);
	BeginList(m_ngenList,GL_COMPILE);
	CCl_Group * pCl = GetAt(0);
	while(pCl)
	{
		pCl->DisplayOffset(pView);
		pCl = pCl->m_pNext;
	}

	EndList();
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}
#endif
void CClLinkList::PlotRapidLine(VIEW * pView, COLORREF rgbcolor, CPtrArray * pArr,CDPoint pt1,CDPoint pt2)
{
	if(pArr == NULL) return;
	CDPoint ptLast = pt1;
	CCl_Ele * pTemp;
	CLine line;
	CDPoint ptRpd;
	int cnt = pArr->GetSize();
	for(int ii = 0; ii < cnt; ii++)
	{
		pTemp = (CCl_Ele *)pArr->GetAt(ii);
		ptRpd = pTemp->GetXYPoint();
		pTemp->GetElement()->DisplaySub(pView,rgbcolor,pTemp->GetElement()->GetLineType());
		ptLast = ptRpd;
		if(pTemp->GetMiscString().GetLength() > 0)
		{
			pTemp->DisplayText(0,ii,pView,rgbcolor,1);
		}
		pTemp->DisplayPause(pView,rgbcolor);
	}
	
//	line.m_ngenList = 0;
	ptRpd = pt2;
	line.SetOriginPoint(ptLast);
	line.SetEndPoint(ptRpd);
	line.SetLineType(LINETYPE_HIDDEN);
	line.DisplaySub(pView,rgbcolor,line.GetLineType());
}

void CClLinkList::DisplayNo	(int no,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CCl_Group * pCl = GetAt(0);
	while(pCl)
	{
		pCl->DisplayNo(pView,RGB(128,128,128));
		pCl = pCl->GetNext();
	}
}

void CClLinkList::Display(int no,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(IsDraw() && (GetSize() > 0))
	{
		CString stNo;
		DisplayOriginPoint(pView,RGB(128,0,0),no);
		CCl_Group * pCl = GetAt(0);
		int nocl = 1;
		int noGrp=1;
		CDPoint pt1,pt2;
		pt1 = GetLinkHomeStartPoint();
		int	size;
		size = GetSize();
TRACE("CClLinkList::Display = size %d\n",size);
		size = pCl->GetAtCut_No(0);
		pt2 = pCl->GetStartPoint_Indi(size);
		PlotRapidLine(pView,RGB(128,128,128),m_pArrRapidPoint,pt1,pt2);
		while(pCl)
		{
			CDPoint pt = pCl->GetStartPoint();
			if(pCl->GetNoGenList() != 0)
			{
				pCl->DefineDisplay();
				if(pCl->m_ngenNo == 0)
				{
					pCl->DisplayNumber(pView,noGrp);
					pCl->CallSequenceList();
				}
			}
			else
			{
				pCl->Display(pView,pCl->GetColorRGB());
//				pCl->SetNoGenList(pCl->GetNoGenList()-1);
				pCl->DisplayOffset(pView);
				pCl->DisplayNumber(pView,noGrp);
			}
			pCl->DisplayPunchBirdge(pView,noGrp);
/*
#ifdef _DEBUG
			pCl->DrawRect(pView,RGB(128,50,50));
#endif
*/
			if(pCl->m_pNext)
			{  //GetCutSizeReal   GetCutSize
				int size = pCl->GetCutSizeReal();
				size = pCl->GetAtCut_No(size-1);
				pt1 = pCl->GetLastIndi(size)->GetXYPoint();
				size = pCl->m_pNext->GetAtCut_No(0);
				pt2 = pCl->m_pNext->GetStartPoint_Indi(size);
				pCl->PlotRapidLine(pView,RGB(128,128,128),pCl->m_pArrRapidPoint,pt1,pt2);
			}
			else
			{
				int size = pCl->GetCutSizeReal();
				size = pCl->GetAtCut_No(size-1);
				pt1 = pCl->GetLastIndi(size)->GetXYPoint();
				pt2 = GetLinkHomeStartPoint();
				pCl->PlotRapidLine(pView,RGB(128,128,128),pCl->m_pArrRapidPoint,pt1,pt2);
			}
			noGrp++;
			pCl = pCl->m_pNext;
		}
	}
}

void CClLinkList::OnPrintStartPosition(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int nColor,double ht,int penwidth,int flag)
{
	double dHt_Txt = ht * 10;
/*
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(-((int)dHt_Txt), 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	CFont * oldfont = pDC->SelectObject(&font);
*/
	pDC->SetROP2(R2_COPYPEN);
	CSize sz = pDC->GetTextExtent(_T("가"));
	int xx,yy,my;
	xx = 	10;
	yy = (int)(pInfo->m_rectDraw.top - 20 - dHt_Txt);
	my = sz.cy + (int)(dHt_Txt / 6);
	pDC->SetTextAlign(TA_LEFT);

	CCl_Group * pGp;
	double x,y;
	CString strx,stry,strln;
	pGp = GetAt(0);
	CString str;
	int cnt = 1;
	while(pGp)
	{
		x = pGp->GetHomeStartPoint().x;
		y = pGp->GetHomeStartPoint().y;
		g_DoubleToStr(3,x,&strx);
		g_DoubleToStr(3,y,&stry);
//		if(bCutLng == TRUE)
//		{
			g_DoubleToStr(2,pGp->GetLength(),&strln);
			str.Format(_T("%d(X%s Y%s)(L=%s)"),cnt++,strx,stry,strln);
//		}
//		else
//			str.Format(_T("%d(X%s Y%s)"),cnt++,strx,stry);

		pDC->TextOut(xx,yy,str);
		yy -= my;
		if(yy < 20)
		{
			xx = pInfo->m_rectDraw.right / 2;
			yy = pInfo->m_rectDraw.top - 20 - (int)dHt_Txt;
		}
		pGp = pGp->m_pNext;
	}


//	pDC->SelectObject(oldfont);
//	DeleteObject(font);

}

void CClLinkList::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int nColor,double ht,int penwidth,int flag)
{
	if(IsDraw() && (GetSize() > 0))
	{
		CCl_Group * pCl = GetAt(0);
		double scale = ptBase.z;
		int cnt = 1;
		CString str;
		CCircle cir;
		CDPoint ptSt = GetLinkHomeStartPoint();
		cir.SetOriginPoint(ptSt);
		cir.SetRadius(2.5/scale);
		cir.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,7);
		CDPoint pt1,pt2;
		pt1 = ptSt.Rotate(PI/4,2.5/scale);
		pt2 = pt1.Rotate(ptSt,PI);
		CLine line(pt1,pt2);
		line.SetLineType(LINETYPE_CONTINUOS);
		line.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,7);
		line.Rotate(ptSt,PI/2);
		line.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,7);

		if((flag & 2) > 0)
		{
			pt2 = ptSt;
			pt1 = pCl->GetHomeStartPoint();
			line.SetPoint(pt1);
			line.SetPoint(pt2,FALSE);
			line.SetLineType(LINETYPE_HIDDEN);
			line.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,1);
		}

		while(pCl)
		{
			pCl->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,nColor,penwidth);

			if((flag & 1) > 0)
			{
				str.Format(_T("%d"),cnt++);
				pCl->OnPrintText(pDC,pInfo,0,ptBase,&rect,str,ht,penwidth);
			}
			if((flag & 2) > 0)
			{
				int cntrpd = pCl->m_pArrRapidPoint->GetSize();
				CCl_Ele * pEle;
				for(int i=0; i < cntrpd; i++)
				{
					pEle = (CCl_Ele *)pCl->m_pArrRapidPoint->GetAt(i);
					pEle->GetElement()->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,1);
					pt1 = pEle->GetXYPoint();
				}
				if(pCl->m_pNext)
					pt2 = pCl->m_pNext->GetHomeStartPoint();
				else
					pt2 = ptSt;

				if(pt1.Length(pt2) > 0.01)
				{
					line.SetPoint(pt1);
					line.SetPoint(pt2,FALSE);
					line.SetLineType(LINETYPE_HIDDEN);
					line.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,1);
				}
				pt1 = pt2;
			}
			pCl = pCl->m_pNext;
		}
	}
}
void CClLinkList::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CCl_Group  * pGroup = m_pHeadCl;
	CCl_Ele * pEle;
	while(pGroup)
	{
		pEle = pGroup->GetHead();
		while(pEle)
		{
			pEle->GetElement()->PlotEntity(pView,hdc,pEle->GetColor(),ltype,x,y,xScale,yScale,Rotation);
			pEle = pEle->m_pNext;
		}
		pGroup = pGroup->m_pNext;
	}
}

void CClLinkList::SetRectRapid()
{
	CCl_Ele * pEle;
	int	size = m_pArrRapidPoint->GetSize();
	for(int i=0; i<size; i++)
	{
		pEle = (CCl_Ele *)m_pArrRapidPoint->GetAt(i);
		m_Rect.left = __min(m_Rect.left, pEle->GetElement()->GetRect()->left);
		m_Rect.bottom = __min(m_Rect.bottom, pEle->GetElement()->GetRect()->bottom);
		m_Rect.right = __max(m_Rect.right, pEle->GetElement()->GetRect()->right);
		m_Rect.top = __max(m_Rect.top, pEle->GetElement()->GetRect()->top);
	}
}

int	CClLinkList::DisplaySub(int no,VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	 if(no == 0)
	 {
		 m_ngenList--;
		 return 0;
	 }
	 if(no == 2)
			m_ngenList = glGenLists(2);
	glNewList(m_ngenList,GL_COMPILE);
	CCl_Group  * pGroup = m_pHeadCl;
	CCl_Ele * pEle;
	while(pGroup)
	{
		if(no == 2)
			rgbcolor = pGroup->GetColorRGB();
		else
			rgbcolor = CadColor[COLOR_SELECTED];
		pEle = pGroup->GetAtIndi(0,1);
		while(pEle)
		{
			pEle->Display(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
			pEle = pEle->m_pNext;
		}
		pGroup = pGroup->m_pNext;
	}
	glEndList();
  if(no == 2)
		m_ngenList++;
	return DisplaySub(no-1,pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);
}

void CClLinkList::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if( GetAt(0) == NULL) return;
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_BACK);

	COLORREF col;
	if(GetNoGenList() == 0)
	{
		DisplaySub(2,pView,0,1,x,y,xScale,yScale,Rotation,cx,cy);
		glDrawBuffer(GL_FRONT);
		glCallList(m_ngenList);
	}
	else
	{
	// restore all the drawing modes
//	glFlush();
		glDrawBuffer(GL_FRONT);
		Display(0,NULL);
	}
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}
/*
void CClLinkList::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	COLORREF col;
	CCl_Group  * pGroup = m_pHeadCl;
	CCl_Ele * pEle;
	while(pGroup)
	{
		col = pGroup->GetColorRGB();
		pGroup->glPlotEntity(hdc,hRC,pView,col);
		pGroup = pGroup->m_pNext;
	}
}
*/

void CClLinkList::Remove_CallList()
{
	if(m_ngenList != 0)
	{
	  glDeleteLists(m_ngenList,2);
		m_ngenList = 0;
	}
}

void CClLinkList::glPlotHidden(HDC hdc, HGLRC hRC,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	COLORREF col;
	CCl_Group  * pGroup = m_pHeadCl;
	CCl_Ele * pEle;
	while(pGroup)
	{
		pGroup->DisplayHidden(pView,0);
		pGroup = pGroup->m_pNext;
	}

	glFlush();

	// restore all the drawing modes
//	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}


void CClLinkList::WriteBitmap(VIEW * pView, CDC * pDC, HDC hdc, COLORREF rgbcolor, int ltype,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CCl_Group  * pGroup = m_pHeadCl;
	CCl_Ele * pEle;
	while(pGroup)
	{
		pGroup->WriteBitmap(pView,pDC,hdc,rgbcolor,ltype,x, y, xScale, yScale, Rotation, cx, cy);
		pGroup = pGroup->m_pNext;
	}
}

void CClLinkList::SetRect(REALRECT	* pRect)
{
	m_Rect.top = __max(pRect->top, m_Rect.top);
	m_Rect.left = __min(pRect->left, m_Rect.left);
	m_Rect.bottom = __min(pRect->bottom, m_Rect.bottom);
	m_Rect.right = __max(pRect->right, m_Rect.right);
}

void CClLinkList::SetRect()
{
	m_Rect.top = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;
	m_Rect.left = DBL_MAX;
	m_Rect.right = -DBL_MAX;
	CCl_Group * pGrp;
	pGrp = m_pHeadCl;
	while(pGrp)
	{
		m_Rect.left = __min(m_Rect.left, pGrp->GetRect()->left);
		m_Rect.bottom = __min(m_Rect.bottom,  pGrp->GetRect()->bottom);
		m_Rect.right = __max(m_Rect.right,  pGrp->GetRect()->right);
		m_Rect.top = __max(m_Rect.top,  pGrp->GetRect()->top);
		pGrp = pGrp->m_pNext;
	}
	m_Rect.left = __min(m_Rect.left, GetLinkHomeStartPoint().x);
	m_Rect.bottom = __min(m_Rect.bottom,  GetLinkHomeStartPoint().y);
	m_Rect.right = __max(m_Rect.right,  GetLinkHomeStartPoint().x);
	m_Rect.top = __max(m_Rect.top,  GetLinkHomeStartPoint().y);
	SetRectRapid();
}


BOOL CClLinkList::ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2)
{
	CCl_Group * pGroup;
	BOOL bExe = FALSE;

	pGroup = m_pHeadCl;
	if(pGroup)
	{
		bExe = TRUE;
		while(pGroup)
		{
			pGroup->ZoomExtend(pView,pt1,pt2);
			pGroup = pGroup->m_pNext;
		} //  while

		int	size = m_pArrRapidPoint->GetSize();
		CCl_Ele * pEle;
		for(int i=0; i<size; i++)
		{
			pEle = (CCl_Ele *)m_pArrRapidPoint->GetAt(i);
			pEle->GetElement()->ZoomExtend(pView,pt1,pt2);
		}
/*
nc trace에서 0,0
		CDPoint pt = GetLinkHomeStartPoint();
		pt1.x = __min(pt1.x,pt.x);
		pt1.y = __min(pt1.y,pt.y);
		pt2.x = __max(pt2.x,pt.x);
		pt2.y = __max(pt2.y,pt.y);
*/
		m_Rect.left = __min(pt1.x,pt2.x);
		m_Rect.bottom = __min(pt1.y,pt2.y);
		m_Rect.right = __max(pt1.x,pt2.x);
		m_Rect.top = __max(pt1.y,pt2.y);
	}

/*	if(bExe)
	{
		double midx,midy;
		midx = (eleExtend.Strp.x + eleExtend.Endp.x) / 2;
		midy = (eleExtend.Strp.y + eleExtend.Endp.y) / 2;
		eleExtend.Strp.x = ((eleExtend.Strp.x - midx) * 1.05) + midx;
		eleExtend.Endp.x = ((eleExtend.Endp.x - midx) * 1.05) + midx;
		eleExtend.Strp.y = ((eleExtend.Strp.y - midy) * 1.05) + midy;
		eleExtend.Endp.y = ((eleExtend.Endp.y - midy) * 1.05) + midy;
		pele = eleExtend;
	}
*/	return bExe;
}
void CClLinkList::RemoveAllSimulatorEle()
{
	if(m_pSimulate)
		delete m_pSimulate;
	m_pSimulate = NULL;
}
void CClLinkList::AddSimuEle(CCl_Ele * pEle)
{
	pEle->m_pNext = NULL;
	if(m_pSimulate == NULL)
	{
		m_pSimulate = pEle;
		m_pSimulate->m_pReverse = NULL;
	}
	else
	{
		m_pTail->m_pNext = pEle;
		 pEle->m_pReverse = m_pTail;
	}
	m_pTail = pEle;
}


CDPoint CClLinkList::WriteRapidPosition(CDPoint & ptOld,CPtrArray * pArr)
{
	CCl_Ele *pTemp,* pAdd;
	CDPoint pt1,pt2;
	pt1 = ptOld;
	if(pArr)
	{
		for(int ii = 0; ii < pArr->GetSize(); ii++)
		{///  삽입 급속 이동 점 
			pTemp =(CCl_Ele *)pArr->GetAt(ii);
			pt2 = pTemp->GetXYPoint();
			pAdd = new CCl_Ele(pt1,pt2);
			AddSimuEle(pAdd);
			pt1 = pt2;
		}
	}
	return pt1;
}


void CClLinkList::MachSimulator()
{
	CCl_Ele * pTemp,* pEle,* pAdd;
	CPtrArray * pArray;
	double preTaperAng,z1,z2,z5;
	CCl_Group * pGrpCur;
	int nCutGrpNo,nCutCLNo,nCLRepeat,noStart;
	BOOL bDiaCom;
	CDPoint ptOld,pt4Old,ptSt;
	if(IsDraw() && (GetSize() > 0))
	{
		bDiaCom = FALSE;
		preTaperAng = 0.;
		z1 = z2 = z5 = 1e5;
		pArray = GetArrayRapid();
		pGrpCur = NULL;
		nCutGrpNo = 0;
		nCutCLNo = 0;
/////////// define Origin Point
		RemoveAllSimulatorEle();

		ptOld = GetLinkHomeStartPoint();
		pt4Old = ptOld;
		pEle = new CCl_Ele(ptOld);
		AddSimuEle(pEle);
		SetPostBusy(); // 모든 그룹을 가동 할수 있게 한다
		ptOld = WriteRapidPosition(ptOld,pArray);
		nCLRepeat = pGrpCur->GetCutSizeReal();
		for(nCutGrpNo = 0; nCutGrpNo < No_SQC_Array; nCutGrpNo++)  
		{  ////// 반복 횟수만큼 NC데이타를 출력한다.
			pGrpCur = GetAt(0);
			pArray = NULL;
			int no_Breidge = pGrpCur->GetCondition()->GetPunchBridgeNo();
			while(pGrpCur)
			{
	/////////////////////////////////////////////////////////////////////
				nCLRepeat = pGrpCur->GetBreak_Post_Position(0);  // 
				noStart = pGrpCur->GetPostCount(0);
				for(int no_brg = 0; no_brg < no_Breidge; no_brg++)
				{
		// 이동 시작
					if(noStart < pGrpCur->GetCutSizeReal() )
					{
		// 이동 루틴 끝
						ptSt = pGrpCur->GetPostprocessEle(noStart,0)->GetXYPoint();
						pEle = new CCl_Ele(ptOld,ptSt);
						AddSimuEle(pEle);
						ptOld = ptSt;
						for(nCutCLNo = noStart; nCutCLNo < nCLRepeat; nCutCLNo++)
						{
							if(pGrpCur->GetCondition()->IsSkipCut(nCutCLNo) == TRUE)
									continue; // 가공조건에서 비활성와 되있으면 건너뛴다. 
							pTemp = pGrpCur->GetPostprocessEle(nCutCLNo,0);
							while(pTemp)
							{
								pAdd = new CCl_Ele(pTemp);
								AddSimuEle(pAdd);
								pTemp = pTemp->m_pNext;
							}
						} // for m_nCutCLNo
						pGrpCur->SetPostCount(nCLRepeat);
						pArray = pGrpCur->m_pArrRapidPoint;
						ptOld = WriteRapidPosition(ptOld,pArray);
					}
				}  // no_brg;
				pGrpCur = pGrpCur->m_pNext;
			}  // while m_pGrpCur != NULL
		}
	}
}
