#include "StdAfx.h"
#include "DrawLinkProperty.h"

#include "wiresetInfor.h"
#include "line.h"
#include "arc.h"
#include "circle.h"
#include "polyline.h"
#include "lwpolyline.h"
#include "offset.h"
#include "mymtext.h"
#include "insert.h"

#include "global_draw.h"
#include "..\Interface\VC\globalArr.h"
#include "..\Interface\VC\messagedef.h"

//#include "..\emtio\global.h"
typedef struct tag_ESCAPE
{
	UINT	start,end;
	double off;
} NO_ESCAPE;


#include "Cl_Group.h"

IMPLEMENT_SERIAL(CCl_Group,CObject,1)
CCl_Group::CCl_Group(void)
{
	Initial(NULL);
}

CCl_Group::CCl_Group(double * pIniArr)
{
	Initial(pIniArr);
}

CCl_Group::CCl_Group(CDrawLinkProperty * pGrp,double * pIniArr)
{
	m_ptOrigin = pGrp->GetOriginPoint();
	Initial(pIniArr);
}

CCl_Group::CCl_Group(CCl_Group * pOrg,double * pIniArr)
{
	Initial(pIniArr);
	SetCondition(pOrg->GetCondition());

	m_Axis = pOrg->m_Axis;
	m_iType = pOrg->m_iType;
	m_ptOrigin = pOrg->m_ptOrigin;
	m_ptStart = pOrg->m_ptStart;
	m_ptSecond = pOrg->m_ptSecond;
	m_ptEnd = pOrg->m_ptEnd;

	m_dTol = pOrg->m_dTol;
	m_dDistUpper = pOrg->m_dDistUpper;
	m_dDistWork = pOrg->m_dDistWork;
	m_dDistLower = pOrg->m_dDistLower;
	m_dWireDia = pOrg->m_dWireDia;
	m_dClerance = pOrg->m_dClerance;
	m_dProductThick = pOrg->m_dProductThick;
	m_dMatrial = pOrg->m_dMatrial;
	m_number = pOrg->m_number;

	m_ArrSqc.Copy(pOrg->m_ArrSqc);

	memcpy(&m_Rect,&pOrg->m_Rect,sizeof(REALRECT));
	BOOL axis = Is4AxisCut();
	CCl_Ele * pCl = pOrg->GetAt(0);
	CCl_Ele * pNew;
	while(pCl)
	{
		pNew = new CCl_Ele(pCl);
		Add(pNew);
		pCl = pCl->m_pNext;
	}
	int n = pOrg->m_pArrIndiEle->GetSize();
	for (int i=0; i<n; i++)
	{
		CCl_Ele  * pEle,* pHead;
		pEle = (CCl_Ele *)pOrg->m_pArrIndiEle->GetAt(i);
		pHead = new CCl_Ele(pEle);
		m_pArrIndiEle->Add(pHead);
		pEle = pEle->m_pNext;
		while(pEle)
		{
			pNew = new CCl_Ele(pEle);
			pNew->CopyStyle(pEle->GetProperty());
			pHead->Add(pNew);
			if(axis)
			{
			}
			pEle = pEle->m_pNext;
		}
	}
		n = pOrg->m_pArrRapidPoint->GetSize();
		for(int i=0; i<n; i++)
		{
			CCl_Ele  * pEle,* pNew;
			pEle = (CCl_Ele *)pOrg->m_pArrRapidPoint->GetAt(i);
			pNew = new CCl_Ele(pEle);
			m_pArrRapidPoint->Add(pNew);
		}
//	SetUVElement();
//	JoinUVElement();

 }

CCl_Group::~CCl_Group(void)
{
/*		CCl_Ele * pCl;
		while(m_pHead)
		{
			pCl = m_pHead;
			m_pHead = m_pHead->m_pNext;
			pCl->m_pNext = pCl->m_pReverse = NULL;
			delete pCl;
		}
*/
	if(m_pOffsetPoly)
		delete m_pOffsetPoly;
	delete m_pHead;
	m_pHead = NULL;
	CCl_Ele  * pHead;

	int n = m_pArrRapidPoint->GetSize();
	for (int i=0; i<n; i++)
		delete (CCl_Ele *)m_pArrRapidPoint->GetAt(i);

	m_pArrRapidPoint->RemoveAll();
	delete m_pArrRapidPoint;

	n = m_pArrIndiEle->GetSize();
	for (int i=0; i<n; i++)
	{
//	CCl_Ele  * pEle,* pHead;
		pHead = (CCl_Ele *)m_pArrIndiEle->GetAt(i);
		delete pHead;
/*		while(pHead)
		{
			pEle = pHead;
			pHead = pHead->m_pNext;
			pEle->m_pNext = pEle->m_pReverse = NULL;
			delete pEle;
		}
*/	}

	m_pArrIndiEle->RemoveAll();
	delete m_pArrIndiEle;

	n = m_pArrOffsetEle->GetSize();
	for (int i=0; i<n; i++)
		delete (CCl_Ele *)m_pArrOffsetEle->GetAt(i);

	m_pArrOffsetEle->RemoveAll();
	delete m_pArrOffsetEle;

	delete m_pWireSetInfo;
	m_ArrSqc.RemoveAll();
	Remove_CallList();
	if(m_ngenNo != 0)
		glDeleteLists(m_ngenNo,1);
	if(m_pNext)
		delete m_pNext;

}

void CCl_Group::SetTolerance(double tol)
{
	m_dTol=tol;
}

void CCl_Group::Initial(double * pIniArr)
{
	m_pArrRapidPoint = new CPtrArray();
	m_pArrIndiEle = new CPtrArray();
	m_pArrOffsetEle = new CPtrArray();
	m_pWireSetInfo = new CWireData();
	m_pHead = NULL;
	m_pTail = NULL;
	m_pOffsetPoly = NULL;

	m_iType = CLOSE_CUT;
	m_bDone =  FALSE;
	m_bDirty = false;
	m_Axis = 0;
	SetAxis(AXIS_2);
	m_dTol = 0.01;
	m_bIsPostFinished = 0;
	m_bIsSelected = FALSE;
	m_ngenList = 	m_ngenOffset = m_ngenNo = 0;
	m_pNext = m_pReverse = NULL;
	m_dDistUpper = m_dDistLower = m_dDistWork = 0.;
	m_dWireDia = m_dClerance = m_dProductThick = m_dMatrial =0.;
	for(int i = 0; i < No_GCode_Array; i++)
		memset(m_FindNo,-1,sizeof(int) * No_GCode_Array);

	m_Rect.top = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;
	m_Rect.left = DBL_MAX;
	m_Rect.right = -DBL_MAX;
}


void CCl_Group::operator=(CCl_Group & pGrp)
{
}

void CCl_Group::SetBlanking()
{
	int off = GetCondition()->GetOffsetDir(0);
	off ^= 3;
	GetCondition()->SetOffsetDir(0,off);
	GetCondition()->SetWaterPiercing(SHEARING_BLANKING);
	GetCondition()->SetColor(COLOR_GREEN);
	CreateAll_Condition_Waterjet();
}

void CCl_Group::SetWater_In_Out(int inout)
{
	inout <<= 4;
	m_iType &= 0xffffff0f;
	m_iType |= inout;
}

BOOL CCl_Group::IsWaterCut_In()
{
	int rt = m_iType & 0xf0;
	rt >>= 4;
	return rt;
}

int CCl_Group::GetCutType()
{
	int rt = (m_iType & 0xf);
	return rt;
}
void CCl_Group::SetCutType(int type)
{
	m_iType &= 0xfffffff0;
	m_iType |= type;
}

void CCl_Group::SetCondition(CWireData * Info )
{
	m_pWireSetInfo->RemoveWire_Condition();
	m_pWireSetInfo->CopyData(Info);
}

void CCl_Group::SetCondition(CWireSetInfor * Info )
{
	m_pWireSetInfo->RemoveWire_Condition();
	m_pWireSetInfo->SetData(Info);
}


CCl_Ele * CCl_Group::ExtractAt(CCl_Ele * pCl)
{
	ASSERT(pCl);
	CCl_Ele * pPre;
	pPre = pCl->m_pReverse;
	
 	if(pPre == NULL)
	{
		m_pHead = m_pHead->m_pNext;
		if(m_pHead)
			m_pHead->m_pReverse = NULL;
		else
			m_pTail = NULL;
	}
	else
	{
		pPre->m_pNext = pCl->m_pNext ;
		if(pCl->m_pNext)
			pCl->m_pNext->m_pReverse = pPre;
		else
			m_pTail = pPre;
	}
	
	pCl->m_pNext = NULL;
	pCl->m_pReverse = NULL;
	return pCl;
}


void CCl_Group::RemoveAll_Offset_Array(BOOL bCreate)
{
	int n = m_pArrOffsetEle->GetSize();
	for (int i=0; i<n; i++)
		delete (CDraw *)m_pArrOffsetEle->GetAt(i);
	m_pArrOffsetEle->RemoveAll();
	delete m_pArrOffsetEle;
	m_pArrOffsetEle = NULL;
	if(bCreate)
		m_pArrOffsetEle = new CPtrArray();
}

void CCl_Group::RemoveAll_Indi(bool bRapid)
{
//	if(m_pReverseGroup != NULL) 
//		delete m_pReverseGroup;
	CCl_Ele * pDel;
	int i,n;
//	if(bRapid == true)
	{
		ASSERT(m_pArrRapidPoint);
		n = m_pArrRapidPoint->GetSize();
		for (i=0; i<n; i++)
			delete (CDraw *)m_pArrRapidPoint->GetAt(i);
		m_pArrRapidPoint->RemoveAll();
	}
	n = m_pArrIndiEle->GetSize();
	for (i=0; i<n; i++)
	{
		pDel = (CCl_Ele *)m_pArrIndiEle->GetAt(i);
		delete pDel;
	}
/*
	for (int i=0; i<n; i++)
	{
		CCl_Ele  * pEle,* pHead;
		pHead = (CCl_Ele *)m_pArrIndiEle->GetAt(i);
		while(pHead)
		{
			pEle = pHead;
			pHead = pHead->m_pNext;
			pEle->m_pNext = pEle->m_pReverse = NULL;
			delete pEle;
		}
	}
*/
	m_pArrIndiEle->RemoveAll();

	n = m_pArrOffsetEle->GetSize();
	for (int i=0; i<n; i++)
		delete (CCl_Ele *)m_pArrOffsetEle->GetAt(i);

	m_pArrOffsetEle->RemoveAll();
	m_ArrSqc.RemoveAll();
}


void CCl_Group::RemoveAt(CCl_Ele * pDel)
{
	m_pTail = pDel->m_pReverse;
	pDel->m_pReverse = NULL;
	m_pTail->m_pNext = NULL;
	delete pDel;
}

void CCl_Group::RemoveAt2End(CCl_Ele * pDel)
{
	m_pTail = pDel->m_pReverse;
	pDel->m_pReverse = NULL;
	m_pTail->m_pNext = NULL;
	delete pDel;
}

void CCl_Group::RemoveAt_Indi(int no)
{

//	if(m_pReverseGroup != NULL) 
//		delete m_pReverseGroup;
	int i,n;
	ASSERT(m_pArrRapidPoint);
	n = m_pArrRapidPoint->GetSize();
	for (i=0; i<n; i++)
		delete (CDraw *)m_pArrRapidPoint->GetAt(i);
	m_pArrRapidPoint->RemoveAll();

	n = m_pArrIndiEle->GetSize();
	if(n < no) return;
	CDraw * pEle;
	pEle = (CDraw *)m_pArrIndiEle->GetAt(no);
	delete pEle;
	m_pArrIndiEle->RemoveAt(no);
	return;
}


void CCl_Group::RedefineOldVer()
{
	BOOL bDetect;
	CCl_Ele * pEle;
	int size;
	size = m_pArrIndiEle->GetSize();
	for(int i=0; i < size; i++)
	{
		bDetect = FALSE;
		pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(i);
		while(pEle)
		{
			if(pEle->GetApproachType() == 3)
				pEle->SetApproachType(TYPE_APPROACH);
			pEle = pEle->m_pNext;
		}
	}
}

int CCl_Group::GetSizeIndi(int noCut)
{
	CCl_Ele * pEle;
	int i = 1;
	int cnt;
	cnt = m_pArrIndiEle->GetSize();
	if(cnt < noCut+1)
		return -1;

	pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(noCut);
	if(!pEle)
	{
		return 0;
	}
	while(pEle->m_pNext)
	{
		pEle = pEle->m_pNext;
		i++;
	}
	return i;
}

CDPoint CCl_Group::GetStartPoint_Indi(int no)
{
	CDPoint pt;
	if(GetCutType() == DRILL_CUT)
	{
		pt = GetHomeStartPoint();
	}
	else if((GetCondition()->GetCutNoGrid() > no) && (m_pArrIndiEle->GetSize() > 0))
		pt = ((CCl_Ele*)m_pArrIndiEle->GetAt(no))->GetXYPoint();
	else
	{
TRACE(_T("CDPoint CCl_Group::GetStartPoint_Indi(int no)\n"));
	}
	return pt;
}

CDPoint CCl_Group::GetEndPoint_Indi(int no)
{
	CDPoint pt;
	if(GetCutType() == DRILL_CUT)
	{
		pt = GetHomeStartPoint();
	}
	else if((GetCondition()->GetCutNoGrid() > no) && (m_pArrIndiEle->GetSize() > 0))
	{
		CCl_Ele * pEle;
		pEle = GetAtIndi(no,-1);
		pt = pEle->GetXYPoint();
	}
	else
	{
TRACE(_T("CDPoint CCl_Group::GetStartPoint_Indi(int no)\n"));
	}
	return pt;
}

BOOL CCl_Group::IsPunchAddBridgeCut(int no)
{
	int count = (m_ArrSqc[no] & BIT_FIRST_CUT);
	return (count > 0) ? TRUE : FALSE;
}

int CCl_Group::GetNo_PostprocessEle(int no)
{
	int count;
	if(m_ArrSqc[no] < 0) return -1;
	count = (m_ArrSqc[no] & BIT_COUNT);
	return count;
}

CCl_Ele * CCl_Group::GetPostprocessEle(int no,int cnt)
{
	CCl_Ele * pEle = NULL;
	int count = GetNo_PostprocessEle(no);
	if(count >= 0)
		pEle = GetAtIndi(count,cnt);
	return pEle;
}
int CCl_Group::GetBreak_Post_Position(int noBrg)
{
	int start = GetPostCount(noBrg);
	int nUntil;
	int no_Breidge,size;
	no_Breidge = GetCondition()->GetPunchBridgeNo();
	start += (noBrg * GetCondition()->GetCutNoGrid());
	size = m_ArrSqc.GetSize();
	for(nUntil=start; nUntil < size; nUntil++)
	{
		if(m_ArrSqc[nUntil] & BIT_BREAK)
		{
			nUntil++;
			break;
		}
	}
	return nUntil;
}

int CCl_Group::GetPostCount(int no)
{
	int size = m_pArrIndiEle->GetSize();
	int cntMain = GetCondition()->GetCutNoGrid();
	return m_bIsPostFinished;
}

void CCl_Group::SetPostCount(int no)
{
	m_bIsPostFinished = no;
	if(no == GetCondition()->GetCutNoGrid())
		SetDone(true);
	else
		SetDone(false);
}

int CCl_Group::GetCutSizeReal()
{
	return m_pArrIndiEle->GetSize();
}

bool CCl_Group::IsSqc_Break(int no)
{
	return (m_ArrSqc[no] & BIT_BREAK) ? true : false;
}

BOOL CCl_Group::RemoveAllPauseElement()
{
	BOOL rt,rt1;
	rt = rt1 = FALSE;
	int size = GetCutSizeReal();
	for(int i=0; i < size; i++)
	{
		rt1 = RemovePauseElement(i);
		rt |= rt1;
	}
	return rt;
}

BOOL CCl_Group::RemovePauseElement(int noCut)
{
	BOOL rt = FALSE;
	CCl_Ele *pEle;
	pEle  = GetAtIndi(noCut,0);
	int noGrid = GetCondition()->GetCutNoGrid()-1;
	while(pEle)
	{
		if((pEle->IsPause() & STR_STOP_PAUSE) > 0)
		{
			rt = TRUE;
			pEle = pEle->RemovePause();
			break;
		}
		pEle = pEle->m_pNext;
	}
	if(rt == TRUE)
	{
		pEle = GetAtIndi(noCut,1);
		while(pEle)
		{
			if(pEle->IsMiscStringEmpty() == FALSE)
			{
				pEle->SetProperty_PauseStr(GetCondition());
			}
			pEle = pEle->m_pNext;
		}
	}
	return rt;
}

void CCl_Group::SetCutStringSequence(CString stSqc,BOOL bLeave)
{
	unsigned __int16 i;
	int cnt = GetCutSize();
	TCHAR ch;
	ch = stSqc.GetAt(0);
	int j;
	i=0;
	for(j=1; j < stSqc.GetLength(); j++)
	{  // 0~9
		if((ch >= 0x31) && (ch <= 0x39))
		{
			if((ch-0x30) > cnt)
			{
				CString str;
				str.Format(_T("Out of size"));
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)str.GetBuffer());
			}
			else
				m_ArrSqc[i++]= ch-0x31;
		}
		else if(ch == '-')
		{
			int inc;
			inc = m_ArrSqc[i-1];
			m_ArrSqc[i++] = ++inc;
			ch = stSqc.GetAt(j++);
			int sub_cnt = ch-0x31;;
			for(int k=i;k <= sub_cnt; k++)
			{
				m_ArrSqc[i++] = ++inc;
			}
		}
		else if(ch == '+')
		{
			ch = stSqc.GetAt(j++);
			int sub_cnt = ch-0x31;;
			m_ArrSqc[i++] = sub_cnt;
		}
		else if(ch == ',')
		{
			m_ArrSqc[i-1] += BIT_BREAK;
		}
		ch = stSqc.GetAt(j);
	}

	if((ch >= 0x31) && (ch <= 0x39))
	{
		if((ch-0x30) > cnt)
		{
			CString str;
			str.Format(_T("Out of size"));
		::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)str.GetBuffer());
		}
		else
			m_ArrSqc[i++]= ch-0x31 + BIT_BREAK;
	}
	else if(ch == '~')
	{
		int inc;
		inc = m_ArrSqc[i-1];
		for(j=i;; j++)
		{
			if(inc == (cnt-1))
			{
				m_ArrSqc[j-1] += BIT_BREAK;
				break;
			}
			m_ArrSqc[j] = ++inc;
		}
	}
	else if(ch == '-')
	{
		bool bSame;
		int inc;
		inc = m_ArrSqc[i-1];
		for(int noAdd=i;; noAdd++)
		{
			bSame = false;
			if(inc == (cnt-1))
			{
				m_ArrSqc[noAdd-1] += BIT_BREAK;
				break;
			}
			inc++;
			for(int nCompare = 0; nCompare <= noAdd; nCompare++)
			{
				if((m_ArrSqc[nCompare] & 0xff) == inc)
				{
//							cnt--;
					bSame = true;
					noAdd--;
					break;
				}
			}
			if(bSame == false)
				m_ArrSqc[noAdd] = inc;
		}
	}
	else
		m_ArrSqc[i-1] += BIT_BREAK;

}

void CCl_Group::SqcAddRange(unsigned __int16 start, int cnt)
{
    for (int i = 0; i < cnt; i++)
		{
        unsigned __int16 val = (unsigned __int16)(start + i);
        m_ArrSqc.Add(val);
		}
}

void CCl_Group::SqcSetBreak(int idx)
{
    m_ArrSqc[idx] |= BIT_BREAK;
}

void CCl_Group::SqcSetFirstCut(int idx, int& no)
{
    no++;
    int nosqc = no << NO_SHIFT_NOCUT;
    m_ArrSqc[idx] |= BIT_FIRST_CUT | nosqc;
}

void CCl_Group::SetCutSequence(int mode,CString stSqc,BOOL bLeave)
{
	unsigned __int16 i;
	int no,nosqc;
	m_ArrSqc.RemoveAll();
  int cnt = (GetCondition()->GetPathType() == PATH_PUNCH_JOIN) ? 1 : GetCutSize();
  bool isPunch = (GetPathType() == PATH_PUNCH);
	switch(mode)
	{
		case SQC_COMPLETE:
		{
	    SqcAddRange(0, cnt);
			if (m_pWireSetInfo->IsPunchStartPoint() && (cnt & 1) == 0)
					SqcSetBreak(SqcLastIdx() - 1);
			SqcSetBreak(SqcLastIdx());
			if (m_pWireSetInfo->IsPunchBridgeEnd())
					SqcSetBreak(cnt - 2);
		}break;
		case SQC_ONEAFTERFINISH:
		{
	    SqcAddRange(0, cnt);
			if(GetPathType() == PATH_PUNCH)
			{
				m_ArrSqc[0] += BIT_BREAK;
				if(m_pWireSetInfo->IsPunchBridgeEnd() == TRUE)
					SqcSetBreak(cnt-2);
			}
			else
			{
				m_ArrSqc[0] += BIT_BREAK;
				if((GetPathType() == PATH_AUTO_ONE) || (GetPathType() == PATH_AUTO_ZIGZAG))
					SqcSetBreak(1);
			}
			if(cnt > 0)
				SqcSetBreak(cnt-1);
		}break;
		case SQC_ONEONLY:
		{
			for(i =0; i < cnt; i++)
			{
				m_ArrSqc.Add(i);
				m_ArrSqc[i] += BIT_BREAK;
			}
		}break;
		case SQC_BRIDGE_COMPLETE:
		{
			if(GetPathType() == PATH_PUNCH)
			{
				for(i =0; i < cnt; i++)
					m_ArrSqc.Add(i);
				int cn = i-m_pWireSetInfo->GetPunchBridgeNo()-1;
				m_ArrSqc[cn] |= BIT_BREAK;
			}
			else
			{
				for(i =0; i < cnt; i++)
					m_ArrSqc.Add(i);
				m_ArrSqc[0] |= BIT_BREAK;
			}
			m_ArrSqc[i-1] |= BIT_BREAK;
		}break;
		case SQC_BRIDGE_USER_DEF:
		{
		}break;
		case SQC_BRIDGE_ADD_ALL: //펀치 리드 추가
		{   // 브릿지 본가공 다음으로 이동
			if(GetPathType() == PATH_PUNCH)
			{
				int size = m_pArrIndiEle->GetSize();
				int cntMain = GetCondition()->GetCutNoGrid()-1;
				int nbrg = m_pWireSetInfo->GetPunchBridgeNo();
				unsigned __int16 val,add;
				val = 0;
				no = 0;
				for(int i =0; i < nbrg; i++)
				{
					m_ArrSqc.Add(val);
					m_ArrSqc[val] |= BIT_FIRST_CUT;
					no++;
					nosqc = no << NO_SHIFT_NOCUT;
					m_ArrSqc[val] |= nosqc;
					val++;
					for(int ad=1;ad<cntMain;ad++)
					{
						m_ArrSqc.Add(val);
						val++;
					}
				}
				m_ArrSqc[val-1] |= BIT_BREAK; // 본가공 마지막

				for(int j = 0; j < nbrg; j++)
				{
					no++;
					nosqc = no << NO_SHIFT_NOCUT;
					add = val | BIT_FIRST_CUT | nosqc;
					m_ArrSqc.Add(add);
					val++;
				}
				m_ArrSqc[val-1] |= BIT_BREAK; // 본가공 마지막
				if(bLeave == TRUE)
					m_ArrSqc[val-2] |= BIT_BREAK; // 본가공 마지막
			}
		}break;
		case SQC_BRIDGE_ADD_ONEAFTERFINISH: //펀치 리드 추가 일차후 모두 가공
		{
			no=0;
			if(GetPathType() == PATH_PUNCH)
			{
				int cntMain = GetCondition()->GetCutNoGrid()-1;
				int nbrg = m_pWireSetInfo->GetPunchBridgeNo();
				unsigned __int16 val,add;
				for(i =0; i < nbrg; i++)
				{
					no++;
					nosqc = no << NO_SHIFT_NOCUT;
					val = (i * cntMain);
					val |= nosqc;
					m_ArrSqc.Add(val);
				}
				SqcSetBreak(SqcLastIdx());
				for(i =0; i < nbrg; i++)
				{
					for(int ad=1;ad<cntMain;ad++)
					{
						val = (i * cntMain) + ad;
						m_ArrSqc.Add(val);
					}
				}
				i = m_ArrSqc.GetSize();
				SqcSetBreak(i-1);
				for(int j = 0; j < nbrg; j++)
				{
					add = (nbrg * cntMain) + j;
					add |= BIT_FIRST_CUT;
					no++;
					nosqc = no << NO_SHIFT_NOCUT;
					add |= nosqc;
					m_ArrSqc.Add(add);
				}
				SqcSetBreak(SqcLastIdx());
				if(bLeave == TRUE)
					SqcSetBreak(m_ArrSqc.GetSize()-2);
			}
		}break;
		case SQC_BRIDGE_ADD_ONEONLY: //펀치 리드 추가 일차씩 가공
		{
			no=0;
			if(GetPathType() == PATH_PUNCH)
			{
				int cntMain = GetCondition()->GetCutNoGrid()-1;
				int nbrg = m_pWireSetInfo->GetPunchBridgeNo();
				int size = nbrg;
				unsigned __int16 val;
				for(int ad=0;ad<cntMain;ad++)
				{
					for(i =0; i < nbrg; i++)
					{ // 본가공 가공
						val = (i * cntMain) + ad;
						if(ad == 0)
						{
							val |= BIT_FIRST_CUT;
							no++;
							nosqc = no << NO_SHIFT_NOCUT;
							val |= nosqc;
						}
						m_ArrSqc.Add(val);
					}
					size = m_ArrSqc.GetSize();
					m_ArrSqc[size-1] |= BIT_BREAK;
				}

				for(int j = 0; j < nbrg; j++)
				{ // 브릿지 가공
					val = (nbrg * cntMain) + j;
					val |= BIT_FIRST_CUT;
					no++;
					nosqc = no << NO_SHIFT_NOCUT;
					val |= nosqc;
					m_ArrSqc.Add(val);
				}
				size = m_ArrSqc.GetSize();
				m_ArrSqc[size-1] |= BIT_BREAK; // 본가공 마지막
				if(bLeave == TRUE)
					m_ArrSqc[size-2] |= BIT_BREAK; // 본가공 마지막
			}
		}break;
		case SQC_BRIDGE_ADD_ONE_COMPLETE:
		{
			no=0;
			int cntMain = GetCondition()->GetCutNoGrid()-1;
			int nbrg = m_pWireSetInfo->GetPunchBridgeNo();
			unsigned __int16 val,add;
			for(i =0; i < nbrg; i++)
			{
				no++;
				nosqc = no << NO_SHIFT_NOCUT;
				val = (i * cntMain);
				val |= nosqc;
				m_ArrSqc.Add(val);
			}
			SqcSetBreak(SqcLastIdx());
			for(i =0; i < nbrg; i++)
			{
				for(int ad=1;ad<cntMain;ad++)
				{
					val = (i * cntMain) + ad;
					m_ArrSqc.Add(val);
				}
			}
			for(int j = 0; j < nbrg; j++)
			{
				add = (nbrg * cntMain) + j;
				add |= BIT_FIRST_CUT;
				no++;
				nosqc = no << NO_SHIFT_NOCUT;
				add |= nosqc;
				m_ArrSqc.Add(add);
			}
			if(bLeave == TRUE)
				SqcSetBreak(m_ArrSqc.GetSize()-2);
		}break;
	}
#ifdef _DEBUG
	i = m_ArrSqc.GetSize();
	for(int j = 0; j < i; j++)
	{
		TRACE(_T("m_ArrSqc %d,%d\n"),j,m_ArrSqc[j]&BIT_BREAK);
	}
#endif
}

int CCl_Group::ReplaceSqc(int ad,int rg,int cnt)
{
	int i;
	for(i = ad; i < (ad+cnt-1); i++)
	{
		m_ArrSqc[i] = rg++;
	}
	m_ArrSqc[i-1] += BIT_BREAK;
	return i;
}

double CCl_Group::GetElec1stLength(int no)
{
	CString code = m_pWireSetInfo->GetInitial_AppCode(no);
	code = code.Mid(code.Find(',')+1);
	return _ttof(code);
}

BOOL CCl_Group::IsMarkingCut()
{
	BOOL bOk;
	if((GetCutType() == CIRCLE_CUT)  || GetCutType() == DRILL_CUT)
		bOk = TRUE;
	else
		bOk = FALSE;
	return bOk;
}

CString CCl_Group::GetElec1stCode(int no)
{
	CString code;
	CString str = m_pWireSetInfo->GetInitial_AppCode(no);
	int size = str.Find(',');
	if(size >= 0)
		code = str.Left(size);
	else 
		code =str;
	return code;
}


void CCl_Group::Rotate(double mx,double my,double ang,BOOL bOrigin)
{
	CDPoint ptCen = CDPoint(mx,my);
	if(bOrigin)
	{
		m_ptOrigin = m_ptOrigin.Rotate(ptCen,ang);
		m_ptStart = m_ptStart.Rotate(ptCen,ang);
		m_ptSecond = m_ptSecond.Rotate(ptCen,ang);
		m_ptEnd = m_ptEnd.Rotate(ptCen,ang);
		CCl_Ele * pEle = GetHead();
		while(pEle)
		{
			pEle->Rotate(mx,my,ang);
			pEle = pEle->m_pNext;
		}
		int n = m_pArrIndiEle->GetSize();
		for (int i=0; i<n; i++)
		{
			pEle = (CCl_Ele *)m_pArrIndiEle->GetAt(i);
			while(pEle)
			{
				pEle->Rotate(mx,my,ang);
				pEle = pEle->m_pNext;
			}
		}
		n = m_pArrRapidPoint->GetSize();
		for(int i=0; i<n; i++)
		{
			pEle = (CCl_Ele *)m_pArrRapidPoint->GetAt(i);
			pEle->Rotate(mx,my,ang);
		}
	}
}

void CCl_Group::Move(double mx,double my,BOOL bOrigin)
{
	m_Rect.left += mx;
	m_Rect.right += mx;
	m_Rect.bottom += my;
	m_Rect.top += my;
	if(bOrigin)
	{
		m_ptOrigin += CDPoint(mx,my);
		m_ptStart += CDPoint(mx,my);
		m_ptSecond += CDPoint(mx,my);
		m_ptEnd += CDPoint(mx,my);
		CCl_Ele * pEle = GetHead();
		while(pEle)
		{
			pEle->Move(mx,my);
			pEle = pEle->m_pNext;
		}
	}
	int n = m_pArrIndiEle->GetSize();
	for (int i=0; i<n; i++)
	{
		CCl_Ele  * pEle;
		pEle = (CCl_Ele *)m_pArrIndiEle->GetAt(i);
		while(pEle)
		{
			pEle->Move(mx,my);
			pEle = pEle->m_pNext;
		}
	}
	n = m_pArrRapidPoint->GetSize();
	CCl_Ele  * pEle;
	for(int i=0; i<n; i++)
	{
		pEle = (CCl_Ele *)m_pArrRapidPoint->GetAt(i);
		pEle->Move(mx,my);
	}
}

void CCl_Group::MoveOrogin(double mx,double my,BOOL bStart)
{
	m_Rect.left += mx;
	m_Rect.right += mx;
	m_Rect.bottom += my;
	m_Rect.top += my;
	if(bStart)
	{
		m_ptOrigin += CDPoint(mx,my);
		m_ptStart += CDPoint(mx,my);
		m_ptSecond += CDPoint(mx,my);
		m_ptEnd += CDPoint(mx,my);
	}
	CCl_Ele * pEle = GetHead();
	while(pEle)
	{
		pEle->Move(mx,my);
		pEle = pEle->m_pNext;
	}
}


CCl_Ele * CCl_Group::GetAt(int n)
{
	int i = 0;
	if(n < 0) return NULL;
	CCl_Ele * pEle = GetHead();
	
	BOOL Flag = FALSE;

	while(pEle)
	{
		if(i == n)
		{
			Flag = TRUE;
			break;
		}
		i++;
		pEle = pEle->m_pNext;
	}
	if(Flag == FALSE) pEle = NULL;
	
	return pEle;
}

CCl_Ele * CCl_Group::GetTail()
{
	return m_pTail;
	CCl_Ele * pEle;
	pEle = m_pHead;
	while(pEle->m_pNext)
	{
		pEle = pEle->m_pNext;
	}
	return pEle;
}

CCl_Ele * CCl_Group::FindByLength(CCl_Ele * pStart,double lng,CDPoint & pt)
{
	CCl_Ele * pFind;
	pFind = pStart->FindByLength(lng,pt,TRUE);
	return pFind;
}

CCl_Ele * CCl_Group::FindByLengthReverse(CCl_Ele * pStart,double lng,CDPoint & pt)
{
	CCl_Ele * pFind;
	pFind = pStart->FindByLength(lng,pt,FALSE);
	return pFind;
}

CCl_Ele * CCl_Group::Find_App_Retract_Ele(int noCut,BOOL bApp)
{
	CCl_Ele * pEle = NULL;
	int i = 0;
	if(noCut >= m_pArrIndiEle->GetSize())
		return NULL;

	pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(noCut);
	BOOL Flag = FALSE;
	while(pEle)
	{
		if(pEle->GetApproachType() == bApp)
		{
			return pEle;
		}
		pEle = pEle->m_pNext;
	}
	return pEle;
}

CCl_Ele * CCl_Group::GetAtApproach(int noCut)
{
	CCl_Ele * pEle = NULL;
	if(m_pArrIndiEle->GetSize() == 0)
		return NULL;

	pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(noCut);
	while(pEle)
	{
		if(pEle->IsApproachType() == TRUE)
			return pEle;
		pEle = pEle->m_pNext;
	}
	return NULL;
}

CCl_Ele * CCl_Group::GetAtIndi(int noCut,int cnt)
{
	CCl_Ele * pEle = NULL;
	int i = 0;
	if(m_pArrIndiEle->GetSize() == 0)
		return NULL;

	pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(noCut);
	
	BOOL Flag = FALSE;
	while(pEle)
	{
		if(i == cnt)
		{
			Flag = TRUE;
			return pEle;
		}
		else if(cnt == -1)
		{  // tail
			if(pEle->m_pNext == NULL)
			{
				return pEle;
			}
		}
		i++;
		pEle = pEle->m_pNext;
	}
	return NULL;
}

int CCl_Group::GetAtIndiCount(int noCut,CCl_Ele * pSel)
{
	int i = 0;
	CCl_Ele * pEle;
	pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(noCut);
	while(pEle)
	{
		if(pEle == pSel)
		{
			return i;
		}
		i++;
		pEle = pEle->m_pNext;
	}
	return -1;
}

int CCl_Group::FindElement(CCl_Ele * pFind)
{
	int cnt,size;
	size = GetCutSizeReal();
	for(int i=0; i < size; i++)
	{
		cnt = GetAtIndiCount(i,pFind);
		if(cnt >= 0)
		{
			cnt = i;
			break;
		}
	}
	return cnt;
}
void CCl_Group::ReverseClEleIndiAll()
{
	int no = GetCutSize();
	for(int i =0; i < no; i++)
		ReverseClEleIndiAt(i,no);
}

CCl_Ele * CCl_Group::ReverseClEleIndiAt_Origin(int noCnd,CCl_Ele * pHead,CCl_Ele * pTail)
{
//	RemovePauseElement(no);
//	ReverseCutOff(pHead,pTail);
	CCl_Ele * pEnd;
	pEnd = ReverseClEleIndi(noCnd,pHead,pTail);
	return pEnd;
}

CCl_Ele * CCl_Group::ReverseClEleIndiAt(int no,int noCnd)
{
	CCl_Ele * pHead,* pTail;
	pHead = GetAtIndi(no,0);
	pTail =  GetAtIndi(no,-1);
	RemovePauseElement(no);
//	ReverseCutOff(pHead,pTail);
	ReverseClEleIndi(noCnd,pHead,pTail);
	pHead = GetAtIndi(no,0);
	pTail =  GetAtIndi(no,-1);
	pTail->SetPause(STR_STOP_NONE);

	pHead->FirstProperty(noCnd,GetCondition(),0);
	if(GetCondition()->IsApproachCodeUnused() == FALSE)
	{
		pHead->m_pNext->SetShareData(noCnd,POS_APP_INI_CODE,GetCondition());
		pHead->m_pNext->FirstProperty(noCnd,GetCondition(),0);
	}
	if(GetCondition()->IsRetractCodeUnused() == FALSE)
		pTail->SetShareData(noCnd,POS_RCT_CODE,GetCondition());
	return pTail;
}

CCl_Ele * CCl_Group::ReverseCutOff(CCl_Ele * pHead,CCl_Ele * pTail)
{
	CCl_Ele * pEle;
	pEle = pTail;
	pHead->m_pNext->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
	
	while(pEle)
	{
		pEle->m_pNext = pEle->m_pReverse;
		pEle = pEle->m_pNext;
	}

	pEle = pTail;
	pEle->m_pReverse = NULL;
	while(pEle->m_pNext)
	{
		pEle->m_pNext->m_pReverse = pEle;
		pEle->ExchangePathProperty();
		pEle = pEle->m_pNext;
	}

	pHead->m_pReverse->m_pNext = NULL;
	pHead->m_pReverse = NULL;
	pHead->m_pNext = pTail;
//	pHead->SetXYPoint(pHead->m_pNext->GetXYPoint(FALSE));
//	pTail->m_pReverse = pHead;
//	pHead->m_pNext->SetProperty(no,GetCondition(),pHead->m_pNext->GetColorNo());
//	pHead->m_pNext->SetApproachType(TYPE_APPROACH);
	pEle = pHead;
	while(pEle->m_pNext)
	{
		pEle->ReverseProperty();
		pEle = pEle->m_pNext;
	}
	return pEle;
}

CCl_Ele * CCl_Group::ReverseClEleIndi(int no,CCl_Ele * pHead,CCl_Ele * pTail)
{
	CCl_Ele * pEle;
	pEle = pTail;
	pHead->m_pNext->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
	
	while(pEle)
	{
		pEle->m_pNext = pEle->m_pReverse;
		pEle = pEle->m_pNext;
	}

	pEle = pTail;
	pEle->m_pReverse = NULL;
	while(pEle->m_pNext)
	{
		pEle->m_pNext->m_pReverse = pEle;
		pEle->ExchangePathProperty();
		if(pEle->m_pNext->IsPause() == TRUE)
		{
			pEle->SetPause(STR_STOP_PAUSE);
		}
		pEle = pEle->m_pNext;
	}
	pHead->m_pReverse->m_pNext = NULL;
	pHead->m_pReverse = NULL;
	pHead->m_pNext = pTail;
	pHead->SetXYPoint(pHead->m_pNext->GetXYPoint(FALSE));
	if(Is4AxisCut() == TRUE)
		pHead->SetXYPoint4(pHead->m_pNext->GetXYPoint4(FALSE));
	pTail->m_pReverse = pHead;
	pHead->m_pNext->SetProperty(pHead->m_pNext->m_pNext);
	pHead->m_pNext->SetApproachType(TYPE_APPROACH);
	pEle = pHead;
	while(pEle->m_pNext)
	{
		pEle->ReverseProperty();
		pEle = pEle->m_pNext;
	}
	pEle->ReverseProperty();
	return pEle;
}
void CCl_Group::ReverseClEle()
{
	CDPoint ptTemp;
	ptTemp = m_ptOrigin;
	m_ptOrigin = m_ptEnd;
	m_ptEnd = ptTemp;
	CCl_Ele *ptemp, * pEle = m_pTail;

	CCl_Ele * pTail = m_pTail;
	CCl_Ele * pHead = m_pHead;
	
	while(pEle)
	{
		pEle->m_pNext = pEle->m_pReverse;

		pEle = pEle->m_pNext;
	}

	pEle = m_pTail;
	pEle->m_pReverse = NULL;
	while(pEle->m_pNext)
	{
		pEle->m_pNext->m_pReverse = pEle;
		pEle->ExchangePathProperty();

		pEle = pEle->m_pNext;
	}
	ptemp = pHead;
	m_pHead = pTail;
	m_pTail = ptemp;
	m_pTail->ExchangePathProperty();
}


CCl_Ele * CCl_Group::GetApproachVerticalty(int no,CCl_Ele * pOrg,CCl_Ele * pNext)
{
	CCl_Ele * pVet = NULL;
	CDPoint ptExt,ptNor;
	double angNor;
	double lng = m_pWireSetInfo->GetAppNorLength(no);

	if(m_pWireSetInfo->GetAppEdgeType() == NORMAL_CUT)
	{ // 수직으로 접근 할때
		if(lng == 0.)
		{
			if((GetCutType() == CIRCLE_CUT) || GetCutType() == CLOSE_CUT)
			{
					pOrg->SetXYPoint(GetHomeStartPoint(),FALSE);
					pOrg->m_pReverse->SetXYPoint(GetHomeStartPoint());
			}
			goto ADD_PUNCH;
		}

		pVet = new CCl_Ele(pOrg);
		pVet->SetMoveType(MOVE_LINE);

		double lngpt;
		lngpt = m_ptOrigin.Length(m_ptEnd);
/*		if((GetCutType() == OPEN_CUT) && (lngpt > 1e-3))
		{
			CDPoint pt;
			pt = pVet->GetPointLength(lng,FALSE);
			pVet->SetXYPoint(pt,FALSE);
		}
		else
*/		{
			if((m_pWireSetInfo->GetPathType() == PATH_PUNCH) && (m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF) && (m_pWireSetInfo->IsPunchApplyOffset() == TRUE))
				lng -= m_pWireSetInfo->GetLengthPunchOffsetDist();
			switch(pNext->GetMoveType())
			{
				case MOVE_LINE:
				{
					angNor = pNext->GetAngle(TRUE);
					if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
						angNor = angNor + ( PI / 2.);
					else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
						angNor = angNor - ( PI / 2.);

					CDPoint ptNor;
					ptNor = pNext->GetXYPoint(FALSE).Rotate(angNor,lng);
					pVet->SetXYPoint(ptNor,FALSE);
				}break;
				case MOVE_ARC_CW:
				{ // 시계 방향 일때
					angNor = pNext->GetCenterPoint().Angle(pNext->GetXYPoint(FALSE));

					if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
						pVet->SetXYPoint(pNext->GetCenterPoint().Rotate(angNor,pNext->GetRadius()+lng),FALSE);
					else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
						pVet->SetXYPoint(pNext->GetCenterPoint().Rotate(angNor,pNext->GetRadius()-lng),FALSE);
				}break;
				case MOVE_ARC_CCW:
				{
					angNor = pNext->GetCenterPoint().Angle(pNext->GetXYPoint(FALSE));

					if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
					{
						pVet->SetXYPoint(pNext->GetCenterPoint().Rotate(angNor,pNext->GetRadius()-lng),FALSE);
					}
					else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
					{
						ptNor = pNext->GetCenterPoint().Rotate(angNor,pNext->GetRadius()+lng);
						pVet->SetXYPoint(ptNor,FALSE);
					}
				}break;
			}
		}
	}
	else
	{ // 모서리로 접근 할때

		CCl_Ele * p1st,* p2nd,* p3rd;
		CDPoint pt;
		p1st = GetAtIndi(no,GetSizeIndi(no)-2);
		p2nd = p1st->m_pNext;
		p3rd = GetAtIndi(no,2);
		pVet = p1st->CreateBetweenAng(lng,p2nd,p3rd);
	}
//	pVet->SetTaperAngle(0.);
	pOrg->Insert(pVet);
ADD_PUNCH:
	if((m_pWireSetInfo->GetLengthPunchJoinDist() != 0)  && (m_pWireSetInfo->IsPunchApplyOffset() == TRUE))
	{
		if((m_pWireSetInfo->GetPathType() == PATH_PUNCH) && (m_pWireSetInfo->GetGridCutModeDir(no) != PATH_MODE_CUTOFF))
		{
			CDPoint pts,pte;
			pNext->Put(m_pWireSetInfo->GetLengthPunchJoinDist(),TRUE,TRUE,this->GetAxis());
			pNext->Offset(m_pWireSetInfo->GetLengthPunchOffsetDist(),pts,pte);
			pNext->Repleace(pts,TRUE);
		}
	}
	return pVet;
}

int CCl_Group::Cl2CutNo(CCl_Ele ** pArr)
{
	int rt=-1;
	CCl_Ele * pEle,* ptar;
	int size = GetCutSizeReal();
	for(int k =0; k < NO_SEL_MAX; k++)
	{
		ptar = pArr[k];
		if(ptar != NULL)
		{
			for(int i=0; i < size; i++)
			{
				pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(i);
				while(pEle)
				{
					if(pEle == ptar)
					{
						rt = i;
						break;
					}
					pEle = pEle->GetNext();
				}
			}
		}
	}
	return rt;
}

CCl_Ele *  CCl_Group::GetLastIndi(int noCut)
{
	CCl_Ele * pEle;
	pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(noCut);
	if(!pEle)
	{
		return NULL;
	}
	while(pEle->m_pNext)
	{
		pEle = pEle->m_pNext;
	}
	return pEle;
}


CCl_Ele * CCl_Group::SetRetractVerticalty(int no)
{
	double angNor;
	CCl_Ele * pEleLast = GetLastIndi(no);
	CCl_Ele * pEleNew;
//	extlng = fabs(m_pWireSetInfo->GetRctExtLength(no));
	CDPoint ptLast;
	int cnt;
	COLORREF color;

	if(m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF)
		color = COLOR_CUTOFF;
	else if(m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_AUTO)
		color = COLOR_REST;
	else
		color = m_pWireSetInfo->GetColor();
	if(m_pWireSetInfo->GetAppEdgeType() == EDGE_CUT)
	{ // 모서리로 빠질때
		if(m_pWireSetInfo->GetRctNorLength(no) == 0)
			m_pWireSetInfo->SetRctNorLength(no,1.);

		double lng = m_pWireSetInfo->GetRctNorLength(no);
		CCl_Ele * p1st,* p2nd,* p3rd;
		CDPoint pt;
		p1st = GetAtIndi(no,GetSizeIndi(no)-2);
		p2nd = p1st->m_pNext;
		p3rd = GetAtIndi(no,3); //1차는 무조건 수직값이 있으므로 3

		pEleNew = p1st->CreateBetweenAng(lng,p2nd,p3rd);
	}
	else
	{  // 수직으로 빠짐
		double lng	=	m_pWireSetInfo->GetRctNorLength(no);
		if(lng == 0)
		{
			pEleNew = new CCl_Ele(pEleLast,pEleLast->GetXYPoint(),GetHomeEndPoint());
			pEleNew->SetProperty(no,m_pWireSetInfo,color);
			pEleNew->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
			pEleNew->SetTaperAngle(0.);
			pEleNew->SetShareData(no,POS_RCT_CODE,GetCondition());
			pEleNew->SetMoveCode(MOVE_LINE);
			pEleLast->Add(pEleNew);
			if(pEleNew->GetLength() < 5.)
				pEleNew->SetMoveCode(MOVE_LINE);
			goto ADD_PUNCH;
		}
		else if(lng == DIACOM_CANCEL_VALUE)
			goto ADD_PUNCH;

		if((m_pWireSetInfo->GetPathType() == PATH_PUNCH) && (m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF) && (m_pWireSetInfo->IsPunchApplyOffset() == TRUE))
			lng -= m_pWireSetInfo->GetLengthPunchOffsetDist();

		cnt = GetSizeIndi(no);
		pEleNew = new CCl_Ele(pEleLast,pEleLast->GetXYPoint(),pEleLast->GetXYPoint());
		pEleNew->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
		pEleNew->SetColor(color);
		double lngpt;
		lngpt = m_ptOrigin.Length(m_ptEnd);
/*		if((GetCutType() == OPEN_CUT) && (lngpt > 1e-3))
		{
			pEleNew->SetXYPoint(m_ptEnd);
			CDPoint pt;
			pt = pEleNew->GetPointLength(lng,TRUE);
			pEleNew->SetXYPoint(pt);
		}
		else
*/		{
			switch(pEleLast->GetMoveType())
			{
				case MOVE_LINE:
				{  // 직선 이동
						double angExt = pEleLast->GetAngle(TRUE);
						if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
							angNor = angExt + ( PI / 2.);
						else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
							angNor = angExt - ( PI / 2.);
						else if(m_pWireSetInfo->GetTurnType() == TURN_LEFT)
							angNor = angExt + ( PI / 2.);
						else
							angNor = angExt - ( PI / 2.);
						pEleNew->SetXYPoint(pEleLast->GetXYPoint().Rotate(angNor,lng));
				}break;
				case MOVE_ARC_CW:
				{ // 시계 방향 일때
					angNor = pEleLast->GetCenterPoint().Angle(pEleLast->GetXYPoint());
					if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
						pEleNew->SetXYPoint(pEleLast->GetCenterPoint().Rotate(angNor,pEleLast->GetRadius()+lng));
					else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
						pEleNew->SetXYPoint(pEleLast->GetCenterPoint().Rotate(angNor,pEleLast->GetRadius()-lng));
				}break;
				case MOVE_ARC_CCW:
				{
					angNor = pEleLast->GetCenterPoint().Angle(pEleLast->GetXYPoint());
					if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
						pEleNew->SetXYPoint(pEleLast->GetCenterPoint().Rotate(angNor,pEleLast->GetRadius()-lng));
					else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
						pEleNew->SetXYPoint(pEleLast->GetCenterPoint().Rotate(angNor,pEleLast->GetRadius()+lng));
				}break;
				default:
				{
					delete pEleNew;
					pEleNew = NULL;
					goto ADD_PUNCH;
				}break;
			}
		}
	}
//	if((m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF) || (m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_AUTO))
//	{ // 펀치 Cutoff시 절단코드 삽입
//		pEleNew->SetPause(STR_WIRE_BREAK);
//	}
	pEleNew->SetTaperAngle(0.);
	pEleNew->SetShareData(no,POS_RCT_CODE,GetCondition());
	pEleLast->Insert(pEleNew);

ADD_PUNCH:
	if((m_pWireSetInfo->GetLengthPunchOffsetDist() != 0) && (m_pWireSetInfo->IsPunchApplyOffset() == TRUE))
	{
		if((m_pWireSetInfo->GetPathType() == PATH_PUNCH) && (m_pWireSetInfo->GetGridCutModeDir(no) != PATH_MODE_CUTOFF))
		{
			CDPoint pts,pte;
			double lng = m_pWireSetInfo->GetLengthPunchJoinDist();
			if(lng == 0) lng = 1;
			pEleNew = pEleLast->Put(m_pWireSetInfo->GetLengthPunchJoinDist(),FALSE,TRUE,this->GetAxis());
			pEleNew->Offset(m_pWireSetInfo->GetLengthPunchOffsetDist(),pts,pte);
			pEleNew->Repleace(pte,FALSE);
		}
	}
	pEleLast=pEleLast->GetTail();
	return pEleLast;
}

void CCl_Group::SetLeadInOut_Open(int no)
{
	CDPoint pt,pts,pte;
	double angper;
	int dir;
	if(GetCondition()->GetOffsetDir(no) == OFFSET_ON)
	{
		if(GetCondition()->GetTurnType() == TURN_LEFT)
		{
			angper = PI / 2;
			dir = OFFSET_LEFT;
		}
		else
		{
			angper = -PI / 2;
			dir = OFFSET_RIGHT;
		}
	}
	else
	{
		if(GetCondition()->GetOffsetDir(no) == OFFSET_LEFT)
		{
			angper = PI / 2;
			dir = OFFSET_LEFT;
		}
		else
		{
			angper = -PI / 2;
			dir = OFFSET_RIGHT;
		}
	}
// 시작점
	int AppType,RctType;
	double ang,appext,appnor,radapp,radrct,srad,rctnor,rctext;
	if(((no & 1) == 0) || (m_pWireSetInfo->GetPathType() == PATH_ONE_WAY) 
					|| (m_pWireSetInfo->GetPathType() == PATH_AUTO_ONE))
	{
		AppType = m_pWireSetInfo->GetApproachType(no);
		appnor = GetCondition()->GetAppNorLength(no);
		if(appnor == 0)
			appnor = 1.;
		appext = GetCondition()->GetAppExtLength_Open(no);
		radapp = m_pWireSetInfo->GetAppRadius(no,g_radCornerRound(),srad);

		RctType = m_pWireSetInfo->GetRetractType(no);
		rctnor = GetCondition()->GetRctNorLength(no);
		if(rctnor == 0)
			rctnor = 1.;
		rctext = GetCondition()->GetRctExtLength_Open(no);
		radrct = m_pWireSetInfo->GetRctRadius(no,g_radCornerRound(),srad);
	}
	else
	{
		AppType = m_pWireSetInfo->GetRetractType(no);
		appnor = GetCondition()->GetRctNorLength(no);
		if(appnor == 0)
			appnor = 1.;
		appext = GetCondition()->GetRctExtLength_Open(no);

		radapp = m_pWireSetInfo->GetRctRadius(no,g_radCornerRound(),srad);

		RctType = m_pWireSetInfo->GetApproachType(no);
		rctnor = GetCondition()->GetAppNorLength(no);
		if(rctnor == 0)
			rctnor = 1.;
		rctext = GetCondition()->GetAppExtLength_Open(no);
		radrct = m_pWireSetInfo->GetAppRadius(no,g_radCornerRound(),srad);
	}

	CCl_Ele * pHead,* pOrgHead;
	pHead = GetAtIndi(no,1); 
	pOrgHead = GetAt(0);
//연장선을 오리진 값으로
	pHead->SetXYPoint(pOrgHead->GetXYPoint(FALSE),TRUE);
	pHead->GetNext()->SetXYPoint(pOrgHead->GetXYPoint(FALSE),FALSE);
	pt = pOrgHead->GetXYPoint(FALSE);
	switch(pHead->GetNext()->GetMoveType())
	{
		case MOVE_LINE:
		{
			pte = pOrgHead->GetElement()->GetPointLength(-appext,TRUE);
			ang = pOrgHead->GetElement()->GetAngle();
//				pte = pt.Rotate((ang  - PI),lngext);
			pts = pte.Rotate((ang + angper),appnor);
		}break;
		case MOVE_ARC_CW:
		{
			pte = pOrgHead->GetElement()->GetPointLength(-appext,TRUE);
			ang = pOrgHead->GetElement()->GetOriginPoint().Angle(pte);
			double rad = pOrgHead->GetElement()->GetRadius();
			if(dir == OFFSET_LEFT)
				pts = pOrgHead->GetElement()->GetOriginPoint().Rotate(ang,rad+appnor);
			else
				pts = pOrgHead->GetElement()->GetOriginPoint().Rotate(ang,rad-appnor);
		}break;
		case MOVE_ARC_CCW:
		{
			pte = pOrgHead->GetElement()->GetPointLength(-appext,TRUE);
			ang = pOrgHead->GetElement()->GetOriginPoint().Angle(pte);
			double rad = pOrgHead->GetElement()->GetRadius();
			if(dir == OFFSET_LEFT)
				pts = pOrgHead->GetElement()->GetOriginPoint().Rotate(ang,rad-appnor);
			else
				pts = pOrgHead->GetElement()->GetOriginPoint().Rotate(ang,rad+appnor);
		}break;
	}
	SetHomeStartPoint(pts);
//		SetStartPoint(pts);
	pHead->GetPre()->SetXYPoint(pts,FALSE);
	pHead->SetXYPoint(pts,FALSE);
	pHead->SetXYPoint(pte,TRUE);
	pHead->GetNext()->SetXYPoint(pte,FALSE);
/*	if(AppType != 0)
	{
		CCl_Ele * pElepre;
		pElepre = pHead->Fillet(pHead->GetNext(),COLOR_UNDEL_OMOK,radapp,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
		if(pElepre)
		{
			pHead->Insert(pElepre);
		}
	}
*/
/*
	if(AppType == 0)
	{
		CCl_Ele * pHead,* pOrgHead;
		pHead = GetAtIndi(no,1); 
		pOrgHead = GetAt(0);
	//연장선을 오리진 값으로
		pHead->SetXYPoint(pOrgHead->GetXYPoint(FALSE),TRUE);
		pHead->GetNext()->SetXYPoint(pOrgHead->GetXYPoint(FALSE),FALSE);
		pt = pOrgHead->GetXYPoint(FALSE);
		switch(pHead->GetNext()->GetMoveType())
		{
			case MOVE_LINE:
			{
				pte = pOrgHead->GetElement()->GetPointLength(-appext,TRUE);
				ang = pOrgHead->GetElement()->GetAngle();
//				pte = pt.Rotate((ang  - PI),lngext);
				pts = pte.Rotate((ang + angper),appnor);
			}break;
			case MOVE_ARC_CW:
			{
				pte = pOrgHead->GetElement()->GetPointLength(-appext,TRUE);
				ang = pOrgHead->GetElement()->GetOriginPoint().Angle(pte);
				double rad = pOrgHead->GetElement()->GetRadius();
				if(dir == OFFSET_LEFT)
					pts = pOrgHead->GetElement()->GetOriginPoint().Rotate(ang,rad+appnor);
				else
					pts = pOrgHead->GetElement()->GetOriginPoint().Rotate(ang,rad-appnor);
			}break;
			case MOVE_ARC_CCW:
			{
				pte = pOrgHead->GetElement()->GetPointLength(-appext,TRUE);
				ang = pOrgHead->GetElement()->GetOriginPoint().Angle(pte);
				double rad = pOrgHead->GetElement()->GetRadius();
				if(dir == OFFSET_LEFT)
					pts = pOrgHead->GetElement()->GetOriginPoint().Rotate(ang,rad-appnor);
				else
					pts = pOrgHead->GetElement()->GetOriginPoint().Rotate(ang,rad+appnor);
			}break;
		}
		SetHomeStartPoint(pts);
//		SetStartPoint(pts);
		pHead->GetPre()->SetXYPoint(pts,FALSE);
		pHead->SetXYPoint(pts,FALSE);
		pHead->SetXYPoint(pte,TRUE);
		pHead->GetNext()->SetXYPoint(pte,FALSE);
	}
	else
	{ // 라운딩
		CCl_Ele * pHead,* pOrgHead,* pRct;
		pHead = GetAtIndi(no,1); 
		pOrgHead = GetAt(0);
	//연장선을 오리진 값으로
		CCl_Ele * pHeadNext;
		pHeadNext = pHead->GetNext();
		pHead->SetXYPoint(pOrgHead->GetXYPoint(FALSE),TRUE);
		pHeadNext->SetXYPoint(pOrgHead->GetXYPoint(FALSE),FALSE);

		switch(pHeadNext->GetMoveType())
		{
			case MOVE_LINE:
			{
				CDPoint ptc;
				ang = pHeadNext->GetAngle(TRUE);
				if(dir == OFFSET_LEFT)
					ang += (PI/2.);
				else
					ang -= (PI/2.);

				ptc = pHeadNext->GetXYPoint(FALSE).Rotate(ang,radapp);
				pte = pHeadNext->GetXYPoint(FALSE);
				double ea = ptc.Angle(pte);

				if(dir == OFFSET_LEFT)
					pRct = new CCl_Ele(MOVE_ARC_CCW,COLOR_RED,ptc,radapp,ea-(PI / 2.),ea);
				else
					pRct = new CCl_Ele(MOVE_ARC_CW,COLOR_RED,ptc,radapp,ea+(PI / 2.),ea);

				pRct->SetProperty(pHead,MODE_PROPERTY_BOTH_NOTCOLOR);
				pHead->Insert(pRct);
				CDPoint ptAdde,ptAdds,ptHeads;
				ptAdde = pRct->GetXYPoint(FALSE);
				ptAdds = ptAdde.Rotate(ang,0.1);

				CCl_Ele * pAdd = new CCl_Ele(ptAdds,ptAdde);
				pAdd->SetProperty(pHead,MODE_PROPERTY_BOTH);
				pHead->Insert(pAdd);

				ptHeads = ptAdds.Rotate(ang,appnor-0.1);
				pHead->SetXYPoint(ptAdds);
				pHead->SetXYPoint(ptHeads,FALSE);
				pHead->GetPre()->SetXYPoint(ptHeads,FALSE);
				SetHomeStartPoint(ptHeads);
			}break;
			case MOVE_ARC_CW:
			{
				double rad = pHeadNext->GetRadius();
				ang = pHeadNext->GetAngle(TRUE);
				CDPoint ptc;
				if(dir == OFFSET_LEFT)
					ptc = pHeadNext->GetElement()->GetOriginPoint().Rotate(ang,rad+radapp);
				else
					ptc = pHeadNext->GetElement()->GetOriginPoint().Rotate(ang,rad-radapp);
				pte = pHeadNext->GetXYPoint(FALSE);
				double ea = ptc.Angle(pte);
				double sa = ea - (PI / 2.);
				pRct = new CCl_Ele(MOVE_ARC_CCW,COLOR_RED,ptc,radapp,sa,ea);
				pRct->SetProperty(pHead,MODE_PROPERTY_BOTH_NOTCOLOR);
				pHead->Insert(pRct);
				CDPoint ptAdde,ptAdds,ptHeads;
				ptAdde = pRct->GetXYPoint(FALSE);
				ptAdds = ptAdde.Rotate(ang,0.1);

				CCl_Ele * pAdd = new CCl_Ele(ptAdds,ptAdde);
				pAdd->SetProperty(pHead,MODE_PROPERTY_BOTH);
				pHead->Insert(pAdd);

				ptHeads = ptAdds.Rotate(ang,appnor-0.1);
				pHead->SetXYPoint(ptAdds);
				pHead->SetXYPoint(ptHeads,FALSE);
				pHead->GetPre()->SetXYPoint(ptHeads,FALSE);
				SetHomeStartPoint(ptHeads);
			}break;
			case MOVE_ARC_CCW:
			{
				double rad = pHeadNext->GetRadius();
				ang = pHeadNext->GetAngle(TRUE);
				CDPoint ptc;
				if(dir == OFFSET_LEFT)
					ptc = pHeadNext->GetElement()->GetOriginPoint().Rotate(ang,rad-radapp);
				else
					ptc = pHeadNext->GetElement()->GetOriginPoint().Rotate(ang,rad+radapp);
				pte = pHeadNext->GetXYPoint(FALSE);
				double ea = ptc.Angle(pte);
				double sa = ea + (PI / 2.);
				pRct = new CCl_Ele(MOVE_ARC_CW,COLOR_RED,ptc,radapp,sa,ea);
				pRct->SetProperty(pHead,MODE_PROPERTY_BOTH_NOTCOLOR);
				pHead->Insert(pRct);
				CDPoint ptAdde,ptAdds,ptHeads;
				ptAdde = pRct->GetXYPoint(FALSE);
				ptAdds = ptAdde.Rotate(ang,0.1);

				CCl_Ele * pAdd = new CCl_Ele(ptAdds,ptAdde);
				pAdd->SetProperty(pHead,MODE_PROPERTY_BOTH);
				pHead->Insert(pAdd);

				ptHeads = ptAdds.Rotate(ang,appnor-0.1);
				pHead->SetXYPoint(ptAdds);
				pHead->SetXYPoint(ptHeads,FALSE);
				pHead->GetPre()->SetXYPoint(ptHeads,FALSE);
				SetHomeStartPoint(ptHeads);
			}break;
		}
	}
*/

// 끝점
	CCl_Ele * pTail,* pOrgTail,* pRct;
	pTail = GetLastIndi(no);
	pOrgTail = GetTail();
	pTail->SetXYPoint(pOrgTail->GetXYPoint());

		switch(pTail->GetMoveType())
		{
			case MOVE_LINE:
			{
				pt = pTail->GetElement()->GetPointLength(-rctext,FALSE);
				pTail->SetXYPoint(pt);
				ang = pTail->GetAngle();
				pte = pt.Rotate((ang + angper),rctnor);
			}break;
			case MOVE_ARC_CW:
			{
				pt = pTail->GetElement()->GetPointLength(-rctext,FALSE);
				ang = pTail->GetElement()->GetOriginPoint().Angle(pt);
				double rad = pTail->GetElement()->GetRadius();
				if(dir == OFFSET_LEFT)
					pte = pTail->GetElement()->GetOriginPoint().Rotate(ang,rad+rctnor);
				else
					pte = pTail->GetElement()->GetOriginPoint().Rotate(ang,rad-rctnor);
			}break;
			case MOVE_ARC_CCW:
			{
				pt = pTail->GetElement()->GetPointLength(-rctext,FALSE);
				ang = pTail->GetElement()->GetOriginPoint().Angle(pt);
				double rad = pTail->GetElement()->GetRadius();
				if(dir == OFFSET_LEFT)
					pte = pTail->GetElement()->GetOriginPoint().Rotate(ang,rad-rctnor);
				else
					pte = pTail->GetElement()->GetOriginPoint().Rotate(ang,rad+rctnor);
			}break;
		}
		pRct = new CCl_Ele(pt,pte);
		pRct->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
		pRct->SetColor(pTail->GetColorNo());
		pTail->Insert(pRct);
		SetHomeEndPoint(pte);

/*	if(RctType == 0)
	{
		switch(pTail->GetMoveType())
		{
			case MOVE_LINE:
			{
				pt = pTail->GetElement()->GetPointLength(-rctext,FALSE);
				pTail->SetXYPoint(pt);
				ang = pTail->GetAngle();
				pte = pt.Rotate((ang + angper),rctnor);
			}break;
			case MOVE_ARC_CW:
			{
				pt = pTail->GetElement()->GetPointLength(-rctext,FALSE);
				ang = pTail->GetElement()->GetOriginPoint().Angle(pt);
				double rad = pTail->GetElement()->GetRadius();
				if(dir == OFFSET_LEFT)
					pte = pTail->GetElement()->GetOriginPoint().Rotate(ang,rad+rctnor);
				else
					pte = pTail->GetElement()->GetOriginPoint().Rotate(ang,rad-rctnor);
			}break;
			case MOVE_ARC_CCW:
			{
				pt = pTail->GetElement()->GetPointLength(-rctext,FALSE);
				ang = pTail->GetElement()->GetOriginPoint().Angle(pt);
				double rad = pTail->GetElement()->GetRadius();
				if(dir == OFFSET_LEFT)
					pte = pTail->GetElement()->GetOriginPoint().Rotate(ang,rad-rctnor);
				else
					pte = pTail->GetElement()->GetOriginPoint().Rotate(ang,rad+rctnor);
			}break;
		}
		pRct = new CCl_Ele(pt,pte);
		pRct->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
		pRct->SetColor(pTail->GetColorNo());
		pTail->Insert(pRct);
		SetHomeEndPoint(pte);
	}
	else
	{ // 끝 라운딩
		CDPoint ptc;
		switch(pTail->GetMoveType())
		{
			case MOVE_LINE:
			{
				ang = pTail->GetAngle(TRUE);
				if(dir == OFFSET_LEFT)
					ang += (PI/2.);
				else
					ang -= (PI/2.);

				ptc = pTail->GetXYPoint().Rotate(ang,radrct);
				pte = pTail->GetXYPoint();
				double sa = ptc.Angle(pte);

				if(dir == OFFSET_LEFT)
					pRct = new CCl_Ele(MOVE_ARC_CCW,COLOR_RED,ptc,radrct,sa,sa+(PI / 2.));
				else
					pRct = new CCl_Ele(MOVE_ARC_CW,COLOR_RED,ptc,radrct,sa,sa-(PI / 2.));

				pRct->SetProperty(pTail,MODE_PROPERTY_BOTH_NOTCOLOR);
				pTail->Insert(pRct);
				CDPoint ptAdde,ptAdds,ptTaile;
				ptAdds = pRct->GetXYPoint();
				ptAdde = ptAdds.Rotate(ang,0.1);

				CCl_Ele * pAdd = new CCl_Ele(ptAdds,ptAdde);
				pAdd->SetProperty(pTail,MODE_PROPERTY_BOTH);
				pRct->Insert(pAdd);

				ptTaile = ptAdde.Rotate(ang,rctnor-0.1);

				pRct = new CCl_Ele(ptAdde,ptTaile);
				pRct->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
				pRct->SetColor(pTail->GetColorNo());
				pRct->SetTaperAngle(0);
				pAdd->Insert(pRct);
				SetHomeEndPoint(ptTaile);
			}break;
			case MOVE_ARC_CW:
			{
				double rad = pTail->GetRadius();
				ang = pTail->GetAngle(FALSE);
				pte = pTail->GetXYPoint();
				ptc = pte.Rotate(ang,radrct);
				double sa = ptc.Angle(pte);

				if(dir == OFFSET_LEFT)
					pRct = new CCl_Ele(MOVE_ARC_CCW,COLOR_RED,ptc,radrct,sa,sa+(PI / 2.));
				else
					pRct = new CCl_Ele(MOVE_ARC_CW,COLOR_RED,ptc,radrct,sa,sa-(PI / 2.));
				pRct->SetProperty(pTail,MODE_PROPERTY_BOTH_NOTCOLOR);
				pTail->Insert(pRct);
				CDPoint ptAdde,ptAdds,ptTaile;
				ptAdds = pRct->GetXYPoint();
				ptAdde = ptAdds.Rotate(ang,0.1);

				CCl_Ele * pAdd = new CCl_Ele(ptAdds,ptAdde);
				pAdd->SetProperty(pTail,MODE_PROPERTY_BOTH);
				pAdd->SetMoveType(MOVE_LINE);
				pRct->Insert(pAdd);

				ptTaile = ptAdde.Rotate(ang,rctnor-0.1);

				pRct = new CCl_Ele(ptAdde,ptTaile);
				pRct->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
				pRct->SetColor(pTail->GetColorNo());
				pRct->SetTaperAngle(0);
				pAdd->Insert(pRct);
				SetHomeEndPoint(ptTaile);
			}break;
			case MOVE_ARC_CCW:
			{
				double rad = pTail->GetRadius();
				ang = pTail->GetAngle(FALSE);
				pte = pTail->GetXYPoint();
				ptc = pte.Rotate(ang,radrct);
				double sa = ptc.Angle(pte);

				if(dir == OFFSET_LEFT)
					pRct = new CCl_Ele(MOVE_ARC_CCW,COLOR_RED,ptc,radrct,sa,sa+(PI / 2.));
				else
					pRct = new CCl_Ele(MOVE_ARC_CW,COLOR_RED,ptc,radrct,sa,sa-(PI / 2.));
				pRct->SetProperty(pTail,MODE_PROPERTY_BOTH_NOTCOLOR);
				pTail->Insert(pRct);
				CDPoint ptAdde,ptAdds,ptTaile;
				ptAdds = pRct->GetXYPoint();
				ptAdde = ptAdds.Rotate(ang,0.1);

				CCl_Ele * pAdd = new CCl_Ele(ptAdds,ptAdde);
				pAdd->SetProperty(pTail,MODE_PROPERTY_BOTH);
				pAdd->SetMoveType(MOVE_LINE);
				pRct->Insert(pAdd);

				ptTaile = ptAdde.Rotate(ang,rctnor-0.1);

				pRct = new CCl_Ele(ptAdde,ptTaile);
				pRct->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
				pRct->SetColor(pTail->GetColorNo());
				pRct->SetTaperAngle(0);
				pAdd->Insert(pRct);
				SetHomeEndPoint(ptTaile);
			}break;
		}
	}
*/
}

CCl_Ele * CCl_Group::SetLeadInOut(int no)
{
	CCl_Ele * pHeadEle,* pTail,* pAdd;
	pHeadEle = GetAtIndi(no,0); 
	if(!pHeadEle->m_pNext)
		return NULL;
	if(!pHeadEle->m_pNext->m_pNext)
		return NULL;

	pAdd = GetApproachVerticalty(no,pHeadEle->m_pNext,pHeadEle->m_pNext->m_pNext);
	double esc = GetCondition()->GetApproachEscapeHole(no);
	if(esc > 0)
	{
		pHeadEle->AddCircle(esc,-1,true);
	}

 	pTail = SetRetractVerticalty(no);
	 esc = GetCondition()->GetRctractEscapeHole(no);
	if(esc > 0)
	{
		pTail->AddCircle(esc,-1,false);
	}

//2차 가공부터 수직 값이 있을때 시작점 변경
	if((pAdd) && (no > 0))
	{
		CCl_Ele * pEleNew;
		pEleNew = pHeadEle->m_pNext;
		pHeadEle->m_pNext = pHeadEle->m_pNext->m_pNext;
		pHeadEle->m_pNext->m_pReverse = pHeadEle;
		pHeadEle->SetXYPoint(pEleNew->GetXYPoint());
		pHeadEle->SetTaperAngle(pEleNew->GetTaperAngle());
		pHeadEle->m_pNext->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(no)+CODE_DIR_COM_CANCEL,TYPE_APPROACH);
		pEleNew->m_pNext = NULL;
		delete pEleNew;
	}
	return pTail;
}


/////////////////////////////////////////////////////////////////////////////////
//////////  원호로 접근할때 1/4
CCl_Ele * CCl_Group::SetApproachArc(int no,CDPoint ptStart,CCl_Ele * pOrg,CCl_Ele * pNext,int nType)
{
	double angNor,srad;

	CCl_Ele * pEleApr=NULL;
	double rad = m_pWireSetInfo->GetAppRadius(no,g_radCornerRound(),srad);

	double angEnd;
	CDPoint ptCen;
	int gcode;
	if(pNext->GetMoveType() == MOVE_LINE)
	{  // 직선 일때
		CDPoint pts,pte;
		angNor = pNext->GetAngle(TRUE);
		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
		{ // 왼쪽 옵셋
			angNor = angNor + ( PI / 2.);
			angEnd = angNor + ( PI / 2.);
			gcode = MOVE_ARC_CCW;
			ptCen = pOrg->GetXYPoint().Rotate(angNor,rad);
		}
		else /*if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)*/
		{ // 오른쪽 옵셋
			angNor = angNor - ( PI / 2.);
			angEnd = angNor - ( PI / 2.);
			gcode = MOVE_ARC_CW;
			ptCen = pOrg->GetXYPoint().Rotate(angNor,rad);
		}
		pte = pOrg->GetXYPoint();
		pts = ptCen.Rotate(angEnd,rad);
		pEleApr = new CCl_Ele(gcode,pOrg->GetColor(),ptCen,rad,pts,pte);

		pEleApr->SetProperty(no,m_pWireSetInfo);
		pEleApr->SetMoveType(gcode);
	}
	else if(pNext->GetMoveType() >= MOVE_ARC_CW)
	{ // 시계 방향 일때
		CDPoint pt1,pt2;
		angNor = pNext->GetCenterPoint().Angle(pOrg->GetXYPoint());
		pt1 = pOrg->GetXYPoint().Rotate(angNor,rad);
		pt2 = pOrg->GetXYPoint().Rotate(angNor+PI,rad);
		BOOL bRvs = FALSE;
		if(pt1.Length(ptStart) < pt2.Length(ptStart))
			ptCen = pt1;
		else
		{
			ptCen = pt2;
			bRvs = TRUE;
		}

		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)  // 왼쪽 옵셋
		{
			if(!bRvs)
				angEnd = angNor + ( PI / 2.);
			else
				angEnd = angNor - ( PI / 2.);
			gcode = MOVE_ARC_CCW;
		}
		else /*if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)  // 오른쪽 옵셋*/
		{
			if(!bRvs)
				angEnd = angNor - ( PI / 2.);
			else
				angEnd = angNor + ( PI / 2.);
			gcode = MOVE_ARC_CW;
		}
		pt1 = ptCen.Rotate(angEnd,rad);
		pt2 = pOrg->GetXYPoint();
		pEleApr = new CCl_Ele(gcode,pOrg->GetColor(),ptCen,rad,pt1,pt2);
	}
	if(pEleApr)
	{
		pEleApr->SetProperty(pNext);
		pEleApr->SetCLType(INSERT_APP_ROUND);
		pEleApr->SetColor(COLOR_APP_ROUND);
	}
	return pEleApr;
}

/////////////////////////////////////////////////////////////////////////////////
//////////  원호로 접근할때 1/4
CCl_Ele * CCl_Group::SetApproachArcHalf(int no,CDPoint ptStart,CCl_Ele * pOrg,CCl_Ele * pNext)
{
	CCl_Ele * pEleApr = new CCl_Ele();
	double angNor,srad,rad;
	CDPoint ptCen;
	rad = m_pWireSetInfo->GetAppRadius(no,g_radCornerRound(),srad);
//	double angEnd;
	if(pNext->GetMoveType() == MOVE_LINE)
	{  // 직선 일때
//		pEleApr->SetRadius(rad);
		angNor = pOrg->GetXYPoint().Angle(pNext->GetXYPoint());
		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
		{ // 왼쪽 옵셋
			angNor = angNor + ( PI / 2.);
			pEleApr->SetMoveType(MOVE_ARC_CCW);
		}
		else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
		{ // 오른쪽 옵셋
			angNor = angNor - ( PI / 2.);
			pEleApr->SetMoveType(MOVE_ARC_CW);
		}

		ptCen = pOrg->GetXYPoint().Rotate(angNor,pEleApr->GetRadius());
		pEleApr->SetXYPoint(pEleApr->GetCenterPoint().Rotate(angNor,pEleApr->GetRadius()));
	}
	else if(pNext->GetMoveType() == MOVE_ARC_CW)
	{ // 시계 방향 일때
		double angEnd;
		CDPoint pt1,pt2;
		angNor = pEleApr->GetCenterPoint().Angle(pOrg->GetXYPoint());
		pt1 = pOrg->GetXYPoint().Rotate(angNor,pEleApr->GetRadius());
		pt2 = pOrg->GetXYPoint().Rotate(angNor+PI,pEleApr->GetRadius());
		BOOL bRvs = FALSE;
		if(pt1.Length(ptStart) < pt2.Length(ptStart))
			ptCen = pt1;
		else
		{
			ptCen = pt2;
			bRvs = TRUE;
		}

		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)  // 왼쪽 옵셋
		{
			if(bRvs)
				angEnd = angNor - PI;
			else
				angEnd = angNor;
			pEleApr->SetXYPoint(pEleApr->GetCenterPoint().Rotate(angEnd,pEleApr->GetRadius()));
			pEleApr->SetMoveType(MOVE_ARC_CCW);
		}
		else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)  // 오른쪽 옵셋
		{
			if(bRvs)
				angEnd = angNor + PI;
			else
				angEnd = angNor;
			pEleApr->SetXYPoint(pEleApr->GetCenterPoint().Rotate(angEnd,pEleApr->GetRadius()));
			pEleApr->SetMoveType(MOVE_ARC_CW);
		}
	}
	else if(pNext->GetMoveType() == MOVE_ARC_CCW)
	{ // 반 시계 방향 일때
		double angEnd;
		CDPoint pt1,pt2;
		rad = pNext->GetRadius()*0.7;
		angNor = pEleApr->GetCenterPoint().Angle(pOrg->GetXYPoint());
		pt1 = pOrg->GetXYPoint().Rotate(angNor,pEleApr->GetRadius());
		pt2 = pOrg->GetXYPoint().Rotate(angNor+PI,pEleApr->GetRadius());
		BOOL bRvs = FALSE;
		if(pt1.Length(ptStart) < pt2.Length(ptStart))
			ptCen = pt1;
		else
		{
			ptCen = pt2;
			bRvs = TRUE;
		}

		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)  // 왼쪽 옵셋
		{
			if(bRvs)
				angEnd = angNor + PI;
			else
				angEnd = angNor;
			pEleApr->SetXYPoint(pEleApr->GetCenterPoint().Rotate(angEnd,pEleApr->GetRadius()));
			pEleApr->SetMoveType(MOVE_ARC_CCW);
		}
		else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)  // 오른쪽 옵셋
		{
			if(bRvs)
				angEnd = angNor - PI;
			else
				angEnd = angNor;
			pEleApr->SetXYPoint(pEleApr->GetCenterPoint().Rotate(angEnd,pEleApr->GetRadius()));
			pEleApr->SetMoveType(MOVE_ARC_CW);
		}
	}
	return pEleApr;
}


void CCl_Group::MakeAppBridgeType(int no,int dir,CCl_Ele * pOrg,CCl_Ele * p1st)
{
	CCl_Ele * pEleNew;
	double srad,rad;
	rad = m_pWireSetInfo->GetAppRadius(no,g_radCornerRound(),srad);
	if(rad == 0.) return;

	int nType;
	nType = m_pWireSetInfo->GetApproachType(no);
	switch (nType)
	{
		case APPROACH_TYPE_ROUND:	
		{
//  접근
			pEleNew = SetApproachArc(no,pOrg->GetXYPoint(FALSE),pOrg,p1st,2);
			pOrg->Insert(pEleNew);
			break;
		}
		case APPROACH_TYPE_HALF:
		{ // 접근 
			pEleNew = SetApproachAirHoleType_0(dir,rad,srad,pOrg->GetXYPoint(),pOrg,p1st,g_RateAppHole()/100);
			pOrg->Insert(pEleNew);

			if(srad > 0)
			{
				CCl_Ele * pElepre;
				pElepre = pEleNew->Fillet(p1st,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
				if(pElepre)
				{
					pEleNew->Insert(pElepre);
				}
			}
			if(m_pWireSetInfo->GetPathType() != PATH_PUNCH)
			{ // 펀치가 아니고 혹 파기면 
				if(m_pWireSetInfo->IsApproachAngle(no) == FALSE)
				{
					double appExeLng = m_pWireSetInfo->GetAppExtLength(no);
					CDPoint pt = pEleNew->GetPointLength(-appExeLng,TRUE);
					pEleNew->Repleace(pt,TRUE);
				}
			}
		}break;
		case APPROACH_TYPE_FULL:
		{ // 접근 
			pEleNew = SetApproachAirHoleType_2(dir,rad,srad,pOrg->GetXYPoint(),pOrg,p1st);
			pOrg->Insert(pEleNew);

			if(srad > 0)
			{
				CCl_Ele * pElepre;
				pElepre = pEleNew->Fillet(p1st,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
				if(pElepre)
				{
					pEleNew->Insert(pElepre);
				}
			}
		}break;
		case APPROACH_TYPE_FILLET:
		{ // 접근 
			if(m_pWireSetInfo->GetAppEdgeType() == NORMAL_CUT)
			{ // 수직으로 접근
				pEleNew = pOrg->Fillet(p1st,COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),-179,179,FALSE);
				memset(pEleNew->GetProperty()->strMisc,0,sizeof(pEleNew->GetProperty()->strMisc));
				memset(pEleNew->GetProperty()->strCommand,0,sizeof(pEleNew->GetProperty()->strCommand));
				pOrg->Insert(pEleNew);
///////////////////////////////
// 반원으로 진입시 기계에서 왜곡 현상이 일어나 1블록 추가한다 2017/02/16
				CDPoint pt = pOrg->GetPointLength(0.3,FALSE);
				pEleNew = new CCl_Ele(pOrg);
				pEleNew->SetXYPoint(pt,FALSE);
				memset(pEleNew->GetProperty()->strMisc,0,sizeof(pEleNew->GetProperty()->strMisc));
				memset(pEleNew->GetProperty()->strCommand,0,sizeof(pEleNew->GetProperty()->strCommand));
				pOrg->Insert(pEleNew);
////////////////////////////////////
			}
			else
			{
/*
  			CDPoint pt;
				pOrg = GetAtIndi(no,GetSizeIndi(no)-3);
				p1st = pOrg->m_pNext;
				p2nd = GetAtIndi(no,noStart+2);
				pEleNew = pOrg->Fillet_Indi(1,rad,m_pWireSetInfo->GetOffsetDir(no),pOrg,p1st,p2nd,-180.,180,pt);

				if(pEleNew)
				{
					pEleNew->SetTaperAngle(m_pWireSetInfo->GetTaperAngle(no,FALSE));
					pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(no)+CODE_DIR_COM_CANCEL,FALSE);
					double a1;
					pOrg = GetAtIndi(no,noStart);
//						a1 = pOrg->GetXYPoint().Angle(pEleNew->GetCenterPoint());
					a1 = pEleNew->GetCenterPoint().Angle(p1st->GetXYPoint());
					pt = pEleNew->GetCenterPoint().Rotate(a1,pEleNew->GetRadius());
					pOrg = pOrg->m_pNext;
					pOrg->SetXYPoint(pt);

					pEleNew->m_pNext = pOrg->m_pNext;
					pOrg->m_pNext = pEleNew;
				}
*/			}
			break;
		}
	}  // switch
}
void CCl_Group::MakeRetractBridgeType(int no,int dir,CCl_Ele * pOrg,CCl_Ele * p1st)
{
	double srad,rad;
	CCl_Ele * pEleNew;
	rad = m_pWireSetInfo->GetAppRadius(no,g_radCornerRound(),srad);
	switch (m_pWireSetInfo->GetRetractType(no))
	{
		case RETRACT_TYPE_ROUND:	
		{// 빠짐
			pEleNew = SetRetractArc(no,pOrg->GetXYPoint(FALSE),pOrg,p1st);
			pOrg->Insert(pEleNew);
			pEleNew->m_pNext->SetXYPoint(pEleNew->GetXYPoint(),FALSE);
		}break;
		case RETRACT_TYPE_HALF:
		{			// 빠짐
			BOOL rvs = FALSE;
			if(m_pWireSetInfo->GetRctNorLength(no) < 0)
				rvs = TRUE;
			pEleNew = SetRetractAirHoleType_0(dir,fabs(rad),fabs(srad),pOrg->GetXYPoint(TRUE),pOrg,p1st,g_RateAppHole()/100,rvs);
			pOrg->Insert(pEleNew);
			if(srad > 0)
			{
				CCl_Ele * pElepre;
				pElepre = pOrg->Fillet(pEleNew,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
				if(pElepre)
				{
					pOrg->Insert(pElepre);
				}
			}
			if(m_pWireSetInfo->GetPathType() != PATH_PUNCH)
			{ // 펀치가 아니고 혹 파기면 
				if(m_pWireSetInfo->IsApproachAngle(no) == FALSE)
				{
					double appExeLng = m_pWireSetInfo->GetRctExtLength(no);
					if(appExeLng != 0)
					{
						CDPoint pt = pEleNew->GetPointLength(appExeLng,FALSE);
						pEleNew->Repleace(pt,FALSE);
					}

					appExeLng = m_pWireSetInfo->GetRctNorLength(no);
					if(appExeLng != 0)
					{
						double ang = pEleNew->GetAngle(FALSE);
						CDPoint pt = pEleNew->GetCenterPoint().Rotate(ang,pEleNew->GetRadius() - appExeLng);
						pEleNew->m_pNext->Repleace(pt,FALSE);
					}
				}
				else
				{
					double appExeLng = m_pWireSetInfo->GetRctExtLengthAbs(no);
					if(appExeLng != 0)
					{
						CDPoint pt = pEleNew->GetPointLength(appExeLng,FALSE);
						pEleNew->Repleace(pt,FALSE);
					}

					appExeLng = m_pWireSetInfo->GetRctNorLength(no);
					if(appExeLng != 0)
					{
						double ang = pEleNew->GetAngle(FALSE);
						CDPoint pt = pEleNew->GetCenterPoint().Rotate(ang,pEleNew->GetRadius() - appExeLng);
						pEleNew->m_pNext->Repleace(pt,FALSE);
					}
				}
			} 
		}break;
		case RETRACT_TYPE_FILLET:
		{				// 빠짐
			if(m_pWireSetInfo->GetAppEdgeType() == NORMAL_CUT)
			{ // 수직으로 접근
				pEleNew = pOrg->Fillet(p1st,COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),-179,179,FALSE);
				pOrg->Insert(pEleNew);
				CDPoint pt;
				CCl_Ele * pAdd;
				pAdd = new CCl_Ele(pEleNew->m_pNext);
				pt = pEleNew->m_pNext->GetPointLength(0.3,TRUE);
				pAdd->SetXYPoint(pt,TRUE);
				pAdd->SetProperty(pEleNew,MODE_PROPERTY_ONLY);
				pEleNew->Insert(pAdd);
			}
			else
			{
/*  				CDPoint pt;
					pOrg = GetAtIndi(no,GetSizeIndi(no));
					pOrg = GetAtIndi(no,GetSizeIndi(no)-3);
					p1st = pOrg->m_pNext;
//					if(no >= 1) noStart++;
					p2nd = GetAtIndi(no,noStart+3);
					pEleNew = pOrg->Fillet_Indi(COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),pOrg,p1st,p2nd,-179.,179,pt);
					if(pEleNew)
					{
						pEleNew->SetTaperAngle(m_pWireSetInfo->GetTaperAngle(no,FALSE));
						pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(no)+CODE_DIR_COM_CANCEL);
						double a1;
						pOrg = GetAtIndi(no,noStart);
//						a1 = pOrg->GetXYPoint().Angle(pEleNew->GetCenterPoint());
						a1 = pEleNew->GetCenterPoint().Angle(p1st->GetXYPoint());
						pt = pEleNew->GetCenterPoint().Rotate(a1,pEleNew->GetRadius());
						pEleNew->SetXYPoint(pt);
						p1st->SetXYPoint(pEleNew->GetIJPoint());

						pEleNew->m_pNext = p1st->m_pNext;
						p1st->m_pNext = pEleNew;

					}
*/			}
			break;
		}
		default: break;
	}
}

CCl_Ele *  CCl_Group::CreateLeadAppFillet(int noCut)
{
	double rad,srad;
	int no;
	if(noCut >= GetCondition()->GetCutNoGrid())
		no = noCut % (GetCondition()->GetCutNoGrid()-1);
	else
		no = noCut;
/*	if(GetCondition()->GetCutNoGrid() > 1)
		no = noCut % (GetCondition()->GetCutNoGrid()-1);
	else
		no = GetCondition()->GetCutNoGrid()-1;
*/
	CCl_Ele * pOrg,* p1st,* pEleNew;
	pEleNew = NULL;
	if(GetSizeIndi(no) < 3) return NULL;
	rad = m_pWireSetInfo->GetAppRadius(no,g_radCornerRound(),srad);

	int dir;
	if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_ON)
	{//녹이기 일때는 가공방향으로 한다
		dir	= m_pWireSetInfo->GetTurnType();
		dir++;
	}
	else
		dir = m_pWireSetInfo->GetOffsetDir(no);
	int nType;
	if(rad != 0.)
	{
		pOrg = Find_App_Retract_Ele(noCut,TYPE_APPROACH);
//		if(m_pWireSetInfo->GetAppNorLength(no) != 0)
//			pOrg = pOrg->m_pNext;
		p1st = pOrg->m_pNext;
		nType = m_pWireSetInfo->GetApproachType(no);
		switch (nType)
		{
			case APPROACH_TYPE_ROUND:	
			{
	//  접근
				pEleNew = SetApproachArc(no,pOrg->GetXYPoint(FALSE),pOrg,p1st,2);
				pOrg->Insert(pEleNew);
				break;
			}
			case APPROACH_TYPE_HALF:
			{ // 접근 
				pEleNew = SetApproachAirHoleType_0(dir,rad,srad,pOrg->GetXYPoint(),pOrg,p1st,g_RateAppHole()/100);
				pOrg->Insert(pEleNew);
				if(p1st->GetMoveType() > MOVE_ARC_CCW)
				{
	//				((CLWPolyLine*)p1st->GetElement())->RemovePoint(&pEleNew->GetPoint(FALSE),TRUE);
				}

				if(srad > 0)
				{
					CCl_Ele * pElepre;
					pElepre = pEleNew->Fillet(p1st,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
					if(pElepre)
					{
						pEleNew->Insert(pElepre);
					}
				}
				if(m_pWireSetInfo->GetPathType() != PATH_PUNCH)
				{ // 펀치가 아니고 혹 파기면 
					if(m_pWireSetInfo->IsApproachAngle(no) == FALSE)
					{
						double appExeLng = m_pWireSetInfo->GetAppExtLength(no);
						CDPoint pt = pEleNew->GetPointLength(-appExeLng,TRUE);
						pEleNew->Repleace(pt,TRUE);
					}
				}
			}break;
			case APPROACH_TYPE_FULL:
			{ // 접근 
				pEleNew = SetApproachAirHoleType_2(dir,rad,srad,pOrg->GetXYPoint(),pOrg,p1st);
				pOrg->Insert(pEleNew);

				if(srad > 0)
				{
					CCl_Ele * pElepre;
					pElepre = pEleNew->Fillet(p1st,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
					if(pElepre)
					{
						pEleNew->Insert(pElepre);
					}
				}
			}break;
			case APPROACH_TYPE_FILLET:
			{ // 접근 
				if(m_pWireSetInfo->GetAppEdgeType() == NORMAL_CUT)
				{ // 수직으로 접근
					double lngext,lngnor,ang;
					lngext = GetCondition()->GetAppExtLength_Open(no);
					lngnor = GetCondition()->GetAppNorLength(no);
					if(fabs(lngnor) > ZERO)
					{
//						pOrg = pOrg->m_pNext;
//						p1st = p1st->m_pNext;
					}
					CDPoint pt;
					ang = p1st->GetAngle(FALSE);
					pt = p1st->GetPoint(TRUE);
					pt = pt.Rotate(ang,lngext);
					p1st->SetXYPoint(pt,FALSE);
					pOrg->SetXYPoint(pt,TRUE);
					pEleNew = pOrg->Fillet(p1st,COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),-179,179,FALSE);
					if(pEleNew)
					{
						pEleNew->SetProperty(noCut,GetCondition());
						memset(pEleNew->GetProperty()->strMisc,0,sizeof(pEleNew->GetProperty()->strMisc));
						memset(pEleNew->GetProperty()->strCommand,0,sizeof(pEleNew->GetProperty()->strCommand));
						pOrg->Insert(pEleNew);
					}
///////////////////////////////
// 반원으로 진입시 기계에서 왜곡 현상이 일어나 1블록 추가한다 2017/02/16
					if(fabs(lngnor) < ZERO)
					{
						pt = pOrg->GetPointLength(0.2,FALSE);
						pEleNew = new CCl_Ele(pOrg);
						pEleNew->SetXYPoint(pt,FALSE);
						pEleNew->SetProperty(noCut,GetCondition());
						memset(pEleNew->GetProperty()->strMisc,0,sizeof(pEleNew->GetProperty()->strMisc));
						memset(pEleNew->GetProperty()->strCommand,0,sizeof(pEleNew->GetProperty()->strCommand));
						pOrg->Insert(pEleNew);
					}
////////////////////////////////////
				}
				else
				{
/*
  				CDPoint pt;
					pOrg = GetAtIndi(no,GetSizeIndi(no)-3);
					p1st = pOrg->m_pNext;
					p2nd = GetAtIndi(no,noStart+2);
					pEleNew = pOrg->Fillet_Indi(1,rad,m_pWireSetInfo->GetOffsetDir(no),pOrg,p1st,p2nd,-180.,180,pt);

					if(pEleNew)
					{
						pEleNew->SetTaperAngle(m_pWireSetInfo->GetTaperAngle(no,FALSE));
						pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(no)+CODE_DIR_COM_CANCEL);
						double a1;
						pOrg = GetAtIndi(no,noStart);
//						a1 = pOrg->GetXYPoint().Angle(pEleNew->GetCenterPoint());
						a1 = pEleNew->GetCenterPoint().Angle(p1st->GetXYPoint());
						pt = pEleNew->GetCenterPoint().Rotate(a1,pEleNew->GetRadius());
						pOrg = pOrg->m_pNext;
						pOrg->SetXYPoint(pt);

						pEleNew->m_pNext = pOrg->m_pNext;
						pOrg->m_pNext = pEleNew;
					}
*/			}
				break;
				case APPROACH_TYPE_PROTRUSION:
				{
					CDPoint pto = pOrg->GetPointLength(srad,FALSE);
					CDPoint ptn = p1st->GetPointLength(rad,TRUE);
					pEleNew = new CCl_Ele(pOrg,pto,ptn);
					pEleNew->SetCLType(INSERT_APP_AIRHOLE);
					pEleNew->SetColor(COLOR_UNDEL_OMOK);
					pOrg->Insert(pEleNew);
//					pEleNew->SetXYPoint(pt,FALSE);
					memset(pEleNew->GetProperty()->strMisc,0,sizeof(pEleNew->GetProperty()->strMisc));
					memset(pEleNew->GetProperty()->strCommand,0,sizeof(pEleNew->GetProperty()->strCommand));
				}break;
			}
		}  // switch
	}  // if radius
	return pEleNew;
}

CCl_Ele *  CCl_Group::CreateLeadRctFillet(int noCut)
{
	double srad,rad;
	CCl_Ele * pOrg,* p1st,* pEleNew;
	pEleNew = NULL;
	int dir,no;
	if(noCut >= GetCondition()->GetCutNoGrid())
		no = noCut % (GetCondition()->GetCutNoGrid()-1);
	else
		no = noCut;
	if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_ON)
	{//녹이기 일때는 가공방향으로 한다
		dir	= m_pWireSetInfo->GetTurnType();
		dir++;
	}
	else
		dir = m_pWireSetInfo->GetOffsetDir(no);
	rad = m_pWireSetInfo->GetRctRadius(no,g_radCornerRound(),srad);
	if(rad != 0.)
	{
		p1st = Find_App_Retract_Ele(noCut,TYPE_RETRACT);
		if(p1st == NULL) return NULL;
		pOrg = p1st->m_pReverse;
		switch (m_pWireSetInfo->GetRetractType(no))
		{
			case RETRACT_TYPE_ROUND:	
			{// 빠짐
				pEleNew = SetRetractArc(no,pOrg->GetXYPoint(FALSE),pOrg,p1st);
				pOrg->Insert(pEleNew);
				pEleNew->m_pNext->SetXYPoint(pEleNew->GetXYPoint(),FALSE);
			}break;
			case RETRACT_TYPE_HALF:
			{			// 빠짐
				BOOL rvs = FALSE;
				if(m_pWireSetInfo->GetRctNorLength(no) < 0)
					rvs = TRUE;
				pEleNew = SetRetractAirHoleType_0(dir,fabs(rad),fabs(srad),pOrg->GetXYPoint(TRUE),pOrg,p1st,g_RateAppHole()/100,rvs);
				ASSERT(pEleNew);
				if(pOrg->GetMoveType() > MOVE_ARC_CCW)
				{
					((CLWPolyLine*)pOrg->GetElement())->RemovePoint(&pEleNew->GetPoint(TRUE),FALSE);
				}

				pOrg->Insert(pEleNew);
				if(srad > 0)
				{
					CCl_Ele * pElepre;
					pElepre = pOrg->Fillet(pEleNew,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
					if(pElepre)
					{
						pOrg->Insert(pElepre);
					}
				}
				if(m_pWireSetInfo->GetPathType() != PATH_PUNCH)
				{ // 펀치가 아니고 혹 파기면 
					if(m_pWireSetInfo->IsApproachAngle(no) == FALSE)
					{
						double appExeLng = m_pWireSetInfo->GetRctExtLength(no);
						if(appExeLng != 0)
						{
							CDPoint pt = pEleNew->GetPointLength(appExeLng,FALSE);
							pEleNew->Repleace(pt,FALSE);
						}

						appExeLng = m_pWireSetInfo->GetRctNorLength(no);
						if(appExeLng != 0)
						{
							double ang = pEleNew->GetAngle(FALSE);
							CDPoint pt = pEleNew->GetCenterPoint().Rotate(ang,pEleNew->GetRadius() - appExeLng);
							pEleNew->m_pNext->Repleace(pt,FALSE);
						}
					}
					else
					{
						double appExeLng = m_pWireSetInfo->GetRctExtLengthAbs(no);
						if(appExeLng != 0)
						{
							CDPoint pt = pEleNew->GetPointLength(appExeLng,FALSE);
							pEleNew->Repleace(pt,FALSE);
						}

						appExeLng = m_pWireSetInfo->GetRctNorLength(no);
						if(appExeLng != 0)
						{
							double ang = pEleNew->GetAngle(FALSE);
							CDPoint pt = pEleNew->GetCenterPoint().Rotate(ang,pEleNew->GetRadius() - appExeLng);
							pEleNew->m_pNext->Repleace(pt,FALSE);
						}
					}
				} 
			}break;
			case RETRACT_TYPE_FILLET:
			{				// 빠짐
				if(m_pWireSetInfo->GetAppEdgeType() == NORMAL_CUT)
				{ // 수직으로 접근
					pEleNew = pOrg->Fillet(p1st,COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),-179,179,FALSE);
					if(pEleNew)
					{
						pOrg->Insert(pEleNew);
						CDPoint pt;
						CCl_Ele * pAdd;
						pAdd = new CCl_Ele(pEleNew->m_pNext);
						pt = pEleNew->m_pNext->GetPointLength(0.3,TRUE);
						pAdd->SetXYPoint(pt,TRUE);
						pAdd->SetProperty(pEleNew,MODE_PROPERTY_ONLY);
						pEleNew->Insert(pAdd);
					}
				}
				else
				{
	/*  				CDPoint pt;
						pOrg = GetAtIndi(no,GetSizeIndi(no));
						pOrg = GetAtIndi(no,GetSizeIndi(no)-3);
						p1st = pOrg->m_pNext;
	//					if(no >= 1) noStart++;
						p2nd = GetAtIndi(no,noStart+3);
						pEleNew = pOrg->Fillet_Indi(COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),pOrg,p1st,p2nd,-179.,179,pt);
						if(pEleNew)
						{
							pEleNew->SetTaperAngle(m_pWireSetInfo->GetTaperAngle(no,FALSE));
							pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(no)+CODE_DIR_COM_CANCEL);
							double a1;
							pOrg = GetAtIndi(no,noStart);
	//						a1 = pOrg->GetXYPoint().Angle(pEleNew->GetCenterPoint());
							a1 = pEleNew->GetCenterPoint().Angle(p1st->GetXYPoint());
							pt = pEleNew->GetCenterPoint().Rotate(a1,pEleNew->GetRadius());
							pEleNew->SetXYPoint(pt);
							p1st->SetXYPoint(pEleNew->GetIJPoint());

							pEleNew->m_pNext = p1st->m_pNext;
							p1st->m_pNext = pEleNew;

						}
	*/			}
				break;
			}
			case RETRACT_TYPE_PROTRUSION:
			{
				CDPoint pto = pOrg->GetPointLength(rad,FALSE);
				CDPoint ptn = p1st->GetPointLength(srad,TRUE);
				pEleNew = new CCl_Ele(pOrg,pto,ptn);
				pEleNew->SetCLType(INSERT_APP_AIRHOLE);
				pEleNew->SetColor(COLOR_UNDEL_OMOK);
				pOrg->Insert(pEleNew);
//					pEleNew->SetXYPoint(pt,FALSE);
				memset(pEleNew->GetProperty()->strMisc,0,sizeof(pEleNew->GetProperty()->strMisc));
				memset(pEleNew->GetProperty()->strCommand,0,sizeof(pEleNew->GetProperty()->strCommand));
			}break;
			default: break;
		}
	}
	p1st = Find_App_Retract_Ele(no,TYPE_RETRACT);
	if(p1st != NULL)
		p1st->SetDiaAddress(0);

	return p1st;
}
CCl_Ele *  CCl_Group::CreateLeadFillet(int no)
{
	CCl_Ele * pApp,* pRct;
	pApp = CreateLeadAppFillet(no);
	if(GetCondition()->IsApp2nd() == TRUE)
	{
		if((no == 0) && (GetCondition()->GetAppendCondition() == NO_APP_1ST))
			CreateNextCondition(no);
		else if((no == 1) && (GetCondition()->GetAppendCondition() == NO_APP_2ND))
			CreateNextCondition(no);
		else if(GetCondition()->GetGridCutModeDir(no) == PATH_MODE_CUTOFF)
			CreateNextCondition(no);
	}
	pRct = CreateLeadRctFillet(no);
	return pRct;
}

#if 0
CCl_Ele *  CCl_Group::CreateLeadFillet(int no)
{
	CCl_Ele * pEleNew;
	CCl_Ele * p1st,* pOrg;
	double srad,rad;
	if(GetSizeIndi(no) < 3) return NULL;
	rad = m_pWireSetInfo->GetAppRadius(no,g_radCornerRound(),srad);

	int dir;
	if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_ON)
	{//녹이기 일때는 가공방향으로 한다
		dir	= m_pWireSetInfo->GetTurnType();
		dir++;
	}
	else
		dir = m_pWireSetInfo->GetOffsetDir(no);
	int nType;
	if(rad != 0.)
	{
		pOrg = Find_App_Retract_Ele(no,TYPE_APPROACH);
//		if(m_pWireSetInfo->GetAppNorLength(no) != 0)
//			pOrg = pOrg->m_pNext;
		p1st = pOrg->m_pNext;
		nType = m_pWireSetInfo->GetApproachType(no);
		switch (nType)
		{
			case APPROACH_TYPE_ROUND:	
			{
	//  접근
				pEleNew = SetApproachArc(no,pOrg->GetXYPoint(FALSE),pOrg,p1st,2);
				pOrg->Insert(pEleNew);
				break;
			}
			case APPROACH_TYPE_HALF:
			{ // 접근 
				pEleNew = SetApproachAirHoleType_0(dir,rad,srad,pOrg->GetXYPoint(),pOrg,p1st,g_RateAppHole()/100);
				pOrg->Insert(pEleNew);

				if(srad > 0)
				{
					CCl_Ele * pElepre;
					pElepre = pEleNew->Fillet(p1st,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
					if(pElepre)
					{
						pEleNew->Insert(pElepre);
					}
				}
				if(m_pWireSetInfo->GetPathType() != PATH_PUNCH)
				{ // 펀치가 아니고 혹 파기면 
					if(m_pWireSetInfo->IsApproachAngle(no) == FALSE)
					{
						double appExeLng = m_pWireSetInfo->GetAppExtLength(no);
						CDPoint pt = pEleNew->GetPointLength(-appExeLng,TRUE);
						pEleNew->Repleace(pt,TRUE);
					}
				}
			}break;
			case APPROACH_TYPE_FULL:
			{ // 접근 
				pEleNew = SetApproachAirHoleType_2(dir,rad,srad,pOrg->GetXYPoint(),pOrg,p1st);
				pOrg->Insert(pEleNew);

				if(srad > 0)
				{
					CCl_Ele * pElepre;
					pElepre = pEleNew->Fillet(p1st,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
					if(pElepre)
					{
						pEleNew->Insert(pElepre);
					}
				}
			}break;
			case APPROACH_TYPE_FILLET:
			{ // 접근 
				if(m_pWireSetInfo->GetAppEdgeType() == NORMAL_CUT)
				{ // 수직으로 접근
					double lngext,lngnor,ang;
					lngext = GetCondition()->GetAppExtLength_Open(no);
					lngnor = GetCondition()->GetAppNorLength(no);
					if(fabs(lngnor) > ZERO)
					{
//						pOrg = pOrg->m_pNext;
//						p1st = p1st->m_pNext;
					}
					CDPoint pt;
					ang = p1st->GetAngle(FALSE);
					pt = p1st->GetPoint(TRUE);
					pt = pt.Rotate(ang,lngext);
					p1st->SetXYPoint(pt,FALSE);
					pOrg->SetXYPoint(pt,TRUE);
					pEleNew = pOrg->Fillet(p1st,COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),-179,179,FALSE);
					if(pEleNew)
					{
						memset(pEleNew->GetProperty()->strMisc,0,sizeof(pEleNew->GetProperty()->strMisc));
						memset(pEleNew->GetProperty()->strCommand,0,sizeof(pEleNew->GetProperty()->strCommand));
						pOrg->Insert(pEleNew);
					}
///////////////////////////////
// 반원으로 진입시 기계에서 왜곡 현상이 일어나 1블록 추가한다 2017/02/16
					if(fabs(lngnor) < ZERO)
					{
						pt = pOrg->GetPointLength(0.2,FALSE);
						pEleNew = new CCl_Ele(pOrg);
						pEleNew->SetXYPoint(pt,FALSE);
						memset(pEleNew->GetProperty()->strMisc,0,sizeof(pEleNew->GetProperty()->strMisc));
						memset(pEleNew->GetProperty()->strCommand,0,sizeof(pEleNew->GetProperty()->strCommand));
						pOrg->Insert(pEleNew);
					}
////////////////////////////////////
				}
				else
				{
/*
  				CDPoint pt;
					pOrg = GetAtIndi(no,GetSizeIndi(no)-3);
					p1st = pOrg->m_pNext;
					p2nd = GetAtIndi(no,noStart+2);
					pEleNew = pOrg->Fillet_Indi(1,rad,m_pWireSetInfo->GetOffsetDir(no),pOrg,p1st,p2nd,-180.,180,pt);

					if(pEleNew)
					{
						pEleNew->SetTaperAngle(m_pWireSetInfo->GetTaperAngle(no,FALSE));
						pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(no)+CODE_DIR_COM_CANCEL);
						double a1;
						pOrg = GetAtIndi(no,noStart);
//						a1 = pOrg->GetXYPoint().Angle(pEleNew->GetCenterPoint());
						a1 = pEleNew->GetCenterPoint().Angle(p1st->GetXYPoint());
						pt = pEleNew->GetCenterPoint().Rotate(a1,pEleNew->GetRadius());
						pOrg = pOrg->m_pNext;
						pOrg->SetXYPoint(pt);

						pEleNew->m_pNext = pOrg->m_pNext;
						pOrg->m_pNext = pEleNew;
					}
*/			}
				break;
			}
		}  // switch
	}  // if radius
	if(GetCondition()->IsApp2nd() == TRUE)
	{
		if((no == 0) && (GetCondition()->GetAppendCondition() == NO_APP_1ST))
			CreateNextCondition(no);
		else if((no == 1) && (GetCondition()->GetAppendCondition() == NO_APP_2ND))
			CreateNextCondition(no);
		else if(GetCondition()->GetGridCutModeDir(no) == PATH_MODE_CUTOFF)
			CreateNextCondition(no);
	}

//	CountLeadType(no,cnt,nMax);
	rad = m_pWireSetInfo->GetRctRadius(no,g_radCornerRound(),srad);
	if(rad != 0.)
	{
		p1st = Find_App_Retract_Ele(no,TYPE_RETRACT);
		if(p1st == NULL) return NULL;
		pOrg = p1st->m_pReverse;
		switch (m_pWireSetInfo->GetRetractType(no))
		{
			case RETRACT_TYPE_ROUND:	
			{// 빠짐
				pEleNew = SetRetractArc(no,pOrg->GetXYPoint(FALSE),pOrg,p1st);
				pOrg->Insert(pEleNew);
				pEleNew->m_pNext->SetXYPoint(pEleNew->GetXYPoint(),FALSE);
			}break;
			case RETRACT_TYPE_HALF:
			{			// 빠짐
				BOOL rvs = FALSE;
				if(m_pWireSetInfo->GetRctNorLength(no) < 0)
					rvs = TRUE;
				pEleNew = SetRetractAirHoleType_0(dir,fabs(rad),fabs(srad),pOrg->GetXYPoint(TRUE),pOrg,p1st,g_RateAppHole()/100,rvs);
				pOrg->Insert(pEleNew);
				if(srad > 0)
				{
					CCl_Ele * pElepre;
					pElepre = pOrg->Fillet(pEleNew,COLOR_UNDEL_OMOK,srad,m_pWireSetInfo->GetOffsetDir(no),-179.,179,FALSE);
					if(pElepre)
					{
						pOrg->Insert(pElepre);
					}
				}
				if(m_pWireSetInfo->GetPathType() != PATH_PUNCH)
				{ // 펀치가 아니고 혹 파기면 
					if(m_pWireSetInfo->IsApproachAngle(no) == FALSE)
					{
						double appExeLng = m_pWireSetInfo->GetRctExtLength(no);
						if(appExeLng != 0)
						{
							CDPoint pt = pEleNew->GetPointLength(appExeLng,FALSE);
							pEleNew->Repleace(pt,FALSE);
						}

						appExeLng = m_pWireSetInfo->GetRctNorLength(no);
						if(appExeLng != 0)
						{
							double ang = pEleNew->GetAngle(FALSE);
							CDPoint pt = pEleNew->GetCenterPoint().Rotate(ang,pEleNew->GetRadius() - appExeLng);
							pEleNew->m_pNext->Repleace(pt,FALSE);
						}
					}
					else
					{
						double appExeLng = m_pWireSetInfo->GetRctExtLengthAbs(no);
						if(appExeLng != 0)
						{
							CDPoint pt = pEleNew->GetPointLength(appExeLng,FALSE);
							pEleNew->Repleace(pt,FALSE);
						}

						appExeLng = m_pWireSetInfo->GetRctNorLength(no);
						if(appExeLng != 0)
						{
							double ang = pEleNew->GetAngle(FALSE);
							CDPoint pt = pEleNew->GetCenterPoint().Rotate(ang,pEleNew->GetRadius() - appExeLng);
							pEleNew->m_pNext->Repleace(pt,FALSE);
						}
					}
				} 
			}break;
			case RETRACT_TYPE_FILLET:
			{				// 빠짐
				if(m_pWireSetInfo->GetAppEdgeType() == NORMAL_CUT)
				{ // 수직으로 접근
					pEleNew = pOrg->Fillet(p1st,COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),-179,179,FALSE);
					pOrg->Insert(pEleNew);
					CDPoint pt;
					CCl_Ele * pAdd;
					pAdd = new CCl_Ele(pEleNew->m_pNext);
					pt = pEleNew->m_pNext->GetPointLength(0.3,TRUE);
					pAdd->SetXYPoint(pt,TRUE);
					pAdd->SetProperty(pEleNew,MODE_PROPERTY_ONLY);
					pEleNew->Insert(pAdd);
				}
				else
				{
	/*  				CDPoint pt;
						pOrg = GetAtIndi(no,GetSizeIndi(no));
						pOrg = GetAtIndi(no,GetSizeIndi(no)-3);
						p1st = pOrg->m_pNext;
	//					if(no >= 1) noStart++;
						p2nd = GetAtIndi(no,noStart+3);
						pEleNew = pOrg->Fillet_Indi(COLOR_ROUND,rad,m_pWireSetInfo->GetOffsetDir(no),pOrg,p1st,p2nd,-179.,179,pt);
						if(pEleNew)
						{
							pEleNew->SetTaperAngle(m_pWireSetInfo->GetTaperAngle(no,FALSE));
							pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(no)+CODE_DIR_COM_CANCEL);
							double a1;
							pOrg = GetAtIndi(no,noStart);
	//						a1 = pOrg->GetXYPoint().Angle(pEleNew->GetCenterPoint());
							a1 = pEleNew->GetCenterPoint().Angle(p1st->GetXYPoint());
							pt = pEleNew->GetCenterPoint().Rotate(a1,pEleNew->GetRadius());
							pEleNew->SetXYPoint(pt);
							p1st->SetXYPoint(pEleNew->GetIJPoint());

							pEleNew->m_pNext = p1st->m_pNext;
							p1st->m_pNext = pEleNew;

						}
	*/			}
				break;
			}
			default: break;
		}
	}
	p1st = Find_App_Retract_Ele(no,TYPE_RETRACT);
	if(p1st != NULL)
		p1st->SetDiaAddress(0);
	return p1st;
}
#endif
CCl_Ele * CCl_Group::SetApproachAirHoleType_2(int dir,double rad,double srad,
																CDPoint ptPre,CCl_Ele * pOrg,CCl_Ele * pNext)
{

	CCl_Ele * pAppEle;
	CDPoint pt1st,pt2nd,ptCen;
	short int gcode = 0;
	int noInt;
	double lngInt;

	ptCen = pOrg->GetXYPoint();
	CCircle cir(ptCen,rad);
	if(pNext->GetMoveType() == MOVE_LINE)
	{
		if(dir == OFFSET_LEFT)
			gcode = MOVE_ARC_CCW;
		else
			gcode = MOVE_ARC_CW;

		pt1st = pOrg->GetElement()->Intersect(&cir,pOrg->GetXYPoint(FALSE),noInt,lngInt);
		pt2nd = pNext->GetElement()->Intersect(&cir,pNext->GetXYPoint(),noInt,lngInt);
	}
	else if(pNext->GetMoveType() >= MOVE_ARC_CW)
	{	 // G02 방향으로 가공할때
		CDPoint ptNext;
		ptNext = pNext->GetPoint(ptCen,rad,TRUE);
		if(dir == OFFSET_LEFT)
		{
			gcode = MOVE_ARC_CCW;
			pt1st = pOrg->GetElement()->Intersect(&cir,pOrg->GetXYPoint(FALSE),noInt,lngInt);
			pt2nd = pNext->GetElement()->Intersect(&cir,ptNext,noInt,lngInt);
		}
		else if(dir == OFFSET_RIGHT)
		{
			gcode = MOVE_ARC_CW;
			pt2nd = pOrg->GetElement()->Intersect(&cir,pOrg->GetXYPoint(FALSE),noInt,lngInt);
			pt1st = pNext->GetElement()->Intersect(&cir,ptNext,noInt,lngInt);
		}

	}
	pAppEle = new CCl_Ele(gcode,pNext->GetColor(),ptCen,rad,pt1st,pt2nd);
	pAppEle->SetProperty(pNext);
	pAppEle->SetCLType(INSERT_APP_AIRHOLE);
	pAppEle->SetColor(COLOR_UNDEL_OMOK);
	return pAppEle;
}



///////////////////////////////////////////////////////////////////////
//////////// (스타일 0)  공기 구멍으로 가공하고 나올때	
CCl_Ele * CCl_Group::SetRetractAirHoleType_0(int dir,double rad,double srad,
										CDPoint ptOrg , CCl_Ele * p1st , CCl_Ele * p2nd , double lngIn,BOOL rvs)
{
	
	CCl_Ele * pAppEle;
	double angCen;
	double dMinusRad =  rad * lngIn;
	CDPoint pt1st,pt2nd,ptCen,ptNear;
	short int gcode;
	int noInt;
	double lngInt;
	if(dir == OFFSET_LEFT)
		gcode = MOVE_ARC_CCW;
	else
		gcode = MOVE_ARC_CW;
	angCen = p2nd->GetAngle(TRUE);
	switch(p1st->GetMoveType())
	{
		case MOVE_LINE:
		case MOVE_LINE_RAPID:
		{
			if(rvs == TRUE)
				angCen += PI;
			ptCen = p1st->GetXYPoint().Rotate(angCen,dMinusRad);
			CCircle cir(ptCen,rad);
			ptOrg = p1st->GetPoint(p1st->GetXYPoint(),rad,FALSE);
			pt1st = p1st->GetElement()->Intersect(&cir,ptOrg,noInt,lngInt);
			if(rvs == TRUE)
				ptOrg = p2nd->GetXYPoint();
			else
			{
				ptOrg = p2nd->GetPoint(p2nd->GetXYPoint(FALSE),rad,FALSE);
			}
			pt2nd = p2nd->GetElement()->Intersect(&cir,ptOrg,noInt,lngInt);
		}break;
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{	 // G02 방향으로 가공할때
			if(rvs == TRUE)
				angCen += PI;
			ptCen = p2nd->GetXYPoint(FALSE).Rotate(angCen,dMinusRad);
			CCircle cir(ptCen,rad);
			ptOrg = p1st->GetPoint(p1st->GetXYPoint(),rad,FALSE);
			pt1st = p1st->GetElement()->Intersect(&cir,ptOrg,noInt,lngInt);
			if(rvs == TRUE)
				ptOrg = p2nd->GetXYPoint();
			else
				ptOrg = p2nd->GetPoint(p2nd->GetXYPoint(FALSE),rad,FALSE);
			pt2nd = p2nd->GetElement()->Intersect(&cir,ptOrg,noInt,lngInt);
		}break;
		case MOVE_LWPLINE:
		{
			ELEMENT ele;
			POSITION pos;
			double ang;
			if(rvs == TRUE)
				 ang = angCen + PI;
			else
				 ang = angCen;
			ptCen = p1st->GetXYPoint().Rotate(ang,dMinusRad);
			CCircle cir(ptCen,rad);
			ptOrg = p1st->GetPoint(p1st->GetXYPoint(),rad,FALSE);
//ptOrg.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,255));
			pos = ((CLWPolyLine*)p1st->GetElement())->IntersectionPos(&cir,ptOrg,pt1st,ele);
			if(rvs == TRUE)
				ptOrg = p2nd->GetXYPoint();
			else
			{
				ptOrg = p2nd->GetPoint(p2nd->GetXYPoint(FALSE),rad,FALSE);
			}
//			pt2nd = cir.GetCenterPoint().Rotate(angCen,rad);
//ptOrg.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,255));
			pt2nd = p2nd->GetElement()->Intersect(&cir,ptOrg,noInt,lngInt);
#ifdef _DEBUG
//cir.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
//ptOrg.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,255));
pt1st.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,255));
pt2nd.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
		}break;
	}
	pAppEle = new CCl_Ele(gcode,p1st->GetColor(),ptCen,rad,pt1st,pt2nd);
	pAppEle->SetProperty(p1st);
	pAppEle->SetCLType(INSERT_APP_AIRHOLE);
	pAppEle->SetColor(COLOR_UNDEL_OMOK);
	pAppEle->SetPause(STR_STOP_NONE );
	return pAppEle;
}

///////////////////////////////////////////////////////////////////////
////////////(스타일 0)  공기 구멍으로 시작 할때 
CCl_Ele * CCl_Group::SetApproachAirHoleType_0(int dir,double rad,double srad,CDPoint ptOrg ,
								CCl_Ele * p1st , CCl_Ele * p2nd , double lngIn)
{
	CCl_Ele * pAppEle;
	rad = fabs(rad);
	double dMinusRad = rad * lngIn;
	double angCen;
	CDPoint pt1st,pt2nd,ptCen;
	short int gcode;
	int noInt;
	double lngInt;

//	ClEle.m_ptCen = pEle->m_ptXY;
	switch(p2nd->GetMoveType())
	{
		case  MOVE_LINE:
		{	 // G01 방향으로 가공할때
			CCircle cir;
			angCen = p1st->GetAngle(TRUE);
			if(dir == OFFSET_LEFT)
			{
				gcode = MOVE_ARC_CCW;
			}
			else if(dir == OFFSET_RIGHT)
			{
				gcode = MOVE_ARC_CW;
			}
			ptCen = p1st->GetXYPoint().Rotate(angCen+PI,fabs(dMinusRad));
			cir.Set(ptCen,rad);
			ELEMENT ele;
			p1st->GetElement()->Intersection(&cir,ptOrg,pt1st,ele);
			if(ptOrg.Length(ele.Strp) < ptOrg.Length(ele.Endp))
				pt1st = ele.Strp;
			else
				pt1st = ele.Endp;
			pt2nd = p2nd->GetElement()->Intersect(&cir,p2nd->GetXYPoint(),noInt,lngInt);
		}break;
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{	 // 시작 요소가 원호일때
			angCen = p1st->GetAngle(FALSE);
			ptCen = p1st->GetXYPoint().Rotate(angCen,dMinusRad);
			CCircle cir(ptCen,rad);
			CDPoint ptBase;
			double ang;
			if(dir == OFFSET_LEFT)
			{
				gcode = MOVE_ARC_CCW;
				ang = PI / 2.;
			}
			else
			{
				gcode = MOVE_ARC_CW;
				ang = -PI / 2.;
			}
			ELEMENT ele;
			p1st->GetElement()->Intersection(&cir,ptOrg,pt1st,ele);
			ang += ptOrg.Angle(pt1st);
			ptBase = ptOrg.Rotate(ang,rad);
			p2nd->GetElement()->Intersection(&cir,ptBase,pt2nd,ele);
		}break;
		case MOVE_LWPLINE:
		{
			CCircle cir;
			angCen = p1st->GetAngle(TRUE);
			if(dir == OFFSET_LEFT)
			{
				gcode = MOVE_ARC_CCW;
			}
			else if(dir == OFFSET_RIGHT)
			{
				gcode = MOVE_ARC_CW;
			}
			POSITION pos;
			CDPoint ptPick;
			ptCen = p1st->GetXYPoint().Rotate(angCen+PI,fabs(dMinusRad));
			cir.Set(ptCen,rad);
			ELEMENT ele;
			ptPick = p2nd->GetXYPoint(FALSE);
			ptPick = ((CLWPolyLine*)p2nd->GetElement())->GetPointLength(rad);
			pos = ((CLWPolyLine*)p2nd->GetElement())->IntersectionPos(&cir,ptPick,pt2nd,ele);
			pt1st = ptCen.Rotate(angCen,rad);
#ifdef _DEBUG
//cir.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
pt1st.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
pt2nd.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
		}break;
	}
//	SetAppNorPoint(1,ptStart);
//	SetAppExtPoint(ClEle.G_Code[0],ClEle.m_ptXY,ClEle.m_ptCen,ClEle.GetRadius());
	pAppEle = new CCl_Ele(gcode,p1st->GetColor(),ptCen,rad,pt1st,pt2nd);
	pAppEle->SetProperty(p2nd);
	pAppEle->RemoveString();
	pAppEle->SetPause(STR_STOP_NONE );
	pAppEle->SetCLType(INSERT_APP_AIRHOLE);
	pAppEle->SetColor(COLOR_UNDEL_OMOK);
//	p1st->SetXYPoint(pAppEle->GetPoint());
#ifdef _DEBUG
//pAppEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,255));
#endif
	return pAppEle;
}



CCl_Ele * CCl_Group::SetRetractArc(int no,CDPoint ptLast,CCl_Ele * pClTail,CCl_Ele * pClDiaOff)
{
	CDPoint ptEnd = pClDiaOff->GetXYPoint();
	CCl_Ele * pEleApr;
	double angNor,angEnd,rad,srad;
	rad = m_pWireSetInfo->GetRctRadius(no,g_radCornerRound(),srad);
	short int gcode;
	CDPoint ptCen,pt1st,pt2nd;
	if(pClTail->GetMoveType() == MOVE_LINE)
	{  // 직선 일때
		angNor = ptLast.Angle(pClTail->GetXYPoint());
		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
		{
			angNor = angNor + ( PI / 2.);
			angEnd = angNor - ( PI / 2.);
			gcode = MOVE_ARC_CCW;
			ptCen = pClTail->GetXYPoint().Rotate(angNor,rad);
			pt1st = pClTail->GetXYPoint();;
			pt2nd = ptCen.Rotate(angEnd,rad);
		}
		else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
		{
			angNor = angNor - ( PI / 2.);
			angEnd = angNor + ( PI / 2.);
			gcode = MOVE_ARC_CW;
			ptCen = pClTail->GetXYPoint().Rotate(angNor,rad);
			pt2nd = pClTail->GetXYPoint();;
			pt1st = ptCen.Rotate(angEnd,rad);
		}

	}
	else if(pClTail->GetMoveType() >= MOVE_ARC_CW)
	{ // 시계 방향 일때
		CDPoint pt1,pt2;
		angNor = pClTail->GetCenterPoint().Angle(pClTail->GetXYPoint());
		pt1 = pClTail->GetXYPoint().Rotate(angNor,rad);
		pt2 = pClTail->GetXYPoint().Rotate(angNor+PI,rad);
		BOOL bRvs = FALSE;
		if(pt1.Length(ptEnd) < pt2.Length(ptEnd))
			ptCen = pt1;
		else
		{
			ptCen = pt2;
			bRvs = TRUE;
		}

		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)  // 왼쪽 옵셋
		{
			if(!bRvs)
				angEnd = (float)(angNor - ( PI / 2.));
			else
				angEnd = (float)(angNor + ( PI / 2.));
			gcode = MOVE_ARC_CCW;
		}
		else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)  // 오른쪽 옵셋
		{
			if(!bRvs)
				angEnd = (float)(angNor + ( PI / 2.));
			else
				angEnd = (float)(angNor - ( PI / 2.));

			gcode = MOVE_ARC_CW;
		}
	}
	pt2nd = ptCen.Rotate(angEnd,rad);
	pt1st = pClTail->GetXYPoint();;
	pEleApr = new CCl_Ele(gcode,pClTail->GetColor(),ptCen,rad,pt1st,pt2nd);
	pEleApr->SetProperty(pClTail);
	pEleApr->SetCLType(INSERT_APP_ROUND);
	pEleApr->SetColor(COLOR_APP_ROUND);
	return pEleApr;
}

void CCl_Group::ReplaceStrriperCornerIndi(int noCut)
{
//	CClDeleteElement cldelete;
//	CClFillet clFillet(3);
//	CCLOffset clOffset;
	if((GetCutType() == CIRCLE_CUT) && GetSizeIndi(noCut < 2))
		return;
	double dtol,minrad,maxrad,incrad;
	CCl_Ele * pPre, * pCur,* pNext;
	CString str = m_pWireSetInfo->GetCornerRadiusControlText(noCut);
	if(!m_pWireSetInfo->GetControlCornerRad(&str,dtol,minrad,maxrad))
		return;
	pPre =Find_App_Retract_Ele(noCut,TYPE_APPROACH);
	pPre = pPre->m_pNext;// 
	pCur = pPre->m_pNext;
	if(pCur == NULL)
		return;
	pNext = pCur->m_pNext;
	if(pNext == NULL)
		return;

	double rad;
  CDPoint pt;
	BOOL rt,rt1;
	while(pNext)
	{
		if((pPre->IsDisAbled() == FALSE) && (pCur->IsDisAbled() == FALSE) && (pNext->IsDisAbled() == FALSE))
		{
			if((pCur->GetMoveType() == MOVE_ARC_CW) || (pCur->GetMoveType() == MOVE_ARC_CCW))
			{
				rad = pCur->GetRadius();
				if((rad >= minrad) && (rad <= maxrad) && (rad >= dtol))
				{
	//				ang1 = pPre->GetBetweenAngle(pCur);
	//				ang2 = pCur->GetBetweenAngle(pNext);
					ELEMENT ele;
					pt = pCur->GetXYPoint();
					rt = pPre->GetElement()->Intersection(pCur->GetElement(),pt,pt,ele);
					if((rt == FALSE) && (ele.no == 2))
					{
						double lng = ele.Strp.Length(ele.Endp);
						if(lng < g_Get_CornerFillet_Length())
							rt = 1;
					}
					rt1 = pNext->GetElement()->Intersection(pCur->GetElement(),pt,pt,ele);
					if((rt1 == FALSE) && (ele.no == 2))
					{
						double lng = ele.Strp.Length(ele.Endp);
						if(lng < g_Get_CornerFillet_Length())
							rt1 = 1;
					}
					if((rt == 1) && (rt1 == 1))
					{  
//////////////
// 두 요소가 접하고 앞 요소 반지름이 끄면 skip
						if((pNext->GetElement()->GetShapeType() == ENT_ARC) && (pCur->GetElement()->GetShapeType() == ENT_ARC))
						{
							if(pCur->GetRadius() > pNext->GetRadius())
								goto NEXT;
						}
////////////////////
						incrad = StripRad(pCur,m_pWireSetInfo->GetOffsetDir(noCut),rad,dtol);
						if(pPre->Fillet_Replace(pNext,pCur,COLOR_STRIP,incrad) == TRUE)
						{
							pCur->SetCLType(INSERT_STRIP_ARC);
							pPre = pCur;
							pCur = pNext;
							pNext = pNext->m_pNext;
							if(pNext == NULL)
								return;
						}
					}  // noint
				} // rad
			}	//pEle
		} // isdisabled
NEXT:
		pPre = pCur;
		pCur = pNext;
		pNext = pNext->m_pNext;
	}
}
double CCl_Group::StripRad(CCl_Ele * pCur,int nDir,double rad,double dtol)
{
	double incrad;
	if(nDir == OFFSET_LEFT)
	{
		if(pCur->GetMoveType() == MOVE_ARC_CW)
			incrad = rad+dtol;
		else
			incrad = rad-dtol;
	}
	else if(nDir == OFFSET_RIGHT)
	{
		if(pCur->GetMoveType() == MOVE_ARC_CW)
			incrad = rad-dtol;
		else
			incrad = rad+dtol;
	}
	else
	{ //coreless는 무조건 반시계로 한다
		if(pCur->GetMoveType() == MOVE_ARC_CW)
			incrad = rad+dtol;
		else
			incrad = rad-dtol;
	}
	return incrad;
}

BOOL CCl_Group::ChangeOffsetByColor(int nCol)
{
	BOOL rt = TRUE;
	NO_ESCAPE arr[256];
	ZeroMemory(&arr,sizeof(NO_ESCAPE)*256);
	BOOL bTaper = FALSE;
	CCl_Ele * pEle;
	pEle = GetAtIndi(nCol,0);
	int col_org,col_old;
	col_old = 0;
	WIRE_COLOR_DATA * pDataArr;
	WIRE_COLOR_DATA colData;
	ZeroMemory(&colData,sizeof(WIRE_COLOR_DATA));
	pDataArr = g_GetWireColorData();
	UINT noEle = 0;
	int cnt = 0;
	while(pEle)
	{
RESTART:
		col_org = pEle->GetColorOrigin();
		if(col_org != 0)
		{
			if(col_old != col_org)
			{
				colData = pDataArr[col_org];
				col_old = col_org;
			}

			if(((colData.nFlag & 0x40) > 0) && (colData.data[nCol][ROW_ESCAPE-1][0] != 0.))
			{
				arr[cnt].start = noEle;
				arr[cnt].end = noEle;
				arr[cnt].off = colData.data[nCol][ROW_ESCAPE-1][0];
				noEle++;
				pEle = pEle->m_pNext;
				while(pEle)
				{
					col_org = pEle->GetColorOrigin();
					if(col_old == col_org)
					{
						arr[cnt].end = noEle;
						noEle++;
						pEle = pEle->m_pNext;
					}
					else
					{
						cnt++;
						goto RESTART;
					}
				}
				cnt++;
			}
		}
		noEle++;
		if(pEle)
			pEle = pEle->m_pNext;
	}
	CCl_Ele * pStart,* pEnd,* pPre,* pNext;
	CDraw * pOff1;
	int nos,noe,offdir;
	double doff;
	for(int i = cnt-1 ; i >= 0; i--)
	{
		nos = arr[i].start;
		noe = arr[i].end;
		if(GetCondition()->GetOffsetDir(nCol) == OFFSET_LEFT)
		{
			offdir = OFFSET_LEFT;
			doff = 0-arr[i].off;
		}
		else if(GetCondition()->GetOffsetDir(nCol) == OFFSET_RIGHT)
		{
			offdir = OFFSET_RIGHT;
			doff = arr[i].off;
		}
		else
		{
			if(GetCondition()->GetTurnType() == TURN_LEFT)
			{
				offdir = OFFSET_LEFT;
				doff = 0-arr[i].off;
			}
			else
			{
				offdir = OFFSET_RIGHT;
				doff = arr[i].off;
			}
		}

		for(int j= noe; j >= nos; j--)
		{
			pStart = GetAtIndi(nCol,j);
			pStart->SetColor(pStart->GetColorOrigin());
			pStart->SetDisAbled(TRUE);
			pOff1 = pStart->OffsetAbs(doff);
			switch(pStart->GetMoveType())
			{
				case MOVE_LINE:
				{
					pStart->SetXYPoint(pOff1->GetPoint(),FALSE);
					pStart->SetXYPoint(pOff1->GetPoint(FALSE),TRUE);
				}break;
				case MOVE_ARC_CW:
				case MOVE_ARC_CCW:
				{
					pStart->SetRadius(pOff1->GetRadius());
				}break;
			}
			delete pOff1;
		}
		CDPoint pts,ptc,pte,ptcen,pti,ptt;
		CCircle cir;
		int noInt;
		double lngInt;
//  double sa,ea;
//		ELEMENT ele;
////  끝요소 연결
		pEnd = GetAtIndi(nCol,noe);
		pNext = pEnd->GetNext();
		if(pNext)
		{
			ptc = pEnd->GetXYPoint();
		//	noInt = pEnd->GetElement()->Intersection(pNext->GetElement(),ptc,pti,ele);
			ptt = pNext->GetElement()->GetNearPoint(ptc);
			lngInt = ptc.Length(ptt);
			if(lngInt > ZERO)
			{
				pOff1 = pNext->OffsetAbs(doff);
				pts = pOff1->GetPoint(FALSE);
				cir.Set(ptc,fabs(doff));
				ptcen = pOff1->Intersect(&cir,pts,noInt,lngInt,TRUE);
				pte = pNext->GetElement()->GetNearPoint(ptcen);
				pNext->SetXYPoint(pte,FALSE);
	/*
				sa = ptcen.Angle(ptc);
				ea = ptcen.Angle(pte);
				if(offdir == OFFSET_LEFT)
					pEle = new CCl_Ele(MOVE_ARC_CW, pEnd->GetColorOrigin(),ptcen, fabs(doff),sa,ea);
				else
					pEle = new CCl_Ele(MOVE_ARC_CCW, pEnd->GetColorOrigin(),ptcen, fabs(doff),sa,ea);
	*/
				pEle = new CCl_Ele(ptc,pte);
				pEle->SetColor(pEnd->GetColorOrigin());
				pEle->SetProperty(pEnd,MODE_PROPERTY_BOTH);
				pEle->SetMoveType(MOVE_LINE);
				pEnd->Insert(pEle);
				pEnd->SetDisAbled(TRUE);
				delete pOff1;
			}
			else
			{
				pNext->SetXYPoint(ptt,FALSE);
			}
		}
////  시작요소 연결
		pStart = GetAtIndi(nCol,nos);
		pPre = pStart->GetPre();
		ptc = pStart->GetXYPoint(FALSE);
//		noInt = pStart->GetElement()->Intersection(pPre->GetElement(),ptc,pti,ele);
		if(pPre)
		{
			ptt = pPre->GetElement()->GetNearPoint(ptc);
			lngInt = ptc.Length(ptt);
			if(lngInt > ZERO)
			{
				pOff1 = pPre->OffsetAbs(doff);
				pts = pOff1->GetPoint(TRUE);
				cir.Set(ptc,fabs(doff));
				ptcen = pOff1->Intersect(&cir,pts,noInt,lngInt,TRUE);
				pts = pPre->GetElement()->GetNearPoint(ptcen);
				pPre->SetXYPoint(pts);
	/*			sa = ptcen.Angle(pts);
				ea = ptcen.Angle(ptc);
				if(offdir == OFFSET_LEFT)
					pEle = new CCl_Ele(MOVE_ARC_CW, pStart->GetColorOrigin(),ptcen, fabs(doff),sa,ea);
				else
					pEle = new CCl_Ele(MOVE_ARC_CCW, pStart->GetColorOrigin(),ptcen, fabs(doff),sa,ea);
	*/
				pEle = new CCl_Ele(pts,ptc);
				pEle->SetColor(pEnd->GetColorOrigin());
				pEle->SetProperty(pEnd,MODE_PROPERTY_BOTH);
				pEle->SetMoveType(MOVE_LINE);
				pEnd->SetDisAbled(TRUE);
				pPre->Insert(pEle);
				delete pOff1;
			}
			else
			{
				pPre->SetXYPoint(ptt);
			}
		}

///  중간 요소를 연결한다.
		ELEMENT ele;
		pEle = pStart;
		pte = pEle->GetXYPoint();
		int noMid = noe-nos;
		for(int ii = 0; ii < noMid; ii++)
		{
			pts = pEle->GetNext()->GetXYPoint();
			lngInt = pte.Length(pts);
			if(lngInt > ZERO)
			{
				pti = pEle->Intersect(pEle->GetNext(),pts,TRUE);
				pEle->SetXYPoint(pti);
				pEle->GetNext()->SetXYPoint(pti,FALSE);
			}
			pte = pts;
			pEle = pEle->GetNext();
		}
/*
			pOff2 = pEle->Offset(lngoff);
			ptEnd = pOff1->GetPoint(FALSE);
			ptStart = pOff2->GetPoint();
			lng = ptEnd.Length(ptStart);
			if(lng > 0.001)
			{
					intNo = pOff1->Intersection(pOff2,ptEnd,ptInt,ele);
					if(intNo == 0)
					{
						CArc arc(0,0,pEle->GetPoint(),lngoff,pOff1->GetPoint(FALSE),pOff2->GetPoint());
						if(arc.GetBetweenAng() >= (PI-0.001))
							arc.ReverseDir();
						arc.DisplaySub(pView,rgbcolor,LINETYPE_CONTINUOS);
					}
					else
					{
						pOff1->SetPoint(ptInt,FALSE);
						pOff2->SetPoint(ptInt,TRUE);
					}
			}
		do
		{
		}while(pstart != pEnd);
		*/
	}
	return rt;
}

BOOL CCl_Group::ChangePropertyByColor(int nCol)
{
	BOOL bTaper = FALSE;
	CCl_Ele * pEle;
	pEle = GetAtIndi(nCol,1);
	int col_org,col_old,tpDir;
	col_old = 0;
	WIRE_COLOR_DATA * pDataArr;
	WIRE_COLOR_DATA colData;
	ZeroMemory(&colData,sizeof(WIRE_COLOR_DATA));
	pDataArr = g_GetWireColorData();
	BOOL rt;
	int nBit = 1;
	while(pEle)
	{
		col_org = pEle->GetColorOrigin();
		col_org %= 256;
		if(col_org != 0)
		{
			if(col_old != col_org)
			{
				memcpy(&colData,&pDataArr[col_org],sizeof(pDataArr[col_org]));
//				colData = pDataArr[col_org];
				col_old = col_org;
			}
			if((colData.nFlag&0x0000ff) != 0)
			{
				nBit = 1;
				for(int nRow = 0; nRow < MAX_WIRE_COLOR_DATA_ROW-1; nRow++)
				{
					rt = colData.nFlag & nBit;
					if(rt > 0)
					{
						switch(nRow)
						{
							case ROW_COM_ADD-1:
								pEle->SetDiaAddress(colData.data[nCol][ROW_COM_ADD-1][0]);
							break;
							case ROW_ANGLE-1:
								pEle->SetTaperAngle(colData.data[nCol][ROW_ANGLE-1][0],TRUE);break;
							case ROW_TAPER-1:
							{
								tpDir = (int)colData.data[nCol][ROW_TAPER-1][0];
								if(tpDir == 1)
								{
//									GetCondition()->SetGridTaperDir(nCol,RIGHT_TAPER_CONE);
									pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);
//									pEle->SetDisAbled(TRUE);
									bTaper = TRUE;
								}
								else
								{
									pEle->SetDirTaper(CODE_DIR_TAPER_OFF);
									pEle->SetTaperAngle(0);
								}
							}break;
							case ROW_FEEDRATE-1:
								pEle->SetFeedrates(colData.data[nCol][ROW_FEEDRATE-1][0]);break;
							case ROW_ELE-1:
								pEle->SetEDMCondition(colData.data[nCol][ROW_ELE-1][0]);break;
						}
						pEle->SetColor(pEle->GetColorOrigin());
					}
					nBit <<= 1;
				}
			}
		}
		pEle = pEle->m_pNext;
	}
	return bTaper;
}

void CCl_Group::CheckSmallRadius(int no)
{
	if(m_pWireSetInfo->GetOffClearance(no) == 0) 
		return;
	double doff = m_pWireSetInfo->GetOffClearance(no);
	if(fabs(doff) > 1)
		doff /= 1000.;
	CCl_Ele * pEle;
	pEle = GetAtIndi(no,0);
	if(GetSizeIndi(no) < 3) return;
	if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT)
	{
		while(pEle->m_pNext->m_pNext)
		{
			if(pEle->m_pNext->GetMoveType() == MOVE_ARC_CCW)
			{
				if((pEle->m_pNext->GetRadius()-doff) <= 0)
				{
					ELEMENT ele;
					CDPoint ptInt;
					CCl_Ele * pPre, * pNext,* pCur;
					pPre = pEle;
					pCur = pEle->m_pNext;
					pNext = pEle->m_pNext->m_pNext;

					if(pPre->GetElement()->Intersection(pNext->GetElement(),pPre->GetXYPoint(),ptInt,ele))
					{
						pPre->SetXYPoint(ptInt);
						if(pCur->Extract())
						{
							delete pCur;
							pEle = pPre;
						}
					}
					else
					{
						pEle->m_pNext->SetSelect(false);
					}
				}
			}
			pEle = pEle->m_pNext;
			if(pEle->m_pNext == NULL)
				break;
		}
	}
	else if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
	{
		while(pEle->m_pNext->m_pNext)
		{
			if(pEle->m_pNext->GetMoveType() == MOVE_ARC_CW)
			{
				if((pEle->m_pNext->GetRadius()-doff) <= 0)
				{
					ELEMENT ele;
					CDPoint ptInt;
					CCl_Ele * pPre, * pNext,* pCur;
					pPre = pEle;
					pCur = pEle->m_pNext;
					pNext = pEle->m_pNext->m_pNext;

					if(pPre->GetElement()->Intersection(pNext->GetElement(),pPre->GetXYPoint(),ptInt,ele))
					{
						pPre->SetXYPoint(ptInt);
						if(pCur->Extract())
						{
							delete pCur;
							pEle = pPre;
						}
					}
					else
					{
						pEle->m_pNext->SetSelect(false);
					}
				}
			}
			pEle = pEle->m_pNext;
			if(pEle->m_pNext == NULL)
				break;
		}
	}
}


double CCl_Group::GetArea(CDPoint & ptCen)
{
	double area;
	area = 0;
	if(GetCutType() == CIRCLE_CUT)
	{
		return PI * m_pHead->GetRadius() * m_pHead->GetRadius();
	}
	else if(GetCutType() == DRILL_CUT)
	{
		return 0.;
	}
/*
	CCl_Ele * pEle;
	pEle = GetAt(1);
	int size = GetSize();
	double x1,y1,x2,y2,cx,cy;
	cx = cy = 0;
	while(pEle->m_pNext)
	{
		x1 = pEle->GetPoint().x;
		y1 = pEle->GetPoint().y;
		x2 = pEle->m_pNext->GetPoint().x;
		y2 = pEle->m_pNext->GetPoint().y;

		area += x1 * y2;
		area -= x2 * y1;
		cx += ((x1 + x2) * ((x1 * y2) - (x2 * y1)));
		cy += ((y1 + y2) * ((x1 * y2) - (x2 * y1)));
		pEle = pEle->m_pNext;
	}
	x1 = pEle->GetPoint().x;
	y1 = pEle->GetPoint().y;
	x2 = GetAt(1)->GetPoint().x;
	y2 = GetAt(1)->GetPoint().y;

	area += x1 * y2;
	area -= x2 * y1;
	cx += ((x1 + x2) * ((x1 * y2) - (x2 * y1)));
	cy += ((y1 + y2) * ((x1 * y2) - (x2 * y1)));
	area = area / 2.;
	area = fabs(area);
	cx = cx / (6 * area);
	cy = cy / (6 * area);
	ptCen.x = cx;
	ptCen.y = cy;
	return area;
*/
	area = 0;
	double x1,y1,x2,y2,cx,cy;
	CDPoint pt1,pt2;
	cx = cy = 0;
	double factor;
	int size = GetSize();
	int j;
	for(int i = 0;i<size;i++)
	{
		j = (i+1) % size;
		x1 = GetAt(i)->GetPoint().x;
		y1 = GetAt(i)->GetPoint().y;
		x2 = GetAt(j)->GetPoint().x;
		y2 = GetAt(j)->GetPoint().y;

		factor = ((x1 * y2) - (x2 * y1));
		area += factor;
//		area += x1 * y2;
//		area -= y1 * x2;
		cx += (x1 + x2) * factor;
		cy += (y1 + y2) * factor;
	}
	area /= 2.;
	area *= 6.0f;
	factor = 1 / area;

	cx *= factor;
	cy *= factor;
	ptCen.x = cx;
	ptCen.y = cy;
	area = fabs(area) / 6;
	return area;
}

void CCl_Group::ReplaceEdgeApproach(CDPoint * pt)
{
	CCl_Ele * pEle;

	pEle = m_pHead;
	m_pHead = m_pHead->m_pNext;
	pEle->m_pNext = NULL;
	m_pTail->SetXYPoint(m_pHead->GetXYPoint(FALSE));
	delete pEle;
	return;
}

BOOL CCl_Group::ChangeCondition()
{
	BOOL rt = TRUE;
	int cnt = m_pWireSetInfo->GetCutNoGrid();
	int size =	m_pArrIndiEle->GetSize();
	int no;
	CCl_Ele * pHeadEle;
	for(int noCut = 0; noCut < size;  noCut++)
	{
		no = noCut % cnt;
		pHeadEle = (CCl_Ele*)m_pArrIndiEle->GetAt(noCut);
		while(pHeadEle)
		{
			if(pHeadEle->IsApproachType() == TRUE)
			{
				pHeadEle->SetShareData(no,POS_APP_INI_CODE,GetCondition());
			}
			else if(pHeadEle->IsRetractType() == TRUE)
			{
				pHeadEle->SetShareData(no,POS_RCT_CODE,GetCondition());
			}
			pHeadEle->FirstProperty(no,GetCondition(),TRUE);
			pHeadEle = pHeadEle->GetNext();
		}
	}
	return rt;
}

void CCl_Group::Punch_Join_Append(CCl_Ele * pStart,CCl_Ele * pEnd)
{
	CCl_Ele * pNew,* pMove,* pOld;
	short int size = GetCutSize();
	double rad,srad;
	rad = GetCondition()->GetAppRadius(1,0,srad);
	pOld = pStart;
	for(short int i=1; i < size; i++)
	{
		GetCondition()->SetApproachCondition(i); // 조건 설정
		pMove = pStart;
/// approach
		pNew = new CCl_Ele(pMove);
		pNew->ReverseAll();
		pNew->SetApproachCondition(i,pMove->GetColorNo(),m_pWireSetInfo,TRUE);
//		pNew->SetProperty(i,m_pWireSetInfo,pMove->GetColorNo());
//		pNew->SetShareData(i,POS_APP_INI_CODE,GetCondition());
//		pNew->SetApproachType(TYPE_APPROACH);
#ifdef _DEBUG
		pNew->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
////////////////
		pOld = pOld->InsertAt(pNew);

		pMove = pMove->GetPre();
		while(pMove != pEnd)

		{
			pNew = new CCl_Ele(pMove);
			pNew->ReverseAll();
			pNew->SetProperty(i,m_pWireSetInfo,pMove->GetColorNo());
			pOld->InsertAt(pNew);
#ifdef _DEBUG
			pNew->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
			pMove = pMove->GetPre();
			pOld = pNew;
		}
/////////// Retract
		pNew = new CCl_Ele(pMove);
		pNew->ReverseAll();
//		pNew->SetProperty(i,m_pWireSetInfo,pMove->GetColorNo());
//		pNew->SetDiaComCancelOnly(CODE_DIR_COM_CANCEL);
//		pNew->SetApproachType(TYPE_RETRACT);
		pNew->SetRetractCondition(i,pNew->GetColorNo(),m_pWireSetInfo);
#ifdef _DEBUG
		pNew->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif

		pOld = pOld->InsertAt(pNew);
//////////////
		i++;
		if(i < size)
		{
			GetCondition()->SetApproachCondition(i); // 조건 설정
			pMove = pEnd;
			pNew = new CCl_Ele(pMove);
//			pNew->ReverseAll();
			pNew->SetApproachCondition(i,pMove->GetColorNo(),m_pWireSetInfo);
#ifdef _DEBUG
			pNew->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
			pOld = pOld->InsertAt(pNew);
			pMove = pMove->GetNext();
			while(pMove != pStart)
			{
				pNew = new CCl_Ele(pMove);
	//			pNew->ReverseAll();
				pNew->SetProperty(i,m_pWireSetInfo,pMove->GetColorNo());
				pOld->InsertAt(pNew);
#ifdef _DEBUG
				pNew->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
				pMove = pMove->GetNext();
				pOld = pNew;
			}
/////////// Retract
//			pMove = pMove->GetNext();
			pNew = new CCl_Ele(pMove);
//			pNew->ReverseAll();
//			pNew->SetProperty(i,m_pWireSetInfo,pMove->GetColorNo());
//			pNew->SetDiaComCancelOnly(CODE_DIR_COM_CANCEL);
//			pNew->SetApproachType(TYPE_RETRACT);
			pNew->SetRetractCondition(i,pNew->GetColorNo(),m_pWireSetInfo);
#ifdef _DEBUG
			pNew->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
		pOld = pOld->InsertAt(pNew);
//////////////
		}
	}
	if(rad > 0)
		pStart->AddCircle(rad,-1,true);
	if(pEnd->GetPre())
		pEnd->GetPre()->AddCircle(rad,-1,true);
	else
		return;

	if((size & 1) == 0)
	{ // 짝수일때 다음까지 급송이송 추가
//		pOld->SetPause(STR_WIRE_BREAK);
		CDPoint pts,pte;
		pts = pOld->GetXYPoint();
		pte = pStart->GetXYPoint(TRUE);
		pNew = new CCl_Ele(pEnd->GetPre(),pts,pte);
		pNew->SetProperty(0,m_pWireSetInfo,COLOR_WHITE);
		pNew->SetMoveCode(MOVE_LINE_RAPID);
		pNew->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,255));
//		pOld->SetPause(STR_WIRE_BREAK);
		pNew->SetPause(STR_WIRE_BREAK);//STR_WIRE_THREAD
		pOld->InsertAt(pNew);
	}
}


void CCl_Group::Punch_Join_RebuildPath()
{
	BOOL b1st;
	CCl_Ele * pHeadEle,* pCur,* pStart,* pEnd;//,* pAdd;
	pHeadEle = (CCl_Ele*)m_pArrIndiEle->GetAt(0);
	pHeadEle->RepleaceDiaCompensation(GetCondition()->GetColor(),CODE_DIR_COM_CANCEL);
	pCur = pHeadEle;
	int colchg = GetCondition()->GetColor();
	int col;
	b1st = FALSE;
	CDPoint pts,pte;
//	double lng;
	GetCondition()->SetApproachCondition(0); // 조건 설정
	while(pCur)
	{
		col = pCur->GetColorOrigin();
		if(col == colchg)
		{
			pStart = pCur;
			pts = pStart->GetXYPoint(FALSE);
#ifdef _DEBUG
			pts.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
			pCur = pCur->GetNext();
			while(pCur)
			{
				col = pCur->GetColorOrigin();
				if(col != colchg)
				{
					pStart->SetApproachCondition(0,pStart->GetColorNo(),m_pWireSetInfo);
					pEnd = pCur->m_pReverse;
					pEnd->SetRetractCondition(0,pEnd->GetColorNo(),m_pWireSetInfo);
#ifdef _DEBUG
					pStart->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
					pEnd->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
					if((pStart == NULL)  || (pStart->GetPre() == NULL)|| (pEnd == NULL) || (pEnd->GetPre() == NULL))
					{
						AfxMessageBox(_T("Color mismatch"));
						return;
					}
					else if(pStart == pEnd)
					{
						AfxMessageBox(_T("There must be 2 or more elements"));
						return;
					}
					Punch_Join_Append(pEnd,pStart);//2~차 경로 추가
					GetCondition()->SetApproachCondition(0); // 조건 설정
					break;
				}
				pCur = pCur->GetNext();
			}
			if(pCur == NULL)
			{
				AfxMessageBox(_T("The last element color is mismatch"));
				return;
			}
		}
		pCur = pCur->GetNext();
	}
}

CCl_Ele * CCl_Group::CheckUnderCut()
{
	BOOL bok = TRUE;
	double ang,angnext,ba;
	CDPoint pte;
	double angMax = g_GetAngleUnderCut();
	CCl_Ele * pEle,* pUnder;
	pUnder = NULL;
	pEle = GetAt(0);
	if(pEle->GetMoveType() == MOVE_LINE)
		ang = pEle->GetAngle();
	else
			ang = ((CArc*)pEle->GetElement())->GetAngleTangentUnderCut(FALSE);
	pEle = pEle->m_pNext;
	while(pEle)
	{
		if((pEle->GetMoveType() == MOVE_LINE) && (pEle->m_pReverse->GetMoveType() == MOVE_LINE))
		{
			angnext = pEle->GetAngle();
			ba = g_BetweenAngAbs(ang,angnext);
			if(ba < angMax)
			{
				bok = FALSE;
				pte = pEle->GetXYPoint(FALSE);
				pUnder = pEle;
				break;
			}
		}
		else if((pEle->m_pReverse->GetMoveType() == MOVE_LINE) && (pEle->GetMoveType() != MOVE_LINE))
		{
			angnext = ((CArc*)pEle->GetElement())->GetAngleTangentUnderCut(TRUE);
			ba = g_BetweenAngAbs(ang,angnext);
			if(ba < angMax)
			{
				bok = FALSE;
				pte = pEle->GetXYPoint(FALSE);
				pUnder = pEle;
				break;
			}
			angnext = ((CArc*)pEle->GetElement())->GetAngleTangentUnderCut(FALSE);
		}
		else if((pEle->m_pReverse->GetMoveType() != MOVE_LINE) && (pEle->GetMoveType() == MOVE_LINE))
		{
			angnext = pEle->GetAngle();
			ba = g_BetweenAngAbs(ang,angnext);
			if(ba < angMax)
			{
				bok = FALSE;
				pte = pEle->GetXYPoint(FALSE);
				pUnder = pEle;
				break;
			}
		}
		else
		{
			angnext = ((CArc*)pEle->GetElement())->GetAngleTangentUnderCut(TRUE);
			ba = g_BetweenAngAbs(ang,angnext);
			if(ba < angMax)
			{
				bok = FALSE;
				pte = pEle->GetXYPoint(FALSE);
				pUnder = pEle;
				break;
			}
			angnext = ((CArc*)pEle->GetElement())->GetAngleTangentUnderCut(FALSE);
		}
		pEle = pEle->m_pNext;
		ang = angnext;
	}
	if(bok == FALSE)
	{
		CString str,str1;
//		str.LoadStringW(g_hInstance,IDS_MESSAGE_1014);
//		g_SendMessageLog(MSG_LOG,1,(PVOID)&str);
		str.LoadStringW(g_hInstance,IDS_MESSAGE_1015);
		str1.Format(str,angMax,ba);
		g_SendMessageLog(MSG_LOG,1,(PVOID)&str1);
		SetLastErrorPoint(pte);
	}
	return pUnder;
}

CCl_Ele * CCl_Group::GetApproachCorner(int no,CCl_Ele * pApp,CCl_Ele * pOrg,CCl_Ele * pNext)
{
	ASSERT(pOrg);
	CDPoint ptExt,ptNor,pt1,ptst,ptend;
	CDraw *off1,*off2;
	ELEMENT ele;
	double ang;
	ptst = pOrg->GetPoint();
	ptend = pNext->GetXYPoint();
	if(ptst.Length(ptend) > ZERO)
	{
		double lng = m_pWireSetInfo->GetAppNorLength(no);
		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
			lng = 0 - lng;
//		if(GetCondition()->GetWaterPiercing() == SHEARING_BLANKING)
//			lng = 0 - lng;
		off1 = pOrg->GetElement()->Offset(lng);
		pt1 = off1->GetPoint();
		pApp->SetXYPoint(pt1,FALSE);
		pApp->m_pReverse->SetXYPoint(pt1,TRUE);
		SetHomeStartPoint(pt1);
		delete off1;
	}
	else
	{
		double lng = 0.01; //m_pWireSetInfo->GetAppNorLength(no);
		CDPoint pt2;
		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
			lng = 0 - lng;
//		if(GetCondition()->GetWaterPiercing() == SHEARING_BLANKING)
//			lng = 0 - lng;

		pt1 = pOrg->GetElement()->GetPoint();
		off1 = pOrg->GetElement()->Offset(lng);
		off2 = pNext->GetElement()->Offset(lng);
		int rt;
		rt = off1->Intersection(off2,pt1,pt2,ele);
		if(rt == 0)
		{
			pt2 = off1->GetPoint();
		}
		lng = m_pWireSetInfo->GetAppNorLength(no);
		ang = pt1.Angle(pt2);
		pt2 = pt1.Rotate(ang,lng);
		pApp->SetXYPoint(pt1,TRUE);
		pApp->SetXYPoint(pt2,FALSE);
		SetHomeStartPoint(pt2);
		pApp->m_pReverse->SetXYPoint(pt2,TRUE);
		delete off1;
		delete off2;
	}
	return pApp;
}

////////////////////////////////////////////////////////////////////////////////
//워터젯용 접근
/////////////////////////////////////////////////////////////////////////
CCl_Ele * CCl_Group::GetApproachVerticaltyWater(int no,CCl_Ele * pOrg,CCl_Ele * pNext)
{
	CCl_Ele * pVet = NULL;
	CDPoint ptExt,ptNor;
	double angNor;
	double lng = m_pWireSetInfo->GetAppNorLength(no);

	pVet = new CCl_Ele(pOrg);
	pVet->SetMoveType(MOVE_LINE);

	double lngpt;
	lngpt = m_ptOrigin.Length(m_ptEnd);
	if((GetCutType() == OPEN_CUT) && (lngpt > 1e-3))
	{
		CDPoint pt;
		pt = pVet->GetPointLength(lng,FALSE);
		pVet->SetXYPoint(pt,FALSE);
	}
	else
	{
		switch(pNext->GetMoveType())
		{
			case MOVE_LINE:
			{
				angNor = pNext->GetAngle(TRUE);
				if((m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT) || (m_pWireSetInfo->GetTurnType() == TURN_LEFT))
					angNor = angNor + ( PI / 2.);
				else if((m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT) || (m_pWireSetInfo->GetTurnType() == TURN_LEFT))
					angNor = angNor - ( PI / 2.);

				CDPoint ptNor;
				ptNor = pNext->GetXYPoint(FALSE).Rotate(angNor,lng);
				pVet->SetXYPoint(ptNor,FALSE);
			}break;
			case MOVE_ARC_CW:
			{ // 시계 방향 일때
				angNor = pNext->GetCenterPoint().Angle(pNext->GetXYPoint(FALSE));

				if((m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT) || (m_pWireSetInfo->GetTurnType() == TURN_LEFT))
					pVet->SetXYPoint(pNext->GetCenterPoint().Rotate(angNor,pNext->GetRadius()+lng),FALSE);
				else if((m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT) || (m_pWireSetInfo->GetTurnType() == TURN_LEFT))
					pVet->SetXYPoint(pNext->GetCenterPoint().Rotate(angNor,pNext->GetRadius()-lng),FALSE);
			}break;
			case MOVE_ARC_CCW:
			{
				angNor = pNext->GetCenterPoint().Angle(pNext->GetXYPoint(FALSE));

				if((m_pWireSetInfo->GetOffsetDir(no) == OFFSET_LEFT) || (m_pWireSetInfo->GetTurnType() == TURN_LEFT))
				{
					pVet->SetXYPoint(pNext->GetCenterPoint().Rotate(angNor,pNext->GetRadius()-lng),FALSE);
				}
				else if((m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT) || (m_pWireSetInfo->GetTurnType() == TURN_LEFT))
				{
					ptNor = pNext->GetCenterPoint().Rotate(angNor,pNext->GetRadius()+lng);
					pVet->SetXYPoint(ptNor,FALSE);
				}
			}break;
		}
	}
//	pVet->SetTaperAngle(0.);
	pOrg->Insert(pVet);
	return pVet;
}
CCl_Ele * CCl_Group::SetRetractVerticaltyWater(int no,CCl_Ele * pTail)
{
	BOOL badd = FALSE;
	CCl_Ele * pEleLast = GetLastIndi(no);
	if(pTail != NULL)
		pEleLast = pEleLast->m_pReverse;
//	extlng = fabs(m_pWireSetInfo->GetRctExtLength(no));
	CDPoint ptLast;
	int cnt;
	COLORREF color;
	if(m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF)
		color = COLOR_CUTOFF;
	else if(m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_AUTO)
		color = COLOR_REST;
	else
		color = m_pWireSetInfo->GetColor();

	double lng	=	m_pWireSetInfo->GetRctNorLength(no);
	cnt = GetSizeIndi(no);
	if(pTail == NULL)
	{
		badd = TRUE;
		pTail = new CCl_Ele(pEleLast,pEleLast->GetXYPoint(),pEleLast->GetXYPoint());
		pTail->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
	}
//		pEleNew->SetIsApproach(TRUE);
	double lngpt;
	lngpt = m_ptOrigin.Length(m_ptEnd);
	if((GetCutType() == OPEN_CUT_WATERJET) && (lngpt > 1e-3))
	{
		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
			lng = 0 - lng;

		CDraw *off1;
		off1 = pEleLast->GetElement()->Offset(lng);
		pTail->SetXYPoint(m_ptEnd);
		CDPoint pt;
		pt = off1->GetPoint(FALSE);
		pTail->SetXYPoint(pt);
		delete off1;
	}
	else
	{
		CCl_Ele * pHead = GetAtIndi(no,2);
		CDraw *off1,*off2;
		ELEMENT ele;
		CDPoint pt1;
		double lng = 0.01; //m_pWireSetInfo->GetAppNorLength(no);
		CDPoint pt2;
		if(m_pWireSetInfo->GetOffsetDir(no) == OFFSET_RIGHT)
			lng = 0 - lng;

		pt1 = pTail->GetElement()->GetPoint(FALSE);
		off1 = pEleLast->GetElement()->Offset(lng);
		off2 = pHead->GetElement()->Offset(lng);
		int rt;
		rt = off1->Intersection(off2,pt1,pt2,ele);

		lng = m_pWireSetInfo->GetRctNorLength(no);
		double ang = pt1.Angle(pt2);
		pt2 = pt1.Rotate(ang,lng);
		pTail->SetXYPoint(pt2);
		delete off1;
		delete off2;
	}
//	if((m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF) || (m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_AUTO))
//	{ // 펀치 Cutoff시 절단코드 삽입
//		pEleNew->SetPause(STR_WIRE_BREAK);
//	}
	if(badd)
	{
		pTail->SetTaperAngle(0.);
		pTail->SetShareData(no,POS_RCT_CODE,GetCondition());
		pEleLast->Insert(pTail);
	}
	return pEleLast;
}


void CCl_Group::SetLeadInOut_Waterjet(int no)
{
	CCl_Ele * pHeadEle,* pTail;
	pHeadEle = GetAtIndi(no,0); 
	pTail = GetAtIndi(no,-1);
	GetApproachCorner(no,pHeadEle->m_pNext,pHeadEle->m_pNext->m_pNext,pTail);
 	pTail = SetRetractVerticaltyWater(no);
//	CDraw * pOrg = pHeadEle->m_pNext->GetElement();
//	pOrg->SetPoint(pAdd->GetElement()->GetPoint());
//	pOrg->SetPoint(pAdd->GetElement()->GetPoint(FALSE),FALSE);
//	delete pAdd;
}



BOOL CCl_Group::CreateAll_Condition_Waterjet(BOOL bReplc, CDPoint * ptPick)
{
	BOOL rt = TRUE;
	RemoveAll_Indi(false);
	SetAxis(AXIS_2);
	if(GetCutType() == DRILL_CUT)
	{
		unsigned __int16 ii = 0;
		m_ArrSqc.Add(ii);
		CCl_Ele * pHeadEle;
		pHeadEle = new CCl_Ele(GetHomeStartPoint());
		pHeadEle->SetProperty(0,CODE_DIR_COM_CANCEL,MOVE_LINE_RAPID,CODE_DIR_TAPER_OFF,
			GetCondition()->GetOffsetAddress(0),GetCondition()->GetFeedrate(0),
			GetCondition()->GetElectronic(0),GetCondition()->GetTaperAngle(0,FALSE),GetCondition());
	//	pHeadEle->ResetCondition();

	// 실제 가공 경로를 만든다
		pHeadEle->SetColor(GetCondition()->GetColor());
		m_pArrIndiEle->Add(pHeadEle);
		return rt;
	}
	m_pWireSetInfo->SetAppEdgeType(NORMAL_CUT);

	CDPoint ptCen;
	CDPoint ptStart = GetHomeStartPoint();
	int noCut = 0;

	SetGroupInOut(noCut,ptStart,ptPick);  // 
	if(m_pWireSetInfo->IsUnderCutRecover())
	{
		CheckSmallRadius(noCut);
	}
	SetLeadInOut_Waterjet(noCut);  // lead in/out수직 요소 삽입 
	SetCutSequence(SQC_COMPLETE,_T(""),FALSE);
	SetRectWater();
	return rt;
}


BOOL CCl_Group::CreateAll_Condition(int nFix, CDPoint * ptPick)
{
	BOOL bok = TRUE;
	RemoveAll_Indi(false);
	SetAxis(AXIS_2);
	if(GetCutType() == DRILL_CUT)
	{
		unsigned __int16 ii = 0;
		m_ArrSqc.Add(ii);
		CCl_Ele * pHeadEle;
		pHeadEle = new CCl_Ele(GetHomeStartPoint());
		pHeadEle->SetProperty(0,CODE_DIR_COM_CANCEL,MOVE_LINE_RAPID,CODE_DIR_TAPER_OFF,
			GetCondition()->GetOffsetAddress(0),GetCondition()->GetFeedrate(0),
			GetCondition()->GetElectronic(0),GetCondition()->GetTaperAngle(0,FALSE),GetCondition());
	//	pHeadEle->ResetCondition();

	// 실제 가공 경로를 만든다
		pHeadEle->SetColor(GetCondition()->GetColor());
		m_pArrIndiEle->Add(pHeadEle);
		return TRUE;
	}
	if(GetCutType() == CIRCLE_CUT)
	{
		m_pWireSetInfo->SetAppEdgeType(NORMAL_CUT);
	}
	if((m_pWireSetInfo->GetAppEdgeType() == EDGE_CUT) && (GetCutType() == CLOSE_CUT))
		ReplaceEdgeApproach(ptPick);// 수직에서 모서리 접근으로 바꾼다

	CDPoint ptCen;
//	double area = GetArea(ptCen);
	m_pWireSetInfo->SetPunchBridgeNo(1);
	CDPoint ptStart = GetHomeStartPoint();
	int size = m_pWireSetInfo->GetCutNoGrid();
  if(GetCondition()->GetPathType() == PATH_PUNCH_JOIN)
		size = 1;
	else 	if(GetCondition()->GetEjectMode() != NO_EJECT_NO)
	{
		CheckStartPoint_In_Element();
	}

	for(int noCut = 0; noCut <size;  noCut++)
	{
		GetCondition()->SetApproachCondition(noCut); // 조건 설정

		if((m_pWireSetInfo->GetGridCutModeDir(noCut) == PATH_MODE_REVERSE) 
						|| (m_pWireSetInfo->GetGridCutModeDir(noCut) == PATH_MODE_AUTO))
			ReverseClEle();
		else if((m_pWireSetInfo->GetGridCutModeDir(noCut) == PATH_MODE_CUTOFF) 
											&& ((noCut & 1) == 0))
			ReverseClEle();  //펀치 짝수 나머지 가공 할때
//#ifdef _DEBUG
//			PrintMessage(g_hwndCommand,WM_USER_MESSAGE_INFO,MSG_INFO);
//#endif

		SetGroupInOut(noCut,ptStart,ptPick);  // 
////  색깔별 속성 변경
		if(GetCondition()->IsColorCnd_Apply() == TRUE)
		{
			if(	ChangePropertyByColor(noCut) == TRUE)
			{
				GetCondition()->SetGridTaperDir(noCut,RIGHT_TAPER_CONE);
				CCl_Ele * pEle;
				pEle = Find_App_Retract_Ele(noCut,TYPE_APPROACH);
				pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);
			}
////////////////
///////색상별 옵셑
			ChangeOffsetByColor(noCut);
//////////////////////
		}
		if(GetCondition()->IsUnderCutRecover())
		{
			CheckSmallRadius(noCut);
		}

		if(GetCutType() != CIRCLE_CUT)
		{
			if(!GetCondition()->IsStriperUnused())
 				ReplaceStrriperCornerIndi(noCut);  // 코너 라운딩 R 제어 
//		if(!m_pWireSetInfo->IsIncornerUnused())
				if(CornerFillet(noCut) == FALSE) // 코너 째기 
				{
					bok = FALSE;
//					MessageBeep((WORD)-1);
				}
		}
		if(GetCondition()->IsCorelessCut() &&  (m_pWireSetInfo->GetGridCutModeDir(0) == PATH_MODE_CORELESS) && (noCut == 0))
			OffsetCut();  // coreless가공

		CCl_Ele * pTail = NULL;
		if(GetCutType() == OPEN_CUT_NONE_START)
			SetLeadInOut_Open(noCut);  // lead in/out수직 요소 삽입 
		else
			pTail = SetLeadInOut(noCut);  // lead in/out수직 요소 삽입 

		if(pTail)
			pTail->SetProperty_PauseStr(GetCondition());
//			GetCondition()->SetRetractCondition(noCut); //퇴각조건 읽기
//			pTail->SetProperty_Until_End(noCut,GetCondition(),0); //끝요소까지 퇴각조건 지정

		if((GetCondition()->GetPathType() == PATH_PUNCH) && 
				(GetCondition()->IsPunchStartPoint() == TRUE) && 
				(GetCondition()->GetGridCutModeDir(noCut) == PATH_MODE_CUTOFF))
		{
				if((noCut & 1) == 1)
					ReverseClEleIndiAt(noCut,noCut);
		}
//			pTail = CreateLeadFillet(noCut); // 진입타입

		CreateLeadAppFillet(noCut);
		if(GetCondition()->IsApp2nd() == TRUE)
		{
			if((noCut == 0) && (GetCondition()->GetAppendCondition() == NO_APP_1ST))
				CreateNextCondition(noCut);
			else if((noCut == 1) && (GetCondition()->GetAppendCondition() == NO_APP_2ND))
				CreateNextCondition(noCut);
			else if((GetCondition()->GetGridCutModeDir(noCut) == PATH_MODE_CUTOFF) &&
							(GetCondition()->GetAppendCondition() == NO_APP_CUTOFF))
				CreateNextCondition(noCut);
		}
		pTail = CreateLeadRctFillet(noCut);
		if((noCut == 0) && ((GetCondition()->GetPathType() != PATH_PUNCH) 
								&& (GetCondition()->GetPathType() != PATH_AUTO_ONE)
								&& (GetCondition()->GetPathType() != PATH_AUTO_ZIGZAG)))
			SetPausePosition(0); //잠시멈춤 코드 삽입
		else if((noCut == 1) && ((GetCondition()->GetPathType() == PATH_AUTO_ONE) 
								|| (GetCondition()->GetPathType() == PATH_AUTO_ZIGZAG)))
			SetPausePosition(0); //잠시멈춤 코드 삽입
		else if((noCut == size-1) && (GetCondition()->GetPathType() == PATH_PUNCH))
			SetPausePosition(0); //잠시멈춤 코드 삽입

		if(pTail)
			pTail->SetProperty_PauseStr(GetCondition());

		if((m_pWireSetInfo->GetGridCutModeDir(noCut) == PATH_MODE_REVERSE) 
						|| (m_pWireSetInfo->GetGridCutModeDir(noCut) == PATH_MODE_AUTO))
			ReverseClEle();  //역방향시 첨으로 돌린다.
		else if((m_pWireSetInfo->GetGridCutModeDir(noCut) == PATH_MODE_CUTOFF) 
							&& ((noCut & 1) == 0))
			ReverseClEle(); //펀치 짝수 나머지 가공 할때
		
//	if((m_pWireSetInfo->GetPathType() == PATH_PUNCH) &&(m_pWireSetInfo->IsPunchStartPoint() == TRUE))
//		ptStart = GetHomeStartPoint();PATH_ONE_WAY
//	else
		if(m_pWireSetInfo->GetPathType() == PATH_ONE_WAY)
			ptStart = GetHomeStartPoint();
		else
			ptStart = GetAtIndi(noCut,-1)->GetXYPoint();
	}  // for noCut

	if(m_pWireSetInfo->GetPathType() == PATH_PUNCH)
	{
		m_pWireSetInfo->SetPunchBridgeNo(0);
		SetBridgeNumberIncrease(m_pWireSetInfo->IsPunchStartPoint());
	}
	else if(GetCondition()->GetPathType() == PATH_PUNCH_JOIN)
	{
		Punch_Join_RebuildPath();
	}
	if(GetCondition()->GetEjectMode() != NO_EJECT_NO)
		SetEjectPin_Condition();
	SetCutSequence(m_pWireSetInfo->GetSequenceMode(),_T(""),FALSE);

//	if(GetCondition()->IsApp2nd() == TRUE)
//		CreateNextCondition();  // 2,3차 진입 조건을 추가한다

//	SetPausePosition(0); //잠시멈춤 코드 삽입

	if(m_pWireSetInfo->IsReturnHome())
	{
		AppendReturnHome(m_pWireSetInfo->GetCuttingNo()-1);
	}
//	ResetUV();  // 각도 마추기
	SetUVElement();
	JoinUVElement();
#ifdef _DEBUG
//			PrintMessageIndiData(g_hwndCommand,WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
//	SetMachinePath(g_pDrawView,g_hdcDrawView);
	SetRect();
	if(m_pWireSetInfo->GetGridTaperDir(0) == RIGHT_TAPER_CYLINDER)
	{
		if(g_isCylinder4Axis() == TRUE)
			Make_Cylinder_4Axis();
		else
			Make_Taper_CylinderType();
	}

	return bok;
}

void CCl_Group::SetBridgeNumberIncrease(BOOL bstart)
{
	int nobrg = GetCondition()->GetPunchBridgeNo();
	nobrg++;
	GetCondition()->SetPunchBridgeNo(nobrg);
	int size = GetCutSizeReal();

	int noCut = GetCondition()->GetCutNoGrid();
	noCut--;
	CCl_Ele * pBrg,* pBrgEnd, * pmajor;
	if(nobrg > 1)
	{
		double lng,lngmin;
		lngmin = DBL_MAX;
		int no,sqc = 0;
		int nomaj = 0;
		int noShort = -1;
		int st = noCut * nobrg;
		pBrgEnd = GetAtIndi(st,0);
		pBrgEnd->SetBridgeStartType(bstart);
		for(int i = st; i < size; i++)
		{
			pmajor = GetAtIndi(nomaj,0);
			lng = pmajor->GetLengthToBridge(pBrgEnd);
			if(lng < lngmin)
			{
				lngmin = lng;
				noShort = i;
				no = sqc;
			}
			nomaj += noCut;
			sqc++;
		}
		for(int i = noShort; i < size; i++)
		{
			pBrg = GetAtIndi(i,0);
			pBrg->SetBridgeSequence(no);
			no++;
		}
	}
	else
	{
		pBrg = GetAtIndi(noCut,0);
		pBrg->SetBridgeSequence(0);
		pBrg->SetBridgeStartType(bstart);
	}
}

void CCl_Group::Make_Taper_CylinderType()
{
	double stHt,endHt;
	CCl_Ele *pStart,*pEnd;
//	htPd = GetHtProduct();
//	m_pWireSetInfo->GetTaperAngle(0,TRUE);
	stHt = GetTaperHt();
	endHt = GetTaperEndHt();
	BOOL rt=FALSE;
	int cnt = m_pArrIndiEle->GetSize();

	for(int noCut = 0; noCut <cnt;  noCut++)
	{
		pStart =Find_App_Retract_Ele(noCut,TYPE_APPROACH);
		pEnd =Find_App_Retract_Ele(noCut,TYPE_RETRACT);
		if(CreateTaper_Cylinder(pStart,pEnd) == TRUE)
			rt = TRUE;
	}
}

void CCl_Group::Make_Cylinder_4Axis()
{
	double stHt,endHt;
	CCl_Ele *pEle,*pStart,*pEnd;
//	htPd = GetHtProduct();
//	m_pWireSetInfo->GetTaperAngle(0,TRUE);
	stHt = GetTaperHt();
	endHt = GetTaperEndHt();
	BOOL rt=FALSE;
	int cnt = m_pArrIndiEle->GetSize();

	for(int noCut = 0; noCut <cnt;  noCut++)
	{
		pStart =Find_App_Retract_Ele(noCut,TYPE_APPROACH);
		pEnd =Find_App_Retract_Ele(noCut,TYPE_RETRACT);
		if(CreateCornerRepleace(pStart,pEnd) == TRUE)
			rt = TRUE;
	}
	if(rt == TRUE)
	{
		SetAxis(AXIS_4);
		for(int noCut = 0; noCut <cnt;  noCut++)
		{
			pEle = GetAtIndi(noCut,0);
			while(pEle)
			{
				pEle->m_pEle4Axis = pEle->m_pEleUV->CreateEle();
				pEle->SetMoveType4(pEle->GetMoveType());
				pEle = pEle->m_pNext;
			}
		}
	}
}

int CCl_Group::GetAtCut_No(int no)
{
	int noArr;
//	int cnt = GetCutSizeReal();
//	if(cnt <= no)
//		noArr = (m_ArrSqc[cnt-1] & BIT_COUNT);
//	else
		noArr = (m_ArrSqc[no] & BIT_COUNT);
	return noArr;
}

void CCl_Group::AppendReturnHome(int no)
{
	if(m_pWireSetInfo->GetRctNorLength(no) != 0)
	{
		CCl_Ele * pLast,* pAdd;
		pLast = GetLastIndi(GetAtCut_No(no));
		pAdd = new CCl_Ele(pLast,pLast->GetXYPoint(),GetHomeEndPoint());
		pLast->Add(pAdd);
	}
}

void CCl_Group::SetPausePosition(double lngstop)
{
	CCl_Ele * pEle,* pPause,* pAdd,* pTail;
	pAdd = NULL;
	CDPoint pt;
	//IsCutoffStop()//
	if(m_pWireSetInfo->GetCodeBefor_Rct() < 2)
	{
		switch(m_pWireSetInfo->GetPathType())
		{
			case PATH_PUNCH:
			{
				pEle = Find_App_Retract_Ele(m_pWireSetInfo->GetCutNoGrid()-1,TYPE_RETRACT);
				pEle = pEle->m_pReverse;
				if(m_pWireSetInfo->GetCodeBefor_Rct() == 0)
					pEle->SetPause(STR_STOP_RETRACT);
				else
					pEle->SetPause(STR_WIRE_BREAK);
			}break;
/*
			case PATH_AUTO_ZIGZAG:
			case PATH_AUTO_ONE:
			{
				pEle = Find_App_Retract_Ele(1,TYPE_RETRACT);
				pEle = pEle->m_pReverse;
				if(m_pWireSetInfo->GetCodeBefor_Rct() == 0)
					pEle->SetPause(STR_STOP_RETRACT);
				else
					pEle->SetPause(STR_WIRE_BREAK);
			}break;
*/
			default:
			{
				pEle = Find_App_Retract_Ele(0,TYPE_RETRACT);
				ASSERT(pEle);
				pEle = pEle->m_pReverse;
				ASSERT(pEle);
				if(m_pWireSetInfo->GetCodeBefor_Rct() == 0)
					pEle->SetPause(STR_STOP_RETRACT);
				else
					pEle->SetPause(STR_WIRE_BREAK);
			}break;
		}
	}

/*
	int i;
	i = m_pWireSetInfo->GetEjectMode();
	if(m_pWireSetInfo->GetEjectMode() >= NO_EJECT_B)
	{
		for(i = 0; i < 10; i++)
		{
			if(m_pWireSetInfo->GetEjectCut_Mode(i) == 0)
				break;
		}
		pEle = Find_App_Retract_Ele(i,TYPE_APPROACH);
		ASSERT(pEle);
		for(i = 0; i < 4; i++)
			pEle = pEle->m_pNext;

		double lngLand = m_pWireSetInfo->GetEjectLength_Land();
		pAdd = new CCl_Ele(pEle,fabs(lngLand)-0.5,true);
		pEle->Insert(pAdd);
		pEle->SetPause(STR_STOP_PAUSE);
	}
*/
	if((m_pWireSetInfo->GetPauseLength() == 0.) || (m_pWireSetInfo->GetGridCutModeDir(0) == PATH_MODE_CORELESS))
		return;

	lngstop = m_pWireSetInfo->GetPauseLength();
	int noCut;
	if((m_pWireSetInfo->GetPathType() == PATH_ONE_WAY) 
		|| (m_pWireSetInfo->GetPathType() == PATH_ZIGZAG) || 
		  (m_pWireSetInfo->GetPathType() == PATH_PUNCH_JOIN))
	{
		noCut = 0;
		lngstop += m_pWireSetInfo->GetRctExtLength(0);
	}
	else if(m_pWireSetInfo->GetPathType() == PATH_PUNCH)
	{
		noCut = m_pWireSetInfo->GetCutNoGrid()-1;
	}
	else
		noCut = 1;

	int noDis = 0;
	switch (m_pWireSetInfo->GetRetractType(noCut))
	{
		case RETRACT_TYPE_HALF:
		case RETRACT_TYPE_FULL:
		{
			noDis = 1;
			break;
		}
		case RETRACT_TYPE_ROUND:
		case RETRACT_TYPE_FILLET:
		{
			noDis = 2;
			break;
		}
	}

	pTail = pEle = Find_App_Retract_Ele(noCut,TYPE_RETRACT);
	pEle = pEle->m_pReverse;
	pPause = FindByLengthReverse(pEle,lngstop,pt);
#ifdef _DEBUG
	pt.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
	if(pPause != NULL)
	{
		if(pPause->GetElement()->GetShapeType() == ENT_LINE)
			pAdd = new CCl_Ele(pPause,pt,pPause->GetXYPoint());
		else if(pPause->GetElement()->GetShapeType() == ENT_ARC)
			pAdd = new CCl_Ele(pPause,pPause->GetColor(),pPause->GetCenterPoint(),
				pPause->GetRadius(),pt,pPause->GetXYPoint());
		else
		{
			CLWPolyLine *p1,*p2;
			p1 = new CLWPolyLine();
			p2 = new CLWPolyLine();
			CDPoint pttemp;
			((CLWPolyLine*)pPause->GetElement())->Divide (&pt,pttemp,p1,p2,0.1);
			pPause->SetElement(p1);
			if(p2->GetList()->GetCount() > 0)
			{
				pAdd = new CCl_Ele ();
				pAdd->SetElement(p2);
				pAdd->SetProperty(pPause);
			}
			else
				delete p2;
		}

		if(pAdd)
		{
			pAdd->SetPause(pPause->GetPause());
			pPause->Insert(pAdd);
			pAdd->SetColor(pPause->GetColorNo());
		}
		pPause->SetCLType(INSERT_STOP_PAUSE);
		pPause->SetPause(STR_STOP_PAUSE);
		pPause->SetShareData(0,POS_PAUSE_ELE,GetCondition());
		pPause->SetProperty_PauseStr(GetCondition());
	}
	return;
}

void CCl_Group::CreateSecondCondition(int cnt,int bt,double lng,CCl_Ele * pTarget,CString str,BOOL bForward)
{
	CCl_Ele * pAdd;
	CDPoint pt;
	if(pTarget == NULL) return;
	pTarget = pTarget->FindByLength(fabs(lng),pt,bForward);
	if(pTarget)
	{
		if(pTarget->GetMoveType() == MOVE_LINE)
			pAdd = new CCl_Ele(pTarget,pt,pTarget->GetXYPoint());
		else
		{
			pAdd = new CCl_Ele(pTarget,pTarget->GetColor(),
			pTarget->GetCenterPoint(),pTarget->GetRadius(),pt,pTarget->GetXYPoint());
		}
		pAdd->SetCLType(INSERT_2ND_ELE + cnt);

		pTarget->SetShareData(bt,POS_2ND_ELE,GetCondition());
		if(lng < 0)
		{
			pAdd->SetApproachType(FALSE);
			pTarget->SetTaperAngle(0);
		}
		pTarget->Insert(pAdd);
		pTarget->SetPause(STR_STOP_NONE);
		pAdd->SetColor(pTarget->GetColorNo());

		pTarget->SetProperty_PauseStr(GetCondition());
		pAdd->SetProperty_PauseStr(GetCondition());
	}
}

void CCl_Group::CreateNextCondition(int no)
{
	BOOL rt;
	CString s2nd,s3rd,str,str1;
	double d2nd,d3rd;
	double lng[2];
	CCl_Ele * pAdd,* p1st,* p2nd;
	p1st = p2nd = NULL;
	int bTail2,bTail3,bt,bt1;//,nobrg,nobase;
	s2nd = GetCondition()->GetCommandAppElecAdd(2,d2nd,bTail2);
	s3rd = GetCondition()->GetCommandAppElecAdd(3,d3rd,bTail3);
//	nobase = 	GetCondition()->GetCutNoGrid() - 1;
//	nobrg = nobase * GetCondition()->GetPunchBridgeNo();
//	no--;
//	nobase *= no;
//	nobrg += no;
	for(int i=0; i < 2; i++)
	{
		if(i == 0)
		{
			if(d3rd < d2nd)
			{
				str = s3rd;
				str1 = s2nd;
				lng[0] = d3rd;
				lng[1] = d2nd;
				bt = bTail3;
				bt1 = bTail2;
				rt=1;
			}
			else
			{
				bt1= bTail3;
				bt = bTail2;
				lng[0] = d2nd;
				lng[1] = d3rd;
				str1= s3rd;
				str = s2nd;
				rt=0;
			}
		}
		else
		{
			str = str1;
			bt = bt1;
			rt ^= 1;
		}
		if(lng[i] == 0) continue;

		if(lng[i] < 0)
		{
			if((GetCondition()->GetPathType() == PATH_PUNCH) && (GetCondition()->GetAppendCondition() == NO_APP_CUTOFF))
			{
				if(bt)
				{
					p1st = Find_App_Retract_Ele(no,TYPE_RETRACT);
					p1st = p1st->m_pReverse;
				}
				else
				{
					p1st = Find_App_Retract_Ele(no,TYPE_APPROACH);
				}
			}
			else if(GetCondition()->GetAppendCondition() == NO_APP_2ND)
			{
				if(bt == TRUE)
				{
					p1st = Find_App_Retract_Ele(no,TYPE_RETRACT);
					p1st = p1st->m_pReverse;
				}
				else
				{
					p1st = Find_App_Retract_Ele(no,TYPE_APPROACH);
				}
			}
			else
			{
				if(bt == TRUE)
				{
					p1st = Find_App_Retract_Ele(no,TYPE_RETRACT);
					p1st = p1st->m_pReverse;;
				}
				else
				{
					p1st = Find_App_Retract_Ele(no,TYPE_APPROACH);
					if((i == 1) && (p1st->GetCLType() == INSERT_2ND_ELE))
					{
						p1st = p1st->m_pNext;
					}
				}
			}
			CreateSecondCondition(i,rt,lng[i],p1st,str,FALSE);
		}
		else if(lng[i] > 0)
		{
			if((GetCondition()->GetPathType() == PATH_PUNCH) && (GetCondition()->GetAppendCondition() == NO_APP_CUTOFF))
			{
				if(bt)
				{
					p1st = Find_App_Retract_Ele(no,TYPE_RETRACT);
				}
				else
				{
					p1st = Find_App_Retract_Ele(no,TYPE_APPROACH);
					p1st = p1st->m_pNext;
					if((i == 1) && (p1st->GetCLType() == INSERT_2ND_ELE))
					{
						p1st = p1st->m_pNext;
					}
				}
			}
			else if(GetCondition()->GetAppendCondition() == NO_APP_2ND)
			{
				p1st = Find_App_Retract_Ele(no,TYPE_APPROACH);
				p1st = p1st->m_pNext;
				if((i == 1) && (p1st->GetCLType() == INSERT_2ND_ELE))
					p1st = p1st->m_pNext;
			}
			else
			{
				p1st = Find_App_Retract_Ele(no,TYPE_APPROACH);
				p1st = p1st->m_pNext;
				if((i == 1) && (p1st->GetCLType() == INSERT_2ND_ELE))
					p1st = p1st->m_pNext;
			}
//			CreateSecondCondition(rt,lng,p1st,str,TRUE);
			CDPoint pt;
			p1st = FindByLength(p1st,lng[i],pt);
			if(p1st)
			{
				if(p1st->GetMoveType() == MOVE_LINE)
					pAdd = new CCl_Ele(p1st,pt,p1st->GetXYPoint());
				else
				{
					pAdd = new CCl_Ele(p1st,p1st->GetColor()
							,p1st->GetCenterPoint(),p1st->GetRadius()
							,pt,p1st->GetXYPoint());
				}

				pAdd->SetColor(p1st->GetColorNo());
				pAdd->SetCLType(INSERT_2ND_ELE + i);
				p1st->Insert(pAdd);
				p1st->SetPause(STR_STOP_NONE);
				p1st->SetShareData(rt,POS_2ND_ELE,GetCondition());
				p1st->SetProperty_PauseStr(GetCondition());
	//				int len = sizeof(TCHAR[SIZE_DOUBLE_CHAR])*MAX_MACHINE_NO;
//				ZeroMemory(p1st->GetProperty()->strMisc,len);
			}
		}
	}  // if(fabs(d2nd - d3rd) > 0.001)
	return;
}


CCl_Ele * CCl_Group::OnLength(CDPoint pt,double & lng)
{
	CCl_Ele * pEle,* pSel;
	CDPoint ptInt,ptSel;
	double minlng = 1e10;
	double dist;
	pEle = m_pHead;
	pSel = NULL;
	while(pEle)
	{
		if(pEle->IsPtOnLine(pt,ptInt,dist))
		{
			if(dist < minlng)
			{
				pSel = pEle;
				ptSel = ptInt;
				minlng = dist;
			}
		}
		pEle = pEle->m_pNext;
	}
	lng = 0;
	pEle = m_pHead;
	while(pEle)
	{
		if(pEle == pSel)
		{
			dist = pEle->GetLength(ptSel,TRUE);
			lng += dist;
			break;
		}
		else
			lng += pEle->GetLength();

		pEle = pEle->m_pNext;
	}
	return pSel;
}

CDPoint CCl_Group::GetPosition(double lng)
{
	CDPoint pst;
	double tlng,sum;
	tlng= GetLength();
	tlng += lng;
	sum = 0.;
	CCl_Ele * pEle = m_pHead;
	while(pEle)
	{
		if((pEle->GetLength() + sum) < tlng)
			sum += pEle->GetLength();
		else
		{
			pst = pEle->GetPointLength((tlng-sum),TRUE);
			return pst;
		}
		pEle = pEle->m_pNext;
	}
	return CDPoint(999.,999.);
}

double CCl_Group::GetLength()
{
	ASSERT(m_pHead);
	double lng = 0.;

	CCl_Ele * pEle = m_pHead;
	CDPoint pt;
	if(GetCutType() == CIRCLE_CUT)
	{
		lng = 2. * PI * pEle->GetRadius();
	}
	else
	{
		while(pEle)
		{
			lng += pEle->GetLength();
			pEle = pEle->m_pNext;
		}
	}
	return lng;
}
/* //////////////////////////////////////////////////
0 = 시작부터 끝까지
1 = 시작과 퇴각 전 까지
2 = 본 가공만
*////////////////////////////////////////////////////
double CCl_Group::GetLengthIndi(int mode,int no)
{
	ASSERT(m_pHead);
	double lng = 0.;
	if(GetCutType() == DRILL_CUT)
		return 1;
	CCl_Ele * pStart,* pEnd;
	pStart = GetAtIndi(no,0);
	pEnd = GetLastIndi(no);
	switch(mode)
	{
		case 1:	
		{
			switch(GetPathType())
			{
				case PATH_ZIGZAG:
				case PATH_ONE_WAY:
				{
					pEnd = Find_App_Retract_Ele(no,TYPE_RETRACT); 
					pEnd = pEnd->m_pReverse;
				}break;
				case PATH_AUTO_ONE:
				case PATH_AUTO_ZIGZAG:
				{
					pEnd = Find_App_Retract_Ele(no,TYPE_RETRACT); 
					pEnd = pEnd->m_pReverse;
				}break;
				case PATH_PUNCH:
				{
					pEnd = Find_App_Retract_Ele(no,TYPE_RETRACT); 
					pEnd = pEnd->m_pReverse;
					while(pStart != pEnd)
					{
						lng += pStart->GetLength();
						pStart = pStart->m_pNext;
					}
					lng += pStart->GetLength();
					int cnt = GetCondition()->GetCutNoGrid()-1;
					pStart = GetAtIndi(cnt,0);
					pStart = pStart->m_pNext;
					pEnd = Find_App_Retract_Ele(cnt,TYPE_RETRACT); 
				}break;
			}
		}break;
		case 2:
		{
			pStart = Find_App_Retract_Ele(no,TYPE_APPROACH);
			if(	pStart == NULL)
			{
				pStart = (CCl_Ele*)m_pArrIndiEle->GetAt(no);
				pStart = pStart->m_pNext;
			}
			else
				pStart = pStart->m_pNext;

			pEnd = Find_App_Retract_Ele(no,TYPE_RETRACT); 
			pEnd = pEnd->m_pReverse;
		}break;
	}

	while(pStart != pEnd)
	{
		lng += pStart->GetLength();
		pStart = pStart->m_pNext;
	}
	lng += pStart->GetLength();
	return lng;
}

void CCl_Group::SetHomeStartPoint(CDPoint pt)
{
	m_ptOrigin = pt;
	m_ptEnd = pt;
}

CDPoint CCl_Group::GetStartPoint()
{
	CDPoint pt;
	if(GetCutType() == DRILL_CUT)
		pt = GetHomeStartPoint();
	else
		pt = GetPostprocessEle(0,0)->GetXYPoint();
	return pt;
}
void CCl_Group::SetStartPoint(CDPoint pt)
{
	CCl_Ele * pEle;
	pEle = GetAtIndi(0,0);
	pEle->SetXYPoint(pt);
	pEle->m_pNext->GetElement()->SetPoint(pt,TRUE);
}

double CCl_Group::GetTotalLength(int type,int cutno)
{
	double lng = GetLength();
	if(lng > 0.)
	{
		if(type <= 1)
			lng += GetHomeStartPoint().Length(GetAt(0)->GetXYPoint());
		if(type == 0)
			lng += GetHomeStartPoint().Length(m_pTail->GetXYPoint());
	}
  return lng;
}

double CCl_Group::GetTotalLengthAt(int type,int cutno)
{
	double lng = GetLengthIndi(type,cutno);
	if(lng > 0.)
	{
		if(type <= 1)
			lng += GetHomeStartPoint().Length(GetAt(0)->GetXYPoint());
		if(type == 0)
			lng += GetHomeStartPoint().Length(m_pTail->GetXYPoint());
	}
  return lng;
}


CCl_Ele * CCl_Group::CreateHeadElement(double lng ,double & relng,CDPoint & ptTail)
{
	if(lng == 0) 
	{
		return NULL;
	}
	CCl_Ele * pEle;
	double incLng = 0.;
	double preLng = 0.;
		pEle = GetHead();
	relng = 0.;
	while(pEle)
	{
		incLng += pEle->GetLength();
		if(incLng >= lng)
		{
			relng = lng-preLng;
			ptTail = pEle->GetPoint(pEle->GetXYPoint(FALSE),relng);
			return pEle;
		}
		pEle = pEle->m_pNext;
		preLng = incLng;
	}
	return pEle;
}

CCl_Ele * CCl_Group::CreateTailPoint(double lng,CDPoint & npt)
{
	CCl_Ele * pEle;
	double incLng = 0.;
	double preLng = 0.;
	int no = 0;
	double extlng = fabs(lng);
	if(lng > 0)
	{
	RESTART:
		pEle = GetHead();
		while(pEle)
		{
			incLng = pEle->GetLength();
			if(incLng >= extlng)
			{
				npt = pEle->GetPoint(pEle->GetXYPoint(FALSE),extlng,TRUE);
	//			if(pEle->GetLengthOn(npt) <= 0.001)
	//				no++;
				return pEle;
			}
			no++;
			pEle = pEle->m_pNext;
			extlng -= incLng;
		}
		goto RESTART;
	}
	else
	{
	RESTARTBACK:
		pEle = GetTail();
		while(pEle)
		{
			incLng = pEle->GetLength();
			if(incLng >= extlng)
			{
				npt = pEle->GetPoint(pEle->GetXYPoint(TRUE),extlng,FALSE);
	//			if(pEle->GetLengthOn(npt) <= 0.001)
	//				no++;
				return pEle;
			}
			no++;
			pEle = pEle->m_pReverse;
			extlng -= incLng;
		}
		goto RESTARTBACK;
	}
	return 0;
}
/*
void CCl_Group::PutElement2Str(int no,CString str, double angMin, double angMax,int insNo)
{
	CCl_Ele * pEle = Find_App_Retract_Ele(no,TYPE_APPROACH);
	CCl_Ele * pTail = GetLastIndi(no);
	double angOld,angNew,angBtw;
	CCl_Ele * pEleOld;
	CDPoint pt;

	if(pEle->m_pNext->GetMoveType() == MOVE_LINE)
	  angOld = pEle->m_pNext->GetPreviouseEleAngle(pEle->GetXYPoint());
	else
	  angOld = pEle->m_pNext->GetPreviouseEleAngle(pEle->GetXYPoint());

	pt = pEle->GetXYPoint();
	pEleOld = pEle;
	pEle = pEle->m_pNext;
	while(pEle->m_pNext != NULL)
//	while((pEle->m_pNext != pTail) && (pEle->m_pNext != NULL))
  {
		angNew = pEle->GetPreviouseEleAngle(pt);
		pt = pEle->GetXYPoint();
		angBtw = pEle->BetweenAngWire(angOld,angNew);
		if(m_pWireSetInfo->GetOffsetDir(no) != 1)
      angBtw = -angBtw;
    if((angBtw >= angMin) && (angBtw <= angMax))
		{
	    if((angBtw != 0) && (pEleOld->GetCLType() == 0) && (pEle->GetCLType() == 0))
			{
				for(int i=0;i< MAX_MACHINE_NO; i++)
					pEleOld->SetMiscString(&str,i);
			}
		}
		if(pEle->GetMoveType() == MOVE_LINE)
			angOld = angNew;
    else 
			angOld = pEle->GetPreviouseEleAngle(pt);
		pEleOld = pEle;

		pEle = pEle->m_pNext;
	}
}
*/


void CCl_Group::PutElement2Str(int no,CString str, double angMin, double angMax,int insNo)
{
	CCl_Ele * pEle = Find_App_Retract_Ele(no,TYPE_APPROACH);
	CCl_Ele * pTail = GetLastIndi(no);
	double angBtw;
	CDPoint pt;

	pt = pEle->GetXYPoint();
	pEle = pEle->m_pNext;
	while(pEle->m_pNext != NULL)
  {
		angBtw = pEle->GetBetweenAngle(pEle->m_pNext);
		if(m_pWireSetInfo->GetOffsetDir(no) != 1)
      angBtw = -angBtw;
    if((angBtw >= angMin) && (angBtw <= angMax))
		{
			if((angBtw != 0) && (pEle->GetCLType() == INSERT_APP_NONE) && (pEle->m_pNext->GetCLType() == INSERT_APP_NONE))
			{
				for(int i=0;i< MAX_MACHINE_NO; i++)
					pEle->SetMiscString(&str,i);
			}
		}
		pEle = pEle->m_pNext;
	}
}

BOOL CCl_Group::CreateEdgeControl(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double rad,double srad,double angMin,double angMax)
{
	BOOL bOk = TRUE;

	rad = fabs(rad);
	CDPoint pts,pte;

	CCl_Ele * pEle, * pNew;
	pEle = pFirst;
	pEle = pEle->m_pNext;
	
	while(pEle->m_pNext != NULL)
	{
		if((pEle->IsDisAbled() == FALSE) && (pEle->GetNext()->IsDisAbled() == FALSE))
		{
			pNew = pEle->EdgeUnderCut_Hole(pEle->m_pNext,COLOR_UNDEL_OMOK,rad,dir,angMin,angMax,g_RateAppHole()/100.);
			if(pNew)
			{
				BOOL rt1,rt2;
				pts= pNew->GetXYPoint(FALSE);
				pte= pNew->GetXYPoint();
				rt1 = pEle->GetElement()->IsPtOn(pts);
				rt2 = pEle->m_pNext->GetElement()->IsPtOn(pte);
				if(rt1 && rt2)
				{
					pEle->Insert(pNew);
					if(srad > 0)
					{
						CCl_Ele * pElepre, * pEle2nd;
						pElepre = pEle->Fillet(pEle->m_pNext,COLOR_UNDEL_OMOK,srad,dir,-179.,179,FALSE);
						if(pElepre)
						{
							pEle->Insert(pElepre);
							pEle = pElepre;
						}

						pEle2nd = pNew->Fillet(pNew->m_pNext,COLOR_UNDEL_OMOK,srad,dir,-179.,179,FALSE);
						if(pEle2nd)
						{
							pNew->Insert(pEle2nd);
							pEle = pEle2nd;
						}
					}
					else
					{
						pEle = pNew;
					}
				}
				else
				{
					CString str,strinfo;
					str.LoadStringW(g_hInstance,IDS_MESSAGE_1013);
					g_SendMessageLog(MSG_LOG,1,(PVOID)&str);
					SetLastErrorPoint(pte);
					if(rt1 == FALSE)
						SetLastErrorPoint(pEle->GetXYPoint());
					else
						SetLastErrorPoint(pEle->m_pNext->GetXYPoint());

					delete pNew;
					bOk = FALSE;
				}
			}
		}
		pEle = pEle->m_pNext;
	}
	return bOk;
}

BOOL CCl_Group::InsertCornerPerpendicular(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double rad,double srad,double angMin,double angMax)
{
	BOOL rt=TRUE;
	rad = fabs(rad);

	CCl_Ele * pEle, * pNew;
	pEle = pFirst;
	
//	while((pEle->m_pNext != pTail) && (pEle->m_pNext != NULL))
	while(pEle->m_pNext != NULL)
	{
		if((pEle->IsDisAbled() == FALSE) && (pEle->GetNext()->IsDisAbled() == FALSE))
		{
			if((pEle->GetCLType() == INSERT_APP_NONE) && (pEle->m_pNext->GetCLType() == INSERT_APP_NONE))
			{
				pNew = pEle->CircleQuadrant_3(pEle->m_pNext,COLOR_UNDEL_OMOK,rad,dir,angMin,angMax,FALSE);
				if(pNew)
				{
					pEle->Insert(pNew);
					pEle = pNew;
				}
			}
		}
		pEle = pEle->m_pNext;
	}
	return rt;
}

BOOL CCl_Group::CreateCornerFillet(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double rad,double srad,double angMin,double angMax)
{
	BOOL bOk = TRUE;

	rad = fabs(rad);

	CCl_Ele * pEle, * pNew;
	pEle = pFirst;
	pEle = pEle->m_pNext;

	BOOL rt1,rt2;
	CDPoint pts,pte;
//	while((pEle->m_pNext != pTail) && (pEle->m_pNext != NULL))
	while(pEle->m_pNext != NULL)
	{
		if((pEle->IsDisAbled() == FALSE) && (pEle->GetNext()->IsDisAbled() == FALSE))
		{
			if((pEle->GetCLType() == INSERT_APP_NONE) && (pEle->m_pNext->GetCLType() == INSERT_APP_NONE))
			{
				pNew = pEle->Fillet(pEle->m_pNext,COLOR_UNDEL_OMOK,rad,dir,angMin,angMax,FALSE);
				if(pNew)
				{
					pts= pNew->GetXYPoint(FALSE);
					pte= pNew->GetXYPoint();
					rt1 = pEle->GetElement()->IsPtOn(pts);
					rt2 = pEle->m_pNext->GetElement()->IsPtOn(pte);
					if(rt1 && rt2)
					{
						pEle->Insert(pNew);
						pEle = pNew;
					}
					else
					{
						if(rt1 == FALSE)
							SetLastErrorPoint(pts);
						else
							SetLastErrorPoint(pte);
						bOk = FALSE;
						delete pNew;
					}
				}
			}
		}
		pEle = pEle->m_pNext;
	}
	return bOk;
}

BOOL CCl_Group::CreateCornerTryAngle(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double dWidth,double lngExt,double angMin,double angMax)
{
	BOOL bOk = TRUE;
	CCl_Ele * pElepre = pFirst;
	CDPoint ptInc;
	CCl_Ele * pEleNew;
	CCl_Ele	* pEleBefore;
	pElepre = pElepre->m_pNext;
	BOOL rt1,rt2;
	CDPoint pts,pte;
	while(pElepre->m_pNext != NULL)
	{
		if((pElepre->IsDisAbled() == FALSE) && (pElepre->GetNext()->IsDisAbled() == FALSE))
		{
			pEleNew = pElepre->Triangle(pElepre->m_pNext,COLOR_UNDEL_OMOK,dir,dWidth,lngExt,angMin,angMax,&pEleBefore);
			if(pEleNew)
			{
				pts= pEleBefore->GetXYPoint(FALSE);
				pte= pEleNew->GetXYPoint();
				rt1 = pElepre->GetElement()->IsPtOn(pts);
				rt2 = pElepre->m_pNext->GetElement()->IsPtOn(pte);
				if(rt1 && rt2)
				{
					pElepre->Insert(pEleBefore);
					pEleBefore->Insert(pEleNew);
					pElepre = pEleNew;

				}
				else
				{
					if(rt1 == FALSE)
						SetLastErrorPoint(pts);
					else
						SetLastErrorPoint(pte);
					bOk = FALSE;
					delete pEleNew;
					delete pEleBefore;
				}
			}
		}
		pElepre = pElepre->m_pNext;
	}
	return bOk;
}

BOOL CCl_Group::CreateTaper_Cylinder(CCl_Ele * pFirst,CCl_Ele * pTail)
{
	BOOL bOk = FALSE;
	CCl_Ele * pPre = pFirst;
	CDPoint ptInc;
	CCl_Ele * pCur,* pNext;
	pCur = pPre->m_pNext;
	if(pCur == NULL) return FALSE;
	BOOL rt1,rt;
	CDPoint pt;
	while((pCur->m_pNext != pTail) && (pCur->m_pNext != NULL))
	{
		pNext = pCur->m_pNext;

		if((pCur->GetMoveType() == MOVE_ARC_CW) || (pCur->GetMoveType() == MOVE_ARC_CCW))
		{
			ELEMENT ele;
			pt = pCur->GetXYPoint();
			rt = pPre->GetElement()->Intersection(pCur->GetElement(),pt,pt,ele);
			if(ele.no == 2)
			{
				double lng = ele.Strp.Length(ele.Endp);
				if(lng < 0.001)
					rt = 1;
			}
			rt1 = pNext->GetElement()->Intersection(pCur->GetElement(),pt,pt,ele);
			if(ele.no == 2)
			{
				double lng = ele.Strp.Length(ele.Endp);
				if(lng < 0.001)
					rt1 = 1;
			}
			if((rt == 1) && (rt1 == 1))
			{  
				if(pPre->Fillet_Replace(pNext,pCur,COLOR_STRIP,pCur->GetRadius(),1) == TRUE)
				{
					rt1 = pPre->GetElement()->Intersection(pNext->GetElement(),pt,pt,ele);
					pCur->SetColor(COLOR_TAPER_CYLINDER);
					pCur->SetCLType(INSERT_TAPER_CYLINDER);
					pPre->SetXYPoint(pt);
					pNext->SetXYPoint(pt,FALSE);
					bOk = TRUE;
				}
			}  // noint

			pPre = pNext;
			pCur = pNext->m_pNext;
		}
		else
		{
			pPre = pPre->m_pNext;
			pCur = pCur->m_pNext;
			pNext = pNext->m_pNext;
		}
	}
	return bOk;
}

BOOL CCl_Group::CreateCornerRepleace(CCl_Ele * pFirst,CCl_Ele * pTail)
{
	BOOL bOk = FALSE;
	CCl_Ele * pPre = pFirst;
	CDPoint ptInc;
	CCl_Ele * pCur,* pNext;
	pCur = pPre->m_pNext;
	if(pCur == NULL) return FALSE;
	BOOL rt1,rt;
	CDPoint pt;
	while((pCur->m_pNext != pTail) && (pCur->m_pNext != NULL))
	{
		pNext = pCur->m_pNext;

		if((pCur->GetMoveType() == MOVE_ARC_CW) || (pCur->GetMoveType() == MOVE_ARC_CCW))
		{
			ELEMENT ele;
			pt = pCur->GetXYPoint();
			rt = pPre->GetElement()->Intersection(pCur->GetElement(),pt,pt,ele);
			if(ele.no == 2)
			{
				double lng = ele.Strp.Length(ele.Endp);
				if(lng < 0.001)
					rt = 1;
			}
			rt1 = pNext->GetElement()->Intersection(pCur->GetElement(),pt,pt,ele);
			if(ele.no == 2)
			{
				double lng = ele.Strp.Length(ele.Endp);
				if(lng < 0.001)
					rt1 = 1;
			}
			if((rt == 1) && (rt1 == 1))
			{  
				if(pPre->Fillet_Replace(pNext,pCur,COLOR_STRIP,pCur->GetRadius(),1) == TRUE)
				{
					bOk = TRUE;
				}
			}  // noint

			pPre = pNext;
			pCur = pNext->m_pNext;
		}
		else
		{
			pPre = pPre->m_pNext;
			pCur = pCur->m_pNext;
			pNext = pNext->m_pNext;
		}
	}
	return bOk;
}

BOOL CCl_Group::CreateCornerRectangle(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double dWidth,double lngExt,double angMin,double angMax)
{
	BOOL bOk = TRUE;
	CCl_Ele * pElepre = pFirst;
	CDPoint ptInc;
	CCl_Ele * pEleNew;
	CCl_Ele	* pEleBefore;
	pElepre = pElepre->m_pNext;
//	while((pElepre->m_pNext != pTail) && (pElepre->m_pNext != NULL))
	CDPoint pts,pte;
	while(pElepre->m_pNext != NULL)
	{
//		pElepre = pElepre->m_pNext;
		if((pElepre->IsDisAbled() == FALSE) && (pElepre->GetNext()->IsDisAbled() == FALSE))
		{
			pEleNew = pElepre->Rectangle(pElepre->m_pNext,COLOR_UNDEL_OMOK,dir,dWidth,lngExt,angMin,angMax,&pEleBefore);
			if(pEleNew)
			{
					pElepre->Insert(pEleBefore);
					pEleBefore->Insert(pEleNew);
					pElepre = pEleNew;
#ifdef _DEBUG
pElepre->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
pEleBefore->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
pEleNew->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
	/*			pts= pEleBefore->GetXYPoint(FALSE);
				pte= pEleNew->GetXYPoint();
				rt1 = pElepre->GetElement()->IsPtOn(pts);
				rt2 = pElepre->m_pNext->GetElement()->IsPtOn(pte);
				if(rt1 && rt2)
				{
					pElepre->Insert(pEleBefore);
					pEleBefore->Insert(pEleNew);
					pElepre = pEleNew;
				}
				else
				{
					if(rt1 == FALSE)
						SetLastErrorPoint(pts);
					else
						SetLastErrorPoint(pte);
					bOk = FALSE;
					delete pEleNew;
					delete pEleBefore;
				}
	*/
			}
		}
		pElepre = pElepre->m_pNext;
	}
	return bOk;
}

BOOL CCl_Group::CreateCornerRectangle45(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double dWidth,double lngExt,double angMin,double angMax)
{
	BOOL bOk = TRUE;
	CCl_Ele * pElepre = pFirst;
	CDPoint ptInc;
	CCl_Ele * pEleNew;
	CCl_Ele	* pEleBefore[2];
	pElepre = pElepre->m_pNext;
	BOOL rt1,rt2;
	CDPoint pts,pte;
//	while((pElepre->m_pNext != pTail) && (pElepre->m_pNext != NULL))
	while(pElepre->m_pNext != NULL)
	{
//		pElepre = pElepre->m_pNext;
		if((pElepre->IsDisAbled() == FALSE) && (pElepre->GetNext()->IsDisAbled() == FALSE))
		{
			pEleNew = pElepre->Rectangle45(pElepre->m_pNext,COLOR_UNDEL_OMOK,dir,dWidth,lngExt,angMin,angMax,pEleBefore);
			if(pEleNew)
			{
				pts= pEleBefore[0]->GetXYPoint(FALSE);
				pte= pEleNew->GetXYPoint();
				rt1 = pElepre->GetElement()->IsPtOn(pts);
				rt2 = pElepre->m_pNext->GetElement()->IsPtOn(pte);
				if(rt1 && rt2)
				{
					pElepre->Insert(pEleBefore[0]);
					pEleBefore[0]->Insert(pEleBefore[1]);
					pEleBefore[1]->Insert(pEleNew);
					pElepre = pEleNew;
				}
				else
				{
					if(rt1 == FALSE)
						SetLastErrorPoint(pts);
					else
						SetLastErrorPoint(pte);
					bOk = FALSE;
					delete pEleNew;
					delete pEleBefore[0];
					delete pEleBefore[1];
				}
			}
		}
		pElepre = pElepre->m_pNext;
	}
	return bOk;
}

void CCl_Group::SetAxis(int axis)
{
	int i = m_Axis;
	i &= 0xfffffff0;
	m_Axis  = i | axis;
}

int CCl_Group::GetAxis()
{
	int i = m_Axis;
	i = i & 0xf;
	return i;
}

BOOL CCl_Group::CornerFillet(int ii)
{
//		CClRemoveSmallRadius cl(m_pClGroup,m_pClGroup->m_pWireSetInfo->GetRemoveCornerSmallRadiusOmok(),TRUE);
//		cl.AllFillet(m_pClGroup->m_pWireSetInfo->GetRemoveCornerSmallRadiusBolok(),FALSE);
	BOOL rt = TRUE;
// 오목
		if(!m_pWireSetInfo->IsIncornerUnused())
		{
			double rad,srad;
			CCl_Ele * pEle = Find_App_Retract_Ele(ii,TYPE_APPROACH);
			CCl_Ele * pTail = GetLastIndi(ii);
			int dir = m_pWireSetInfo->GetOffsetDir(ii); // 진행방향'
			switch (m_pWireSetInfo->GetEdgeInType(ii))
			{
				case CORNER_CTR_TXT:
				{
					PutElement2Str(ii,m_pWireSetInfo->GetEdgeInText(ii),g_angUnderAcuteMin(),g_angUnderAcuteMax(),1);
//					PutElement2Str(ii,m_pWireSetInfo->GetEdgeInText(ii),1,179,1);
				}break;
				case CORNER_CTR_CIR:
				{
					rad = m_pWireSetInfo->GetEdgeInRadius(ii,g_radCornerRound(),srad);
					if(rad < 0.)
						rt = CreateEdgeControl(pEle,pTail,dir,rad,srad,g_angUnderAcuteMin(),g_angUnderAcuteMax());
					else if(rad > 0.)
						rt = CreateCornerFillet(pEle,pTail,dir,rad,srad,g_angUnderAcuteMin(),g_angUnderAcuteMax());
				}break;
				case CORNER_CTR_INSERT:
				{
					if((m_pWireSetInfo->GetEdgeIn_Width(ii)) != 0. && (m_pWireSetInfo->GetEdgeIn_Height(ii) != 0.))
					{
						rt = CreateCornerTryAngle(pEle,pTail,dir,m_pWireSetInfo->GetEdgeIn_Width(ii),m_pWireSetInfo->GetEdgeIn_Height(ii),g_angUnderAcuteMin(),g_angUnderAcuteMax());
					}
				}break;
				case CORNER_CTR_REC:
				{
					if((m_pWireSetInfo->GetEdgeIn_Width(ii)) != 0. && (m_pWireSetInfo->GetEdgeIn_Height(ii) != 0.))
					{
						rt = CreateCornerRectangle(pEle,pTail,dir,m_pWireSetInfo->GetEdgeIn_Width(ii),m_pWireSetInfo->GetEdgeIn_Height(ii),g_angUnderAcuteMin(),g_angUnderAcuteMax());
					}
				}break;
				case CORNER_CTR_REC_45:
				{
					if((m_pWireSetInfo->GetEdgeIn_Width(ii)) != 0. && (m_pWireSetInfo->GetEdgeIn_Height(ii) != 0.))
					{
						rt = CreateCornerRectangle45(pEle,pTail,dir,m_pWireSetInfo->GetEdgeIn_Width(ii),m_pWireSetInfo->GetEdgeIn_Height(ii),g_angUnderAcuteMin(),g_angUnderAcuteMax());
					}
				}break;
				case CORNER_CTR_IN_PERPENDICULAR:
				{
					rad = m_pWireSetInfo->GetEdgeInRadius(ii,g_radCornerRound(),srad);
					InsertCornerPerpendicular(pEle,pTail,dir,rad,srad,g_angUnderAcuteMin(),g_angUnderAcuteMax());
				}break;
			}
		}

// 볼록
		if(!m_pWireSetInfo->IsOutcornerUnused())
		{
			CCl_Ele * pEle = Find_App_Retract_Ele(ii,TYPE_APPROACH);
			CCl_Ele * pTail = GetLastIndi(ii);
			int dir = m_pWireSetInfo->GetOffsetDir(ii); // 진행방향'
//			dir++;
			switch (m_pWireSetInfo->GetEdgeOutType(ii))
			{
				case CORNER_CTR_TXT:
				{
						PutElement2Str(ii,m_pWireSetInfo->GetEdgeOutText(ii),g_angUnderObtuseMin(),g_angUnderObtuseMax(),1);
						
				}break;
				case CORNER_CTR_CIR:
				{
					double rad;
					rad = m_pWireSetInfo->GetEdgeOutRadius(ii);
					if(rad > 0.)
						CreateCornerFillet(pEle,pTail,dir,m_pWireSetInfo->GetEdgeOutRadius(ii),0,g_angUnderObtuseMin(),g_angUnderObtuseMax());
				}break;
				case CORNER_CTR_OUT_RCT:
				{
					if((m_pWireSetInfo->GetEdgeOut_Width(ii)) != 0. && (m_pWireSetInfo->GetEdgeOut_Height(ii) != 0.))
					{
						CreateCornerTryAngle(pEle,pTail,dir,m_pWireSetInfo->GetEdgeOut_Width(ii),m_pWireSetInfo->GetEdgeOut_Height(ii),g_angUnderObtuseMin(),g_angUnderObtuseMax());
					}
				}break;
				case CORNER_CTR_OUT_PERPENDICULAR:
				{
					double rad;
					rad = m_pWireSetInfo->GetEdgeOutRadius(ii);
					if(rad > 0.)
						InsertCornerPerpendicular(pEle,pTail,dir,rad,0,g_angUnderObtuseMin(),g_angUnderObtuseMax());
				}break;
			}  // swich 볼록
		}
		return rt;
}

CCl_Ele * CCl_Group::CreateHeadElementAngle(int no,double ang ,double & reang,CDPoint & ptInt)
{
	CCl_Ele * pEle,* pSel;
	pSel = NULL;
	double angStart,angIndi = 0.;
	double lng;
	pEle = GetAt(0);
	int noInt;
	CDPoint pt,ptStart,ptFirst;
	ptStart = GetHomeStartPoint();
	pt = pEle->GetXYPoint(FALSE);
	angStart = ptStart.Angle(pt);
	double maxlng = 1e11;
	angStart -= ang;
	ptFirst = ptStart.Rotate(angStart,1e10);
	CLine lineStart(ptStart,ptFirst);
	while(pEle)
	{
		pt = pEle->Intersect(&lineStart,ptStart,noInt,lng);
		if(noInt > 0)
		{
			if(lng < maxlng)
			{
				maxlng = lng;
				ptInt = pt;
				pSel = pEle;
			}
		}
		pEle = pEle->m_pNext;
	}
	return pSel;
}

void CCl_Group::CreateCircleAdd_Wen_CCW(int nowen,int count,CCl_Ele * pEleOrg,CCl_Ele * pHeadEle,double angStart,int color,double angExdRct)
{
	double angadd = 15 * PI_RAD;
	MyPoint pt1,pt2,pt11,pt12;
	CCl_Ele * pEleNew ;
	CDPoint ptaddcen,ptCen;
	ptCen = pEleOrg->GetCenterPoint();
	int noint;
	double rad = pEleOrg->GetRadius();
	double angorg = angStart;
	double anginc = (360. / (double)nowen) * PI_RAD;
	double angsel = angadd;
	double bsa,bea;
	for(int i = 0; i < nowen; i++)
	{
		if(pEleOrg->GetMoveType() == MOVE_ARC_CCW)
		{
			if(angsel >  angStart)
				break;
			angsel += anginc;
		}
		else
		{
			if(angsel <  angStart)
				break;
			angsel -= anginc;
		}
	}
	pt1.x = ptCen.x;
	pt1.y = ptCen.y;
	pt1.z = ptCen.z;
	for(int i = 0; i < nowen; i++)
	{
		pt2.x = ptCen.Rotate(angsel,rad-0.13).x;
		pt2.y = ptCen.Rotate(angsel,rad-0.13).y;
		pt2.z = ptCen.z;
		noint = g_IntSC2C(pt1,rad,pt2,0.15,pt11,pt12);
		bsa = ptCen.Angle(pt11.x,pt11.y);
		bea = ptCen.Angle(pt12.x,pt12.y);
		if(bsa > bea)
		{
			g_swap(bsa,bea,bsa,bea);
			g_swap(pt11.x,pt12.x,pt11.x,pt12.x);
			g_swap(pt11.y,pt12.y,pt11.y,pt12.y);
		}
		pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart,bsa);
		pEleNew->SetProperty(count,m_pWireSetInfo,color);
		pHeadEle->Add(pEleNew);
		ptaddcen = CDPoint(pt2.x,pt2.y,pt2.z);
		bsa = ptaddcen.Angle(pt11.x,pt11.y);
		bea = ptaddcen.Angle(pt12.x,pt12.y);
		pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),COLOR_UNDEL_OMOK, ptaddcen,	0.15,bsa,bea);
		pEleNew->SetProperty(count,m_pWireSetInfo,color);
		pEleNew->SetColor(COLOR_UNDEL_OMOK);
		pHeadEle->Add(pEleNew);
		angStart = ptCen.Angle(pt12.x,pt12.y);
		angsel += anginc;
	}
	angorg += angExdRct;
	pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart , angorg);
	pEleNew->SetProperty(count,m_pWireSetInfo,color);
	pHeadEle->Add(pEleNew);
}
void CCl_Group::CreateCircleAdd_Wen_CW(int nowen,int count,CCl_Ele * pEleOrg,CCl_Ele * pHeadEle,double angStart,int color,double angExdRct)
{
	double angadd = 15 * PI_RAD;
	MyPoint pt1,pt2,pt11,pt12;
	CCl_Ele * pEleNew ;
	CDPoint ptaddcen,ptCen;
	ptCen = pEleOrg->GetCenterPoint();
	int noint;
	double rad = pEleOrg->GetRadius();
	double angorg = angStart;
	double anginc = (360. / (double)nowen) * PI_RAD;
	double angsel = angadd;
	double bsa,bea;
	for(int i = 0; i < nowen; i++)
	{
		if(pEleOrg->GetMoveType() == MOVE_ARC_CCW)
		{
			if(angsel >  angStart)
				break;
			angsel += anginc;
		}
		else
		{
			if(angsel <  angStart)
				break;
			angsel -= anginc;
		}
	}
	pt1.x = ptCen.x;
	pt1.y = ptCen.y;
	pt1.z = ptCen.z;
	for(int i = 0; i < nowen; i++)
	{
		pt2.x = ptCen.Rotate(angsel,rad-0.13).x;
		pt2.y = ptCen.Rotate(angsel,rad-0.13).y;
		pt2.z = ptCen.z;
		noint = g_IntSC2C(pt1,rad,pt2,0.15,pt11,pt12);
		bsa = ptCen.Angle(pt11.x,pt11.y);
		bea = ptCen.Angle(pt12.x,pt12.y);
		if(bsa < bea)
		{
			g_swap(bsa,bea,bsa,bea);
			g_swap(pt11.x,pt12.x,pt11.x,pt12.x);
			g_swap(pt11.y,pt12.y,pt11.y,pt12.y);
		}
		pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart,bsa);
		pEleNew->SetProperty(count,m_pWireSetInfo,color);
		pHeadEle->Add(pEleNew);
		ptaddcen = CDPoint(pt2.x,pt2.y,pt2.z);
		bsa = ptaddcen.Angle(pt11.x,pt11.y);
		bea = ptaddcen.Angle(pt12.x,pt12.y);
		pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),COLOR_UNDEL_OMOK, ptaddcen,	0.15,bsa,bea);
		pEleNew->SetProperty(count,m_pWireSetInfo,color);
		pEleNew->SetColor(COLOR_UNDEL_OMOK);
		pHeadEle->Add(pEleNew);
		angStart = ptCen.Angle(pt12.x,pt12.y);
		angsel -= anginc;
	}
	angorg -= angExdRct;
	pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart , angorg);
	pEleNew->SetProperty(count,m_pWireSetInfo,color);
	pHeadEle->Add(pEleNew);
}
void CCl_Group::CreateCircleCut(int count)
{
//	double rctExtAng = m_pWireSetInfo->GetRctExtLength(count);
	const int cnt = 3;
	double angExdApp,angExdRct;
	CDPoint hPt,tPt,ptCen,ptStart;
	CCl_Ele * pEleOrg, * pEleNew,* pHeadEle,* pAdd;
	pEleOrg = GetAt(0);
	ptCen = pEleOrg->GetCenterPoint();
	ptStart = pEleOrg->GetXYPoint();
	double angStart,angInc,rad,ea;
	rad = pEleOrg->GetRadius();
	angStart = ptCen.Angle(ptStart);
	if(m_pWireSetInfo->IsApproachAngle(count) == TRUE)
	{
		if(pEleOrg->GetMoveType() == MOVE_ARC_CCW)
		{
			double lngrct;
			angInc = (PI+PI)/cnt;
			angExdApp = m_pWireSetInfo->GetAppExtLength(count);// * PI_RAD;
			lngrct = angExdApp + m_pWireSetInfo->GetRctExtLength(count);// * PI_RAD;
			angExdRct = lngrct / rad;
			angExdApp = angExdApp * PI_RAD;
			angStart -= angExdApp;
			ptStart = ptCen.Rotate(angStart,rad);
		}
		else
		{
			double lngrct;
			angInc = (PI+PI)/cnt;
			angExdApp = m_pWireSetInfo->GetAppExtLength(count);// * PI_RAD;
			lngrct = angExdApp + m_pWireSetInfo->GetRctExtLength(count);// * PI_RAD;
			angExdRct = -lngrct / rad;
			angExdApp = angExdApp * PI_RAD;
			angStart += angExdApp;
			ptStart = ptCen.Rotate(angStart,rad);
		}
		ea = angStart + angInc;
	}
	else
	{
		if((m_pWireSetInfo->GetGridCutModeDir(count) == PATH_MODE_CUTOFF) || (m_pWireSetInfo->GetGridCutModeDir(count) == PATH_MODE_AUTO))
		{
			if(pEleOrg->GetMoveType() == MOVE_ARC_CCW)
			{
				angInc = (PI+PI)/cnt;
				angExdApp = m_pWireSetInfo->GetAppExtLength(count) / rad;
				angExdRct = angExdApp + m_pWireSetInfo->GetRctExtLength(count) / rad;
				angStart -= angExdApp;
				ptStart = ptCen.Rotate(angStart,rad);
			}
			else
			{
				angInc = -(PI+PI)/cnt;
				angExdApp = m_pWireSetInfo->GetAppExtLength(count) / rad;
				angExdRct = -(angExdApp + m_pWireSetInfo->GetRctExtLength(count) / rad);
				angStart += angExdApp;
				ptStart = ptCen.Rotate(angStart,rad);
			}
			ea = angStart + angExdRct;
		}
		else
		{
			if(pEleOrg->GetMoveType() == MOVE_ARC_CCW)
			{
				angInc = (PI+PI)/cnt;
				angExdApp = m_pWireSetInfo->GetAppExtLength(count) / rad;
				angExdRct = angExdApp + m_pWireSetInfo->GetRctExtLength(count) / rad;
				angStart -= angExdApp;
				ptStart = ptCen.Rotate(angStart,rad);
			}
			else
			{
				angInc = -(PI+PI)/cnt;
				angExdApp = m_pWireSetInfo->GetAppExtLength(count) / rad;
				angExdRct = -(angExdApp + m_pWireSetInfo->GetRctExtLength(count) / rad);
				angStart += angExdApp;
				ptStart = ptCen.Rotate(angStart,rad);
			}
			ea = angStart + angInc;
		}
	}

	pHeadEle = new CCl_Ele(GetHomeStartPoint());
	pHeadEle->SetProperty(count,CODE_DIR_COM_CANCEL,MOVE_LINE_RAPID,CODE_DIR_TAPER_OFF,
		m_pWireSetInfo->GetOffsetAddress(count),m_pWireSetInfo->GetFeedrate(count),
		m_pWireSetInfo->GetElectronic(count),m_pWireSetInfo->GetTaperAngle(count,FALSE),m_pWireSetInfo);
//	pHeadEle->ResetCondition();

// 실제 가공 경로를 만든다
	int color;
	if(m_pWireSetInfo->GetGridCutModeDir(count) == PATH_MODE_CUTOFF)
		color = COLOR_CUTOFF;
	else if(m_pWireSetInfo->GetGridCutModeDir(count) == PATH_MODE_AUTO)
		color = COLOR_REST;
	else
		color = m_pWireSetInfo->GetColor();
	pHeadEle->SetColor(color);
	m_pArrIndiEle->Add(pHeadEle);

	pEleNew = new CCl_Ele(GetHomeStartPoint(),ptStart);
	pEleNew->SetProperty(count,m_pWireSetInfo,color);
	pEleNew->SetApproachType(TYPE_APPROACH);
	pEleNew->SetShareData(count,POS_APP_INI_CODE,GetCondition());
	pEleNew->SetOffClearance(OFFSET_ZERO);
	pHeadEle->Add(pEleNew);

	if((m_pWireSetInfo->GetGridCutModeDir(count) != PATH_MODE_CUTOFF) && (m_pWireSetInfo->GetGridCutModeDir(count) != PATH_MODE_AUTO))
	{
		double angadd = 15 * PI_RAD;
		int no = m_pWireSetInfo->GetNoWen_Hole(count);
		if(no <= 0)
		{
			if(g_isCircle_One_Block() == TRUE)
			{
				if(m_pWireSetInfo->GetAppNorLength(count) > 0)
				{
					double lng,ang;
					lng = pEleNew->GetLength();
					if(lng > m_pWireSetInfo->GetAppNorLength(count))
					{
						ang = pEleNew->GetAngle();
						CDPoint pt = pEleNew->GetPointLength(lng-m_pWireSetInfo->GetAppNorLength(count),TRUE);
						pEleNew->SetXYPoint(pt,FALSE);
						pHeadEle->SetXYPoint(pt,FALSE);
					}
				}

				if(angExdRct < 0)
				{
					ea = angStart + angExdRct;
					pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart,ea);
					pEleNew->SetProperty(count,m_pWireSetInfo,color);
					pHeadEle->Add(pEleNew);
				}
				else if(angExdRct > 0)
				{
					pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart,angStart);
					pEleNew->SetProperty(count,m_pWireSetInfo,color);
					pHeadEle->Add(pEleNew);
					CCl_Ele * pAdd;
					ea = angStart + angExdRct;
					pAdd = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart,ea);
					pAdd->SetProperty(count,m_pWireSetInfo,color);
					pEleNew->Add(pAdd);
				}
				else
				{
					pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart,angStart);
					pEleNew->SetProperty(count,m_pWireSetInfo,color);
					pHeadEle->Add(pEleNew);
				}
			}
			else
			{ // 3blocks

				pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart,ea);
				pEleNew->SetProperty(count,m_pWireSetInfo,color);
				pHeadEle->Add(pEleNew);

				pAdd = new CCl_Ele(pEleNew);
				pAdd->Rotate(ptCen.x,ptCen.y,angInc);
				pHeadEle->Add(pAdd);

				pAdd = new CCl_Ele(pEleNew);
				pAdd->Rotate(ptCen.x,ptCen.y,angInc+angInc);
				pHeadEle->Add(pAdd);
			// 시각과 끝점을 재 지정한다
				if(fabs(angExdRct) > 1e-5)
				{
					double ang;
					CDPoint pt;
					ang = angStart + angExdRct;
					pt = ptCen.Rotate(ang,rad);
					pAdd->Repleace(pt,FALSE);
				}
			}
		}
		else
		{
			if(pEleOrg->GetMoveType() == MOVE_ARC_CCW)
				CreateCircleAdd_Wen_CCW(no,count,pEleOrg,pHeadEle,angStart,color,angExdRct);
			else
				CreateCircleAdd_Wen_CW(no,count,pEleOrg,pHeadEle,angStart,color,angExdRct);
		}
	}
	else
	{
		pEleNew = new CCl_Ele(pEleOrg->GetMoveType(),m_pWireSetInfo->GetColor(), ptCen,	rad,angStart,ea);
		pEleNew->SetProperty(count,m_pWireSetInfo,color);
		pHeadEle->Add(pEleNew);
	}
}
void CCl_Group::SetGroupInOut(int count,CDPoint ptStart,CDPoint * ptEnd)
{
	double appExeLng,relng,appExeLngSum,OutExtLng;
	CCl_Ele * pHead,* pTail;
	int tno , hno,noin,noout;
	CDPoint hPt,tPt;
	hno = tno = -1;
	pHead = pTail = NULL;
	relng = 0;
 	if(GetCutType() == CIRCLE_CUT)
	{
		CreateCircleCut(count);
		return;
	}
	appExeLng = m_pWireSetInfo->GetAppExtLength(count);
	OutExtLng = m_pWireSetInfo->GetRctExtLength(count);
	if((m_pWireSetInfo->GetApproachType(count) == APPROACH_TYPE_HALF) && (m_pWireSetInfo->GetPathType() != PATH_PUNCH))
	{ // 펀치가 아니고 혹 파기면 
		if(m_pWireSetInfo->IsApproachAngle(count) == FALSE)
			appExeLng = 0;
	}
// Approach
	if(appExeLng == 0)
	{
		noin = 0;
		hno = -1;
		appExeLng = 0.;
		pHead = GetHead();
		hPt = pHead->GetXYPoint(FALSE);
	}
	else if(appExeLng > 0.)
	{
		noin = 1;
		hno = -1;
		if((m_pWireSetInfo->IsApproachAngle(count) == TRUE) && (IsPunchCut() == FALSE))
		{
				pHead = CreateHeadElementAngle(count,appExeLng * PI_RAD,relng,hPt);
				if(pHead == NULL)
				{
					pHead = GetAt(0);
					appExeLng = 0;
					OutExtLng = 0;
					noin = 0;
					hno = -1;
					hPt = pHead->GetXYPoint(FALSE);
				}
/*				if(pHead == NULL)
				{
					CDPoint ptTemp;
					double tol;
					pHead = FindItemNearOrigin(ptStart,ptTemp,tol);
					if(pHead == NULL) pHead = GetAt(0);
				}
*/
		}
		else
		{
			if((GetCutType() == OPEN_CUT) || (GetCutType() == OPEN_CUT_NONE_START))
			{
				noin = -1;
				pHead = GetAt(0);
				hPt = pHead->GetExtendPoint(appExeLng,pHead->GetXYPoint(FALSE),FALSE);
			}
			else
			{
				appExeLngSum = GetLength() - appExeLng;
				pHead = CreateHeadElement(appExeLngSum,relng,hPt);
				hPt = pHead->GetPoint(pHead->GetPoint(),relng);
			}
		}
	}
	else
	{
		noin = -1;
		if(m_pWireSetInfo->IsApproachAngle(count) == TRUE)
		{
		}
		else
			pHead = CreateTailPoint(fabs(appExeLng),hPt);
	}
// Retract
//	 zzz = m_pWireSetInfo->GetRctExtLength(count);
	if((m_pWireSetInfo->GetRetractType(count) == RETRACT_TYPE_HALF) && (m_pWireSetInfo->GetPathType() != PATH_PUNCH))
	{ // 펀치가 아니고 혹 파기면 
		if(m_pWireSetInfo->IsApproachAngle(count) == FALSE)
			OutExtLng = 0;
	}
	if(OutExtLng > 0.)
	{
			if((GetCutType() == OPEN_CUT) || (GetCutType() == OPEN_CUT_NONE_START))
			{
				noout = 0;
				pTail = GetTail();
				tPt = pTail->GetExtendPoint(OutExtLng,pTail->GetXYPoint(),TRUE);
			}
			else
			{
				noout = 1;
				if((m_pWireSetInfo->GetGridCutModeDir(count) == PATH_MODE_CUTOFF) || (m_pWireSetInfo->GetGridCutModeDir(count) == PATH_MODE_AUTO))
					pTail = CreateHeadElement(OutExtLng,relng,tPt);
				else
					pTail = CreateTailPoint(OutExtLng,tPt);
			}
	}
	else if(OutExtLng == 0.)
	{
		noout = 0;
		tno = -1;
		pTail = m_pTail;
		tPt = m_pTail->GetXYPoint();
	}
	else
	{  // 0보다 작을때
		noout = -1;
		if((m_pWireSetInfo->GetRetractType(count) == RETRACT_TYPE_HALF) && (m_pWireSetInfo->GetPathType() != PATH_PUNCH))
		{
			if(m_pWireSetInfo->IsApproachAngle(count) == FALSE)
			{
				if(fabs(m_pWireSetInfo->GetRctExtLength(count) + m_pWireSetInfo->GetAppExtLength(count)) > ZERO)
				{
					tno = -1;
					OutExtLng = 0;
					goto SHIFT_NEXT;
				}
			}
		}
		if((m_pWireSetInfo->IsApproachAngle(count) == TRUE) && (IsPunchCut() == FALSE))
		{
			appExeLng = m_pWireSetInfo->GetAppExtLength(count);
			double lng;
			if(m_pWireSetInfo->GetRetractType(count) == RETRACT_TYPE_HALF)
				lng = 0;
			else
				lng = appExeLng + OutExtLng;
			if(lng == 0)
			{
				pTail = pHead;
				tPt = hPt;
			}
			else
			{
				lng = m_pWireSetInfo->GetRctExtLengthAbs(count);
				pTail = FindMiddleElement(pHead,lng,hPt,tPt);
//				double temp;
//				temp = GetLength() + lng;//m_pWireSetInfo->GetRctExtLength(count);
//				pTail = CreateHeadElement(lng,relng,tPt);
			}
		}
		else
		{
//			appExeLng = GetLength() + OutExtLng;//m_pWireSetInfo->GetRctExtLength(count);
//			pTail = CreateHeadElement(appExeLng,relng,tPt);
			pTail = CreateTailPoint(OutExtLng,tPt);
//			pTail = CreateHeadElement(fabs(OutExtLng),relng,tPt);
		}
	}
SHIFT_NEXT:
	CreateIndiGroup(count,pHead,hno,hPt,pTail,tno,tPt,ptStart,noin,noout);
	pHead = NULL;
	hno = tno = -1;

	return;
}

CCl_Ele * CCl_Group::FindMiddleElement(CCl_Ele * pFirst,double lng ,CDPoint ptStart,CDPoint & outPt)
{
	CCl_Ele * pEle=pFirst;
	CDPoint pt;
	BOOL dir;
	if(lng > 0) dir = TRUE; else dir = FALSE;
	if(dir == TRUE)
	{
		while(!pEle->IsGetPoint(dir,ptStart,lng,outPt))
		{
			ptStart = outPt;
			pEle = pEle->m_pNext;
		}
	}
	else
	{
		double alng = fabs(lng);
		while(!pEle->IsGetPoint(dir,ptStart,alng,outPt))
		{
			ptStart = outPt;
			pEle = pEle->m_pReverse;
		}
	}
	return pEle;
}

void CCl_Group::CreateIndiGroup(int no,CCl_Ele * pHele,int noHead,CDPoint hPt,CCl_Ele * pTail,int noTail,CDPoint tPt,CDPoint ptStart,int noin,int noout)
{
	CCl_Ele * pEle, * pEleNew,* pHeadEle;
	pHeadEle = new CCl_Ele(ptStart);
	pHeadEle->SetProperty(no,CODE_DIR_COM_CANCEL,MOVE_LINE_RAPID,CODE_DIR_TAPER_OFF,
		m_pWireSetInfo->GetOffsetAddress(no),m_pWireSetInfo->GetFeedrate(no),
		m_pWireSetInfo->GetElectronic(no),GetCondition()->GetTaperAngle(no,FALSE),m_pWireSetInfo);
	pHeadEle->ResetCondition();

	pHeadEle->FirstProperty(no,m_pWireSetInfo,GetCondition()->IsAppCode_to_MainCnd());
	((CLinePoint*)pHeadEle->GetElement())->SetRad(0.25);
	pHeadEle->SetColor(1);
	if((m_pWireSetInfo->GetThreadType(0) & THREAD_AUTO) > 0)
		((CLinePoint*)pHeadEle->GetElement())->SetDrawStyle(POINT_TRYANGLE);
	else
		((CLinePoint*)pHeadEle->GetElement())->SetDrawStyle(POINT_RECT);

	m_pArrIndiEle->Add(pHeadEle);
	if(pHele == NULL) return;
	pEle = pHele;
// 접근시 연장 위치를 만든다

// 실제 가공 경로를 만든다
	int color;
	if(m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF)
		color = COLOR_CUTOFF;
	else if(m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_AUTO)
		color = COLOR_REST;
	else
		color = m_pWireSetInfo->GetColor();
//	pHeadEle->SetColor(color);

	switch(noin)
	{
		case 0:  // appext = 0;
		{
			if((m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF) || (m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_AUTO))
			{//cutoff나 restcut
				if(pEle != pTail)
				{
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					pHeadEle->Add(pEleNew);
					pEle = pEle->m_pNext;
				}
			}
			else
			{  // 일반 가공
				pEleNew = new CCl_Ele(pEle);
				pEleNew->SetProperty(no,m_pWireSetInfo,color);
				if(pEle->GetMoveType() == MOVE_LINE_RAPID)
					pEleNew->SetMoveRapidType();
				pHeadEle->Add(pEleNew);
				pEle = pEle->m_pNext;
			}
		}break;
		case -1:  // appext = -1;
		{
			if((m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF) || (m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_AUTO))
			{//cutoff나 restcut
				if(pEle == pTail)
				{
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					pEleNew->SetXYPoint(hPt,FALSE);
					pEleNew->SetXYPoint(tPt);
					pHeadEle->Add(pEleNew);
					goto ADDHEAD;
				}
				else
				{
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					pEleNew->SetXYPoint(hPt,FALSE);
					pHeadEle->Add(pEleNew);
					pEle = pEle->m_pNext;
				}
			}
			else
			{  // 일반 가공
				pEle = pHele;
				pEleNew = new CCl_Ele(pEle);
				pEleNew->SetProperty(no,m_pWireSetInfo,color);
				pEleNew->SetXYPoint(hPt,FALSE);
				pHeadEle->Add(pEleNew);
				pEle = pEle->m_pNext;
			}
		}break;
		case 1:  //// appext > 0;
		{
			if((m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF) || (m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_AUTO))
			{//cutoff나 restcut
				if(pEle->m_pNext == NULL)
				{
					if((pTail == GetHead()) || (pEle == pTail))
					{
						pEleNew = new CCl_Ele(pEle);
						pEleNew->SetProperty(no,m_pWireSetInfo,color);
						pEleNew->SetXYPoint(hPt,FALSE);
						pEleNew->SetXYPoint(tPt);
						pHeadEle->Add(pEleNew);
						goto ADDHEAD;
					}
					else
					{
						pEleNew = new CCl_Ele(pEle);
						pEleNew->SetProperty(no,m_pWireSetInfo,color);
						pEleNew->SetXYPoint(hPt,FALSE);
						pHeadEle->Add(pEleNew);
						pEle = GetHead();
					}
				}
				else
				{
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					pEleNew->SetXYPoint(hPt,FALSE);
					pHeadEle->Add(pEleNew);
					pEle = pEle->m_pNext;
				}
			}
			else
			{
				pEle = pHele;
				while(pEle->m_pNext)
				{
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					pEleNew->SetXYPoint(hPt,FALSE);
					pHeadEle->Add(pEleNew);
					hPt = pEleNew->GetXYPoint();
					pEle = pEle->m_pNext;
				}
				pEle = GetHead();
				pEleNew = new CCl_Ele(pEle);
				pEleNew->SetProperty(no,m_pWireSetInfo,color);
				pEleNew->SetXYPoint(hPt,FALSE);
				pHeadEle->Add(pEleNew);
				pEle = pEle->m_pNext;
			}
		}break;
	}  // switch

	if(pEle && (m_pWireSetInfo->GetGridCutModeDir(no) != PATH_MODE_CUTOFF) && (m_pWireSetInfo->GetGridCutModeDir(no) != PATH_MODE_AUTO))
	{  // cutoff autocut일 아닐때만
		switch(noout)
		{
			case 0:
			{
				while(pEle->m_pNext)
				{
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					if(pEle->GetMoveType() == MOVE_LINE_RAPID)
						pEleNew->SetMoveRapidType();
					pHeadEle->Add(pEleNew);
					pEle = pEle->m_pNext;
				}
			}break;
			case 1:
			{
				while(pEle->m_pNext)
				{
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					pHeadEle->Add(pEleNew);
					pEle = pEle->m_pNext;
				}
				if(GetHead() == pTail)
				{  // 
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					pEleNew->SetXYPoint(tPt);
					pHeadEle->Add(pEleNew);
					goto ADDHEAD;
				}
				else
				{
					pEleNew = new CCl_Ele(pEle);
					pEleNew->SetProperty(no,m_pWireSetInfo,color);
					pEle = GetHead();
					pEleNew->SetXYPoint(pEle->GetXYPoint());
					pHeadEle->Add(pEleNew);
					pEle = pEle->m_pNext;
				}
			}break;
		}
	}
	pEleNew = CreateOverCut(no,color,pHeadEle,pEle,tPt,pTail);
ADDHEAD:
// 시작점에서 시작 요소까지 추가
	CCl_Ele * pStart;
	pStart = new CCl_Ele();
	pHeadEle->Insert(pStart,true);
	pStart->SetProperty(no,m_pWireSetInfo,color);
//	pStart->SetTaperAngle(0);
	pStart->SetApproachType(TYPE_APPROACH);
	pStart->FirstProperty(no,m_pWireSetInfo,GetCondition()->IsAppCode_to_MainCnd());
	pStart->SetShareData(no,POS_APP_INI_CODE,GetCondition());
	pStart->SetOffClearance(OFFSET_ZERO);
	if(GetCondition()->GetPathType() == PATH_PUNCH)
	{
		if((m_pWireSetInfo->GetGridCutModeDir(no) == PATH_MODE_CUTOFF) && (m_pWireSetInfo->IsPunchApplyOffset() == TRUE))
		{
			Offset(pHeadEle->m_pNext->m_pNext,pHeadEle->m_pNext->m_pNext->GetDiaCompensation(),m_pWireSetInfo->GetLengthPunchOffsetDist());
			pHeadEle->m_pNext->SetXYPoint(pHeadEle->m_pNext->m_pNext->GetXYPoint(FALSE));
		}
	}
	return;
}


CCl_Ele * CCl_Group::CreateOverCut(int no,int color,CCl_Ele * pHeadEle,CCl_Ele * pTail,CDPoint tPt,CCl_Ele * pEnd)
{
	if(pTail == NULL)
	{
		pHeadEle->m_pNext->SetXYPoint(tPt);
		return NULL;
	}
	CCl_Ele * pEleNew;
	while(pTail != pEnd)
	{
		pEleNew = new CCl_Ele(pTail);
		pEleNew->SetProperty(no,m_pWireSetInfo,color);
		pHeadEle->Add(pEleNew);
		pTail = pTail->m_pNext;
		if(pTail == NULL)
			pTail = GetHead();
	};
	pEleNew = new CCl_Ele(pEnd);
	pEleNew->SetXYPoint(tPt);
	pEleNew->SetProperty(no,m_pWireSetInfo,color);
	pHeadEle->Add(pEleNew);
	return pEleNew;
}


CCl_Ele * CCl_Group::CreateAppExtend(int noCut,CCl_Ele * pHeadEle,CCl_Ele * pEle,CDPoint & hPt,int noHead)
{
	double lngExt = m_pWireSetInfo->GetAppExtLength(noCut);
	CCl_Ele * pEleNew = NULL;
	if(GetCutType() == OPEN_CUT)
	{
		CCl_Ele * pNext;
		CDPoint pt;
		pEleNew = new CCl_Ele(GetHead());
		pEleNew->SetApproachType(TYPE_APPROACH);
		pHeadEle->Add(pEleNew);

		pEle = GetHead();
		pNext = pEle->m_pNext;
		pt = pNext->GetExtendPoint(lngExt,pEleNew->GetXYPoint(),TRUE);
		pEleNew->SetXYPoint(pt);
		pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(noCut)+CODE_DIR_COM_CANCEL,FALSE);
		pEle = GetHead()->m_pNext;
	}
	else if((GetCutType() == CLOSE_CUT) || (GetCutType() == CIRCLE_CUT))
	{
		if(lngExt > 0.)
		{  // app ext 값이 0보다 클때
			pEleNew = new CCl_Ele(pHeadEle,pHeadEle->GetXYPoint(),hPt);
//			pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(noCut)+CODE_DIR_COM_CANCEL,TYPE_RETRACT);
			pEleNew->SetProperty(noCut,m_pWireSetInfo);
			pEleNew->SetColor(m_pWireSetInfo->GetColor());
			pEleNew->SetApproachType(TYPE_APPROACH);
			pHeadEle->Add(pEleNew);
			while(pEle->m_pNext->m_pNext)
			{
				pEleNew = new CCl_Ele(pEle);
				pEleNew->SetProperty(noCut,m_pWireSetInfo);
				pEleNew->SetXYPoint(hPt,FALSE);
//				pEleNew->SetApproachType(TYPE_APPROACH);
				pHeadEle->Add(pEleNew);
				pEle = pEle->m_pNext;
				hPt = pEleNew->GetXYPoint();
			}
			pEle = GetHead()->m_pNext;
		}
		else if(lngExt == 0)
		{ // app ext 값이 0일때
			pEle = GetHead();
			pEleNew = new CCl_Ele(GetHomeStartPoint(),pEle->GetXYPoint(FALSE));
			pEleNew->SetProperty(noCut,m_pWireSetInfo);
			pEleNew->SetApproachType(TYPE_APPROACH);
			pHeadEle->Add(pEleNew);
			hPt = pEleNew->GetXYPoint();
		}
		else if(lngExt < 0)
		{  // app ext 값이 0보다 작을때
			pEle = GetAt(noHead);
			pEleNew = new CCl_Ele(pEle,GetHomeStartPoint(),hPt);
			pEleNew->SetProperty(noCut,m_pWireSetInfo);
			pEleNew->SetApproachType(TYPE_APPROACH);
//			pEleNew->SetColor(color);
//			pEleNew->SetDiaCompensation(m_pWireSetInfo->GetOffsetDir(noCut)+CODE_DIR_COM_CANCEL,TYPE_RETRACT);
			hPt = pEleNew->GetXYPoint();
			pHeadEle->Add(pEleNew);
		}
	}
	return pEle;
}


CCl_Ele * CCl_Group::GetAtIndiView(int noCut,int cnt)
{
	CCl_Ele * pEle = NULL;
	int sz = GetSizeIndi(noCut);
	if((cnt < 0) || (sz < 0)) return NULL;

	int i = 0;
	pEle = (CCl_Ele*)m_pArrOffsetEle->GetAt(noCut);
	
	BOOL Flag = FALSE;

	while(pEle)
	{
		if(i == cnt)
		{
			Flag = TRUE;
			break;
		}
		i++;
		pEle = pEle->m_pNext;
	}
	if(Flag == FALSE) pEle = NULL;
	

	return pEle;
}



unsigned int CCl_Group::GetSize()
{
//////////////////////////////////////////
//현재 멤버변수m_pClElement에 연결되어	//
//있는 CCl_Ele최대갯수를 반환한다.		//
//////////////////////////////////////////
	unsigned int i = 0;
	CCl_Ele * pEle;
	pEle = m_pHead;
	while(pEle)
	{
		pEle = pEle->m_pNext;
		i++;
	}
	return i;
}

void CCl_Group::Hidden(VIEW * pView, HDC hdc)
{
	CCl_Ele * pEle;
	pEle = m_pHead;
	while(pEle)
	{
		if(pEle->GetElement()->isInViewableArea(pView))
			pEle->GetElement()->PlotEntity(pView,hdc,0);
		pEle = pEle->m_pNext;
	}
	int cnt,size;
	size = m_pArrIndiEle->GetSize();
	for(cnt = 0 ; cnt < size; cnt++)
	{
		pEle = GetAtIndi(cnt,0);
		while(pEle)
		{
			if(pEle->GetElement()->isInViewableArea(pView))
				pEle->PlotEntity(pView,hdc,0);
			pEle = pEle->m_pNext;

			}
		}  //while(pClDraw)
}

void CCl_Group::SetMachinePath(VIEW * pView,HDC hdc)
{
	double lng;
	int noDia;
	for(int i=0; i < GetCutSize(); i++)
	{
		CCl_Ele * pEle;
		pEle = GetAtIndi(i,1);
		while(pEle->m_pNext)
		{
			noDia = (int)pEle->GetDiaAddress(0);
			lng = g_pOffset_arr[noDia];
			pEle = pEle->m_pNext;
		}
	}
}

void CCl_Group::DrawDiaCompasation(CCl_Ele * pEle,VIEW * pView,HDC hdc)
{
	static CLine line2,line;
	static CArc arc;
	double lng = 5. / pView->ZoomLevel;
	double ang;
	CDPoint pt,ptend;
	int dir;
/*
if(m_pWireSetInfo->IsCorelessCut() == TRUE)
		dir = m_pWireSetInfo->GetOffsetDir(1);
	else
		dir = m_pWireSetInfo->GetOffsetDir(0);
*/
	dir = pEle->GetDiaCompensation();
	switch(pEle->GetMoveType())
	{
		case MOVE_LINE:
		{
			ang = pEle->GetElement()->GetAngle();
			if((dir == OFFSET_LEFT) || (dir == CODE_DIR_COM_LEFT))
				ptend = pEle->GetXYPoint(FALSE).Rotate(ang + PI /2,lng);
			else if((dir ==  OFFSET_RIGHT) || (dir == CODE_DIR_COM_RIGHT))
				ptend = pEle->GetXYPoint(FALSE).Rotate(ang - PI /2,lng);
			else
			{
				ptend = pEle->GetXYPoint(FALSE).Rotate(ang - PI /2,lng);
				lng = 0;
			}

			((CLine*)pEle->GetElement())->Offset(ptend,lng,line2);
			pt = line2.GetMiddlePoint();
			line2.SetPoint(pt,FALSE);
			line2.DisplaySub(pView,RGB(0xFF,0x80,0x40));

			CLine line;
			ptend = line2.GetPoint(FALSE);
			if(dir == CODE_DIR_COM_LEFT)
			{
				line2.DisplaySub(pView,RGB(0xFF,0,0));
				pt = ptend.Rotate(ang-3.5,lng+lng);
				line.SetPoint(ptend);
				line.SetPoint(pt,FALSE);
				line.DisplaySub(pView,RGB(0xFF,0,0));
			}
			else
			{
				line2.DisplaySub(pView,RGB(0,0xFF,0));
				pt = ptend.Rotate(ang+3.5,lng+lng);
				line.SetPoint(ptend);
				line.SetPoint(pt,FALSE);
				line.DisplaySub(pView,RGB(0,0xFF,0));
			}
		}break;
		default: 
		{
			arc = pEle->GetElement();
			CDPoint ptMid = arc.GetMiddlePoint();
			arc.SetPoint(ptMid,FALSE);

			if((dir == OFFSET_LEFT) || (dir == CODE_DIR_COM_LEFT))
			{
				if(arc.GetDir() == DIR_CCW)
				{
					arc.SetRadius(arc.GetRadius() - lng);
					ang = arc.GetAngleEnd() + (PI / 2.);
				}
				else
				{
					arc.SetRadius(arc.GetRadius() + lng);
					ang = arc.GetAngleEnd() - (PI / 2.);
				}
			}
			else if((dir ==  OFFSET_RIGHT) || (dir == CODE_DIR_COM_RIGHT))
			{
				if(arc.GetDir() == DIR_CCW)
				{
					arc.SetRadius(arc.GetRadius() + lng);
					ang = arc.GetAngleEnd() + (PI / 2.);
				}
				else
				{
					arc.SetRadius(arc.GetRadius() - lng);
					ang = arc.GetAngleEnd() - (PI / 2.);
				}
			}
			ptend = arc.GetPoint(FALSE);
			if(dir == CODE_DIR_COM_LEFT)
			{
				arc.DisplaySub(pView,RGB(0xFF,0,0));
				pt = ptend.Rotate(ang-3.5,lng+lng+lng);
				line.SetPoint(ptend);
				line.SetPoint(pt,FALSE);
				line.DisplaySub(pView,RGB(0xFF,0,0));
			}
			else if(dir == CODE_DIR_COM_RIGHT)
			{
				arc.DisplaySub(pView,RGB(0,0xFF,0));
				pt = ptend.Rotate(ang+3.5,lng+lng+lng);
				line.SetPoint(ptend);
				line.SetPoint(pt,FALSE);
				line.DisplaySub(pView,RGB(0,0xFF,0));
			}
		}break;
	}
}

void CCl_Group::PlotRapidLine(VIEW * pView, COLORREF rgbcolor, CPtrArray * pArr,CDPoint pt1,CDPoint pt2)
{
	if(pArr == NULL) return;
	CDPoint ptLast = pt1;
	CCl_Ele * pTemp;
	CLine line;
	CDPoint ptRpd;
	int ltype = LINETYPE_HIDDEN;
	int cnt = pArr->GetSize();
	switch(GetCondition()->GetThreadType(0))
	{
		case THREAD_MANUAL_AUTO:
			rgbcolor = 0x8000;break;
		case THREAD_AUTO:
			rgbcolor = 0x80;break;
	}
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
	line.SetLineType(ltype);
	line.DisplaySub(pView,rgbcolor,line.GetLineType());
}

void CCl_Group::Remove_CallList_No()
{
	if(m_ngenNo != 0)
	{
	  glDeleteLists(m_ngenNo,1);
		m_ngenNo = 0;
	}
}

void CCl_Group::Remove_CallList(BOOL bAll)
{
	if(m_ngenList != 0)
	{
	  glDeleteLists(m_ngenList,2);
		m_ngenList = 0;
	}
	if(bAll == TRUE)
	{
		if(m_ngenOffset != 0)
		{
			glDeleteLists(m_ngenOffset,1);
			m_ngenOffset = 0;
		}
	}
}

void CCl_Group::ReBuildBridge_Remain(CCl_Ele * pHead,double ext,double nor)
{
	CCl_Ele * pBreak,* pRetract;
	pRetract = pHead;
	CDPoint ptStart = pHead->GetXYPoint();
	while(pRetract)
	{
		if(pRetract->IsRetractType() == TRUE)
			break;
		pRetract = pRetract->GetNext();
	}
	ASSERT(pRetract);
	pBreak = pRetract->GetPre();
	ASSERT(pBreak);

	CDPoint pt,ptInt2;
	if(pBreak->GetLength() > fabs(ext))
	{
		pt = pBreak->GetXYPoint();
		ptInt2 = pBreak->GetPoint(pt,fabs(ext),FALSE);
		pBreak->SetXYPoint(ptInt2);
		pRetract->SetXYPoint(ptInt2,FALSE);

		if(Is4AxisCut() == TRUE)
		{
			pt = pBreak->GetXYPoint4();
			ptInt2 = pBreak->GetPoint4(pt,fabs(ext),FALSE);
			pBreak->SetXYPoint4(ptInt2);
			pRetract->SetXYPoint4(ptInt2,FALSE);
		}

		CDPoint ptNor;
		if(fabs(nor) > ZERO)
		{
			pt = pBreak->GetXYPoint();
			if(Is4AxisCut() == TRUE)
			{
				CDPoint pttemp = pBreak->GetXYPoint4();
				if(ptStart.Length(pttemp) < ptStart.Length(pt))
					pt = pttemp;
			}
			double ang = pBreak->GetAngle();
			ang += (PI / 2.);
			if(pBreak->GetDiaCompensation() == CODE_DIR_COM_LEFT)
				ptNor = pt.Rotate(ang,nor);
			else
				ptNor = pt.Rotate(ang,-nor);
			pRetract->SetXYPoint(ptNor);

			if(Is4AxisCut() == TRUE)
			{
				pRetract->SetXYPoint4(ptNor);
			}
		}
	}
}

void CCl_Group::glBlinking_Indi(HDC hdc, HGLRC hRC,VIEW * pVIEW,COLORREF colref,CCl_Ele * pHead)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
	CCl_Ele * pEle;
	pEle  = pHead;
	while(pEle)
	{
		pEle->GetElement()->Display(pVIEW,colref);
		pEle = pEle->GetNext();
	}
	glFlush();
	wglMakeCurrent(oldhDC, oldhglRC);
	Sleep(100);
	// restore all the drawing modes
	wglMakeCurrent(hdc, hRC);
	pEle  = pHead;
	while(pEle)
	{
		pEle->GetElement()->Display(pVIEW,pEle->GetElement()->GetColorRGB());
		pEle = pEle->GetNext();
	}
	glFlush();

	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}

void CCl_Group::glBlinking_Indi(HDC hdc, HGLRC hRC,VIEW * pVIEW,int no,COLORREF colref)
{
	CCl_Ele * pEle;
	pEle  = GetAtIndi(no,1);
	glBlinking_Indi(hdc,hRC,pVIEW,colref,pEle);
}

void CCl_Group::glBlinking(HDC hdc, HGLRC hRC)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
//	glLogicOp(GL_COPY);

	glCallList(m_ngenList+1);
	glFlush();
	wglMakeCurrent(oldhDC, oldhglRC);


	Sleep(150);
	wglMakeCurrent(hdc, hRC);
	glCallList(m_ngenList);

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}

void GetNormal(GLfloat a[3], GLfloat b[3], GLfloat c[3], GLfloat normal[3])
{
     GLfloat ba[3];
     GLfloat ca[3];
     GLfloat n[3];
 
     // 두 정점간의 벡터 계산
     ba[0]=b[0]-a[0];ba[1]=b[1]-a[1];ba[2]=b[2]-a[2];
     ca[0]=c[0]-a[0];ca[1]=c[1]-a[1];ca[2]=c[2]-a[2];
    
     // 외적 구함
     n[0]=ba[1]*ca[2]-ca[1]*ba[2];
     n[1]=ca[0]*ba[2]-ba[0]*ca[2];
     n[2]=ba[0]*ca[1]-ca[0]*ba[1];
 
     // 정규화
     GLfloat l=sqrt(n[0]*n[0] + n[1]*n[1] + n[2]*n[2]);
     normal[0]=n[0]/l;normal[1]=n[1]/l;normal[2]=n[2]/l;
}
 

// Fill the top (UV) and bottom (XY) caps of every closed CL contour as shaded
// metallic faces (mode = MODE_BLANKING). Walks the drawn element chain starting
// at pHead, splitting it into contours at pierce points (ENT_POINT) and rapid
// moves. All contours are tessellated in one pass so GLU's odd-winding rule
// fills separate islands and punches holes out of nested ones automatically.
void CCl_Group::RenderUpDownCaps(CCl_Ele * pHead,COLORREF col)
{
	if(pHead == NULL)
		return;

	CPtrArray botContours,topContours;	// entries are CPtrArray* of double[3]
	CPtrArray * pxy = NULL;
	CPtrArray * puv = NULL;
	int k;
	CCl_Ele * pEle = pHead;
	while(pEle != NULL)
	{
		CDraw * pe = pEle->GetElement();
		BOOL boundary = (pe == NULL) || (pe->GetShapeType() == ENT_POINT)
						|| (pEle->GetMoveType() == MOVE_LINE_RAPID);
		if(boundary)
		{
			if(pxy != NULL)		// close the current contour
			{
				if(pxy->GetSize() >= 3 && puv->GetSize() >= 3)
				{
					botContours.Add(pxy);
					topContours.Add(puv);
				}
				else
				{
					for(k = 0; k < pxy->GetSize(); k++) delete [] (double*)pxy->GetAt(k);
					for(k = 0; k < puv->GetSize(); k++) delete [] (double*)puv->GetAt(k);
					delete pxy;
					delete puv;
				}
				pxy = NULL;
				puv = NULL;
			}
		}
		else
		{
			if(pxy == NULL)
			{
				pxy = new CPtrArray();
				puv = new CPtrArray();
			}
			pEle->AddVertex4(0,16,pxy);	// bottom contour (z = 0)
			pEle->AddVertex4(1,16,puv);	// top contour (z = height)
		}
		pEle = pEle->m_pNext;
	}
	if(pxy != NULL)		// flush the last open contour
	{
		if(pxy->GetSize() >= 3 && puv->GetSize() >= 3)
		{
			botContours.Add(pxy);
			topContours.Add(puv);
		}
		else
		{
			for(k = 0; k < pxy->GetSize(); k++) delete [] (double*)pxy->GetAt(k);
			for(k = 0; k < puv->GetSize(); k++) delete [] (double*)puv->GetAt(k);
			delete pxy;
			delete puv;
		}
	}
	if(botContours.GetSize() == 0)
		return;

	// shaded / hidden-surface state, same look as the ruled side walls
	glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT);
	if(CCl_Ele::IsShade4Axis()) glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
	{
		GLfloat mspec[4] = {0.9f,0.9f,0.95f,1.0f};
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mspec);
		glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 64);
	}
	glEnable(GL_NORMALIZE);
	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, 1);
	glEnable(GL_LIGHT0);
	{
		GLfloat lamb[4] = {0.35f,0.35f,0.35f,1.0f};
		GLfloat ldif[4] = {0.85f,0.85f,0.85f,1.0f};
		GLfloat lspc[4] = {1.0f,1.0f,1.0f,1.0f};
		GLfloat lpos[4] = {0.3f,0.4f,1.0f,0.0f};
		glLightfv(GL_LIGHT0, GL_AMBIENT, lamb);
		glLightfv(GL_LIGHT0, GL_DIFFUSE, ldif);
		glLightfv(GL_LIGHT0, GL_SPECULAR, lspc);
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glLoadIdentity();
		glLightfv(GL_LIGHT0, GL_POSITION, lpos);
		glPopMatrix();
	}
	glShadeModel(GL_FLAT);
	if(CCl_Ele::IsShade4Axis()) glEnable(GL_LIGHTING);
	glColor3ub(GetRValue(col),GetGValue(col),GetBValue(col));

	// odd-winding -> separate islands fill, nested loops become holes
	gluTessProperty(g_pTess, GLU_TESS_WINDING_RULE, GLU_TESS_WINDING_ODD);

	double * dt;
	int ci,vi;
	CPtrArray * pc;

	// bottom cap (XY plane, normal -Z): all contours in one polygon
	glNormal3d(0.0,0.0,-1.0);
	gluTessBeginPolygon(g_pTess, NULL);
	for(ci = 0; ci < botContours.GetSize(); ci++)
	{
		pc = (CPtrArray*)botContours.GetAt(ci);
		gluTessBeginContour(g_pTess);
		for(vi = 0; vi < pc->GetSize(); vi++)
		{
			dt = (double*)pc->GetAt(vi);
			gluTessVertex(g_pTess, dt, dt);
		}
		gluTessEndContour(g_pTess);
	}
	gluTessEndPolygon(g_pTess);

	// top cap (UV plane, normal +Z)
	glNormal3d(0.0,0.0,1.0);
	gluTessBeginPolygon(g_pTess, NULL);
	for(ci = 0; ci < topContours.GetSize(); ci++)
	{
		pc = (CPtrArray*)topContours.GetAt(ci);
		gluTessBeginContour(g_pTess);
		for(vi = 0; vi < pc->GetSize(); vi++)
		{
			dt = (double*)pc->GetAt(vi);
			gluTessVertex(g_pTess, dt, dt);
		}
		gluTessEndContour(g_pTess);
	}
	gluTessEndPolygon(g_pTess);

	if(CCl_Ele::IsShade4Axis()) glDisable(GL_LIGHTING);
	glPopAttrib();

	// free collected vertices
	for(ci = 0; ci < botContours.GetSize(); ci++)
	{
		pc = (CPtrArray*)botContours.GetAt(ci);
		for(vi = 0; vi < pc->GetSize(); vi++) delete [] (double*)pc->GetAt(vi);
		delete pc;
	}
	for(ci = 0; ci < topContours.GetSize(); ci++)
	{
		pc = (CPtrArray*)topContours.GetAt(ci);
		for(vi = 0; vi < pc->GetSize(); vi++) delete [] (double*)pc->GetAt(vi);
		delete pc;
	}
}
// MODE_PIERCING: build a cuboid stock slightly larger than the NC data bounds
// and punch the cut contours through it as holes. Top/bottom faces (with holes)
// use capCol; the 4 outer side walls use wallCol. The inner hole walls are the
// ruled surface already drawn by Display4Axis during the trace.
void CCl_Group::RenderPierceBox(CCl_Ele * pHead,COLORREF capCol,COLORREF wallCol)
{
	if(pHead == NULL)
		return;

	// collect bottom(XY) and top(UV) hole contours (split at pierce / rapid)
	CPtrArray botContours,topContours;
	CPtrArray * pxy = NULL;
	CPtrArray * puv = NULL;
	int k;
	CCl_Ele * pEle = pHead;
	while(pEle != NULL)
	{
		CDraw * pe = pEle->GetElement();
		BOOL boundary = (pe == NULL) || (pe->GetShapeType() == ENT_POINT)
						|| (pEle->GetMoveType() == MOVE_LINE_RAPID);
		if(boundary)
		{
			if(pxy != NULL)
			{
				if(pxy->GetSize() >= 3 && puv->GetSize() >= 3)
				{ botContours.Add(pxy); topContours.Add(puv); }
				else
				{
					for(k=0;k<pxy->GetSize();k++) delete [] (double*)pxy->GetAt(k);
					for(k=0;k<puv->GetSize();k++) delete [] (double*)puv->GetAt(k);
					delete pxy; delete puv;
				}
				pxy = NULL; puv = NULL;
			}
		}
		else
		{
			if(pxy == NULL){ pxy = new CPtrArray(); puv = new CPtrArray(); }
			pEle->AddVertex4(0,16,pxy);
			pEle->AddVertex4(1,16,puv);
		}
		pEle = pEle->m_pNext;
	}
	if(pxy != NULL)
	{
		if(pxy->GetSize() >= 3 && puv->GetSize() >= 3)
		{ botContours.Add(pxy); topContours.Add(puv); }
		else
		{
			for(k=0;k<pxy->GetSize();k++) delete [] (double*)pxy->GetAt(k);
			for(k=0;k<puv->GetSize();k++) delete [] (double*)puv->GetAt(k);
			delete pxy; delete puv;
		}
	}
	if(botContours.GetSize() == 0)
		return;

	// bounds + z range over all collected vertices
	double minx=1e30,miny=1e30,maxx=-1e30,maxy=-1e30,zbot=1e30,ztop=-1e30;
	int ci,vi;
	double * dt;
	CPtrArray * pc;
	for(ci=0;ci<botContours.GetSize();ci++)
	{
		pc=(CPtrArray*)botContours.GetAt(ci);
		for(vi=0;vi<pc->GetSize();vi++)
		{
			dt=(double*)pc->GetAt(vi);
			if(dt[0]<minx)minx=dt[0];
			if(dt[0]>maxx)maxx=dt[0];
			if(dt[1]<miny)miny=dt[1];
			if(dt[1]>maxy)maxy=dt[1];
			if(dt[2]<zbot)zbot=dt[2];
			if(dt[2]>ztop)ztop=dt[2];
		}
	}
	for(ci=0;ci<topContours.GetSize();ci++)
	{
		pc=(CPtrArray*)topContours.GetAt(ci);
		for(vi=0;vi<pc->GetSize();vi++)
		{
			dt=(double*)pc->GetAt(vi);
			if(dt[0]<minx)minx=dt[0];
			if(dt[0]>maxx)maxx=dt[0];
			if(dt[1]<miny)miny=dt[1];
			if(dt[1]>maxy)maxy=dt[1];
			if(dt[2]<zbot)zbot=dt[2];
			if(dt[2]>ztop)ztop=dt[2];
		}
	}
	double mrg = (maxx-minx > maxy-miny ? maxx-minx : maxy-miny) * 0.1;
	if(mrg <= 0.0) mrg = 1.0;
	minx-=mrg; miny-=mrg; maxx+=mrg; maxy+=mrg;
	if(ztop <= zbot) ztop = zbot + 1.0;	// guard against flat stock

	double rb[4][3] = {{minx,miny,zbot},{maxx,miny,zbot},{maxx,maxy,zbot},{minx,maxy,zbot}};
	double rt[4][3] = {{minx,miny,ztop},{maxx,miny,ztop},{maxx,maxy,ztop},{minx,maxy,ztop}};

	// shaded / hidden-surface state, same look as the ruled side walls
	glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT);
	if(CCl_Ele::IsShade4Axis()) glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
	{
		GLfloat mspec[4] = {0.9f,0.9f,0.95f,1.0f};
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mspec);
		glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 64);
	}
	glEnable(GL_NORMALIZE);
	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, 1);
	glEnable(GL_LIGHT0);
	{
		GLfloat lamb[4] = {0.35f,0.35f,0.35f,1.0f};
		GLfloat ldif[4] = {0.85f,0.85f,0.85f,1.0f};
		GLfloat lspc[4] = {1.0f,1.0f,1.0f,1.0f};
		GLfloat lpos[4] = {0.3f,0.4f,1.0f,0.0f};
		glLightfv(GL_LIGHT0, GL_AMBIENT, lamb);
		glLightfv(GL_LIGHT0, GL_DIFFUSE, ldif);
		glLightfv(GL_LIGHT0, GL_SPECULAR, lspc);
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glLoadIdentity();
		glLightfv(GL_LIGHT0, GL_POSITION, lpos);
		glPopMatrix();
	}
	glShadeModel(GL_FLAT);
	if(CCl_Ele::IsShade4Axis()) glEnable(GL_LIGHTING);
	gluTessProperty(g_pTess, GLU_TESS_WINDING_RULE, GLU_TESS_WINDING_ODD);

	// bottom face (z=zbot): outer rectangle minus XY holes
	glColor3ub(GetRValue(capCol),GetGValue(capCol),GetBValue(capCol));
	gluTessNormal(g_pTess, 0.0,0.0,1.0);
	glNormal3d(0.0,0.0,-1.0);
	gluTessBeginPolygon(g_pTess, NULL);
	gluTessBeginContour(g_pTess);
	for(vi=0;vi<4;vi++) gluTessVertex(g_pTess, rb[vi], rb[vi]);
	gluTessEndContour(g_pTess);
	for(ci=0;ci<botContours.GetSize();ci++)
	{
		pc=(CPtrArray*)botContours.GetAt(ci);
		gluTessBeginContour(g_pTess);
		for(vi=0;vi<pc->GetSize();vi++){ dt=(double*)pc->GetAt(vi); gluTessVertex(g_pTess, dt, dt); }
		gluTessEndContour(g_pTess);
	}
	gluTessEndPolygon(g_pTess);

	// top face (z=ztop): outer rectangle minus UV holes
	glNormal3d(0.0,0.0,1.0);
	gluTessBeginPolygon(g_pTess, NULL);
	gluTessBeginContour(g_pTess);
	for(vi=0;vi<4;vi++) gluTessVertex(g_pTess, rt[vi], rt[vi]);
	gluTessEndContour(g_pTess);
	for(ci=0;ci<topContours.GetSize();ci++)
	{
		pc=(CPtrArray*)topContours.GetAt(ci);
		gluTessBeginContour(g_pTess);
		for(vi=0;vi<pc->GetSize();vi++){ dt=(double*)pc->GetAt(vi); gluTessVertex(g_pTess, dt, dt); }
		gluTessEndContour(g_pTess);
	}
	gluTessEndPolygon(g_pTess);

	// 4 outer side walls of the stock
	glColor3ub(GetRValue(wallCol),GetGValue(wallCol),GetBValue(wallCol));
	glBegin(GL_QUADS);
	for(vi=0;vi<4;vi++)
	{
		int j=(vi+1)%4;
		double e1x=rb[j][0]-rb[vi][0], e1y=rb[j][1]-rb[vi][1], e1z=0.0;
		double e2x=rt[vi][0]-rb[vi][0], e2y=rt[vi][1]-rb[vi][1], e2z=rt[vi][2]-rb[vi][2];
		glNormal3d(e1y*e2z-e1z*e2y, e1z*e2x-e1x*e2z, e1x*e2y-e1y*e2x);
		glVertex3d(rb[vi][0],rb[vi][1],rb[vi][2]);
		glVertex3d(rb[j][0],rb[j][1],rb[j][2]);
		glVertex3d(rt[j][0],rt[j][1],rt[j][2]);
		glVertex3d(rt[vi][0],rt[vi][1],rt[vi][2]);
	}
	glEnd();

	if(CCl_Ele::IsShade4Axis()) glDisable(GL_LIGHTING);
	glPopAttrib();

	for(ci=0;ci<botContours.GetSize();ci++){ pc=(CPtrArray*)botContours.GetAt(ci); for(vi=0;vi<pc->GetSize();vi++) delete [] (double*)pc->GetAt(vi); delete pc; }
	for(ci=0;ci<topContours.GetSize();ci++){ pc=(CPtrArray*)topContours.GetAt(ci); for(vi=0;vi<pc->GetSize();vi++) delete [] (double*)pc->GetAt(vi); delete pc; }
}
void CCl_Group::RenderTessUpDownFace(int no,CCl_Ele * pStart)
{
	CCl_Ele * pEle,* p1st,* p2nd;
	CDPoint pt1;
	pEle = Find_App_Retract_Ele(0,TYPE_APPROACH);
	p2nd = Find_App_Retract_Ele(0,TYPE_RETRACT);
	pEle = pEle->m_pNext;
	p1st = pEle;

	CPtrArray arrxy,arruv;
	double * dt;
	UINT size,cnt;
	while(pEle != p2nd)
	{
		cnt = pEle->AddVertex(0,0,&arrxy);
		size = pEle->AddVertex(1,cnt-1,&arruv);
		pEle = pEle->m_pNext;
	}

		glShadeModel(GL_FLAT);
     glEnable(GL_DEPTH_TEST);
 
     // 조명을 켠다.
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat ambient[] = { 0.5, 0.5, 0.5, 1.0 };
    glLightfv(GL_LIGHT0,GL_AMBIENT,ambient);
    GLfloat diffuse[] = { 0.5, 0.5, 0.5, 1.0 };
    glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuse);
    GLfloat spec[] = { 1.0, 1.0, 1.0, 1.0 };
    glLightfv(GL_LIGHT0,GL_SPECULAR,ambient);
 
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

//xy면
	size = arrxy.GetSize();
	gluTessBeginPolygon(g_pTess, NULL);
	gluTessBeginContour(g_pTess);
	gluNextContour(g_pTess, GLU_EXTERIOR);
	for(UINT i = 0; i < size; i++)
	{
		dt = (double*)arrxy.GetAt(i);
		gluTessVertex(g_pTess, dt, dt);
	}
	dt = (double*)arrxy.GetAt(0);
	gluTessVertex(g_pTess, dt,dt);
	gluTessEndContour(g_pTess);
	gluTessEndPolygon(g_pTess);

// uv
	gluTessBeginPolygon(g_pTess, NULL);
	gluTessBeginContour(g_pTess);
	gluNextContour(g_pTess, GLU_EXTERIOR);
	for(UINT i = 0; i < size; i++)
	{
		dt = (double*)arruv.GetAt(i);
		gluTessVertex(g_pTess, dt, dt);
	}
	dt = (double*)arruv.GetAt(0);
	gluTessVertex(g_pTess, dt,dt);
	gluTessEndContour(g_pTess);
	gluTessEndPolygon(g_pTess);

////////////////////  측벽
	GLfloat normal[3];
	GLfloat vxy[2][3];
	GLfloat vuv[2][3];
	pEle = p1st;
   glColor3ub(128, 128, 128);
	 glBegin(GL_TRIANGLES);	
	while(pEle != p2nd)
	{ 
		pt1 = pEle->GetElementXY()->GetPoint();
		vxy[0][0] = (float)pt1.x;
		vxy[0][1] = (float)pt1.y;
		vxy[0][2] = (float)pt1.z;
		pt1 = pEle->GetElementXY()->GetPoint(FALSE);
		vxy[1][0] = (float)pt1.x;
		vxy[1][1] = (float)pt1.y;
		vxy[1][2] = (float)pt1.z;
//uv
		pt1 = pEle->GetElementUV()->GetPoint();
		vuv[0][0] = (float)pt1.x;
		vuv[0][1] = (float)pt1.y;
		vuv[0][2] = (float)pt1.z;
		pt1 = pEle->GetElementUV()->GetPoint(FALSE);
		vuv[1][0] = (float)pt1.x;
		vuv[1][1] = (float)pt1.y;
		vuv[1][2] = (float)pt1.z;

		GetNormal(vxy[0], vuv[1], vuv[0],  normal);
		glNormal3fv(normal);
		glVertex3fv(vxy[0]);
		glVertex3fv(vuv[1]);
		glVertex3fv(vuv[0]);

		GetNormal(vxy[0], vxy[1], vuv[1],  normal);
		glNormal3fv(normal);
		glVertex3fv(vxy[0]);
		glVertex3fv(vxy[1]);
		glVertex3fv(vuv[1]);


		pEle = pEle->m_pNext;
	}
	glEnd();
///////////////////////////////////

	for(UINT i = 0; i < size; i++)
	{
		dt = (double*)arrxy.GetAt(i);
		delete dt;
		dt = (double*)arruv.GetAt(i);
		delete dt;
	}

/*
	pEle = p1st;
	gluTessBeginPolygon(g_pTess, NULL);
	gluTessBeginContour(g_pTess);
	gluNextContour(g_pTess, GLU_EXTERIOR);
	for(int i = 0; i < suzetess; i++)
	{
		pt1 = pEle->GetElementXY()->GetPoint();
		ov[i][0] = pt1.x;
		ov[i][1] = pt1.y;
		ov[i][2] = pt1.z;
		gluTessVertex(g_pTess, ov[i], ov[i]);
		pEle = pEle->m_pNext;
	}
	gluTessVertex(g_pTess, ov[0], ov[0]);
	gluTessEndContour(g_pTess);
	gluTessEndPolygon(g_pTess);
*/
}

void CCl_Group::OnPrintText(CDC* pDC, CPrintInfo* pInfo, COLORREF col,CDPoint pt, REALRECT * rect,CString str,double dFSize,int PenWidth)
{
	MyELEMENT ele;
	CDPoint ptOrg;
	ptOrg = GetHomeStartPoint();
	if(g_DetectLine2In(rect->left,rect->bottom,rect->right,rect->top,ptOrg.x,ptOrg.y,ptOrg.x,ptOrg.y,ele))
	{
		ptOrg = GetHomeStartPoint();
		double scale = pt.z;
		ptOrg = ptOrg.Scale(pt,scale,scale);
		pt.z = 1;  // 비율 고정
		ptOrg *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		CDPoint ptPrintPageCenter = CDPoint(pInfo->m_rectDraw.right/2.,fabs(pInfo->m_rectDraw.top/2.));

		pt *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		ptOrg += (ptPrintPageCenter - pt);
		pDC->TextOut((int)ptOrg.x,(int)ptOrg.y,str);
	}
}

#if 0
void CCl_Group::OnPrintText(CDC* pDC, CPrintInfo* pInfo, COLORREF col,CDPoint pt, REALRECT * rect,CString str,double dFSize,int PenWidth)
{
	//g_PrintText(pDC,pInfo,col,pt,GetHomeStartPoint(),rect,&str,dFSize,PenWidth,1);
	int size = str.GetLength();
	char cWrite;
	CDPoint pt1,pt2,ptOrg;
	ptOrg = GetHomeStartPoint();
	double scale = pt.z;
	ptOrg = ptOrg.Scale(pt,scale,scale);
	pt.z = 1;  // 비율 고정

	for(int j = 0; j < size; j++)
	{
		cWrite = (char)str[j];
		int nn;
		for (int n=0; n<g_nFont; n++)
		{
			if (g_pFont[n].m_cCode == cWrite)
				nn = n;
		}

		// Draw Font
		if (nn > -1)
		{
			for (int i=0; i<g_pFont[nn].m_nLine; i++)
			{
				pt1 = CDPoint(g_pFont[nn].m_arrX[i*2+0]*dFSize*0.7/12,g_pFont[nn].m_arrY[i*2+0]*dFSize/12);
				pt1.x = pt1.x + (dFSize * 0.7 * j);
				pt1 += ptOrg;

				pt2 = CDPoint(g_pFont[nn].m_arrX[i*2+1]*dFSize*0.7/12,g_pFont[nn].m_arrY[i*2+1]*dFSize/12);
				pt2.x = pt2.x + (dFSize * 0.7 * j);
				pt2 += ptOrg;
				g_PrintLine(pDC,pInfo,NULL,pt,pt1,pt2,rect,col,PenWidth,1);
			}
		}
	 }  // for
}
#endif

void CCl_Group::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int nColor,int penwidth)
{
	CCl_Ele * pEle;
	pEle = GetAt(0);
	int size;
	size = GetCutSizeReal();
	COLORREF color= RGB(0,0,0);
	for(int cnt = 0 ; cnt < size; cnt++)
	{
		if(m_pWireSetInfo->IsSkipCut(cnt) == TRUE) continue;
		pEle = GetAtIndi(GetAtCut_No(cnt),0);
		while(pEle)
		{
			if(nColor == 0)
			{
				if(pEle->GetColorNo() != COLOR_WHITE)
					color = pEle->GetColorRGB();
			}
			pEle->GetElementUV()->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,LINETYPE_CONTINUOS,penwidth);
			pEle->GetElementXY()->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,LINETYPE_CONTINUOS,penwidth);
			pEle = pEle->m_pNext;
		} //while(pClDraw)
	} // for
}

void CCl_Group::CallSequenceList()
{
	if(m_ngenNo != 0)
	{
		double scale = 1. / g_pDrawView->ZoomLevel;
//			scale = 1.;
/*		int cnt = GetCondition()->GetPunchBridgeNo();
		if((GetCondition()->GetPathType() == PATH_PUNCH) && (cnt > 1))
		{
			int size = m_ArrSqc.GetSize();
			for(int i=0; i < size; i++)
			{
				CCl_Ele * pTemp = GetPostprocessEle(i,0);
				CDPoint pt = pTemp->GetXYPoint();
				glPushMatrix();
				glTranslated(pt.x,pt.y,0);
				glScaled(scale,scale,1.0f);
				glTranslated(-pt.x,-pt.y,0);
				glCallList(m_ngenNo+i);
				glPopMatrix();
			}
		}
		else
		{
			CDPoint pt = GetHomeStartPoint();
			glPushMatrix();
			glTranslated(pt.x,pt.y,0);
			glScaled(scale,scale,1.0f);
			glTranslated(-pt.x,-pt.y,0);
			glCallList(m_ngenNo);
			glPopMatrix();
		}
*/

			CDPoint pt = GetHomeStartPoint();
			glPushMatrix();
			glTranslated(pt.x,pt.y,0);
			glScaled(scale,scale,1.0f);
			glTranslated(-pt.x,-pt.y,0);
			glCallList(m_ngenNo);
			glPopMatrix();

	}
}

void CCl_Group::DefineDisplay(double scale,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	glPushMatrix();
		//glTranslated(cx+x,cy+y,0);
		//glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		//glScaled(xScale,yScale,1.0f);
		//glTranslated(-cx,-cy,0);
		if(IsSelected() == FALSE)
			glCallList(m_ngenList);
		else
			glCallList(m_ngenList+1);

		if(GetCutType() != DRILL_CUT)
		{
			CCl_Ele * pEle;
			if(GetCondition()->IsCorelessCut() == TRUE)
				pEle = GetAtIndi(1,0);
			else
				pEle = GetAtIndi(0,0);

			while(pEle)
			{
				if(pEle->IsApproachType() == TRUE)
					break;
				pEle = pEle->GetNext();
			}
			pEle = pEle->GetNext();
//			if(GetCondition()->GetAppNorLength(0) > 0)
//				pEle = pEle->GetNext();
	
			ASSERT(pEle);
			DrawDiaCompasation(pEle,g_pDrawView,0);

			if(GetPathType() == PATH_PUNCH)
			{
				int size,st;
				size = m_pArrIndiEle->GetSize();
				int noCut,nobrg;
				nobrg = GetCondition()->GetPunchBridgeNo();
				noCut = GetCondition()->GetCutNoGrid();
				noCut--;
				st = nobrg * noCut;
			//  noCut = GetCuttingNo();
				for(int i = st; i < size; i++)
				{
						pEle = GetAtIndi(i,2);
						DrawDiaCompasation(pEle,g_pDrawView,0);
				}
			}
		}
		if((m_ngenOffset != 0) && (g_isDrawOffset_CL() == TRUE))
			glCallList(m_ngenOffset);
		CallSequenceList();
/*
		if(GetPathType() == PATH_PUNCH)
		{
			int cnt = GetCondition()->GetPunchBridgeNo();
			if(cnt > 1)
			{
				int size = m_ArrSqc.GetSize();
				for(int i =0;i < size; i++)
				{
				}
			}
		}
*/
		//glPopMatrix();
}


void CCl_Group::glDefineDisplay(HDC hdc, HGLRC hRC,VIEW * pView,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
		glTranslated(cx+x,cy+y,0);
		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		glScaled(xScale,yScale,1.0f);
		glTranslated(-cx,-cy,0);

		if(IsSelected() == FALSE)
			glCallList(m_ngenList);
		else
			glCallList(m_ngenList+1);

		CCl_Ele * pEle;
		pEle = GetAt(0);
		DrawDiaCompasation(pEle,g_pDrawView,0);

	glFlush();
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
}

COLORREF CCl_Group::GetColorRGB()
{
	COLORREF rgb;
	int col = GetColor();
	rgb = CadColor[col];
	return rgb;
}

void CCl_Group::WriteBitmap(VIEW * pView, CDC * pDC, HDC hdc, COLORREF rgbcolor, int ltype,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	COLORREF col;
	CCl_Ele * pEle;
	pEle = GetHead();
	while(pEle)
	{
		if(pDC->IsPrinting() == TRUE)
			col = rgbcolor;
		else
			col = pEle->GetColorRGB();
		switch(pEle->GetElement()->GetShapeType())
		{
				case ENT_POINT:	break;
				default:
				{
					pEle->GetElement()->PlotEntity(pView,hdc,col
						,pEle->GetElement()->GetLineType(),x,y,xScale,yScale,Rotation);
				}break;
		}
		pEle = pEle->m_pNext;
	}
}

void CCl_Group::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
//	glLogicOp(GL_COPY);
	if((m_ngenList == 0)  || (m_bDirty == true))
	{
		Display(pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(rgbcolor == 0)
		DisplaySub(1,pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);
	else if(IsSelected() == false)
		glCallList(m_ngenList);
	else
		glCallList(m_ngenList+1);

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}

static GLuint g_nGLFontBase = 0;

static BOOL InitGLFont(HDC hDC, int nHeight = 14)
{
    if (g_nGLFontBase) return TRUE;
    if (hDC == NULL) return FALSE;

    HFONT hFont = ::CreateFont(-nHeight, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
        FF_DONTCARE | DEFAULT_PITCH, _T("Arial"));
    HFONT hOld = (HFONT)::SelectObject(hDC, hFont);

    g_nGLFontBase = glGenLists(256);
    BOOL bOk = wglUseFontBitmaps(hDC, 0, 256, g_nGLFontBase);
    if (!bOk) bOk = wglUseFontBitmaps(hDC, 0, 256, g_nGLFontBase);

    ::SelectObject(hDC, hOld);
    ::DeleteObject(hFont);

    if (!bOk) { glDeleteLists(g_nGLFontBase, 256); g_nGLFontBase = 0; }
    return bOk;
}

// (x,y,z) 월드 좌표 기준, 픽셀 오프셋(dx,dy)만큼 떨어진 곳에 문자열 출력
static void GLDrawText(double x, double y, double z, const char* psz,
                       COLORREF rgb, float dx = 4.0f, float dy = 4.0f)
{
    if (!g_nGLFontBase || !psz || !*psz) return;

    glPushAttrib(GL_LIST_BIT | GL_CURRENT_BIT | GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glColor3ub(GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)); // glRasterPos 전에
    glRasterPos3d(x, y, z);
    glBitmap(0, 0, 0, 0, dx, dy, NULL);   // 선과 겹치지 않게 픽셀 단위로 살짝 이동

    glListBase(g_nGLFontBase);
    glCallLists((GLsizei)strlen(psz), GL_UNSIGNED_BYTE, psz);
    glPopAttrib();
}

void CCl_Group::DisplayNo(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
		// 폰트 리스트가 없으면 생성 (디스플레이 리스트 컴파일 중에는 생성 불가)
		if(g_nGLFontBase == 0)
		{
			GLint nCurList = 0;
			glGetIntegerv(GL_LIST_INDEX, &nCurList);
			if(nCurList != 0) return;			// glNewList 안에서 호출된 경우
			if(InitGLFont(wglGetCurrentDC()) == FALSE) return;
		}
		CCl_Ele * pEle;
		CDPoint pt;
		char szNo[8];
		pEle = GetAt(0);
		int no = 1;
		while(pEle)
		{
			pt = pEle->GetElement()->GetPoint();
			sprintf_s(szNo, sizeof(szNo), "%d", no);
			GLDrawText(pt.x, pt.y, pt.z, szNo, rgbcolor);
			no++;
			pEle = pEle->GetNext();
		}
}

void CCl_Group::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	glDisable(GL_LIGHTING);
//	glDisable(GL_COLOR_MATERIAL);
//	glDisable(GL_DEPTH_TEST);
//	glPushMatrix();
//	glTranslated(x,y,0);
//	glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
//	glScaled(xScale,yScale,1.0f);
	
		if(m_ngenList == 0)
		{
			m_ngenList = glGenLists(2);
			m_bDirty = true;
		}

		if(m_bDirty == true)
		{
			glNewList(m_ngenList,GL_COMPILE);
				DisplaySub(0,pView, rgbcolor,ltype, x, y, xScale,yScale,Rotation, cx, cy);
			glEndList();
			glNewList(m_ngenList+1,GL_COMPILE);
				rgbcolor = CadColor[g_Color_Select()];
				DisplaySub(1,pView, rgbcolor,ltype, x, y, xScale,yScale,Rotation, cx, cy);
			glEndList();
			m_bDirty = false;
		}
		glCallList(m_ngenList);
//		DisplayNo(pView,rgbcolor);
}

int CCl_Group::DisplaySub(int no,VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
TRACE(_T("[CCl_Group::DisplaySub] m_ngenList No = %d\n"),m_ngenList);

		CDPoint pt1,pt2;
		CCl_Ele * pEle;
//		pEle = GetAt(0);
//		DrawDiaCompasation(pEle,pView,0);
		int cnt,size;
		size = GetCutSizeReal();
		for(cnt = 0 ; cnt < size; cnt++)
		{
			if(m_pWireSetInfo->IsSkipCut(cnt) == TRUE) continue;
			pEle = GetAtIndi(GetAtCut_No(cnt),1);
			while(pEle)
			{
				if(Is4AxisCut() == TRUE)
				{
					pt1 = pEle->GetElementUV()->GetPoint(FALSE);
					pt2 = pEle->GetElementXY()->GetPoint(FALSE);
					glBegin(GL_LINES);		//UV와 XY를 연결한다
						glVertex3d(pt1.x,pt1.y,pt1.z);
						glVertex3d(pt2.x,pt2.y,pt2.z);
					glEnd();
					pEle->Display4Axis(no,GetTolerance(),pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
				}
				else
				{
						if(pEle->GetElementUV())
						{
							pt1 = pEle->GetElementUV()->GetPoint(FALSE);
							pt2 = pEle->GetElementXY()->GetPoint(FALSE);
							glBegin(GL_LINES);		//UV와 XY를 연결한다
								glVertex3d(pt1.x,pt1.y,pt1.z);
								glVertex3d(pt2.x,pt2.y,pt2.z);
							glEnd();
							pEle->GetElementUV()->DisplaySub(pView,RGB(128,128,128),ltype,x,y,xScale,yScale,Rotation,cx,cy);
							pEle->GetElementXY()->DisplaySub(pView,RGB(200,200,200),ltype,x,y,xScale,yScale,Rotation,cx,cy);
						}
					if(no == 0)
						pEle->Display(pView,pEle->GetColorRGB(),ltype,x,y,xScale,yScale,Rotation,cx,cy);
					else
						pEle->Display(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
				}
//				pEle->DisplayText(0,cnt,pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);

				pEle = pEle->m_pNext;
			} //while(pClDraw)
		} // for
		if(GetCondition()->GetEjectMode() ==NO_EJECT_NO)
			DisplayString(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		else
			DisplayEjectAngle(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
//	glPopMatrix();
		return 0;
}

int CCl_Group::DisplayHidden(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
		CDPoint pt1,pt2;
		CCl_Ele * pEle;
		pEle = GetAt(0);
//		DrawDiaCompasation(pEle,pView,0);
		int cnt,size;
		size = GetCutSizeReal();
		for(cnt = 0 ; cnt < size; cnt++)
		{
			if(m_pWireSetInfo->IsSkipCut(cnt) == TRUE) continue;
			pEle = GetAtIndi(GetAtCut_No(cnt),1);
			while(pEle)
			{
				if(Is4AxisCut() == TRUE)
				{
					pEle->Display4Axis(1,GetTolerance(),pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
					glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
					pt1 = pEle->GetElementUV()->GetPoint(FALSE);
					pt2 = pEle->GetElementXY()->GetPoint(FALSE);
					glBegin(GL_LINES);		//UV와 XY를 연결한다
						glVertex3d(pt1.x,pt1.y,pt1.z);
						glVertex3d(pt2.x,pt2.y,pt2.z);
					glEnd();
				}
				else
				{
					if(g_isUseAnglrVal() == FALSE)
					{
						if(pEle->GetElementUV())
						{
							glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
							pt1 = pEle->GetElementUV()->GetPoint(FALSE);
							pt2 = pEle->GetElementXY()->GetPoint(FALSE);
							glBegin(GL_LINES);		//UV와 XY를 연결한다
								glVertex3d(pt1.x,pt1.y,pt1.z);
								glVertex3d(pt2.x,pt2.y,pt2.z);
							glEnd();
							pEle->GetElementUV()->DisplaySub(pView,RGB(128,128,128),ltype,x,y,xScale,yScale,Rotation,cx,cy);
							pEle->GetElementXY()->DisplaySub(pView,RGB(200,200,200),ltype,x,y,xScale,yScale,Rotation,cx,cy);
						}
					}
					pEle->Display(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
				}
				pEle->DisplayText(1,cnt,pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);

				pEle = pEle->m_pNext;
			} //while(pClDraw)
		} // for
//		DisplayString(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
//	glPopMatrix();
		return 0;
}

void CCl_Group::DisplayEjectAngle(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
		CCl_Ele * pEle;
		int cntcl = 0;
		double ang;
		pEle = GetAtIndi(0,0);
		if(IsSelected())
			rgbcolor = pEle->GetColor(COLOR_SEL_CL);
		else
		{
			if(pEle->IsSelected())
				rgbcolor = pEle->GetColor(COLOR_SEL_CL_INDI);
			else
				rgbcolor = pEle->GetColor();
		}
		while(pEle)
		{
			if((cntcl == 2) || (cntcl == 4) || (cntcl == 6))
			{
				if(g_isWire_Ini_DrawText() == TRUE)
					pEle->DisplayText(0,0,pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);
				pEle->DisplayPause(pView,rgbcolor,1);
				ang = pEle->GetTaperAngle();
				CMyText text;
				CDPoint pt;
				CString str;
				double lngtp;
				g_DoubleToStr(3,ang,&str);
				lngtp = pEle->GetElementUV()->GetLength();
				pt = pEle->GetElementUV()->GetPointLength(lngtp * (4. / 10.));
	//						pt = pEle->GetElementUV()->GetMiddlePoint();
				text.SetHeight(0.5);
				text.SetOriginPoint(pt);
				text.SetSecondAlignmentPoint(pt);
				text.SetRotationAngle(0);
				text.SetWidthFactor(0.6);
				text.SetJustification(TJ_TOPCENTER);
				text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
				text.DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
			}
			cntcl++;
			pEle = pEle->m_pNext;
		} //while(pClDraw)
}

void CCl_Group::DisplayString(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint pt1,pt2;
	CCl_Ele * pEle;
	int size,noCut,noReal;
	noCut = GetCutSize();
	size = GetCutSizeReal();
	double anggrp,ang;
	for(int cnt = 0 ; cnt < size; cnt++)
	{
		noReal = cnt % noCut;
		if(m_pWireSetInfo->IsSkipCut(noReal) == TRUE) continue;
		pEle = GetAtIndi(cnt,0);
		anggrp = GetCondition()->GetTaperAngle(noReal);
		while(pEle)
		{
			if(IsSelected())
				rgbcolor = pEle->GetColor(COLOR_SEL_CL);
			else
			{
				if(pEle->IsSelected())
					rgbcolor = pEle->GetColor(COLOR_SEL_CL_INDI);
				else
					rgbcolor = pEle->GetColor();
			}

			if(g_isWire_Ini_DrawText() == TRUE)
				pEle->DisplayString(0,GetCondition()->GetMachineNo(),pView,rgbcolor,cnt,x,y,xScale,yScale,Rotation,cx,cy);
			pEle->DisplayPause(pView,rgbcolor,1);
			ang = pEle->GetTaperAngle();
//			if((g_isCLDrawTaper() == TRUE) && (pEle->GetApproachType() == FALSE) && (IsEjectPin_CutMode() > 0))
			if((fabs(anggrp - ang) > ZERO) && (g_isCLDrawTaper() == TRUE))
			{
//			if(fabs(m_pWireSetInfo->GetTaperAngle(noReal,FALSE)) < g_GetAngleTaperMin())
//			{
				if((fabs(ang) > g_GetAngleTaperMin()))
				{
					CMyText text;
					CDPoint pt;
					CString str;
					double lngtp;
					g_DoubleToStr(3,ang,&str);
					lngtp = pEle->GetElementUV()->GetLength();
					pt = pEle->GetElementUV()->GetPointLength(lngtp * (4. / 10.));
//						pt = pEle->GetElementUV()->GetMiddlePoint();
					text.SetHeight(0.5);
					text.SetOriginPoint(pt);
					text.SetSecondAlignmentPoint(pt);
					text.SetRotationAngle(0);
					text.SetWidthFactor(0.6);
					text.SetJustification(TJ_TOPCENTER);
					text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
					text.DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
				}
//			}
			}
			pEle = pEle->m_pNext;
		} //while(pClDraw)
	} // for
}



/*
void CCl_Group::DisplayNumber(VIEW * pView,int no)
{
	CDPoint ptStart;
	CString str;
	CMyText  text;

	text.SetHeight(g_Get_Number_Height());
	text.SetRotationAngle(0);
	text.SetWidthFactor(0.8);

	m_ngenNo = glGenLists(1);
	BeginList(m_ngenNo, GL_COMPILE);
	str.Format(_T("%d"),no);
	text.SetOriginPoint(GetHomeStartPoint());
	text.SetSecondAlignmentPoint(GetHomeStartPoint());
	text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
	text.m_pEnt->DisplaySub(pView,RGB(255,0,0),1);
	EndList();

	int cnt = GetCondition()->GetPunchBridgeNo();
	if((GetCondition()->GetPathType() == PATH_PUNCH) && (cnt > 1))
	{
		int size = m_ArrSqc.GetSize();
		int noCut;
		CDPoint pt;
		CCl_Ele * pTemp;
		m_ngenNo = glGenLists(1);
		BeginList(m_ngenNo, GL_COMPILE);
		for(int i =0;i < size; i++)
		{
			noCut = (unsigned __int16)m_ArrSqc[i];
			noCut >>= NO_SHIFT_NOCUT;
			if(noCut > 0)
			{
				pTemp = GetPostprocessEle(i,0);
				pt = pTemp->GetXYPoint();
				str.Format(_T("%d-%d"),no,noCut);
				text.SetOriginPoint(pt);
				text.SetSecondAlignmentPoint(pt);
				text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
				text.m_pEnt->DisplaySub(pView,RGB(255,255,255),1);
			}
		}
		EndList();
	}
	else
	{
		m_ngenNo = glGenLists(1);
		BeginList(m_ngenNo, GL_COMPILE);
		str.Format(_T("%d"),no);
		text.SetOriginPoint(GetHomeStartPoint());
		text.SetSecondAlignmentPoint(GetHomeStartPoint());
		text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
		text.m_pEnt->DisplaySub(pView,RGB(255,255,255),1);
		EndList();
	}
}
*/
void CCl_Group::DisplayNumber(VIEW * pView,int no)
{
	CDPoint ptStart;
	CString str;
	CMyText  text;
	text.SetHeight(g_Get_Number_Height());
	text.SetRotationAngle(0);
	text.SetWidthFactor(0.8);
	int cnt = GetCondition()->GetPunchBridgeNo();
	m_ngenNo = glGenLists(1);
	glNewList(m_ngenNo, GL_COMPILE);
		str.Format(_T("%d"),no);
		text.SetOriginPoint(GetHomeStartPoint());
		text.SetSecondAlignmentPoint(GetHomeStartPoint());
		text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
		text.DisplaySub(pView,RGB(255,255,255),1);
	glEndList();
}

void CCl_Group::DisplayPunchBirdge(VIEW * pView,int no)
{
	int noBrg = GetCondition()->GetPunchBridgeNo();
	if(noBrg > 1)
	{
//	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));

		CDPoint ptCen;
		CMyText  text;
		CCl_Ele * pEle;
		int size,noCut,noReal;
		noCut = GetCutSize();
		size = GetCutSizeReal();
		double scale = 1. / g_pDrawView->ZoomLevel;
		CString str;
		text.SetHeight(14);
		text.SetRotationAngle(0);
		text.SetWidthFactor(0.8);
		text.SetSecondAlignmentPoint(ptCen);
		text.SetJustification(TJ_BOTTOMCENTER);
		text.SetColor(COLOR_RED);

		noReal = ((noCut - 1) * noBrg);
		for(int cnt = 0 ; cnt < noBrg; cnt++)
		{
			pEle = GetAtIndi(GetAtCut_No(noReal),0);
			ptCen = pEle->GetXYPoint();
			str.Format(_T("%d-%d"),no,cnt+1);
			text.SetOriginPoint(ptCen);
			text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
	
			glPushMatrix();
			glTranslated(ptCen.x,ptCen.y,0);
			glScaled(scale,scale,1.0f);
			glTranslated(-ptCen.x,-ptCen.y,0);
			text.DisplaySub(pView,RGB(0,128,0),1);
			glPopMatrix();
			noReal++;
		}
	}
}

void CCl_Group::JoinUVElement()
{
	if(GetCutType() == DRILL_CUT) return;
	CCl_Ele * pEle;
	CDraw * puv,* puvNext,* pxy,* pxyNext;
	CDPoint ptInt;
	double lng;
	int size,intNo;
	ELEMENT ele;
	size = m_pArrIndiEle->GetSize();
	for(int cnt = 0 ; cnt < size; cnt++)
	{
			pEle = GetAtIndi(cnt,1);
			while(pEle->m_pNext)
			{
					puv = pEle->GetElementUV();
					puvNext = pEle->m_pNext->GetElementUV();
					lng = puv->GetPoint(FALSE).Length(puvNext->GetPoint());
					if(lng > g_GetLengthWireChain())
					{
						intNo = puv->Intersection(puvNext,puv->GetPoint(FALSE),ptInt,ele);
//						ptInt = puv->Intersect(puvNext,puv->GetPoint(FALSE),intNo,lngInt,TRUE);
						if(intNo > 0)
						{
							ptInt.z = puv->GetPoint().z;
							puv->SetPoint(ptInt,FALSE);
							puvNext->SetPoint(ptInt,TRUE);
						}
					}

					pxy = pEle->GetElementXY();
					pxyNext = pEle->m_pNext->GetElementXY();
					lng = pxy->GetPoint(FALSE).Length(pxyNext->GetPoint());
					if(lng > g_GetLengthWireChain())
					{
						intNo = pxy->Intersection(pxyNext,pxy->GetPoint(FALSE),ptInt,ele);
//						ptInt = pxy->Intersect(pxyNext,pxy->GetPoint(FALSE),intNo,lngInt,TRUE);
						if(intNo > 0)
						{
							ptInt.z = pxy->GetPoint().z;
							pxy->SetPoint(ptInt,FALSE);
							pxyNext->SetPoint(ptInt,TRUE);
						}
					}
				pEle = pEle->m_pNext;
			} //while(pClDraw)
	} // for
}



void CCl_Group::OffsetNC()
{
	CCl_Ele * pEle,* pEleOld;
	ELEMENT ele;
	pEle = GetAtIndi(0,1);
	double lngoff;
	CDraw * pOff1,* pOff2;
	CDPoint ptEnd,ptStart,ptInt;
	int intNo,diacom;
	diacom = CODE_DIR_COM_CANCEL;
	while(pEle)
	{
		if(pEle->GetMoveType() != MOVE_LINE_RAPID)
		{
			lngoff = 0.;
			pOff1 = pEle->Offset(lngoff);
			pEle->m_pEleXY = pOff1;
			pEle->SetColor(COLOR_RED);
			diacom = pEle->GetDiaCompensation();
			pEleOld = pEle;
			pEle = pEle->m_pNext;
			break;
		}
		pEle = pEle->m_pNext;
	}
	while(pEle)
	{
		if(pEle->GetMoveType() != MOVE_LINE_RAPID)
		{
			if(pEle->GetDiaCompensation() != CODE_DIR_COM_CANCEL)
			{
				if(diacom == CODE_DIR_COM_CANCEL)
				{
					lngoff = 0.;
				}
				else
				{
					intNo = (int)pEle->GetDiaAddress(0);
					lngoff = g_GetOffsetValue(intNo);
				}
			}
			else
				lngoff = 0.;

			diacom = pEle->GetDiaCompensation();
			pOff2 = pEle->Offset(lngoff);
			pEle->m_pEleXY = pOff2;
			pEle->SetColor(COLOR_RED);
			ptEnd = pOff1->GetPoint(FALSE);
			ptStart = pOff2->GetPoint();
			if(ptEnd.Length(ptStart) > ZERO)
			{
/*					intNo = pOff1->Intersection(pOff2,ptEnd,ptInt,ele);
					if(intNo == 0)
					{
						CArc arc(0,0,pEle->GetPoint(),lngoff,pOff1->GetPoint(FALSE),pOff2->GetPoint());
						if(arc.GetBetweenAng() >= (PI-0.001))
							arc.ReverseDir();
						arc.DisplaySub(pView,rgbcolor,LINETYPE_CONTINUOS);
					}
					else
					{
						pOff1->SetPoint(ptInt,FALSE);
						pOff2->SetPoint(ptInt,TRUE);
					}
*/
				intNo = pOff1->Intersection(pOff2,ptEnd,ptInt,ele);
//				ptInt = pOff1->Intersect(pOff2,ptEnd,intNo,lngInt,TRUE);
				if(intNo != 0)
				{
					pOff1->SetPoint(ptInt,FALSE);
					pOff2->SetPoint(ptInt,TRUE);
				}
//				pEleOld->SetXYPoint(pOff1->GetPoint(),FALSE);
//				pEleOld->SetXYPoint(pOff1->GetPoint(FALSE),TRUE);
//				pEle->SetXYPoint(pOff2->GetPoint(FALSE),TRUE);
//				pEle->SetXYPoint(pOff2->GetPoint(),FALSE);
			}
			pEleOld = pEle;
			pOff1 = pOff2;
		}
		pEle = pEle->m_pNext;
	}
}



void CCl_Group::DisplayOffset(VIEW * pView,int mode)
{
	if((GetCutType() == DRILL_CUT) || (mode == 0))	return;
	CCl_Ele * pEle;

	CDraw * pOff1,* pOff2;
	CDPoint ptEnd,ptStart,ptInt;
	int size,intNo;
	double lngoff,lng;
	size = m_pArrIndiEle->GetSize();
	if(m_ngenOffset == 0)
	{
		m_ngenOffset = glGenLists(1);
		m_bDirtyOffset = true;
	}
	if(m_bDirtyOffset == true)
	{
		glNewList(m_ngenOffset, GL_COMPILE);
		COLORREF rgbcolor;
		ELEMENT ele;
		int no=0;
		int no_start = 0;
		if(GetCondition()->IsCorelessCut() == TRUE)
			no_start = 1;
		int no_col[10]={10,51,91,130,161,211,31,30,9,64};
		for(int cnt = no_start ; cnt < size; cnt++)
		{
	//		 rgbcolor = CadColor[60+cnt];
			 rgbcolor = CadColor[no_col[no]];
			pEle = GetAtApproach(cnt);
			lngoff = 0;//pEle->GetOffClearance(0);
			pOff1 = pEle->Offset(lngoff);
			pEle = pEle->m_pNext;
			while(pEle)
			{
				lngoff = pEle->GetOffClearance(0);
				pOff2 = pEle->Offset(lngoff);
				ptEnd = pOff1->GetPoint(FALSE);
				ptStart = pOff2->GetPoint();
				lng = ptEnd.Length(ptStart);
				if(lng > 0.001)
				{
					intNo = pOff1->Intersection(pOff2,ptEnd,ptInt,ele);
					if(intNo != 0)
					{
						if(ptEnd.Length(ele.Strp) < ptEnd.Length(ele.Endp))
							ptInt = ele.Strp;
						else
							ptInt = ele.Endp;
					}
					ptInt.glPlotEntity(g_hdcDrawView,g_gl_hRC,pView,RGB(255,0,0));
					if(intNo == 0)
					{
						CArc arc(0,0,pEle->GetPoint(),lngoff,pOff1->GetPoint(FALSE),pOff2->GetPoint());
						if(arc.GetBetweenAng() >= (PI-0.001))
							arc.ReverseDir();
						arc.DisplaySub(pView,rgbcolor,LINETYPE_CONTINUOS);
					}
					else
					{
						pOff1->SetPoint(ptInt,FALSE);
						pOff2->SetPoint(ptInt,TRUE);
					}
				}
				pOff1->DisplaySub(pView,rgbcolor,LINETYPE_CONTINUOS);
				delete pOff1;
				pOff1 = pOff2;
				pEle = pEle->m_pNext;
			} //while(pClDraw)
			delete pOff1;
			no++;
			if(no >= 10)
				no = 0;
		} // for
		glEndList();
		m_bDirtyOffset = false;
	}
	glCallList(m_ngenOffset);
}
void CCl_Group::SetUVElement(bool bInt)
{
	if(GetCutType() == DRILL_CUT) return;
	CCl_Ele * pEle;
	int cnt,size;
	size = m_pArrIndiEle->GetSize();
	double htPd,htPlane,htEnd,wduv,wdxy,ang;
	htPd = GetHtProduct();
	htPlane = GetTaperHt();
	htEnd = GetTaperEndHt();
	for(cnt = 0 ; cnt < size; cnt++)
	{
		pEle = GetAtIndi(cnt,0);
		while(pEle)
		{
			ang = pEle->GetTaperAngle();
			if((g_isUseAnglrVal() == TRUE) && (ang != 0))
			{
				ang = g_GetOffsetValue((int)ang);
			}
			if((ang != 0) && (pEle->GetApproachType() == FALSE))
			{
//				wduv = (htPd-htPlane) * tan(ang*PI_RAD);
//				wdxy = (htEnd-htPlane) * tan(ang*PI_RAD);
				wduv = (htEnd-htPlane) * tan(ang*PI_RAD);
				wdxy = 0;
				if(pEle->m_pEleUV)
					delete pEle->m_pEleUV;
				pEle->m_pEleUV = pEle->OffsetTaper(wduv);

				if(pEle->m_pEleXY)
					delete pEle->m_pEleXY;
				pEle->m_pEleXY = pEle->OffsetTaper(wdxy);
			}
			else
			{
				if(pEle->m_pEleUV)
					delete pEle->m_pEleUV;
				pEle->m_pEleUV = pEle->GetElement()->CreateEle();
				if(pEle->m_pEleXY)
					delete pEle->m_pEleXY;
				pEle->m_pEleXY = pEle->GetElement()->CreateEle();
			}
			pEle->GetElementUV()->Set_Z_Position(htEnd);
			pEle->GetElementXY()->Set_Z_Position(htPlane);
			pEle->GetElement()->Set_Z_Position(htPlane);
			pEle = pEle->m_pNext;
		} //while(pClDraw)
	} // for
}

void CCl_Group::SetUVElement_4Axis(double ht)
{
	CCl_Ele * pEle;
	int cnt,size;
	size = m_pArrIndiEle->GetSize();
	double htPd,htPlane;
	htPd = ht;
	htPlane =GetTaperHt();
	for(cnt = 0 ; cnt < size; cnt++)
	{
		pEle = GetAtIndi(cnt,0);
		while(pEle)
		{
			if(pEle->m_pEleXY)
				delete pEle->m_pEleXY;
			pEle->m_pEleXY = pEle->GetElement()->CreateEle();

			if(pEle->m_pEleUV)
				delete pEle->m_pEleUV;
			pEle->m_pEleUV = pEle->GetElement4()->CreateEle();

			pEle = pEle->m_pNext;
		} //while(pClDraw)
	} // for
}


void CCl_Group::PlotEntity(VIEW * pView, HDC hdc,int color, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CCl_Ele * pEle;
	COLORREF rgbcolor;
/*
pEle = m_pHead;
	while(pEle)
	{
		if(pEle->GetElement()->isInViewableArea(pView))
			pEle->PlotEntity(pView,hdc,pEle->GetColorRGB());
//		pEle->GetElement()->PlotEntity(pView,hdc,pEle->GetColorRGB(),x,y,xScale,yScale,Rotation);
		pEle = pEle->m_pNext;
	}
*/
/*	pEle = m_pClCoreless;
	while(pEle)
	{
		if(pEle->GetElement()->isInViewableArea(pView))
		{
			rgbcolor = pEle->GetColor(color);
//			pEle->PlotEntity(pView,hdc,rgbcolor);
		}
		pEle = pEle->m_pNext;
	}
*/
	pEle = GetAt(0);
	DrawDiaCompasation(pEle,pView,hdc);
	int cnt,size;
	size = m_pArrIndiEle->GetSize();
	for(cnt = 0 ; cnt < size; cnt++)
	{
		if(m_pWireSetInfo->IsSkipCut(cnt) == TRUE) continue;
		pEle = GetAtIndi(cnt,0);
		while(pEle)
		{
			if(pEle->GetElement()->isInViewableArea(pView))
			{
				if(IsSelected())
					rgbcolor = pEle->GetColor(COLOR_SEL_CL);
				else
				{
					if(pEle->IsSelected())
						rgbcolor = pEle->GetColor(COLOR_SEL_CL_INDI);
					else
						rgbcolor = pEle->GetColor(color);
				}

				pEle->PlotEntity(pView,hdc,rgbcolor);
			}
			pEle = pEle->m_pNext;
		} //while(pClDraw)
	} // for

//	GetEntityData()->PlotEntity(pView,hdc,color,x,y,xScale,yScale,Rotation);
}

void CCl_Group::AddRapid(int no,CCl_Ele * pEle)
{
	int size = GetSizeRapidPoint();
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


int CCl_Group::FindRapidPoint(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint ptLink,CCl_Ele ** pArrEle)
{
	int i,size;
	double lng;
	size = GetSizeRapidPoint();
	CDPoint pt,ptOld,ptPick;
	CLine line;
	ptOld = GetLastIndi(GetCutSize()-1)->GetXYPoint();
	for(i =0; i < size; i++)
	{
		CCl_Ele * pEle;
		pEle = (CCl_Ele*)m_pArrRapidPoint->GetAt(i);
		lng = pEle->GetElement()->FindItem(SnapM,pView,FIND_RADIUS,point,ptPick,MAX_TOL,NULL);
		if(lng == 1)
		{
			pArrEle[0] = pEle;
			return i;
		}
		ptOld = pEle->GetXYPoint();
	}

	if(m_pNext)
		pt = m_pNext->GetStartPoint_Indi(0);
	else
		pt = ptLink;

	line.SetPoint(ptOld);
	line.SetPoint(pt,FALSE);
	lng = line.FindItem(SnapM,pView,FIND_RADIUS,point,ptPick,MAX_TOL,NULL);
	if(lng == 1)
		return i;

	return -1;
}

CCl_Ele * CCl_Group::FindCLElement(int snap,VIEW * pView,int gap,CDPoint pt,CDPoint & ptPick,int nMaxGap)
{
	CCl_Ele * pEle,* pSel;
	CDPoint ptOld;
////  시작점에서 
/*
	if(m_ClAppNor.Find(pt,GetStartPoint(),npre))
		return TRUE;

	else if(m_ClEnd.Find(pt,m_ClRctNor.m_ptXY,npre))
		return TRUE;
*/

////
	double mintol = 1e5;
	double tol;
	pEle = m_pHead->m_pNext;
	unsigned int i = 1;
	while(pEle)
	{
		tol = pEle->FindItem(snap,pView,gap,pt,ptOld,nMaxGap,NULL);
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
BOOL CCl_Group::IsIn_XAxis(CDPoint v,CDPoint & ptNear,int & vec_x,int & vec_y)
{
	BOOL rt1 = FALSE;
	CDPoint ptInt;
	CLine right(CDPoint(1e10,v.y),v);
	CLine left(CDPoint(-1e10,v.y),v);

	int nol,nor,nou,nob,xr,xl;
	nou = nob = nol = nor = 0;
	double near_x,near_y;
	near_x = near_y = DBL_MAX;
	double lng;
	CCl_Ele * pEle = m_pHead;
	if(GetCutType() == CIRCLE_CUT)
	{
		CDPoint ptCen = pEle->GetElement()->GetCenterPoint();
		lng = v.Length(ptCen);
		if(lng < pEle->GetElement()->GetRadius())
			return TRUE;
		else
			return FALSE;
	}

	while(pEle)
	{
		if(left.IntersectionBOth(pEle->GetElement(),v,ptInt) == TRUE)
		{
			lng = v.Length(ptInt);
			if(lng < near_x)
			{
				near_x = lng;
				vec_x = -1;
				ptNear.x = ptInt.x;
			}
			nol++;
		}

		if(right.IntersectionBOth(pEle->GetElement(),v,ptInt) == TRUE)
		{
			lng = v.Length(ptInt);
			if(lng < near_x)
			{
				near_x = lng;
				vec_x = 1;
				ptNear.x = ptInt.x;
			}
			nor++;
		}
		pEle = pEle->m_pNext;
	}
	xl = nol % 2;
	xr = nor % 2;
	return xr || xl;
}


BOOL CCl_Group::IsRectInStartPoint(CCl_Group * pGrpTar)
{
	BOOL rt = FALSE;
	int xx,yy;
	CDPoint pts,ptNear;
	pts = pGrpTar->GetAtIndi(0,0)->GetPoint();
	rt = IsIn_XAxis(pts,ptNear,xx,yy);
	return rt;
}

BOOL CCl_Group::IsRectIn(CCl_Group * pGrpTar,CDPoint * ptMove,CDPoint * ptBase,double ang)
{
	CDPoint ptlb,ptrt;
	BOOL rt = FALSE;
	int in,in2;
	ptlb.x = pGrpTar->GetRect()->left;
	ptlb.y = pGrpTar->GetRect()->bottom;
	ptrt.x = pGrpTar->GetRect()->right;
	ptrt.y = pGrpTar->GetRect()->top;

	ptlb = ptlb.Rotate(*ptBase,ang);
	ptrt = ptrt.Rotate(*ptBase,ang);

	ptlb = ptlb.Move(ptMove->x,ptMove->y);
	ptrt = ptrt.Move(ptMove->x,ptMove->y);

/*
	ptlb.x = __min(ptlb.x,GetRect()->left);
	ptlb.y = __min(ptlb.y,GetRect()->bottom);
	ptrt.x = __max(ptrt.x,GetRect()->right);
	ptrt.y = __max(ptrt.y,GetRect()->top);
*/
	ELEMENT ele;
//	g_DetectLine2In(GetRect()->left,GetRect()->bottom,GetRect()->right
//	in = g_DetectRectIn(ptlb.x,ptlb.y,ptrt.x,ptrt.y,GetRect()->left,GetRect()->bottom);
//	in2 = g_DetectRectIn(ptlb.x,ptlb.y,ptrt.x,ptrt.y,GetRect()->right,GetRect()->top);
//	if((in == 1) || (in2 == 1))
//		return TRUE;
	CCl_Ele * pEle = GetAtIndi(0,0);
	CCl_Ele * pTar = pGrpTar->GetAtIndi(0,0);
	CDPoint pt1,pt2;
	while(pEle)
	{
		while(pTar)
		{
			switch(pTar->GetElement()->GetShapeType())
			{
				case ENT_LINE:
				{
					pt1 = pTar->GetElement()->GetPoint();
					pt2 = pTar->GetElement()->GetPoint(FALSE);

					pt1 = pt1.Rotate(*ptBase,ang);
					pt1 = pt1.Move(ptMove->x,ptMove->y);

					pt2 = pt2.Rotate(*ptBase,ang);
					pt2 = pt2.Move(ptMove->x,ptMove->y);

					in = g_DetectRectIn(GetRect()->left,GetRect()->bottom,GetRect()->right,GetRect()->top,pt1.x,pt1.y);
					in2 = g_DetectRectIn(GetRect()->left,GetRect()->bottom,GetRect()->right,GetRect()->top,pt2.x,pt2.y);
					if((in == 1) || (in2 == 1))
					{
						return TRUE;
					}
				}break;
				case ENT_POINT:
				case ENT_ARC:
				{
				}break;
			}
			pTar = pTar->m_pNext;
		}
		pEle = pEle->m_pNext;
	}
	return rt;
}
void CCl_Group::GetRectTranslate(CDPoint & lb,CDPoint &rt)
{
	CDPoint ptlb,ptlt,ptrb,ptrt;
	ptlb.x = ptlt.x = m_Rect.left;
	ptrb.x = ptrt.x = m_Rect.right;
	ptlb.y = ptrb.y = m_Rect.bottom;
	ptlt.y = ptrt.y = m_Rect.top;
	ConvertMatrix(ptlb,ptlb.x,ptlb.y,ptlb.z);
	ConvertMatrix(ptrb,ptrb.x,ptrb.y,ptrb.z);
	ConvertMatrix(ptrt,ptrt.x,ptrt.y,ptrt.z);
	ConvertMatrix(ptlt,ptlt.x,ptlt.y,ptlt.z);
	lb.x = __min(ptlb.x, ptrb.x);
	lb.x = __min(lb.x, ptrt.x);
	lb.x = __min(lb.x, ptlt.x);
	lb.y = __min(ptlb.y, ptrb.y);
	lb.y = __min(lb.y, ptrt.y);
	lb.y = __min(lb.y, ptlt.y);

	rt.x = __max(ptlb.x, ptrb.x);
	rt.x = __max(rt.x, ptrt.x);
	rt.x = __max(rt.x, ptlt.x);
	rt.y = __max(ptlb.y, ptrb.y);
	rt.y = __max(rt.y, ptrt.y);
	rt.y = __max(rt.y, ptlt.y);
}

BOOL CCl_Group::InsertAfter(CCl_Ele * pBase,CCl_Ele * pAdd)
{
	BOOL rt = FALSE;
	CCl_Ele * pEle,* pNext;
	pEle = GetHead();
	while(pEle)
	{
		if(pEle == pBase)
		{
			rt = TRUE;
			if(pBase->m_pNext == NULL)
			{
				pBase->m_pNext = pAdd;
				pAdd->m_pReverse = pBase;
				m_pTail = pAdd;
			}
			else
			{
				pNext = pBase->m_pNext;
				pNext->SetMoveCode(MOVE_LINE);
				pNext->SetXYPoint(pAdd->GetXYPoint(),FALSE);
				pBase->m_pNext = pAdd;
				pAdd->m_pReverse = pBase;
				pAdd->m_pNext = pNext;
			}
			break;
		}
		pEle = pEle->m_pNext;
	}
	return rt;
}

void CCl_Group::AddTail(CCl_Ele * pEle,double x,double y)
{
	if(m_pHead == NULL) return;
	CCl_Ele * pNew;
	pNew = new CCl_Ele();
	pEle->Duplicate(pNew);
	pNew->Move(x,y);
	m_pTail = m_pTail->Add(pNew);
}

void CCl_Group::Add(CCl_Ele * pEle)
{
	pEle->m_pNext = NULL;
	if(!m_pHead)
	{
		m_pHead = pEle;
		m_pHead->m_pReverse = NULL;
	}
	else
	{
		m_pTail->m_pNext = pEle;
	  pEle->m_pReverse = m_pTail;
	}
	m_pTail = pEle;
}


void CCl_Group::AddPolyLine(CPolyLine * pPoly)
{
	CDraw * pDraw;
	CCl_Ele * pEle;
	int size = pPoly->GetSize();
	for(int i=0; i < size; i++)
	{
		pDraw = pPoly->GetAt(0);
		pPoly->Extract(pDraw);
		pEle = new CCl_Ele();
		pEle->SetData(pDraw);
		pEle->SetMoveType();
		pEle->SetColor(GetColor());
		Add(pEle);
	}
}

void CCl_Group::AddCPtrArray(CPtrArray * pArr)
{
	CDraw * pDraw,* pNew;
	CCl_Ele * pEle;
	int size = pArr->GetCount();
	for(int i=0; i < size; i++)
	{
		pDraw = (CDraw*)pArr->GetAt(i);
		pDraw->ClearSelect(TRUE);
		pNew  = pDraw->CreateEle();
		pEle = new CCl_Ele();
		pEle->SetData(pNew);
		pEle->SetMoveType();
		pEle->SetColor(GetColor());
		pEle->SetColorOrigin(pDraw->GetColorNo());
		Add(pEle);
	}
}


void CCl_Group::AddData(CDrawLinkGroup * pGroup,BOOL bSetColor)
{
	CDraw * pDraw;
	pDraw = pGroup->GetHead();
	m_pHead = new CCl_Ele (GetHomeStartPoint());
	while(pDraw)
	{
		pDraw = pDraw->m_pNext;
	}
/*	if(bSetColor)
	{
		CCl_Ele * pEle;
		pEle = m_pData->GetHead();
		while(pEle)
		{
			pEle->SetColor(GetColor());
			pEle = pEle->m_pNext;
		}
	}
*/
}

BOOL CCl_Group::RemoveAtRapid(unsigned int cnt,CDPoint ptPick)
{
	BOOL rt = TRUE;
	int n = m_pArrRapidPoint->GetSize();
	if(n == 0)
		return FALSE;

	CCl_Ele * pEle,*pPre;
	if(cnt == 0)
	{
		pEle = (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt);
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
		pPre = (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt-1);
		delete pPre;
		m_pArrRapidPoint->RemoveAt(cnt-1);
	}
	else
	{
/*
		pPre = (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt-1);
		pEle = (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt);
		if(pPre->GetXYPoint().Length(ptPick) < pEle->GetXYPoint().Length(ptPick))
		{
			delete pPre;
			m_pArrRapidPoint->RemoveAt(cnt-1);
		}
		else
		{
		}
*/
		pPre = (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt-1);
		pEle = (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt);
		if((n - cnt) > 1)
		{
			CCl_Ele * pNext;
			pNext = (CCl_Ele*)m_pArrRapidPoint->GetAt(cnt+1);
			pNext->SetXYPoint(pPre->GetXYPoint(),FALSE);
		}
		delete pEle;
		m_pArrRapidPoint->RemoveAt(cnt);
	}
	return rt;
}



void CCl_Group::SetSelected(bool bok)
{
	m_bIsSelected = bok;
/*
	CDraw * pDraw;
	pDraw = GetEntityData()->GetHead();
	while(pDraw)
	{
		pDraw->SetSelected(bok);
		pDraw = pDraw->m_pNext;
	}
*/
}

void CCl_Group::ClearAll_EleSel_Base()
{
	CCl_Ele * pEle = GetAt(0);
	while(pEle)
	{
		pEle->SetSelect(false);
		pEle = pEle->m_pNext;
	}
}

void CCl_Group::ClearAll_EleSel()
{
	int cnt = GetCondition()->GetCutNoGrid();
	for(int i =0; i < cnt; i++)
	{
		CCl_Ele * pEle = GetAtIndi(i,0);
		while(pEle)
		{
			pEle->SetSelect(false);
			pEle = pEle->m_pNext;
		}
	}
}
void CCl_Group::ClearSelect()
{
	SetSelected(FALSE);
}

bool CCl_Group::Make4Axis(CCl_Group * pUV,double tol,BOOL bSamePosi)
{
	bool rt = false;
	if(GetCutSize() == pUV->GetCutSize())
	{
		int cnt;
		SetTolerance(tol);
		double htang,htpdt;
		htang = GetCondition()->GetTaperHt();
		htpdt = GetCondition()->GetTaperEndHt();
		CCl_Ele * pBase,* pAxis;
		cnt = GetCutSize();
		for(int i = 0; i < cnt; i++)
		{
			int ii,jj;
			ii = GetSizeIndi(i);
			jj = pUV->GetSizeIndi(i);
			if(ii != jj)
			{
				return false;
			}
		}
		SetAxis(AXIS_4);
		pBase = GetAt(0);
		pAxis = pUV->GetAt(0);
		while(pBase)
		{
			pBase->Set_Z_Position(htang);
			pAxis->Set_Z_Position(htpdt);
			pBase->Add4Axis(pAxis,tol);
			pBase = pBase->GetNext();
			pAxis = pAxis->GetNext();
		}

		for(int i = 0; i < cnt; i++)
		{
			pBase = GetAtIndi(i,0);
			pAxis = pUV->GetAtIndi(i,0);
			while(pBase)
			{
				pBase->Set_Z_Position(htang);
				pAxis->Set_Z_Position(htpdt);
				pBase->Add4Axis(pAxis,tol);
				pBase = pBase->GetNext();
				pAxis = pAxis->GetNext();
			}
		}
		if(bSamePosi == TRUE)
		{
			CDPoint ptHome,ptMove;
			CCl_Ele * pApp,* pRct,* pHead;
			ptHome = GetHomeStartPoint();
			CDPoint ptx,ptu;
			for(int i = 0; i < cnt; i++)
			{
				pApp = Find_App_Retract_Ele(i,TYPE_APPROACH);
				ASSERT(pApp);
				ptx = pApp->GetXYPoint(FALSE);
				ptu = pApp->GetXYPoint4(FALSE);
				if(ptx.Length(ptu) > ZERO)
				{
					double lx,lu;
					lx = ptx.Length(ptHome);
					lu = ptu.Length(ptHome);
					if(lx < lu)
					{
						ptMove = ptx - ptu;
						ptx.z = ptu.z;
						pApp->RepleaceOne(ptx,TRUE,AXIS_4);
						pHead = GetAtIndi(i,0);
						while(pHead != pApp)
						{
							pHead->MoveUV(ptMove.x,ptMove.y);
							pHead = pHead->GetNext();
						}
					}
					else
					{
						ptMove = ptu - ptx;
						ptu.z = ptx.z;
						pApp->RepleaceOne(ptu,TRUE,AXIS_2);
//						pApp->MoveXY(ptMove.x,ptMove.y);
						pHead = GetAtIndi(i,0);
						while(pHead != pApp)
						{
							pHead->MoveXY(ptMove.x,ptMove.y);

							pHead = pHead->GetNext();
						}
					}
				}
				pRct = Find_App_Retract_Ele(i,TYPE_RETRACT);
				ptx = pRct->GetXYPoint();
				ptu = pRct->GetXYPoint4();
				if(ptx.Length(ptu) > ZERO)
				{
					double lx,lu;
					lx = ptx.Length(ptHome);
					lu = ptu.Length(ptHome);
					if(lx < lu)
					{
						ptMove = ptx - ptu;
						ptx.z = ptu.z;
						pRct->RepleaceOne(ptx,FALSE,AXIS_4);
						pRct = pRct->GetNext();
						while(pRct)
						{
							pRct->MoveUV(ptMove.x,ptMove.y);
							pRct = pRct->GetNext();
						}
					}
					else
					{
						ptMove = ptu - ptx;
						ptu.z = ptx.z;
						pRct->RepleaceOne(ptu,FALSE,AXIS_2);
						pRct = pRct->GetNext();
						while(pRct)
						{
							pRct->MoveXY(ptMove.x,ptMove.y);
							pRct = pRct->GetNext();
						}
					}
				}
			} //for
		} // bsame
	}
	return true;
}

CCl_Ele * CCl_Group::GetHead()
{
	return m_pHead;
}

void CCl_Group::Serialize(CArchive& ar)
{
	int i,j,k;
	if (ar.IsStoring())
	{	// storing code
		ar.Write(&m_Rect,sizeof(REALRECT));
		int size;
		int cnt = m_pWireSetInfo->GetCutNoGrid();
		size = _msize(m_pWireSetInfo->GetHeaderData());
		ar.Write(m_pWireSetInfo->GetHeaderData(),size);

		ar << cnt;
		size = _msize(m_pWireSetInfo->m_pGridDouble[0][0]);
		for (i = 0; i < cnt; i++)
			for (j = 0; j < MAX_ROW_GRID_2; j++)
			{
				ar.Write(m_pWireSetInfo->m_pGridDouble[i][j],size);
			}


		size = sizeof(TCHAR)*SIZE_DOUBLE_CHAR;
		for(i = 0; i < cnt; i++)
			for (j = 0; j < MAX_ROW_GRID_2; j++)
				for (k = 0; k < MAX_MACHINE_NO; k++)
				{
					ar.Write(m_pWireSetInfo->m_pGrid_ch[i][j][k],size);
				}


		size = _msize(m_pWireSetInfo->m_dMiscArray);
		ar.Write(m_pWireSetInfo->m_dMiscArray,size);

    ar << m_pWireSetInfo->GetComment();
    ar << m_pWireSetInfo->GetMachineName();
    ar << m_pWireSetInfo->GetFileName();
		ar << m_pWireSetInfo->m_sLng2nd;
		ar << m_pWireSetInfo->m_sLng3rd;
//////////////////////////////////////////
//		ar.Write(m_ArrSqc,sizeof(m_ArrSqc));
		cnt = m_ArrSqc.GetSize();
		ar << cnt;
		for(i=0; i < cnt; i++)
			ar << m_ArrSqc[i];
		ar << m_Axis;
		ar << m_iType;
		ar << m_ptOrigin.x << m_ptOrigin.y << m_ptOrigin.z;
		ar << m_ptStart.x << m_ptStart.y << m_ptStart.z;
		ar << m_ptSecond.x << m_ptSecond.y << m_ptSecond.z;
		ar << m_ptEnd.x << m_ptEnd.y << m_ptEnd.z;

		ar << m_dTol;
		ar << m_dDistUpper;
		ar << m_dDistWork;
		ar << m_dDistLower;
		ar << m_dWireDia;
		ar << m_dClerance;
		ar << m_dProductThick;
		ar << m_dMatrial;
		ar << m_number;
///////////////////////////
////////rapid point
		size = m_pArrRapidPoint->GetSize();
		ar << size;
		for(int i=0; i<size; i++)
		{
			ar << (CCl_Ele *)m_pArrRapidPoint->GetAt(i);
		}


////////entities
		size = GetSize();
		ar << size;   // 가공경로 원본 요소 수
		CCl_Ele * pEle = m_pHead;
		while (pEle)
		{
			ar << pEle;
			pEle = pEle->m_pNext;
		}
		k = m_pArrIndiEle->GetSize();
		ar << k;
		for(int i = 0; i < k; i++)
		{
			int j;
			j = GetSizeIndi(i);
			ar << j;
			pEle = GetAtIndi(i,0);
			while (pEle)
			{
				ar << pEle;
				pEle = pEle->m_pNext;
			}
		}
	}
	else
	{	// loading code
		int cnt;
		int size;
		ar.Read(&m_Rect,sizeof(REALRECT));
		m_pWireSetInfo->SetHeaderData(new double [SETTING_PAGE_DATA_MAX_ARRAY]);
		size = _msize(m_pWireSetInfo->GetHeaderData());
		ar.Read(m_pWireSetInfo->GetHeaderData(),size);

		ar >> cnt ;
		m_pWireSetInfo->m_pGridDouble = new double **[cnt];
		for (i = 0; i < cnt; i++)
		{
			m_pWireSetInfo->m_pGridDouble[i] = new double *[MAX_ROW_GRID_2]; 
	    for (j = 0; j < MAX_ROW_GRID_2; j++)
			{
					m_pWireSetInfo->m_pGridDouble[i][j] = new double [MAX_MACHINE_NO]; 
					size = _msize(m_pWireSetInfo->m_pGridDouble[i][j]);
					ar.Read(m_pWireSetInfo->m_pGridDouble[i][j],size);
			}
		}

	size = sizeof(TCHAR)*SIZE_DOUBLE_CHAR;
	m_pWireSetInfo->m_pGrid_ch = new TCHAR ***[cnt]; 
	for (i = 0; i < cnt; i++)
	{
		m_pWireSetInfo->m_pGrid_ch[i] = new TCHAR **[MAX_ROW_GRID_2]; 
		for (j = 0; j < MAX_ROW_GRID_2; j++)
		{
			m_pWireSetInfo->m_pGrid_ch[i][j] = new TCHAR *[MAX_MACHINE_NO]; 
			for (k = 0; k < MAX_MACHINE_NO; k++)
			{
				m_pWireSetInfo->m_pGrid_ch[i][j][k] = new TCHAR [SIZE_DOUBLE_CHAR]; 
				ar.Read(m_pWireSetInfo->m_pGrid_ch[i][j][k],size);
			}
		}
	}

//		for(i = 0 ; i < MAX_DOUBLE_ARR ; i++)
//			ar >> m_pWireSetInfo->m_dMiscArray[i];
		m_pWireSetInfo->m_dMiscArray = new double [MAX_DOUBLE_ARR];
		size = _msize(m_pWireSetInfo->m_dMiscArray);
		ar.Read(m_pWireSetInfo->m_dMiscArray,size);

    ar >> m_pWireSetInfo->m_strComment;
    ar >> m_pWireSetInfo->m_sNameMhc;
		ar >> m_pWireSetInfo->m_sFileName;
		ar >> m_pWireSetInfo->m_sLng2nd;
		ar >> m_pWireSetInfo->m_sLng3rd;
///////////////////
		if(g_EMT_VERSION == 600)
		{
			int arr[20];
			ar.Read(arr,sizeof(arr));
			unsigned __int16 no_brg;
			int brk = 0x100;
			int tmp;
			int noarr = 0;
			while(arr[noarr] >= 0)
			{
				tmp = arr[noarr];
				if((tmp & brk) > 0)
				{
					tmp &= 0xff;
					tmp |= BIT_BREAK;
				}

				no_brg = (unsigned __int16)tmp;

				m_ArrSqc.Add(no_brg);
				noarr++;
			}
		}
		else if(g_EMT_VERSION == 601)
		{
			unsigned __int8 arr;
			unsigned __int16 no_brg;

			int cnt;
			ar >> cnt;
			for(i=0; i < cnt; i++)
			{
				ar >> arr;
				no_brg = (unsigned __int16)arr;
				m_ArrSqc.Add(no_brg);
			}
		}
		else
		{
			ar >>  cnt;
			unsigned __int16 no_brg;
			for(i=0; i < cnt; i++)
			{
				ar >> no_brg;
				m_ArrSqc.Add(no_brg);
			}
		}
		ar >> m_Axis;
		ar >> m_iType;
		ar >> m_ptOrigin.x >> m_ptOrigin.y >> m_ptOrigin.z;
		ar >> m_ptStart.x >> m_ptStart.y >> m_ptStart.z;
		ar >> m_ptSecond.x >> m_ptSecond.y >> m_ptSecond.z;
		ar >> m_ptEnd.x >> m_ptEnd.y >> m_ptEnd.z;

		ar >> m_dTol;
		ar >> m_dDistUpper;
		ar >> m_dDistWork;
		ar >> m_dDistLower;
		ar >> m_dWireDia;
		ar >> m_dClerance;
		ar >> m_dProductThick;
		ar >> m_dMatrial;
		ar >> m_number;
/////////////////////////////////////////////
////////rapid point
		ar >> size;
		CCl_Ele * tempEle;
		for(int i=0; i< size; i++)
		{
			ar >> tempEle;
			m_pArrRapidPoint->Add(tempEle);
		}

////////entities
		ar >> size;
		CCl_Ele * pEle,* p1st;
		for(int i = 0; i < size; i++)
		{
			ar >> pEle;
			Add(pEle);
		}
		ar >> k;
		for(int i = 0; i < k; i++)
		{
			int j;
			ar >> j;
			ar >> p1st;//Ele = GetAtIndi(i,0);
			m_pArrIndiEle->Add(p1st);
			for(int cnt=1; cnt < j; cnt++)
			{
				ar >> pEle;
				p1st->Add(pEle);
			}
		}
//		m_pData->Serialize(ar);
		if(GetAxis()	== AXIS_2)
		{
			SetUVElement();
			JoinUVElement();
			if(m_pWireSetInfo->GetGridTaperDir(0) == RIGHT_TAPER_CYLINDER)
			{
				Make_Taper_CylinderType();
			}
		}
		else
			SetUVElement_4Axis(50);
		SetRect();
	}
}

BOOL CCl_Group::SetRepleaceRapidData(CCl_Ele * pData)
{
	BOOL rt = TRUE;
	int size = m_pArrRapidPoint->GetSize();
	CCl_Ele * pTemp,* pAdd;
	CDPoint ptOld,ptLast;
	int nocnt = GetCondition()->GetCutNoGrid();
	double lng2nd = fabs(pData->GetProperty()->TaperAngle)-0.001;
	if(size == 0)
	{
		if((nocnt & 1) == FALSE)
		{
			ptOld = GetAtIndi(nocnt-1,0)->GetXYPoint(FALSE);
			ptLast = GetAtIndi(nocnt-1,-1)->GetXYPoint();
			pAdd = new CCl_Ele(ptLast,ptOld);
			pAdd->SetMoveCode(MOVE_LINE);
			pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
			pAdd->SetDirTaper(CODE_DIR_TAPER_OFF);
			pAdd->SetPause(STR_WIRE_BREAK);
			pAdd->SetPauseFront(true);
			m_pArrRapidPoint->Add(pAdd);
		}
		else
			ptOld = GetAtIndi(nocnt-1,-1)->GetXYPoint();


		if(m_pNext)
		{
			ptLast = m_pNext->GetAtIndi(0,0)->GetXYPoint(FALSE);
			pAdd = new CCl_Ele(ptOld,ptLast);
			pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
			pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
			pAdd->SetDirTaper(CODE_DIR_TAPER_OFF);
			memcpy(pAdd->GetProperty()->strMisc,pData->GetProperty()->strMisc,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
			memcpy(pAdd->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
			memcpy(pAdd->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
			if((nocnt & 1) == FALSE)
			{
				pAdd->SetPause(STR_WIRE_THREAD);
				pAdd->SetPauseFront(true);
			}
			m_pArrRapidPoint->Add(pAdd);
			if(lng2nd > 0)
			{
				CCl_Ele * pApp;
				pApp = new CCl_Ele(pAdd);
				ptOld = pApp->GetPoint(pApp->GetPoint(),fabs(pData->GetProperty()->TaperAngle));
				pApp->SetXYPoint(ptOld,FALSE);
				pAdd->Insert(pApp);
				pAdd->m_pNext = NULL;
				memcpy(pApp->GetProperty()->strMisc,pData->GetProperty()->strCommand,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
				memcpy(pAdd->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
				memcpy(pAdd->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
				pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
				pAdd->SetDirTaper(CODE_DIR_TAPER_OFF);
				m_pArrRapidPoint->Add(pApp);
			}
		}
	}
	else
	{
		int nStart = 0;
		if((nocnt & 1) == TRUE)
		{ // 홀수 가공
			pTemp = (CCl_Ele *)m_pArrRapidPoint->GetAt(0);
			pTemp->SetMoveType(MOVE_LINE);
			memcpy(pTemp->GetProperty()->strMisc,pData->GetProperty()->strMisc,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
			memcpy(pTemp->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
			memcpy(pTemp->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
			pTemp->SetDiaCompensation(CODE_DIR_COM_CANCEL);
			pTemp->SetDirTaper(CODE_DIR_TAPER_OFF);
		}
		else
		{// 짝수 가공
			CDPoint ptTemp;
			pTemp = (CCl_Ele *)m_pArrRapidPoint->GetAt(0);
			ptTemp = pTemp->GetXYPoint();
			ptOld = GetAtIndi(nocnt-1,0)->GetXYPoint(FALSE);
			ptLast = GetAtIndi(nocnt-1,-1)->GetXYPoint();
			if(ptTemp.Length(ptOld) > 0.01)
			{
				pTemp->SetXYPoint(ptOld,FALSE);
				pTemp->SetMoveType(MOVE_LINE);
				memcpy(pTemp->GetProperty()->strMisc,pData->GetProperty()->strMisc,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
				memcpy(pTemp->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
				memcpy(pTemp->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
				pTemp->SetDiaCompensation(CODE_DIR_COM_CANCEL);
				pTemp->SetDirTaper(CODE_DIR_TAPER_OFF);
				pTemp->SetPause(STR_WIRE_THREAD);
				pTemp->SetPauseFront(true);

				pAdd = new CCl_Ele(ptLast,ptOld);
				pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
				pAdd->SetMoveCode(MOVE_LINE);
				pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
				pAdd->SetDirTaper(CODE_DIR_TAPER_OFF);
				pAdd->SetPause(STR_WIRE_BREAK);
				pAdd->SetPauseFront(true);
				m_pArrRapidPoint->InsertAt(0,pAdd);
			}
			else
			{
				memcpy(pTemp->GetProperty()->strMisc,pData->GetProperty()->strMisc,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
				memcpy(pTemp->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
				memcpy(pTemp->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
				pTemp->SetDiaCompensation(CODE_DIR_COM_CANCEL);
				pTemp->SetDirTaper(CODE_DIR_TAPER_OFF);
			}
			nStart = 1;
		}
		size = m_pArrRapidPoint->GetSize();
		for(int ii = 1; ii < size-1; ii++)
		{
			pTemp = (CCl_Ele *)m_pArrRapidPoint->GetAt(ii);
			pTemp->SetMoveCode(MOVE_LINE);
			pTemp->SetDiaCompensation(CODE_DIR_COM_CANCEL);
			pTemp->SetDirTaper(CODE_DIR_TAPER_OFF);
		}

		if(lng2nd > 0)
		{
			double lngold,lng = 0;
			lngold = 0;
			for(int ii = nStart; ii < size; ii++)
			{
				pTemp = (CCl_Ele *)m_pArrRapidPoint->GetAt(ii);
				lng += pTemp->GetLength();
				if((lng - lng2nd) >= 0.)
				{
					ptOld = pTemp->GetPoint(pTemp->GetPoint(),fabs(pData->GetProperty()->TaperAngle-lngold));
					if(ptOld.Length(pTemp->GetXYPoint()) > 0.1)
					{
						CCl_Ele * pApp;
						pApp = new CCl_Ele(pTemp);
						pTemp->SetXYPoint(ptOld,TRUE);
						pApp->SetXYPoint(ptOld,FALSE);
						memcpy(pApp->GetProperty()->strMisc,pData->GetProperty()->strCommand,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
						memcpy(pApp->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
						memcpy(pApp->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
						pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
						pAdd->SetDirTaper(CODE_DIR_TAPER_OFF);
						m_pArrRapidPoint->InsertAt(ii+1,pApp);
					}
					else
					{
						if(ii < (size-1))
						{
							pTemp = (CCl_Ele *)m_pArrRapidPoint->GetAt(ii+1);
							memcpy(pTemp->GetProperty()->strMisc,pData->GetProperty()->strCommand,sizeof(TCHAR)*SIZE_DOUBLE_CHAR*MAX_MACHINE_NO);
							memcpy(pTemp->GetProperty()->EDMCond,pData->GetProperty()->EDMCond,sizeof(double)*MAX_MACHINE_NO);
							memcpy(pTemp->GetProperty()->Feedrate,pData->GetProperty()->Feedrate,sizeof(double)*MAX_MACHINE_NO);
							pTemp->SetDiaCompensation(CODE_DIR_COM_CANCEL);
							pTemp->SetDirTaper(CODE_DIR_TAPER_OFF);
						}
					}
					break;
				}
				lngold = lng;
			}
		}

		if(m_pNext)
		{
			int size = m_pArrRapidPoint->GetSize();
			if(size > 1)
			{
				pTemp = (CCl_Ele *)m_pArrRapidPoint->GetAt(size-2);
				ptOld = pTemp->GetXYPoint();
				ptLast = m_pNext->GetAtIndi(0,0)->GetXYPoint(FALSE);
				if(ptOld.Length(ptLast) > 0.01)
				{
					pAdd = new CCl_Ele(ptOld,ptLast);
					pAdd->GetElement()->SetLineType(LINETYPE_CONTINUOS);
					pAdd->SetDiaCompensation(CODE_DIR_COM_CANCEL);
					pAdd->SetDirTaper(CODE_DIR_TAPER_OFF);
					m_pArrRapidPoint->Add(pAdd);
				}
			}
			else
				rt = FALSE;
		}
	}
	return rt;
}

CCl_Ele * CCl_Group::GetAtBridge(int noCut,int cnt)
{
	CCl_Ele * pEle = NULL;
	int no = -1;
	int nobrg = GetCondition()->GetPunchBridgeNo();
	int nobrgst = nobrg * (GetCutSize() - 1);
	int i = 0;

	if(m_pArrIndiEle->GetSize() == 0)
		return NULL;

	nobrgst += noCut;
	pEle = (CCl_Ele*)m_pArrIndiEle->GetAt(nobrgst);
	
	BOOL Flag = FALSE;
	while(pEle)
	{
		if(i == cnt)
		{
			Flag = TRUE;
			return pEle;
		}
		else if(cnt == -1)
		{  // tail
			if(pEle->m_pNext == NULL)
			{
				return pEle;
			}
		}
		i++;
		pEle = pEle->m_pNext;
	}
	return NULL;
}


int CCl_Group::FindBridge(VIEW * pView,CDPoint point)
{
	int no = -1;
	int nobrg = GetCondition()->GetPunchBridgeNo();
	int cnt = nobrg * (GetCutSize() - 1);
	CCl_Ele * pEle;
	CDPoint ptpick;
	CDraw * pDraw;
	double tol,mintol = 1e5;
	for(int i=0; i < nobrg; i++)
	{
		pEle = GetAtIndi(cnt+i,0);
		while(pEle)
		{
			pDraw = pEle->GetElement();
			tol = pDraw->FindItem(FIND_NEAR,pView,FIND_RADIUS,point,ptpick,MAX_TOL,NULL);
			if(tol > 0)
			{
				if(tol == 1)
				{
					return i;
				}
				else if((tol < mintol) && (tol < MAX_TOL))
				{
					no = i;
					mintol = tol;
				}
			}
			pEle = pEle->m_pNext;
		}  // while
	}
	return no;
}

CCl_Ele * CCl_Group::FindItemIndi(int no,int SnapM, int ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol)
{
	CDraw * pDraw;
	CCl_Ele * pEle,* pFind;
	double mintol;
	pEle = pFind = NULL;
//	pEle = m_pHead;
	mintol = 1e5;
	CDPoint ptpick = point;
	ptaround = point;
	int cnt = GetCutSizeReal();
	int noAdd = 0;
	pEle = GetAtIndi(no,0);
	while(pEle)
	{
		pDraw = pEle->GetElement();
		if(pDraw->isInViewableArea(pView))
		{
			tol = pDraw->FindItem(SnapM,pView,FIND_RADIUS,point,ptpick,MAX_TOL_CL,NULL);
			if(tol > 0)
			{
				if(tol == 1)
				{
					ptaround = ptpick;
					return pEle;
				}
				else if((tol < mintol) && (tol < MAX_TOL_CL))
				{
					pFind = pEle;
					ptaround = ptpick;
					mintol = tol;
				}
			}
		}
		pEle = pEle->m_pNext;
	}  // while
	tol = mintol;
	return pFind;
}

CCl_Ele * CCl_Group::FindItemIndiNear(int no,CDPoint point,CDPoint & ptaround,double & tol)
{
	CDraw * pDraw;
	CCl_Ele * pEle,* pFind;
	double mintol,lng;
	pEle = pFind = NULL;
//	pEle = m_pHead;
	mintol = 1e5;
	CDPoint ptpick = point;
	ptaround = point;
	int cnt = GetCutSizeReal();
	int noAdd = 0;
	pEle = GetAtIndi(no,0);
	while(pEle)
	{
		pDraw = pEle->GetElement();
		if(pDraw->GetPerpendicular(point,ptaround,lng))
		{
			if(lng < mintol)
			{
				mintol = lng;
				pFind = pEle;
			}
		}
		pEle = pEle->m_pNext;
	}  // while
	tol = mintol;
	return pFind;
}

BOOL CCl_Group::FindRect(CDPoint ptMin,CDPoint ptMax,UINT nFlags)
{
	BOOL rt = TRUE;
	CCl_Ele * pEle;
	pEle = GetAtIndi(0,0);
	ELEMENT ele;
	while(pEle)
	{
		if((nFlags & MK_CONTROL) > 0)
		{
			if(pEle->GetElement()->IsIntersectRect(ptMin,ptMax,ele))
				return TRUE;
			else
				rt = FALSE;
		}
		else
		{
			if(pEle->GetElement()->DetectRectIn(ptMin,ptMax) == FALSE)
				return FALSE;
		}
		pEle = pEle->m_pNext;
	}
	return rt;
}


CCl_Ele * CCl_Group::FindItem(int SnapM, int ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol,CCl_Ele ** pArrEle)
{
	CCl_Ele * pEle,* pFind;
	double mintol;
	pEle = pFind = NULL;
//	pEle = m_pHead;
	mintol = 1e5;
	CDPoint ptpick = point;
	ptaround = point;
	int cnt = GetCutSizeReal();
	int noAdd = 0;
	for(int i =0; i < cnt; i++)
	{
		if(m_pWireSetInfo->IsSkipCut(i) == TRUE) continue;
		pEle = FindItemIndi(i,SnapM,ItemM,pView,point,ptaround,tol);
		if(tol == 1)
		{
			pArrEle[i] = pEle;
			pFind = pEle;
			mintol = tol;
		}
	}
	tol = mintol;
	return pFind;
}

CCl_Ele * CCl_Group::FindItemThread(VIEW * pView,double gap,CDPoint point,CDPoint & ptaround,CDPoint * ptBase)
{
	CCl_Ele * pEle;
	double mintol;
	pEle = NULL;
//	pEle = m_pHead;
	mintol = 1e5;
	double tol_near;
	CDPoint ptpick = point;
	ptaround = point;
	pEle = GetHead();
	while(pEle)
	{
		tol_near = pEle->GetElement()->FindItem(FIND_NEAR,pView,gap,point,ptaround,gap+10.,ptBase);
		if(tol_near < gap)
			return pEle;
		pEle = pEle->GetNext();
	}
	return NULL;
}

int CCl_Group::FindPunchBridge(int SnapM, int ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol,CCl_Ele ** pArrEle)
{
	CCl_Ele * pEle,* pFind;
	double mintol;
	pEle = pFind = NULL;
//	pEle = m_pHead;
	mintol = 1e5;
	CDPoint ptpick = point;
	ptaround = point;
	int noBrg = GetCondition()->GetPunchBridgeNo();
	int	noCut = GetCutSize();
	int	cnt = GetCutSizeReal();
	int noAdd = 0;
	int noReal = ((noCut - 1) * noBrg);
	int noSel = 0;
	for(int i = noReal; i < cnt; i++)
	{
		if(m_pWireSetInfo->GetGridCutModeDir(i) == PATH_MODE_CUTOFF)
		{
			pEle = FindItemIndi(i,SnapM,ItemM,pView,point,ptaround,tol);
			if(tol == 1)
			{
				pArrEle[noAdd] = pEle;
				pFind = pEle;
				noSel = i;
				mintol = tol;
			}
			noAdd++;
		}
	}
	tol = mintol;
	return noSel;
}

int CCl_Group::FindItemOrigin(int SnapM, int ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol,CCl_Ele ** pArrEle)
{
	int rt=0;
	CCl_Ele * pEle;
	CDraw * pDraw;
	double mintol,lng;
	pEle = NULL;

	mintol = 1e5;
	CDPoint ptpick = point;
	ptaround = point;
	pEle = m_pHead;
	int inc=0;
	while(pEle)
	{
		pDraw = pEle->GetElement();
		tol = pDraw->FindItem(SnapM,pView,FIND_RADIUS,point,ptpick,MAX_TOL_CL,NULL);
		if(tol > 0)
		{
			if(tol == 1)
			{
				ptaround = ptpick;
				pArrEle[0] = pEle;
				return 1;
			}
			else if((tol < mintol) && (tol < MAX_TOL_CL))
			{
				pArrEle[0] = pEle;
				ptaround = ptpick;
				mintol = tol;
			}
		}
		pEle = pEle->m_pNext;
	}  // while
	return rt;
}
bool CCl_Group::IsCloseFirstElement(int no)
{
	bool rt=false;
	if((GetCutType() == OPEN_CUT) || (GetCutType() == OPEN_CUT_WATERJET))
		return false;
	int cnt = GetSize();
	cnt--;
	if((no == 0) || (no == cnt))
		rt = true;
	return rt;
}

CCl_Ele * CCl_Group::FindItemNearOrigin(CDPoint point,CDPoint & ptaround,double & tol)
{
	CCl_Ele * pEle,* pFind;
	CDraw * pDraw;
	CDPoint ptTemp;
	pEle = pFind = NULL;
	double mintol = 1e5;
	double lng;
	CDPoint ptpick = point;
	ptaround = point;
	pEle = GetAt(0);
	while(pEle)
	{
		pDraw = pEle->GetElement();
		if(pDraw->GetPerpendicular(point,ptTemp,lng))
		{
			if(lng < mintol)
			{
				mintol = lng;
				ptaround = ptTemp;
				pFind = pEle;
			}
		}
		pEle = pEle->m_pNext;
	}  // while
	tol = mintol;
	return pFind;
}


CCl_Ele * CCl_Group::FindItemNear(CDPoint point,CDPoint & ptaround,double & tol,CCl_Ele ** pArrEle)
{
	CCl_Ele * pEle,* pFind;
	double mintol[10];
	ZeroMemory(mintol,0);
	pEle = pFind = NULL;
//	pEle = m_pHead;
	CDPoint ptpick = point;
	ptaround = point;
	int cnt = GetCutSizeReal();
	int size = m_pWireSetInfo->GetCutNoGrid();
	int rep = cnt / size;
	int noAdd = 0;
	int bmain = rep * (size-1);
	for(int j=0; j < rep; j++)
	{
		for(int i =0; i < size-1; i++)
		{
			pEle = FindItemIndiNear(noAdd,point,ptaround,tol);
			if(pEle)
			{
				if(pArrEle[i] == NULL)
				{
					pArrEle[i] = pEle;
					pFind = pEle;
					mintol[i] = tol;
				}
				else if(tol < mintol[i])
				{
					pArrEle[i] = pEle;
					pFind = pEle;
					mintol[i] = tol;
				}
			}
			noAdd++;
		}
	}
	return pFind;
}


void CCl_Group::PrintMessageIndiData(HWND hwnd,int mode,int wint)
{
	CString str;
	CCl_Ele * pEle;
	str = _T("CL Data");
	::SendMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
	int cnt = GetCutSizeReal();
	for(int i = 0; i < cnt; i++)
	{
		if(m_pWireSetInfo->IsSkipCut(i) == FALSE)
		{
			int no = GetAtCut_No(i);
			pEle = GetAtIndi(no,0);
			str.Format(_T("<<<<<<<<<<<<<<<No Cut %d- data %d>>>>>>>>>>>>"),i+1,no+1);
			::SendMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
			while(pEle)
			{
				str = pEle->PrintMessage(hwnd);
				::SendMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
		//		::PostMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
				pEle = pEle->m_pNext;
			}
			if((m_ArrSqc[i] & BIT_BREAK) > 0)
			{
				::SendMessage(hwnd, mode, wint,(LPARAM)(_T("Thread Off")));
			}
		}
	}
}

void CCl_Group::PrintMessage(HWND hwnd,int mode,int wint)
{
	CString str;
	CCl_Ele * pEle;
	str = _T("Origin Data");
	::SendMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
	str.Format(_T("StartPoint X%0.3f,Y%0.3f"),GetHomeStartPoint().x,GetHomeStartPoint().y);
	::SendMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
	pEle = GetHead();
	while(pEle)
	{
		str = pEle->PrintMessage(hwnd);
		::SendMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
//		::PostMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
		pEle = pEle->m_pNext;
	}
	str.Format(_T("EndPoint X%0.3f,Y%0.3f"),GetHomeEndPoint().x,GetHomeEndPoint().y);
	::SendMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
}

void CCl_Group::SetRectRapid()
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


BOOL CCl_Group::isInViewableArea(VIEW * pView,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	BOOL rt = TRUE;
	CPoint ptTL, ptBR;
	CDPoint ptdTL, ptdBR;

	ptdTL = CDPoint(m_Rect.left,m_Rect.top);
	ptdBR = CDPoint(m_Rect.right,m_Rect.bottom);
	ptdTL = ptdTL.Scale(CDPoint(cx,cy),xScale,yScale);
	ptdBR = ptdBR.Scale(CDPoint(cx,cy),xScale,yScale);
	if(Rotation != 0)
	{
		ptdTL = ptdTL.Rotate(CDPoint(cx,cy),Rotation);
		ptdBR = ptdBR.Rotate(CDPoint(cx,cy),Rotation);
	}
	ptdTL.x += x;
	ptdTL.y += y;
	ptdBR.x += x;
	ptdBR.y += y;

	if((ptdBR.y >= pView->ViewTop) || 
		(ptdTL.y <= pView->ViewBottom) ||
		(ptdBR.x <= pView->ViewLeft) ||
		(ptdTL.x >= pView->ViewRight))
		return FALSE;


	return rt;
}

void CCl_Group::SetRect()
{
	CCl_Ele * pEle;
	m_Rect.top = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;
	m_Rect.left = DBL_MAX;
	m_Rect.right = -DBL_MAX;
	int size = m_pArrIndiEle->GetSize();
	for(int i=0; i < size; i++)
	{
		pEle = GetAtIndi(i,0);
		while(pEle)
		{
			m_Rect.left = __min(m_Rect.left, pEle->GetElement()->GetRect()->left);
			m_Rect.bottom = __min(m_Rect.bottom, pEle->GetElement()->GetRect()->bottom);
			m_Rect.right = __max(m_Rect.right, pEle->GetElement()->GetRect()->right);
			m_Rect.top = __max(m_Rect.top, pEle->GetElement()->GetRect()->top);
			pEle = pEle->m_pNext;
		} //  while
	}
	m_Rect.left = __min(m_Rect.left, GetStartPoint().x);
	m_Rect.bottom = __min(m_Rect.bottom,  GetStartPoint().y);
	m_Rect.right = __max(m_Rect.right,  GetStartPoint().x);
	m_Rect.top = __max(m_Rect.top,  GetStartPoint().y);
	SetRectRapid();
}

void CCl_Group::SetRectRotate(CDPoint ptCen,double ang)
{
//	m_Rect = g_MoveCenterThenRotateRect(m_Rect,ptCen,ang);
	m_Rect = g_RotateRect(m_Rect,ptCen,ang);
	
	SetRectRapid();
}


void CCl_Group::SetRectWater()
{
	CCl_Ele * pEle;
	m_Rect.top = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;
	m_Rect.left = DBL_MAX;
	m_Rect.right = -DBL_MAX;

	if(GetCutType() != DRILL_CUT)
	{
		for(int i=0;i < GetCutSize(); i++)
		{
			pEle = GetAtIndi(i,2);
			while(pEle->m_pNext)
			{
				m_Rect.left = __min(m_Rect.left, pEle->GetElement()->GetRect()->left);
				m_Rect.bottom = __min(m_Rect.bottom, pEle->GetElement()->GetRect()->bottom);
				m_Rect.right = __max(m_Rect.right, pEle->GetElement()->GetRect()->right);
				m_Rect.top = __max(m_Rect.top, pEle->GetElement()->GetRect()->top);
				pEle = pEle->m_pNext;
			} //  while
		}
	}
}

void CCl_Group::DrawRect(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

	CDPoint ptlt,ptrb;
	ptlt = CDPoint(m_Rect.left,m_Rect.top);
	ptrb = CDPoint(m_Rect.right,m_Rect.bottom);
 glLineWidth(1);  
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	glBegin(GL_LINE_STRIP);
		glVertex2d(ptlt.x, ptlt.y);
		glVertex2d(ptrb.x, ptlt.y);
		glVertex2d(ptrb.x, ptrb.y);
		glVertex2d(ptlt.x, ptrb.y);
		glVertex2d(ptlt.x, ptlt.y);
   glEnd();
}


BOOL CCl_Group::ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2)
{
	CCl_Ele * pEle;
	BOOL bExe = FALSE;

	pEle = (CCl_Ele *)m_pArrIndiEle->GetAt(0);
	if(pEle)
		bExe = TRUE;
	while(pEle)
	{
		if(pEle->GetElement()->GetShapeType() != ENT_POINT)
			pEle->GetElement()->ZoomExtend(pView,pt1,pt2);
		pEle = pEle->m_pNext;
	} //  while

	int	size = m_pArrRapidPoint->GetSize();
	for(int i=0; i<size; i++)
	{
		pEle = (CCl_Ele *)m_pArrRapidPoint->GetAt(i);
		pEle->GetElement()->ZoomExtend(pView,pt1,pt2);
	}


	m_Rect.left = __min(pt1.x,pt2.x);
	m_Rect.bottom = __min(pt1.y,pt2.y);
	m_Rect.right = __max(pt1.x,pt2.x);
	m_Rect.top = __max(pt1.y,pt2.y);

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
void CCl_Group::OffsetBridge(int nAxis,CCl_Ele * pStart,CCl_Ele * pEnd,int dir,double lng_off)
{
	if(lng_off == 0) return;
	CCl_Ele * pEle;
	COffset offset;
	CDPoint pt,pt1;
	offset.SetCloseCut(FALSE);
	if(dir == CODE_DIR_COM_RIGHT)
		offset.SetPathLeft(FALSE);
	pEle = pStart->GetNext();
	while(pEle)
	{
		if(pEle == pEnd)
			break;
		if(nAxis == AXIS_2)
		{
			switch(pEle->GetMoveType())
			{
				case MOVE_LINE:
					pt = pEle->GetXYPoint(FALSE);
					pt1 = pEle->GetXYPoint();
					offset.pg.Add(COffsetSection(COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y)));
					break;
				case MOVE_ARC_CW:
					pt = pEle->GetXYPoint(FALSE);
					pt1 = pEle->GetXYPoint();
					offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint().x,pEle->GetCenterPoint().y),pEle->GetRadius(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),FALSE));
					break;
				case MOVE_ARC_CCW:
					pt = pEle->GetXYPoint(FALSE);
					pt1 = pEle->GetXYPoint();
					offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint().x,pEle->GetCenterPoint().y),pEle->GetRadius(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),TRUE));
				break;
				default : return;
			}
		}
		else
		{
			switch(pEle->GetMoveType4())
			{
				case MOVE_LINE:
					pt = pEle->GetXYPoint4(FALSE);
					pt1 = pEle->GetXYPoint4();
					offset.pg.Add(COffsetSection(COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y)));
					break;
				case MOVE_ARC_CW:
					pt = pEle->GetXYPoint(FALSE);
					pt1 = pEle->GetXYPoint();
					offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint4().x,pEle->GetCenterPoint4().y),pEle->GetRadius4(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),FALSE));
					break;
				case MOVE_ARC_CCW:
					pt = pEle->GetXYPoint(FALSE);
					pt1 = pEle->GetXYPoint();
					offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint4().x,pEle->GetCenterPoint4().y),pEle->GetRadius4(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),TRUE));
				break;
				default : return;
			}
		}
		pEle = pEle->m_pNext;
	}

	CDPoint ptold;
	offset.SimpleOffset(lng_off,TRUE); 
	COffsetSection off;
	pEle = pStart->GetNext();
	int i=0;
	while(pEle)
	{
		if(pEle == pEnd)
			break;
		off = offset.m_pgboundary[0][i];
		pEle->Repleace(CDPoint(off.start.x,off.start.y,0),TRUE,nAxis);
//		pEle->SetXYPoint(CDPoint(off.start.x,off.start.y,0),FALSE);
//		pEle->SetXYPoint(CDPoint(off.end.x,off.end.y,0));
		if(off.type != 1)
		{
			pEle->SetRadius(off.radius,nAxis);
		}
		ptold = CDPoint(off.end.x,off.end.y,0);
		i++;
		pEle = pEle->m_pNext;
	}
//	pStart->SetXYPoint(ptold,FALSE);
	pEnd->Repleace(ptold,TRUE,nAxis);
}

void CCl_Group::Offset(CCl_Ele * pStart,int dir,double lng_off)
{
	if(lng_off == 0) return;
	CCl_Ele * pEle;
	COffset offset;
	CDPoint pt,pt1;
	offset.SetCloseCut(FALSE);
	if(dir == CODE_DIR_COM_RIGHT)
		offset.SetPathLeft(FALSE);
	pEle = pStart;
	while(pEle)
	{
		switch(pEle->GetMoveType())
		{
			case MOVE_LINE:
				pt = pEle->GetXYPoint(FALSE);
				pt1 = pEle->GetXYPoint();
				offset.pg.Add(COffsetSection(COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y)));
				break;
			case MOVE_ARC_CW:
				pt = pEle->GetXYPoint(FALSE);
				pt1 = pEle->GetXYPoint();
				offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint().x,pEle->GetCenterPoint().y),pEle->GetRadius(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),FALSE));
				break;
			case MOVE_ARC_CCW:
				pt = pEle->GetXYPoint(FALSE);
				pt1 = pEle->GetXYPoint();
				offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint().x,pEle->GetCenterPoint().y),pEle->GetRadius(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),TRUE));
			break;
			default : return;
		}
		pEle = pEle->m_pNext;
	}

	offset.SimpleOffset(lng_off,TRUE); 
	COffsetSection off;
	pEle = pStart;
	int i=0;
	while(pEle)
	{
		off = offset.m_pgboundary[0][i];
		pEle->SetXYPoint(CDPoint(off.start.x,off.start.y,0),FALSE);
		pEle->SetXYPoint(CDPoint(off.end.x,off.end.y,0));
		if(off.type != 1)
		{
			pEle->SetRadius(off.radius);
		}
		i++;
		pEle = pEle->m_pNext;
	}
}

void CCl_Group::Offset_Local_Area(int noCut,CCl_Ele * p1st,CCl_Ele * p2nd,double lng_off,BOOL bAll)
{
	COffset offset;
	CDPoint pt,pt1;
	CCl_Ele * pEle = p1st;
	pt = pEle->GetXYPoint();
	BOOL bDone = TRUE;

	offset.SetCloseCut(FALSE);
	if(m_pWireSetInfo->GetOffsetDir(noCut) == OFFSET_RIGHT)
		offset.SetPathLeft(FALSE);
	while(pEle != p2nd->m_pNext)
	{
		switch(pEle->GetMoveType())
		{
			case MOVE_LINE:
				pt = pEle->GetXYPoint(FALSE);
				pt1 = pEle->GetXYPoint();
				offset.pg.Add(COffsetSection(COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y)));
				break;
			case MOVE_ARC_CW:
				offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint().x,pEle->GetCenterPoint().y),pEle->GetRadius(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),FALSE));
				break;
			case MOVE_ARC_CCW:
			offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint().x,pEle->GetCenterPoint().y),pEle->GetRadius(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),TRUE));
			break;
		}
		pt = pt1;
		pEle = pEle->m_pNext;
		if((pEle == NULL) || (pEle->GetApproachType()))
		{
			bDone = FALSE;
			break;
		}
	}

	if(!bDone)
	{
		pEle = GetAtIndi(noCut,0);
		while(!pEle->GetApproachType())
		{
			pEle = pEle->m_pNext;
		}
		pEle = pEle->m_pNext;

		while(pEle != p2nd->m_pNext)
		{
			switch(pEle->GetMoveType())
			{
				case MOVE_LINE:
					pt = pEle->GetXYPoint(FALSE);
					pt1 = pEle->GetXYPoint();
					offset.pg.Add(COffsetSection(COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y)));
					break;
				case MOVE_ARC_CW:
					offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint().x,pEle->GetCenterPoint().y),pEle->GetRadius(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),FALSE));
					break;
				case MOVE_ARC_CCW:
				offset.pg.Add(COffsetSection(COffsetPt(pEle->GetCenterPoint().x,pEle->GetCenterPoint().y),pEle->GetRadius(),COffsetPt(pt.x,pt.y),COffsetPt(pt1.x,pt1.y),TRUE));
				break;
			}
			pEle = pEle->m_pNext;
		}
	}
//	Offset_AddData(p1st,p2nd,offset);
	offset.SimpleOffset(-lng_off,bAll); 
	COffsetSection off;
	if(bDone)
	{
		pEle = p1st;
		int size = offset.m_pgboundary[0].GetSize();
		for(int i = 0; i < size; i++)
		{
			off = offset.m_pgboundary[0][i];
			pEle->SetXYPoint(CDPoint(off.start.x,off.start.y,0),FALSE);
			pEle->SetXYPoint(CDPoint(off.end.x,off.end.y,0));
			if(off.type != 1)
			{
				pEle->SetRadius(off.radius);
			}
			pEle = pEle->m_pNext;
		}
	}
	else
	{
		pEle = p1st;
		int i=0;
		int size = offset.m_pgboundary[0].GetSize();
		while(pEle)
		{
			if(pEle->GetApproachType())
				break;
			off = offset.m_pgboundary[0][i];
			pEle->SetXYPoint(CDPoint(off.start.x,off.start.y,0),FALSE);
			pEle->SetXYPoint(CDPoint(off.end.x,off.end.y,0));
			if(off.type != 1)
			{
				pEle->SetRadius(off.radius);
			}
			i++;
			pEle = pEle->m_pNext;
		}
		pEle = GetAtIndi(noCut,0);
		while(!pEle->GetApproachType())
		{
			pEle = pEle->m_pNext;
		}
		pEle = pEle->m_pNext;
		while(pEle != p2nd->m_pNext)
		{
			off = offset.m_pgboundary[0][i];
			pEle->SetXYPoint(CDPoint(off.start.x,off.start.y,0),FALSE);
			pEle->SetXYPoint(CDPoint(off.end.x,off.end.y,0));
			if(off.type != 1)
			{
				pEle->SetRadius(off.radius);
			}
			i++;
			pEle = pEle->m_pNext;
		}
	}
}

bool CCl_Group::Extract()
{
	CCl_Group * pCl;
	pCl = this;
	ASSERT(pCl);
	bool rt = true;
	CCl_Group * pPre,*pNext;
	pPre = pCl->m_pReverse;
	if(pPre == NULL)
		return false;
	pNext = pCl->m_pNext;

	if(pNext)
		pNext->m_pReverse->m_pNext = NULL;
	pPre->m_pNext->m_pReverse = NULL;

	pPre->m_pNext = pNext ;
	if(pNext)
		pNext->m_pReverse = pPre;

	return rt;
}

void CCl_Group::Insert(CCl_Group * pNext)
{
	ASSERT(pNext);

	if(m_pNext == NULL)
	{
		m_pNext = pNext;
		pNext->m_pReverse = this;
	}
	else
	{
		pNext->m_pNext = m_pNext;
		m_pNext->m_pReverse = pNext;
		m_pNext = pNext;
		pNext->m_pReverse = this;
	}
}

void CCl_Group::ChangeMoveProperty(int sqc,bool reset)
{
	CCl_Ele * pEle;
	int no=1;
	for(int i =0; i < GetCutSize(); i++)
	{

		no = 1 << i;
		if((no & sqc) == FALSE) continue;
		pEle = GetAtIndi(i,0);
		while(pEle)
		{
			if(pEle->IsSelected())
			{
				if(pEle->GetMoveType() == MOVE_LINE)
					pEle->SetLine2RapidType(MOVE_LINE_RAPID);
				if(reset)
					pEle->SetSelect(false);
			}
			pEle = pEle->m_pNext;
		}
	}
}

int CCl_Group::NoFindHeadEle(CCl_Ele * pHead)
{
	int rt;
	CCl_Ele * pEle;
	for(rt =0; rt < GetCutSizeReal(); rt++)
	{
		pEle = GetAtIndi(rt,0);
		if(pEle == pHead)
			break;
	}
	return rt;
}

int CCl_Group::NoFindEle(CCl_Ele * pFind)
{
	int rt,cnt;
	CCl_Ele * pEle;
	for(rt =0; rt < GetCutSizeReal(); rt++)
	{
		pEle = GetAtIndi(rt,0);
		cnt=0;
		while(pEle)
		{
			if(pEle == pFind)
				return cnt;
			cnt++;
			pEle = pEle->m_pNext;
		}
	}
	return -1;
}

void CCl_Group::AddBoundary2Polyline(CPolyLine *pPolyLine,COffset & offset,int color)
{
	CDPoint pt,pt2,ptCen;
	int size = offset.m_pgOutput[0].GetSize();
	size = offset.m_pgboundary.GetSize();
	size = offset.m_pgboundary[0].GetSize();
//	size = offset.m_pgOutput[0][0].GetSize();
	COffsetSection off;
	CLine * pLine;
	CArc * pArc;
	double radius;
	for(int i=0; i < size; i++)
	{
		off = offset.m_pgboundary[0][i];
		switch(off.type)
		{
			case 1:
			{
				pt.x = off.start.x;
				pt.y = off.start.y;
				pt.z = 0.;

				pt2.x = off.end.x;
				pt2.y = off.end.y;
				pt2.z = 0.;
				pLine = new CLine(color,0,pt,pt2);
				pPolyLine->AddVertex(pLine);
			}break;
			default:
			{
				ptCen.x = off.center.x;
				ptCen.y = off.center.y;
				ptCen.z = 0.;

				pt.x = off.start.x;
				pt.y = off.start.y;
				pt.z = 0.;

				pt2.x = off.end.x;
				pt2.y = off.end.y;
				pt2.z = 0.;

				radius = off.radius;
				pArc = new CArc(color,0,ptCen,radius,pt,pt2,off.dir);
				pPolyLine->AddVertex(pArc);
			}break;
		}
	}  //for
	pPolyLine->SetCount();
	pPolyLine->SetRect();
	pPolyLine->SetColor(COLOR_RED);
}

void CCl_Group::OffsetCut(CPolyLine *pLine,BOOL bHole,int no,double dofflng,double dstep,double dmargin,double dDia)
{
//	CDrawLinkGroup * pGrpDraw;
	SetOffset_Margin(dofflng);
	CCl_Ele * pEle;
  double totalOff,incOff,pdWidth,angStep,diHole;
	double angTaper;
  CDPoint ptCen,ptOld;
	CCl_Ele * pHeadEle;
	int i=0;

	if(GetCutType() == DRILL_CUT)
	{
		pEle = GetAt(0);
	}
	else
	{  // 폐곡선 가공일때
		BOOL bSucc;
		COffset offset;
		COffsetPt offpt_Last;
//		offset.SetViewDC(pFrame->m_pView->GetDC()->m_hDC);
		CCl_Ele * pClEle,pNext;
		CDPoint ptS;
		if((GetCutType() == OPEN_CUT) || (GetCutType() == OPEN_CUT_WATERJET))
			offset.SetCloseCut(FALSE);
		if(m_pWireSetInfo->GetOffsetDir(0) == OFFSET_RIGHT)
			offset.SetPathLeft(FALSE);


//		CreateCornerFillet(0,0.01,-180,0);
		ptS = GetHomeStartPoint();
		pClEle = GetAt(0);
		COffsetSection offptorg;
		offptorg.center.x = ptS.x;
		offptorg.center.y = ptS.y;
		offptorg.radius = dDia/2.;
		offset.SetCountStart(dofflng,dstep,ptS.Length(pClEle->GetXYPoint()));

		if(m_pWireSetInfo->GetCoreTotalLength() >= 0)
		{// 기초홍이 zero
			CDPoint pts,pte;
			double sa,ea;
			int dir;
			pts = pClEle->GetXYPoint();
			while(pClEle)
			{
				switch(pClEle->GetMoveType())
				{
					case MOVE_LINE:
					{
							offset.pg.Add(COffsetSection(
								COffsetPt(pClEle->GetXYPoint(FALSE).x,pClEle->GetXYPoint(FALSE).y),
								COffsetPt(pClEle->GetXYPoint().x,pClEle->GetXYPoint().y)));
					}break;
					case MOVE_ARC_CW:
					case MOVE_ARC_CCW:
					{
						sa = pClEle->GetAngle(TRUE);
						ea = pClEle->GetAngle(FALSE);
						dir = pClEle->GetDir();
						offset.pg.Add(COffsetSection(COffsetPt(pClEle->GetCenterPoint().x,pClEle->GetCenterPoint().y),pClEle->GetRadius(),sa,ea,dir));
					}
					break;
				}
				pClEle = pClEle->m_pNext;
			}
			bSucc = offset.NormalOffset(dofflng,dstep,offptorg,1); // 100 : max offset number
			if(bSucc == FALSE) return;
		}
//		offset.RemoveEleInBaseHole(offptorg.center,m_pWireSetInfo->GetCoreTotalLength()/2.);
		AddBoundary2Polyline(pLine,offset,COLOR_RED);
//		pEle->SetIsApproach(TRUE);

//		AddCorelessData(offset.m_pgboundary[0],COLOR_GRAY);
//		SortLengthsmallToo_Indi(0);
		offset.m_pgboundary.RemoveAll();
		offset.pg.RemoveAll();
		offset.m_pgOutput.RemoveAll();
	}
	return;
}


void CCl_Group::OffsetCut()
{
//	CDrawLinkGroup * pGrpDraw;
	CCl_Ele * pEle;
  double totalOff,superdia,incOff,step,diHole,ht,tol,angStep;
	double angTaper,incTp;
  CDPoint ptCen,ptOld;
	CCl_Ele * pHeadEle;
	int i=0;
	BOOL bMinus;
	incOff = 0.;
	superdia = m_pWireSetInfo->GetCoreTotalLength();
	step = m_pWireSetInfo->GetCoreStepLength();
	tol = m_pWireSetInfo->GetCoreTolerance();
	angTaper = m_pWireSetInfo->GetTaperAngle(0,TRUE);
	if(angTaper < 0)
	{
		bMinus = TRUE;
		angTaper = fabs(angTaper);
	}
	else
		bMinus = FALSE;

	incTp = angStep = 0.;
	if((m_pWireSetInfo->IsTaperCut(0) == TRUE) && (angTaper != 0))
	{
		ht = m_pWireSetInfo->GetHtProduct();
		angStep = atan(step / ht);
		angStep *= PI_DEG;
	}

	if(GetCutType() == CIRCLE_CUT)
	{  // 원 가공
		CDPoint pt;
		RemoveAt_Indi(0);
		pHeadEle = new CCl_Ele(GetHomeStartPoint());
		pHeadEle->SetProperty(0,m_pWireSetInfo,COLOR_GRAY);
		m_pArrIndiEle->Add(pHeadEle);
		totalOff = (GetAt(0)->GetRadius() - tol);
		if(superdia == 0.)
			diHole = step / 2.;
		else
			diHole = superdia / 2.;

		incOff = diHole;
		int cnt;
		cnt = (int)((totalOff-diHole) / step);
		ptCen = GetAt(0)->GetCenterPoint();
		ptOld =  GetHomeStartPoint();
		double ang = ptCen.Angle(ptOld);
		int dir = GetAt(0)->GetMoveType();
		for(int j = 0 ; j <= cnt; j++)
		{
/// 직선
			incOff += step;
			incTp += angStep;
			if(incOff > totalOff)
				incOff = totalOff;
			if(incTp > angTaper)
				incTp = angTaper;

			pt = ptCen.Rotate(ang,incOff);
			pEle = new CCl_Ele(ptOld,pt);
			pEle->SetProperty(pHeadEle,MODE_PROPERTY_ONLY);
			pEle->SetTaperAngle(0);
			pEle->SetMoveType(MOVE_LINE);
			pEle->SetApproachType(TYPE_CORELESS_APP);
			pEle->SetColor(COLOR_GRAY);
			pHeadEle->Add(pEle);

/// 원호 반대 쪽 
			pEle = new CCl_Ele(dir, COLOR_GRAY,ptCen, incOff,ang,ang+PI);
			pEle->SetProperty(pHeadEle,MODE_PROPERTY_ONLY);
			if(bMinus == TRUE)
				pEle->SetTaperAngle(-incTp);
			else
				pEle->SetTaperAngle(incTp);
			pHeadEle->Add(pEle);
/// 원호 + 180
			pEle = new CCl_Ele(dir, COLOR_GRAY,ptCen, incOff,ang+PI,ang);
			pEle->SetProperty(pHeadEle,MODE_PROPERTY_ONLY);
			if(bMinus == TRUE)
				pEle->SetTaperAngle(-incTp);
			else
				pEle->SetTaperAngle(incTp);
			pHeadEle->Add(pEle);
			i+= 3;
			ptOld = pEle->GetXYPoint();

/////////////////테이퍼 취소
			if(m_pWireSetInfo->IsTaperCut(0) == TRUE)
			{
				pEle = new CCl_Ele(ptOld,GetHomeStartPoint());
				pEle->SetProperty(pHeadEle,MODE_PROPERTY_ONLY);
				pEle->SetTaperAngle(0);
				pEle->SetMoveType(MOVE_LINE);
				pEle->SetColor(COLOR_GRAY);
				pHeadEle->Add(pEle);
			}
//////////////////////////////
			ptOld = pEle->GetXYPoint();
		} // for

		if(m_pWireSetInfo->IsTaperCut(0) == TRUE)
		{
			if(incTp < angTaper)
			{
				while(incTp < angTaper)
				{
					incTp += angStep;
					if(incTp > angTaper)
						incTp = angTaper;

					pt = ptCen.Rotate(ang,incOff);
					pEle = new CCl_Ele(ptOld,pt);
					pEle->SetProperty(pHeadEle,MODE_PROPERTY_ONLY);
					pEle->SetTaperAngle(0);
					pEle->SetMoveType(MOVE_LINE);
					pEle->SetApproachType(TYPE_CORELESS_APP);
					pEle->SetColor(COLOR_GRAY);
					pHeadEle->Add(pEle);

		/// 원호 반대 쪽 
					pt = ptCen.Rotate(ang+PI,incOff);
					pEle = new CCl_Ele(dir, COLOR_GRAY,ptCen, incOff,ang,ang+PI);
					pEle->SetProperty(pHeadEle,MODE_PROPERTY_ONLY);
					if(bMinus == TRUE)
						pEle->SetTaperAngle(-incTp);
					else
						pEle->SetTaperAngle(incTp);
					pHeadEle->Add(pEle);
		/// 원호 + 180
					pt = ptCen.Rotate(ang,incOff);
					pEle = new CCl_Ele(dir, COLOR_GRAY,ptCen, incOff,ang+PI,ang);
					pEle->SetProperty(pHeadEle,MODE_PROPERTY_ONLY);
					if(bMinus == TRUE)
						pEle->SetTaperAngle(-incTp);
					else
						pEle->SetTaperAngle(incTp);
					pHeadEle->Add(pEle);
					i+= 3;

					pEle = new CCl_Ele(pt,GetHomeStartPoint());
					pEle->SetProperty(pHeadEle,MODE_PROPERTY_ONLY);
					pEle->SetTaperAngle(0);
					pEle->SetMoveType(MOVE_LINE);
					pEle->SetColor(COLOR_GRAY);
					pHeadEle->Add(pEle);

					ptOld = pEle->GetXYPoint();
				}  // while
				pEle->m_pReverse->m_pNext = NULL;
				pEle->m_pReverse = NULL;
				delete pEle;
			} // (incTp < angTaper)
			else
			{ // 원점까지 이동하는 요소 삭제
				pEle->m_pReverse->m_pNext = NULL;
				pEle->m_pReverse = NULL;
				delete pEle;
			}
		}
		SetNumber(i+1);
	}
	else
	{  // 폐곡선 가공일때
		BOOL bSucc;
		COffset offset;
		COffsetPt offpt_Last;
//		offset.SetViewDC(pFrame->m_pView->GetDC()->m_hDC);
		CCl_Ele * pClEle,pNext;
		CDPoint ptS;
		if((GetCutType() == OPEN_CUT) || (GetCutType() == OPEN_CUT_WATERJET))
			offset.SetCloseCut(FALSE);
		if(m_pWireSetInfo->GetTurnType() == TURN_RIGHT)
			offset.SetPathLeft(FALSE);


//		CreateCornerFillet(0,0.01,-180,0);
		ptS = GetHomeStartPoint();
		pClEle = GetAtIndi(0,2);
		COffsetSection offptorg;
		offptorg.center.x = ptS.x;
		offptorg.center.y = ptS.y;
		offptorg.radius = m_pWireSetInfo->GetCoreTotalLength()/2.;
		offset.SetCountStart(m_pWireSetInfo->GetCoreTolerance(),m_pWireSetInfo->GetCoreStepLength(),ptS.Length(pClEle->GetXYPoint()));

		if(m_pWireSetInfo->GetCoreTotalLength() >= 0)
		{// 기초홍이 zero
			CDPoint pts,pte;
			double sa,ea;
			int dir;
			pts = pClEle->GetXYPoint();
			while(pClEle)
			{
				switch(pClEle->GetMoveType())
				{
					case MOVE_LINE:
					{
							offset.pg.Add(COffsetSection(
								COffsetPt(pClEle->GetXYPoint(FALSE).x,pClEle->GetXYPoint(FALSE).y),
								COffsetPt(pClEle->GetXYPoint().x,pClEle->GetXYPoint().y)));
					}break;
					case MOVE_ARC_CW:
					case MOVE_ARC_CCW:
					{
						sa = pClEle->GetAngle(TRUE);
						ea = pClEle->GetAngle(FALSE);
						dir = pClEle->GetDir();
						offset.pg.Add(COffsetSection(COffsetPt(pClEle->GetCenterPoint().x,pClEle->GetCenterPoint().y),pClEle->GetRadius(),sa,ea,dir));
					}
					break;
				}
				pClEle = pClEle->m_pNext;
			}
			if(m_pWireSetInfo->IsCorelessCut())
			{
				int cnt = 30;
/*
#ifdef _DEBUG
				cnt = (int)m_pWireSetInfo->GetCoreTotalLength();
#endif
*/
				double zzz = m_pWireSetInfo->GetCoreTotalLength();
				bSucc = offset.NormalOffset(m_pWireSetInfo->GetCoreTolerance(),m_pWireSetInfo->GetCoreStepLength(),offptorg,cnt); // 100 : max offset number
			}
			else
				bSucc = offset.NormalOffset(m_pWireSetInfo->GetAppExtLength(0) / 2.+m_pWireSetInfo->GetCoreTolerance(),m_pWireSetInfo->GetCoreStepLength(),offptorg,0); // 100 : max offset number
			if(bSucc == FALSE) return;
		}
		offset.RemoveEleInBaseHole(offptorg.center,m_pWireSetInfo->GetCoreTotalLength()/2.);
		pEle = AddCoreless(offset,NULL,bMinus,COLOR_GRAY);

//		AddCorelessData(offset.m_pgboundary[0],COLOR_GRAY);
		SortLengthsmallToo_Indi(0);
		offset.m_pgboundary.RemoveAll();
		offset.pg.RemoveAll();
		offset.m_pgOutput.RemoveAll();
	}
/*	pEle = GetAtIndi(0,0);
	while(pEle)
	{
		pEle->SetPropertyCutInfo(0,m_pWireSetInfo);
		pEle = pEle->m_pNext;
	}
*/
pEle = GetAtIndi(0,0);
	pEle->SetDiaCompensation(CODE_DIR_COM_CANCEL);
	pEle = pEle->m_pNext;
	pEle->SetDiaComCancel(m_pWireSetInfo->GetOffsetDir(0)+CODE_DIR_COM_CANCEL,TYPE_APPROACH);
	pEle->SetShareData(0,POS_APP_INI_CODE,GetCondition());
	return;
}

void CCl_Group::SortLengthsmallToo_Indi(int no)
{
		int cnt = GetSizeIndi(no);
		CCl_Ele * pEle,*pdel;
		pEle = GetAtIndi(no,0);
		CDPoint pt = pEle->GetXYPoint();
		pEle = pEle->m_pNext;
		double l;
		BOOL bOk = FALSE;
		while(pEle)
		{
			l = pt.Length(pEle->GetXYPoint()); 
			if(l < ZERO_TOL)
			{
//				pEle->SetDiaCompensation(-1);
				pEle->SetGcodeArr(NO_DIA_COM_TEMP,999);
				pEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,0));
				TRACE("lng = %f\n",l);
				bOk = TRUE;
			}
			else if(l < 0.05)
			{
				pEle->SetMoveType(1);
			}
			pt = pEle->GetXYPoint();
			pEle = pEle->m_pNext;
		}
//		if(bOk = FALSE)
//			return;
		
		pEle = GetAtIndi(no,0);
		while(pEle->m_pNext)
		{
//			if(pEle->m_pNext->GetDiaCompensation() == -1)
			if(pEle->m_pNext->GetGcodeArr(NO_DIA_COM_TEMP) == 999)
			{
				pdel = pEle->m_pNext;
				pEle->m_pNext = pEle->m_pNext->m_pNext;
				pEle->m_pNext->m_pReverse = pEle;
				pdel->m_pNext = NULL;
				delete pdel;
			}
			else
				pEle = pEle->m_pNext;
		}
		cnt = GetSizeIndi(0);
	return;
}

CCl_Ele * CCl_Group::AddCorelessElement(COffsetSection  & off,CCl_Ele * pHead,int color,COffsetPt & ptold)
{
		CDPoint pt,pt2,ptCen;
		CCl_Ele * pEle;
		int gcode;
	if(off.type==1)
	{
		pt.x = off.start.x;
		pt.y = off.start.y;
		pt.z = 0.;

		pt2.x = off.end.x;
		pt2.y = off.end.y;
		pt2.z = 0.;
		gcode = MOVE_LINE;
#ifdef _DEBUG
//		pLine = new CLine(pt,pt2,TRUE);
//		pGrp->Add(pLine,FALSE);
//		pLine->SetColor(G_arrRGB[color]);
#endif
//		if(pt2.Length(CDPoint(ptold.x,ptold.y,0)) > pt.Length(CDPoint(ptold.x,ptold.y,0)))
//		{
//			pt = pt2;
//		}
		pEle = new CCl_Ele(pt,pt2);
	}
	else
	{
		ptCen.x = off.center.x;
		ptCen.y = off.center.y;
		ptCen.z = 0.;

		pt.x = off.start.x;
		pt.y = off.start.y;
		pt.z = 0.;

		pt2.x = off.end.x;
		pt2.y = off.end.y;
		pt2.z = 0.;
//		pEle = new CCl_Ele(MOVE_ARC_CW+off.dir,color,ptCen,off.radius,CDPoint(pt.x,pt.y,0),CDPoint(pt2.x,pt2.y,0));

		if(off.dir)
		{
			pEle = new CCl_Ele(MOVE_ARC_CCW,color,ptCen,off.radius,CDPoint(pt.x,pt.y,0),CDPoint(pt2.x,pt2.y,0));
			gcode = MOVE_ARC_CCW;
#ifdef _DEBUG
//				pArc = new CArc(ptCen,pt,pt2,off.radius,TRUE);
//				pGrp->Add(pArc,FALSE);
//				pArc->SetColor(G_arrRGB[color]);
#endif
		}
		else
		{
			pEle = new CCl_Ele(MOVE_ARC_CW,color,ptCen,off.radius,CDPoint(pt.x,pt.y,0),CDPoint(pt2.x,pt2.y,0));
			gcode = MOVE_ARC_CW;
#ifdef _DEBUG
//				pArc = new CArc(ptCen,pt2,pt,off.radius,TRUE);
//				pGrp->Add(pArc,FALSE);
//				pArc->SetColor(G_arrRGB[color]);
#endif
		}

	}
	pEle->SetColor(color);
//	pEle->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
	pEle->SetProperty(pHead,MODE_PROPERTY_BOTH);
	pEle->SetMoveCode(gcode);
	pEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(128,128,128));
	pHead->Add(pEle);
	ptold.x = pt2.x;
	ptold.y = pt2.y;
	return pEle;
}

CCl_Ele * CCl_Group::AddCoreless(COffset & offset,CCl_Ele * pHead,BOOL bMinus,int color)
{
	COffsetPt ptstart,offpt,offtemp,offtemp1,offtemp2;
	CDPoint pt;
	CCl_Ele * pHeadEle,* pApp,* pLast;
	COffsetSection off;
	pLast = NULL;
	RemoveAt_Indi(0);
	pt = GetHomeStartPoint();
	pHeadEle = new CCl_Ele(pt);
	pHeadEle->SetColor(color);
	pHeadEle->SetProperty(0,m_pWireSetInfo,color);
//		pEleNew->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
//		pEleNew->SetTaperAngle(0.);
	m_pArrIndiEle->Add(pHeadEle);
	int i,k,no,cnt,no_start;
	no = no_start = 0;

	ptstart.x = pt.x;
	ptstart.y= pt.y;
	offpt = ptstart;
//		offset.ResortArray(offset.m_pgOutput[0],offpt);
	COffsetPolygon spg,apg;
//기초홀에서 시작요소까지의 섹션
	int cnt_output = offset.m_pgOutput.GetSize();
	cnt_output--;
	if(offset.m_pgOutput.GetSize() > 0)
		offset.GetStartApproachSection(offset.m_pgOutput[cnt_output],ptstart,spg);
	cnt = spg.GetSize();
	for(i=0;i<cnt;i++)
	{
		pApp = AddCorelessElement(spg[i],pHeadEle,color,offpt);
		pApp->SetTaperAngle(0);
//		pApp->SetTaperAngle(m_pWireSetInfo->GetTaperAngle(0,TRUE));
	}
	offpt = spg[cnt-1].start;
//			CDraw * pDraw;
	double shortlng = 99999.;
	CDPoint shpt;
	int noparent,no_oldparent;

	no_oldparent = offset.m_pgOutput[cnt_output].m_nParent;
	int cnt_arr;
	COffsetPolygonArray bnd_pg;
// 바운드 가까운 쪽으로 sort ㅎ나다
	pLast = AddCorelessGroup(cnt_output,offset,pHeadEle,bMinus); 
	offpt.x = pLast->GetXYPoint().x;
	offpt.y = pLast->GetXYPoint().y;
	cnt_output--;
	for(k = cnt_output; k >= 0; k--)
	{
		cnt_arr = offset.m_pgOutput[k].GetSize();
		noparent = offset.m_pgOutput[k].m_nParent;
		AddCorelessApproach(k,no_oldparent,offset,pHeadEle,offpt);
		pLast = AddCorelessGroup(k,offset,pHeadEle,bMinus);
		offpt.x = pLast->GetXYPoint().x;
		offpt.y = pLast->GetXYPoint().y;
		no_oldparent = noparent;
//				if(i>0)
//					offpt = offset.m_pgOutput[k][i-1].Resort(offpt);
		}
	apg.RemoveAll();
	cnt = offset.m_pgOutput[0].GetSize();
	if(cnt > 1)
	{
		offpt = offset.m_pgOutput[0][1][0].start;
		off = COffsetSection(ptstart,offpt);
		if(offset.m_pgOutput[0][1].IsIntersection(off,offtemp1,offtemp2) >= 0)
		{
			cnt = offset.m_pgOutput[0][1].SearchNearPoint(ptstart);
			for(i=0;i<cnt;i++)
			{
 				AddCorelessElement(offset.m_pgOutput[0][1][i],pHeadEle,noparent+1,offpt);
			}
		}
	}
	else
	{
/*
		offpt = offset.m_pgOutput[0][0][0].start;
		off = COffsetSection(ptstart,offpt);
		if(offset.m_pgOutput[0][0].IsIntersection(off,offtemp1,offtemp2) >= 0)
		{
			cnt = offset.m_pgOutput[0][0].SearchNearPoint(ptstart);
			for(i=0;i<cnt;i++)
			{
				AddCorelessElement(offset.m_pgOutput[0][0][i],pHeadEle,noparent+1,offpt);
			}
		}
*/
	}
	return pLast;
}

void CCl_Group::InsertClEleCoreless(CCl_Ele * pEle)
{
//////////////////////////////////////////////
// 이함수는 CCl_Group클래스의 멤버변수인	//
// m_pClElement에 인자인 pEle를 붙이고		//
// 늘어난 갯수를 반환한다.					//
//////////////////////////////////////////////
	CCl_Ele * pHead;
	pHead = GetAtIndi(0,0);
	pHead->Add(pEle);
/*	if(m_pClCoreless == NULL)
	{
		m_pClCoreless = pEle;
	}
	else
	{
		pEle->SetProperty(m_pClCoreless);
		m_pClCoreless->Add(pEle);
	}
*/
}


void CCl_Group::AddCorelessData(COffsetPolygon & apg,int color)
{
	COffsetSection off;
	CCl_Ele * pEle;
	CDPoint pt,pt2,ptCen,ptold;
	off = apg[0];
	ptold.x = off.start.x;
	ptold.y = off.start.y;
	ptold.z = 0.;
//	pEle = new CCl_Ele(ptold);
//	pEle->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
//	InsertClEleCoreless(pEle);
	int size = apg.GetSize();
	for(int i=0; i < size; i++)
	{
		off = apg[i];
		switch (off.type)
		{
			case 1:
			{
				pt.x = off.start.x;
				pt.y = off.start.y;
				pt.z = 0.;
				pt2.x = off.end.x;
				pt2.y = off.end.y;
				pt2.z = 0.;

//				if(pt2.Length(CDPoint(ptold.x,ptold.y,0)) > pt.Length(CDPoint(ptold.x,ptold.y,0)))
//				{
//					pt = pt2;
//				}
				pEle = new CCl_Ele(pt,pt2);
				pEle->SetColor(color);
			}break;
			case 2:
			{
				ptCen.x = off.center.x;
				ptCen.y = off.center.y;
				ptCen.z = 0.;

				pt.x = off.start.x;
				pt.y = off.start.y;
				pt.z = 0.;

				pt2.x = off.end.x;
				pt2.y = off.end.y;
				pt2.z = 0.;
				pEle = new CCl_Ele(MOVE_ARC_CW+off.dir,color,ptCen,off.radius,CDPoint(pt.x,pt.y,0),CDPoint(pt2.x,pt2.y,0));
/*				if(off.dir)
					pEle = new CCl_Ele(MOVE_ARC_CCW,color,ptCen,off.radius,CDPoint(pt.x,pt.y,0),CDPoint(pt2.x,pt2.y,0));
				else
					pEle = new CCl_Ele(MOVE_ARC_CW,color,ptCen,off.radius,CDPoint(pt.x,pt.y,0),CDPoint(pt2.x,pt2.y,0));
*/
			}break;
		}
		InsertClEleCoreless(pEle);
		ptold.x = pt2.x;
		ptold.y = pt2.y;
	}
}

CCl_Ele * CCl_Group::AddCorelessGroup(int no,COffset & offset,CCl_Ele * pHead,BOOL bMinus,int color)
{
	CCl_Ele * pEle = NULL;
	CCl_Ele * pPre = NULL;
	int cnt_arr = offset.m_pgOutput[no].GetSize();
	CDPoint pt,ptold,ptend,ptHome;
	COffsetPt offpt;
	COffsetSection off;
	double angStep,angTaper,incTp;
	int noGrp,noIndi,cnt_pg,noStart;
	angTaper = fabs(m_pWireSetInfo->GetTaperAngle(0,TRUE));
	incTp = angStep = 0.;
	if((m_pWireSetInfo->IsTaperCut(0) == TRUE) && (angTaper != 0))
	{
		angStep = atan(m_pWireSetInfo->GetCoreStepLength() / m_pWireSetInfo->GetHtProduct());
		angStep *= PI_DEG;
		if(angStep > angTaper)
			angStep = angTaper;
	}

	ptHome = GetHomeStartPoint();
	ptold = ptHome;
	for(noGrp = cnt_arr-1; noGrp >= 0; noGrp--)
	{
		cnt_pg = offset.m_pgOutput[no][noGrp].GetSize();
		noStart = offset.m_pgOutput[no][noGrp].m_noStart;
		incTp += angStep;
		if(incTp > angTaper)
			incTp = angTaper;
		if(noStart < cnt_pg)
		{
			pt.x = offset.m_pgOutput[no][noGrp][noStart].start.x;
			pt.y = offset.m_pgOutput[no][noGrp][noStart].start.y;
			pt.z = 0.;
			pEle = new CCl_Ele(ptold,pt);
			pEle->SetProperty(pHead,MODE_PROPERTY_EDM);
			pEle->SetTaperAngle(0);
			pEle->SetApproachType(TYPE_CORELESS_APP);
			pEle->SetColor(color);
			pEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
			pHead->Add(pEle);
			offpt.x = pt.x;
			offpt.y = pt.y;
//			for(noIndi = offset.m_pgOutput[no][noGrp].m_noStart; noIndi < cnt_pg; noIndi++)
			for(noIndi = noStart; noIndi < cnt_pg; noIndi++)
			{
				pEle = AddCorelessElement(offset.m_pgOutput[no][noGrp][noIndi],pHead,color,offpt);
				if(bMinus == TRUE)
					pEle->SetTaperAngle(-incTp);
				else
					pEle->SetTaperAngle(incTp);
			}

			offset.m_pgOutput[no][noGrp].m_noStart = noIndi;
//////////////테이퍼 취소
			if(m_pWireSetInfo->IsTaperCut(0) == TRUE)
			{
				pEle = new CCl_Ele(pEle->GetXYPoint(),ptHome);
				pEle->SetProperty(pHead,MODE_PROPERTY_NONE);
				pEle->SetTaperAngle(0);
				pEle->SetColor(color);
				pEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
				pHead->Add(pEle);
			}
/////////////////////////////
			ptold = pEle->GetXYPoint();
		}
	}
	if(m_pWireSetInfo->IsTaperCut(0) == TRUE)
	{
		if(incTp < angTaper)
		{
			while(incTp < angTaper)
			{
				cnt_pg = offset.m_pgOutput[no][0].GetSize();
				noStart = 0;
				incTp += angStep;
				if(incTp > angTaper)
					incTp = angTaper;
				pt.x = offset.m_pgOutput[no][0][noStart].start.x;
				pt.y = offset.m_pgOutput[no][0][noStart].start.y;
				pt.z = 0.;
				pEle = new CCl_Ele(ptold,pt);
				pEle->SetProperty(pHead,MODE_PROPERTY_NONE);
				pEle->SetTaperAngle(0);
				pEle->SetApproachType(TYPE_CORELESS_APP);
				pEle->SetColor(color);
				pEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
				pHead->Add(pEle);
				offpt.x = pt.x;
				offpt.y = pt.y;
				for(noIndi = noStart; noIndi < cnt_pg; noIndi++)
				{
					pEle = AddCorelessElement(offset.m_pgOutput[no][0][noIndi],pHead,color,offpt);
					if(bMinus == TRUE)
						pEle->SetTaperAngle(-incTp);
					else
						pEle->SetTaperAngle(incTp);
				}
		//////////////테이퍼 취소
				pEle = new CCl_Ele(pEle->GetXYPoint(),ptHome);
				pEle->SetProperty(pHead,MODE_PROPERTY_NONE);
				pEle->SetTaperAngle(0);
				pEle->SetColor(color);
				pEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
				pHead->Add(pEle);
		/////////////////////////////
				ptold = pEle->GetXYPoint();
			} // while
			// 원점까지 이동하는 요소 삭제
			pPre = pEle->m_pReverse;
			pPre->m_pNext = NULL;
			pEle->m_pReverse = NULL;
			delete pEle;
			pEle = pPre;
		} //(incTp < angTaper)
		else
		{
			// 원점까지 이동하는 요소 삭제
			pPre = pEle->m_pReverse;
			pPre->m_pNext = NULL;
			pEle->m_pReverse = NULL;
			delete pEle;
			pEle = pPre;
		}
	}
	return pEle;
}

void CCl_Group::AddCorelessApproach(int no_grp,int old_parent,COffset & offset,CCl_Ele * pHead,COffsetPt old_pt)
{
		COffsetPolygon apg;
		CDPoint pt;
		COffsetPt pt_last;
		pt_last = old_pt;
		int arr_prt[50];
		int parent = offset.m_pgOutput[no_grp].m_nParent;
		int cnt = 0;
		int cnt_bnd,size_bnd,cnt_isd,no_near;
		if(parent == old_parent)
		{
			no_near = offset.m_pgOutput[no_grp].m_noSqc;
			size_bnd = offset.m_pgOutput[parent].GetSize();
			offset.m_pgOutput[parent][size_bnd-1].SearchNextMovementPosition(offset.m_pgOutput[no_grp][0],0,no_near,apg,old_pt);
			offset.GetApproachTrace(offset.m_pgOutput[no_grp],apg);
		}
		else if(parent >= 0)
		{
			while(parent >= 0)
			{
				arr_prt[cnt] = parent;
				parent = offset.m_pgOutput[parent].m_nParent;
				cnt++;
			}
			switch(cnt)
			{
				case 1:
				{
					cnt_bnd = old_parent;
					if(old_parent != no_grp)
					{
						no_near = offset.m_pgOutput[no_grp].m_noSqc;
						size_bnd = offset.m_pgOutput[cnt_bnd].GetSize();
						offset.m_pgOutput[cnt_bnd][size_bnd-1].SearchNextMovementPosition(offset.m_pgOutput[no_grp][0],0,no_near,apg,old_pt);
						for(int i = cnt; i >0; i--)
						{
							cnt_isd = arr_prt[i];
							offset.GetApproachTrace(offset.m_pgOutput[no_grp],apg);
						}
					}
				}break;
				default:
				{
					for(int i = cnt-1; i > 0; i--)
					{
						COffsetPt zzz;
						cnt_isd = arr_prt[i-1];
						cnt_bnd = arr_prt[i];
						if(old_parent != no_grp)
						{
							no_near = offset.m_pgOutput[cnt_isd].m_noSqc;
							zzz = offset.m_pgOutput[cnt_isd][0][0].start;
							size_bnd = offset.m_pgOutput[cnt_bnd].GetSize();
							offset.m_pgOutput[cnt_bnd][size_bnd-1].SearchNextMovementPosition(offset.m_pgOutput[cnt_isd][0],0,no_near,apg,pt_last);
							offset.GetApproachTrace(offset.m_pgOutput[cnt_isd],apg);
						}
					}
					if(old_parent != no_grp)
					{
					cnt_isd = no_grp;
					cnt_bnd = arr_prt[0];
						no_near = offset.m_pgOutput[cnt_isd].m_noSqc;
						size_bnd = offset.m_pgOutput[cnt_bnd].GetSize();
//							offset.m_pgOutput[cnt_bnd][size_bnd-1].SearchNextMovementPosition(offset.m_pgOutput[cnt_isd][0],0,no_near,apg,old_pt);
				offset.GetApproachTrace(offset.m_pgOutput[no_grp],apg);
					}
				}break;
			}
		}
		AddCorelessPolygon(apg,pHead,no_grp+1,pt_last);
/*		else
		{
			arr_prt[0] = no_grp;
			COffsetSection off;
			off = COffsetSection(old_pt);
			apg.Add(off);
		}
*/
/*
			if(k > 0)
			{ // 담 island까지 이동
				if(offset.m_pgOutput[k-1].m_nParent == noparent)
				{  //부모 같을때 island까지 이동
					if(offset.m_pgOutput[k].m_noSqc == 0)
					{
						int zz = offset.m_pgOutput[k].m_nParent;
						offset.Island_Sort(offpt,zz,TRUE);
						no_start = 0;
					}
					cnt = offset.m_pgOutput[noparent].GetSize();
					if(cnt>0)
					{
						no_start = offset.m_pgOutput[noparent][cnt-1].m_noStart;
						no = offset.m_pgOutput[k-1].m_noSqc;
						offset.m_pgOutput[noparent][cnt-1].SearchNextMovementPosition(offset.m_pgOutput[k-1][0],no_start,no,apg,offpt);
						offset.GetApproachTrace(offset.m_pgOutput[k-1],apg);
						AddCorelessPolygon(apg,pHeadEle,noparent+1,offpt);
						no_start = no; 
						offset.m_pgOutput[noparent][cnt-1].m_noStart = no;
					}
				}
				else
				{ //부모 다를때 island까지 이동
					int sub_prt,cnt_sub_prt = 0;
					noparent = offset.m_pgOutput[k-1].m_nParent;
					if(noparent > 0)
					{
						sub_prt = offset.m_pgOutput[noparent].m_nParent;
						offset.Island_Sort(offpt,sub_prt,FALSE);
						cnt = offset.m_pgOutput[sub_prt].GetSize();
						if(cnt>0)
						{
							no_start = offset.m_pgOutput[sub_prt][cnt-1].m_noStart;
							no = offset.m_pgOutput[k-1].m_noSqc;
							offset.m_pgOutput[sub_prt][cnt-1].SearchNextMovementPosition(offset.m_pgOutput[noparent][0],no_start,no,apg,offpt);
							offset.GetApproachTrace(offset.m_pgOutput[noparent],apg);
							offset.GetApproachTrace(offset.m_pgOutput[k-1],apg);
							AddCorelessPolygon(apg,pHeadEle,noparent+1,offpt);
							no_start = no; 
							offset.m_pgOutput[sub_prt][cnt-1].m_noStart = no;
						}
					}
				}
		}//k
*/
}

void CCl_Group::AddCorelessPolygon(COffsetPolygon  & off,CCl_Ele * pHead,int color,COffsetPt & ptold)
{
	int i;
	COffsetPt pt;
	pt = ptold;
	for(i=0;i<off.GetSize();i++)
	{
		AddCorelessElement(off[i],pHead,color,ptold);
	}
}

int CCl_Group::IsEjectPin_CutMode()
{
	int cnt;
	if(GetSize() != 5) return 0;
	cnt = GetCondition()->IsEjectPin_CutMode();
	return cnt;
}

void CCl_Group::CheckStartPoint_In_Element()
{
	CCl_Ele * pHead = GetAt(0);
	int cnt = 0;
	double angApp = GetHomeStartPoint().Angle(pHead->GetPoint());
	double ang = angApp + (PI / 2.);
	CDPoint pt,ptint;
	pt = GetHomeStartPoint().Rotate(ang,1e2);

	CLine line;
	line.SetPoint(GetHomeStartPoint(),TRUE);
	line.SetPoint(pt,FALSE);
	BOOL rt;
	while(pHead)
	{
		rt= line.IntersectionBOth(pHead->GetElement(),pt,ptint);
		if(rt == TRUE)
			cnt++;
		pHead = pHead->GetNext();
	}
	if((cnt & 1) == 0)
	{ // 요소 밖에 있뜸
		ReverseClEle();
		double z1,z5;
		z1 = GetCondition()->GetTaperHt();
		z5 = GetCondition()->GetTaperEndHt();
		double ang = tan(g_d2r(GetCondition()->GetEjectAngle_0()));
		double wd = ang * (fabs(z1 - z5));
		double lnglnad = GetCondition()->GetEjectLength_Land();
		if(lnglnad > 0)
			GetCondition()->SetEjectLength_Land(lnglnad - wd);
		else
			GetCondition()->SetEjectLength_Land(lnglnad + wd);
		CDPoint ptMove = CDPoint(0,0).Rotate(angApp,wd);
		MoveOrogin(-ptMove.x,-ptMove.y,FALSE);
		GetCondition()->SetTaperHt(z5);
		GetCondition()->SetTaperEndHt(z1);
	}
}

bool CCl_Group::SetEjectPin_Condition()
{ 
	bool bFirst = true;
	bool rt = false;
	int size = GetCutSize();
	if(GetCondition()->IsEjectPin_CutMode() == NO_EJECT_NO) return false;
	double dAngle[9];
	dAngle[0] = GetCondition()->GetEjectAngle_0();
	dAngle[1] = 0;
	dAngle[2] = -dAngle[0];
	dAngle[3] = 0;
	dAngle[4] = dAngle[0];
	dAngle[5] = GetCondition()->GetEject_lng_Pause();
	dAngle[6] = GetCondition()->GetTaperHt();
	dAngle[7] = GetCondition()->GetTaperEndHt();
	dAngle[8] = GetCondition()->GetEjectMode();

	double angtaper;
	int cnt = m_pArrIndiEle->GetSize();
	CCl_Ele * pEle,* pPause;
	pPause = NULL;
	for(int i=0; i < cnt; i++)
	{
	//			GetCondition()->SetGridTaperDir(i,FORWARD_TAPER);
		int dirmode = GetCondition()->GetGridCutModeDir(i);
		angtaper = dAngle[0];
		if(dirmode != PATH_MODE_FOREWAD)
		{
			if(dAngle[0] != 0)
				angtaper = -dAngle[0];
		}

//			GetCondition()->SetGridTaperAngle(i,angtaper);
		pEle = GetAtIndi(i,0);
		while(pEle)
		{
			if(pEle->GetApproachType())
				break;
			pEle = pEle->m_pNext;
		}
		if(GetCondition()->GetEjectCut_Mode(i) == EJECT_TAPER)
		{
			pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);
			angtaper = dAngle[0];
			if(dirmode != PATH_MODE_FOREWAD)
			{
				if(dAngle[0] != 0)
					angtaper = -dAngle[0];
			}
			pEle->SetTaperAngle(angtaper);
			pEle = pEle->m_pNext;
			int j = 0;
			double angOld = pEle->GetAngle(TRUE);
			double ang;
			while(pEle)
			{
				if(pEle->GetApproachType())
					break;

				pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);

				ang = pEle->GetAngle(TRUE);
				if(fabs(ang-angOld) > ZERO)
				{
					j++;
					angOld = ang;
				}
				angtaper = dAngle[j];
				if(dirmode != PATH_MODE_FOREWAD)
				{
					if(dAngle[j] != 0)
						angtaper = -dAngle[j];
				}
				if((j == 1) || (j == 3))
				{
/*					if(GetCondition()->GetEjectMode() == NO_EJECT_B)
					{
						CDraw * pOff;
						double ang;
						double lng;
						ang = GetCondition()->GetTaperEndHt();
						lng = (-GetCondition()->GetTaperHt()) * tan(ang*PI_RAD);
						pOff = pEle->Offset(lng);
						pEle->ReplaceElement(pOff);
						pEle->SetTaperAngle(ang);
					}
					else
*/
					pEle->SetTaperAngle(angtaper);
				}
				else
					pEle->SetTaperAngle(angtaper);
				pEle = pEle->m_pNext;
			}
		}
		else
		{  // No_Taper
			pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);
/*			angtaper = dAngle[0];
			if(dirmode != PATH_MODE_FOREWAD)
			{
				if(dAngle[0] != 0)
					angtaper = -dAngle[0];
			}
			pEle->SetTaperAngle(angtaper);
			pEle->SetColor(225);
*/
			pEle = pEle->m_pNext;
			int j = 0;
			double angOld = pEle->GetAngle(TRUE);
			CDPoint ptInt;
			while(pEle)
			{
				if(pEle->GetApproachType())
				{
					ptInt = pEle->m_pReverse->Intersect(pEle,pEle->GetXYPoint(FALSE),TRUE);
					pEle->m_pReverse->SetXYPoint(ptInt);
					pEle->SetXYPoint(ptInt,FALSE);
					pEle->SetColor(225);
					break;
				}
				pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);
				pEle->SetTaperAngle(0);
				angtaper = dAngle[j];
				CDraw * pOff;
				double lng;
				switch(j)
				{
					case 0:
					case 4:
					{
//							int dirmode = GetCondition()->GetGridCutModeDir(i);
						lng = GetCondition()->GetEjectAppClearance();
						pOff = pEle->Offset(lng);
						pEle->ReplaceElement(pOff);
						angtaper = dAngle[j];
						if(dirmode != PATH_MODE_FOREWAD)
						{
							if(dAngle[0] != 0)
								angtaper = -dAngle[0];
						}
						pEle->SetTaperAngle(angtaper);
					}break;
					case 2:
					{
						lng = GetCondition()->GetEjectLength_Land() + GetCondition()->GetEjectLandClearance();
						pOff = pEle->Offset(lng);
						pEle->ReplaceElement(pOff);
					}break;
					case 3:
					{
						lng = GetCondition()->GetEjectSideClearance();
						pOff = pEle->Offset(lng);
						pEle->ReplaceElement(pOff);
						if(bFirst == true)
						{
							pPause = new CCl_Ele(pEle);
							pPause->SetColor(COLOR_YELLOW);
							pPause->SetCLType(INSERT_STOP_PAUSE);
							pPause->SetPause(STR_STOP_PAUSE);
							ptInt = pEle->GetPre()->Intersect(pPause,pPause->GetXYPoint(FALSE),TRUE);
							pEle->GetPre()->SetXYPoint(ptInt);
							pPause->SetXYPoint(ptInt,FALSE);

							double wd;
							if(GetCondition()->GetTaperHt() < GetCondition()->GetTaperEndHt())
							{
								double ang = tan(g_d2r(GetCondition()->GetEjectAngle_0()));
								wd = ang * (fabs(GetCondition()->GetTaperHt() - GetCondition()->GetTaperEndHt()));
								wd -= (GetCondition()->GetEject_lng_Pause() + GetCondition()->GetEjectLength_Land());
							}
							else
							{
								wd = fabs(GetCondition()->GetEjectLength_Land()) -  GetCondition()->GetEject_lng_Pause();
							}
							CDPoint pt = pPause->GetPointLength(wd,TRUE);
							pPause->SetXYPoint(pt);

							pEle->GetPre()->Insert(pPause);
							pEle->SetXYPoint(pt,FALSE);
							bFirst = false;
							}
					}break;
					default:
					{
						lng = GetCondition()->GetEjectSideClearance();
						pOff = pEle->Offset(lng);
						pEle->ReplaceElement(pOff);
					}break;
				}
				if(pPause)
				{
					pEle->SetColor(225);
					j++;
					pPause = NULL;
				}
				else
				{
					ptInt = pEle->m_pReverse->Intersect(pEle,pEle->GetXYPoint(FALSE),TRUE);
					pEle->m_pReverse->SetXYPoint(ptInt);
					pEle->SetXYPoint(ptInt,FALSE);
					pEle->SetColor(225);
					j++;
				}
				pEle = pEle->m_pNext;
			}
		}
	}
	return true;
}

BOOL CCl_Group::PLine2CL(CPolyLine * pLine,CDPoint * ptStart,CDPoint * ptSelect)
{
	BOOL rt = TRUE;
	BOOL bForward = TRUE;

	int ipath	= GetCondition()->GetTurnType();
	CDraw * pHead,*pDrawStart,*pDrawEnd;
	pDrawStart=pDrawEnd=NULL;
	CDPoint ptNear,ptFar,ptEnd;
	double lng;
	pHead = pLine->FindPerpendicular(*ptSelect,ptNear,lng);
	if(GetCondition()->GetPathType() == PATH_PUNCH_JOIN)
	{
		pHead->GetPerpendicular(*ptStart,ptNear,lng);
		double ang;
		CLine line;
		CDPoint ptInt;
		ELEMENT ele;
		line.SetPoint(*ptStart);
		line.SetPoint(ptNear,FALSE);
		ang = fabs(g_GetAngleJoinCutApp());
		if(GetCondition()->GetTurnType() == TURN_LEFT)
			ang = -ang;
		ang *= PI_RAD;

		line.Rotate(*ptStart,ang);
		line.Intersection(pHead,ptNear,ptNear,ele);
	}
	else if(pHead->GetPerpendicular(*ptStart,ptNear,lng) == FALSE)
		ptNear = pHead->GetMiddlePoint();

	if(pHead->GetShapeType() == ENT_LINE)
	{
		ptFar = ((CLine*)pHead)->GetDirectionTool(ipath,*ptStart,ptNear,ptEnd);
		pDrawStart = pHead->CreateEle();
		pDrawStart->SetPoint(ptNear);
		pDrawStart->SetPoint(ptFar,FALSE);

		pDrawEnd = pHead->CreateEle();
		pDrawEnd->SetPoint(ptEnd);
		pDrawEnd->SetPoint(ptNear,FALSE);
	}
	else if(pHead->GetShapeType() == ENT_ARC)
	{
		BOOL bstart = ((CArc*)pHead)->GetDirectionTool(ipath,*ptStart,ptNear,ptFar,ptEnd);
		if(pHead->GetDir() == bstart)
		{
			pDrawStart = pHead->CreateEle();
			pDrawStart->SetPoint(ptNear,TRUE);
			pDrawEnd = pHead->CreateEle();
			pDrawEnd->SetPoint(ptNear,FALSE);
		}
		else
		{
			pDrawStart = pHead->CreateEle();
			pDrawStart->SetPoint(ptNear,FALSE);
			pDrawStart->SwapData();
			pDrawEnd = pHead->CreateEle();
			pDrawEnd->SetPoint(ptNear,TRUE);
			pDrawEnd->SwapData();
		}
	}
	else
		return FALSE;

	if(ptFar.Length(pHead->GetPoint()) < ptFar.Length(pHead->GetPoint(FALSE)))
		bForward = FALSE;

	BOOL bFirst = FALSE;
	if(pHead == pLine->GetHead())
		bFirst = TRUE;
	CDPoint ptOld;
	int Gtype;
	int color = GetColor();
	CCl_Ele * pAdd;

	ptOld = ptNear;

	pAdd = new CCl_Ele(pDrawStart,ptOld);
	pAdd->SetColor(color);
	pAdd->SetMoveType();
  ptOld = pAdd->FarPoint(&ptOld,Gtype);
	Add(pAdd);

	if(bForward)
	{ // 왼쪽으로 연결
		CDraw * pNext = pHead->m_pNext;
		while(pNext)
		{
			pAdd = new CCl_Ele(pNext,ptOld);
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			Add(pAdd);
			pNext = pNext->m_pNext;
		}
		pNext = pLine->GetHead();
		while(pNext != pHead)
		{
			pAdd = new CCl_Ele(pNext,ptOld);
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			Add(pAdd);
			pNext = pNext->m_pNext;
		}
	}
	else
	{  // 오른쪽으로 연결
		CDraw * pPre = pHead->m_pPre;
		while(pPre)
		{
			pAdd = new CCl_Ele(pPre);
			pAdd->GetElement()->SwapData();
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			Add(pAdd);
			pPre = pPre->m_pPre;
		}
		pPre = pLine->GetTail();
		while(pPre != pHead)
		{
			if((pPre->GetShapeType() == ENT_LINE) || (pPre->GetShapeType() == ENT_ARC))
			{
				pAdd = new CCl_Ele(pPre);
				pAdd->GetElement()->SwapData();
				pAdd->SetMoveType();
				ptOld = pAdd->FarPoint(&ptOld,Gtype);
				pAdd->SetColor(color);
				Add(pAdd);
			}
			else if((pPre->GetShapeType() == ENT_LWPOLYLINE) || (pPre->GetShapeType() == ENT_POLYLINE))
			{
				CDraw * pSub;
				pSub = ((CPolyLine*)pPre)->GetHead();
				while(pSub)
				{
					pAdd = new CCl_Ele(pSub);
					pAdd->GetElement()->SwapData();
					pAdd->SetMoveType();
					ptOld = pAdd->FarPoint(&ptOld,Gtype);
					pAdd->SetColor(color);
					Add(pAdd);
					pSub = pSub->m_pNext;
				}
			}
			pPre = pPre->m_pPre;
		}
	}
	pAdd = new CCl_Ele(pDrawEnd);
	pAdd->SetColor(color);
	pAdd->SetMoveType();
  ptOld = pAdd->FarPoint(&ptOld,Gtype);
	Add(pAdd);

	delete pDrawStart;
	delete pDrawEnd;

	return rt;
}

BOOL CCl_Group::RepleacePLine2CL(CPolyLine * pLine,CDPoint * ptStart,CDPoint * ptSelect)
{
	BOOL rt = TRUE;
	BOOL bForward = TRUE;

	int ipath	= GetCondition()->GetTurnType();
	CDraw * pHead,*pDrawStart,*pDrawEnd;
	pDrawStart=pDrawEnd=NULL;
	CDPoint ptNear,ptSt,ptEnd;
	double lng;
	pHead = pLine->FindPerpendicular(*ptSelect,ptNear,lng);
	if(GetCondition()->GetPathType() == PATH_PUNCH_JOIN)
	{
		pHead->GetPerpendicular(*ptStart,ptNear,lng);
		double ang;
		CLine line;
		CDPoint ptInt;
		ELEMENT ele;
		line.SetPoint(*ptStart);
		line.SetPoint(ptNear,FALSE);
		ang = fabs(g_GetAngleJoinCutApp());
		if(GetCondition()->GetTurnType() == TURN_LEFT)
			ang = -ang;
		ang *= PI_RAD;

		line.Rotate(*ptStart,ang);
		line.Intersection(pHead,ptNear,ptNear,ele);
	}
	else if(pHead->GetPerpendicular(*ptStart,ptNear,lng) == FALSE)
		ptNear = pHead->GetMiddlePoint();

	if((pHead->GetShapeType() == ENT_LINE) || (pHead->GetShapeType() == ENT_ARC))
	{
		ptSt = pHead->GetPoint();
		ptEnd = pHead->GetPoint(FALSE);
		pDrawStart = pHead->CreateEle();
		pDrawStart->SetPoint(ptNear);
		pDrawStart->SetPoint(ptEnd,FALSE);

		pDrawEnd = pHead->CreateEle();
		pDrawEnd->SetPoint(ptSt);
		pDrawEnd->SetPoint(ptNear,FALSE);
	}
	else
		return FALSE;

	BOOL bFirst = FALSE;
	if(pHead == pLine->GetHead())
		bFirst = TRUE;
	CDPoint ptOld;
	int Gtype;
	int color = GetColor();
	CCl_Ele * pAdd;

	ptOld = ptNear;

	pAdd = new CCl_Ele(pDrawStart,ptOld);
	pAdd->SetColor(color);
	pAdd->SetMoveType();
  ptOld = pAdd->FarPoint(&ptOld,Gtype);
	Add(pAdd);

	if(bForward)
	{ // 왼쪽으로 연결
		CDraw * pNext = pHead->m_pNext;
		while(pNext)
		{
			pAdd = new CCl_Ele(pNext,ptOld);
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			Add(pAdd);
			pNext = pNext->m_pNext;
		}
		pNext = pLine->GetHead();
		while(pNext != pHead)
		{
			pAdd = new CCl_Ele(pNext,ptOld);
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			Add(pAdd);
			pNext = pNext->m_pNext;
		}
	}
	else
	{  // 오른쪽으로 연결
		CDraw * pPre = pHead->m_pPre;
		while(pPre)
		{
			pAdd = new CCl_Ele(pPre);
			pAdd->GetElement()->SwapData();
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			Add(pAdd);
			pPre = pPre->m_pPre;
		}
		pPre = pLine->GetTail();
		while(pPre != pHead)
		{
			pAdd = new CCl_Ele(pPre);
			pAdd->GetElement()->SwapData();
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			Add(pAdd);
			pPre = pPre->m_pPre;
		}
	}
	pAdd = new CCl_Ele(pDrawEnd);
	pAdd->SetColor(color);
	pAdd->SetMoveType();
  ptOld = pAdd->FarPoint(&ptOld,Gtype);
	Add(pAdd);

	delete pDrawStart;
	delete pDrawEnd;

	return rt;
}

void CCl_Group::OriginData2PolyLine(CPolyLine * pLine)
{
	CCl_Ele * pEle;
	pEle = m_pHead;
	while(pEle)
	{
		pLine->AddVertex(pEle->m_pEle);
		pEle->m_pEle = NULL;
		pEle = pEle->m_pNext;
	}
	if((GetCutType() == CIRCLE_CUT) || (GetCutType() == CLOSE_CUT))
		pLine->SetClosed(TRUE);
}

void CCl_Group::WaterReposition(CDPoint *pt)
{
	CPolyLine * pLine;
	int n = m_pArrIndiEle->GetSize();
	for (int i=0; i<n; i++)
	{
		delete (CCl_Ele *)m_pArrIndiEle->GetAt(i);
	}
	m_pArrIndiEle->RemoveAll();

	pLine = new CPolyLine();
	OriginData2PolyLine(pLine);
	pLine->MurgeTail();
	delete m_pHead;
	m_pHead = NULL;

	RepleacePLine2CL(pLine,pt,pt);
	SetHomeStartPoint(*pt);
	SetHomeEndPoint(*pt);
	delete pLine;
}
