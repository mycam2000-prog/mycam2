#include "StdAfx.h"

#include "arc.h"
#include "line.h"
#include "circle.h"
#include "insert.h"
#include "mymtext.h"
#include "solid.h"
#include "ellipse.h"
#include "spline_nurbs.h"
#include "Polyline.h"
#include "lwPolyline.h"
#include "DrawLinkProperty.h"
#include "uni2ansi.h"
#include "global_draw.h"

#include "..\Interface\VC\messagedef.h"

////////////////////////////////////////////////////////////////////////////
///////
////// CPolyLine
////////////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CPolyLine,CObject,1)
CPolyLine::CPolyLine(void)
{
	m_pHead = m_pTail = NULL;
	m_nFlag = 0;
	SetShapeType(ENT_POLYLINE);
	m_pHead = m_pTail = NULL;
	m_nVertex = 0;
}

CPolyLine::CPolyLine(UINT n)
{
	m_pHead = m_pTail = NULL;
	m_nFlag = 0;
	SetShapeType(ENT_POLYLINE);
	m_nVertex = n;
}

CPolyLine::CPolyLine(int col,int layer)
{
	m_pHead = m_pTail = NULL;
	m_nFlag = 0;
	SetShapeType(ENT_POLYLINE);
	m_nVertex = 0;
	SetLayer(layer);
	SetColor(col);
}

CPolyLine::CPolyLine(VIEW * pView)
{
	m_pHead = m_pTail = NULL;
	m_nFlag = 0;
	SetShapeType(ENT_POLYLINE);
	m_nVertex = 0;
	SetProperty(pView);
}

CPolyLine::~CPolyLine(void)
{
	RemoveAll();
//	delete m_pHead;
}

void CPolyLine::RemoveAll()
{
	CDraw * pDraw;
	while(m_pHead)
	{
		pDraw = m_pHead;
		m_pHead = m_pHead->m_pNext;
		pDraw->m_pNext = pDraw->m_pPre = NULL;
		delete pDraw;
	}
	m_pHead = NULL;
//	delete m_pHead;
}
void CPolyLine::SetCountinue(BOOL bok)
{
	m_nFlag = m_nFlag & 0x100;
	bok = bok << 8;
	m_nFlag += bok;
}
BOOL CPolyLine::IsCountinued()
{
	return (m_nFlag & 0x100) ? TRUE : FALSE;
}

void CPolyLine::SetClosed(BOOL bok)
{
	m_nFlag = m_nFlag &0x100;
	m_nFlag |= bok;
}
BOOL CPolyLine::IsClosed()
{
	BOOL rt = (m_nFlag & 1) ? TRUE : FALSE;
	if(rt == FALSE)
	{
		rt = IsCloseElement();
	}
	return rt;
}

BOOL CPolyLine::IsCloseElement()
{
	BOOL rt = FALSE;
	CDPoint pts,pte;
	if(m_nVertex <= 1)
		rt = FALSE;
	else
	{
		pts = GetHead()->GetPoint();
		pte = GetTail()->GetPoint(FALSE);
		if(pts.Length(pte) < ZERO_TOL)
			rt = TRUE;
	}
	return rt;
}


void CPolyLine::MurgeTail()
{
	if(IsClosed() != TRUE) return;
	CDraw * pTail;
	CDPoint ptStart;
	pTail = GetTail();
	ptStart = pTail->GetPoint();
	GetHead()->SetPoint(ptStart,TRUE);
	m_pTail = m_pTail->m_pPre;
	m_pTail->m_pNext = NULL;

	pTail->m_pPre = NULL;
	delete pTail;
	m_nVertex--;
}

void CPolyLine::MoveRect(double x,double y,double z)
{
	m_pRect->top += y;
	m_pRect->bottom += y;
	m_pRect->left += x;
	m_pRect->right += x;
	CDraw * pEle;
	pEle = GetHead();
	while(pEle)
	{
		pEle->MoveRect(x,y,z);
		pEle = pEle->m_pNext;
	}
}

void CPolyLine::SetRect()
{
	m_pRect->bottom = m_pRect->left = DBL_MAX;
	m_pRect->right = m_pRect->top = -DBL_MAX;

	CDraw * pDraw;
	pDraw = GetHead();
	while(pDraw)
	{
		pDraw->SetRect();
		m_pRect->top = __max(m_pRect->top, pDraw->GetRect()->top);
		m_pRect->left = __min(m_pRect->left, pDraw->GetRect()->left);
		m_pRect->bottom = __min(m_pRect->bottom, pDraw->GetRect()->bottom);
		m_pRect->right = __max(m_pRect->right, pDraw->GetRect()->right);
		pDraw = pDraw->m_pNext;
	}
}

void CPolyLine::SetRectAll()
{
	m_pRect->bottom = m_pRect->left = DBL_MAX;
	m_pRect->right = m_pRect->top = -DBL_MAX;

	CDraw * pDraw;
	pDraw = GetHead();
	while(pDraw)
	{
		pDraw->SetRect();
		m_pRect->top = __max(m_pRect->top, pDraw->GetRect()->top);
		m_pRect->left = __min(m_pRect->left, pDraw->GetRect()->left);
		m_pRect->bottom = __min(m_pRect->bottom, pDraw->GetRect()->bottom);
		m_pRect->right = __max(m_pRect->right, pDraw->GetRect()->right);
		pDraw = pDraw->m_pNext;
	}
}

CDraw * CPolyLine::MakeCircle()
{
	CDraw * pDraw = NULL;
	CDraw * pEle = m_pHead;
	CDPoint pt1,pt2,pt3,ptCen;
	double r1,r2;
	pt1 = pEle->GetPoint();
	pt2 = pEle->GetPoint(FALSE);
	if(pEle->m_pNext)
	{
		pt3 = pEle->m_pNext->GetPoint(FALSE);
		g_GetCircle3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt3.x,pt3.y,ptCen.x,ptCen.y,r1);
	}
	else
		return NULL;

	while(pEle->m_pNext)
	{
		pt3 = pEle->m_pNext->GetPoint(FALSE);
		g_GetCircle3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt3.x,pt3.y,ptCen.x,ptCen.y,r2);
		if(fabs(r1-r2) < ZERO)
		{
			pt1 = pt2;
			pt2 = pt3;
			pEle = pEle->m_pNext;
		}
		else
			return NULL;
	}
	pDraw = new CCircle(ptCen,r1);
	return pDraw;
}

CDraw * CPolyLine::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CPolyLine();
	pDraw->Duplicate(this);
	return pDraw;
}

BOOL CPolyLine::Extrusion(double * pExt)
{
	BOOL rt = TRUE;
	double ex,ey,ez;
	ex = pExt[0];
	ey = pExt[1];
	ez = pExt[2];
	if((fabs(ex - 0) < ZERO) && (fabs(ey - 0) < ZERO) && (ez >= 0))
	{
		rt =TRUE;
	}
	else if((fabs(ex - 0) < ZERO) && (fabs(ey - 0) < ZERO) && (ez < 0))
	{
		Mirror(CDPoint(0,0),CDPoint(0,10));
		rt =TRUE;
	}
	else
		rt =FALSE;
	return rt;
}

void CPolyLine::MoveMatrix(SGLMatrix44 * pMat)
{
	CDraw * pEle = m_pHead;
	CDPoint pt1,pt2;
	while(pEle)
	{
		pt1 = pEle->GetPoint();
		pt2 = pEle->GetPoint(FALSE);
		pt1 = pMat->operator*(pt1);
		pt2 = pMat->operator*(pt2);
		pEle->SetPoint(pt1);
		pEle->SetPoint(pt2,FALSE);
		pEle = pEle->m_pNext;
	}
}
void CPolyLine::Move(CDPoint pt)
{
	Move(pt.x,pt.y);
}

BOOL CPolyLine::Reverse()
{
	CDraw * pEle;;
	CDraw * pTail = m_pTail;
	CDraw * pHead = GetAt(0);
	pEle = m_pTail;
	while(pEle)
	{
		pEle->m_pNext = pEle->m_pPre;
		pEle = pEle->m_pNext;
	}

	pEle = m_pTail;
	while(pEle->m_pNext)
	{
		pEle->m_pNext->m_pPre = pEle;
		pEle->SwapData();

		pEle = pEle->m_pNext;
	}
	m_pTail = pEle;
	m_pTail->SwapData();
	m_pHead = pTail;
	m_pHead->m_pPre = NULL;
	return TRUE;
}


void CPolyLine::Move(double x,double y,double z)
{
	if((x == 0) && (y == 0))return;
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->Move(x,y,z);
//		pEle->MoveRect(x,y,z);
		pEle = pEle->m_pNext;
	}
}
void CPolyLine::Rotate(CDPoint ptCen,double ang)
{
	if(ang == 0) return;
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->Rotate(ptCen,ang);
		pEle->SetRect();
		pEle = pEle->m_pNext;
	}
}

void CPolyLine::Mirror(CDPoint pt1,CDPoint pt2)
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->Mirror(pt1,pt2);
		pEle->SetRect();
		pEle = pEle->m_pNext;
	}
	SetRect();
}
void CPolyLine::Scale(CDPoint ptbase,double sx,double sy)
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->Scale(ptbase,sx,sy);
		pEle->SetRect();
		pEle = pEle->m_pNext;
	}
	SetRect();
}
BOOL CPolyLine::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	BOOL rt = FALSE;
	CDPoint ip;
	if(DetectRectIn(min,max) == TRUE)
		return TRUE;
	CDPoint pt1,pt2,ptint;
	CLine line;
	pt1 = min;
	pt2 = CDPoint(min.x,max.y);
	line.SetOriginPoint(pt2);
	line.SetEndPoint(pt1);
	if(IntersectionBOth(&line,pt1,ptint))
		return TRUE;

	pt1 = CDPoint(min.x,max.y);
	pt2 = max;
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	if(IntersectionBOth(&line,pt1,ptint))
		return TRUE;

	pt1 = max;
	pt2 = CDPoint(max.x,min.y);
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	if(IntersectionBOth(&line,pt1,ptint))
		return TRUE;
	pt1 = CDPoint(max.x,min.y);
	pt2 = min;
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	if(IntersectionBOth(&line,pt1,ptint))
		return TRUE;

	return rt;
}

BOOL CPolyLine::IsIn(CDPoint v)
{
	BOOL rt=0;
	CLine left,right;
	CDPoint ptInt;
	right.SetPoint(CDPoint(1e10,v.y));
	right.SetPoint(v,FALSE);
	left.SetPoint(CDPoint(-1e10,v.y),FALSE);
	left.SetPoint(v);
	CDraw * pEle = m_pHead;
	int nol,nor,c,d;
	nol = nor = 0;
	while(pEle)
	{
		if(left.IntersectionBOth(pEle,v,ptInt) == TRUE)
			nol++;
		if(right.IntersectionBOth(pEle,v,ptInt) == TRUE)
			nor++;
		pEle = pEle->m_pNext;
	}
	c = nol % 2;
	d = nor % 2;
	rt = c|d;
	return rt;
}

BOOL CPolyLine::IsPtOn(CDPoint v)
{
	BOOL rt=0;
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		if(pEle->IsPtOn(v))
		{
				return TRUE;
		}
		pEle = pEle->m_pNext;
	}
	return rt;
}

BOOL CPolyLine::IsPtOnLine(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt=0;
	CDraw * pEle = m_pHead;
	double lngmin;
	lng = 1e30;
	CDPoint ptNear;
	while(pEle)
	{
		if(pEle->IsPtOnLine(v,ptNear,lngmin))
		{
TRACE(_T("CPolyLine::IsPtOnLin lng %0.3f\n"),lngmin);
			if(lngmin < lng)
			{
				lng = lngmin;
				ip = ptNear;
				rt = TRUE;
			}
		}
		pEle = pEle->m_pNext;
	}
	return rt;
}

CDPoint CPolyLine::Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
	int rt=0;
	CDPoint ptTemp;
	ELEMENT eleTemp;
	int k;
	double lng,lngmin;
	lngmin = 1e5;
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		k = pDraw->Intersection(pEle,ptPick,ptTemp,eleTemp);
		pEle = pEle->m_pNext;
		if(k == 1)
		{
			lng = ptPick.Length(ptTemp);
			if(lng < lngmin)
			{
TRACE(_T("CPolyLine::Intersection lng %0.3f\n"),lng);
			}
		}
	}
	return rt;
}
int CPolyLine::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	CDPoint ptTemp;
	ELEMENT eleTemp;
	int k;
	double lng,lngmin;
	lngmin = 1e5;
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		k = pDraw->Intersection(pEle,ptPick,ptTemp,eleTemp);
		pEle = pEle->m_pNext;
		if(k == 1)
		{
			lng = ptPick.Length(ptTemp);
			if(lng < lngmin)
			{
TRACE(_T("CPolyLine::Intersection lng %0.3f\n"),lng);
				ele = eleTemp;
				ptInt = ptTemp;
				lngmin = lng;
				rt = 1;
			}
		}
	}
	return rt;
}

BOOL CPolyLine::IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt)
{
	BOOL rt=0;
	CDPoint ptTemp;
	ELEMENT eleTemp;
	int k;
	double lngmin;
	lngmin = 1e5;
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		k = pDraw->Intersection(pEle,ptPick,ptTemp,eleTemp);
		if(k > 0)
		{
			rt = (pDraw->IsPtOn(eleTemp.Strp) & pEle->IsPtOn(eleTemp.Strp));
			if(rt == TRUE)
			{
				ptInt = eleTemp.Strp;
				return rt;
			}
			else
			{
				rt = (pDraw->IsPtOn(eleTemp.Endp) & pEle->IsPtOn(eleTemp.Endp));
				if(rt == TRUE)
				{
					ptInt = eleTemp.Endp;
					return rt;
				}
			}
		}
		pEle = pEle->m_pNext;
	}
	return FALSE;
}

CDraw * CPolyLine::Offset(double OffDist)
{
	CDraw * pEle,* pIndi;
	CPolyLine *pOff;
	pOff = new CPolyLine();
	memcpy(&pOff->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	pOff->m_nFlag = this->m_nFlag;

	pEle = GetHead();
	while(pEle)
	{
		pIndi = pEle->Offset(OffDist);
		pOff->AddVertex(pIndi);
		pEle = pEle->m_pNext;
	}

	pEle = pOff->GetHead();
	int rt;
	CDPoint pt1,ptint;
	ELEMENT ele;
	while(pEle->m_pNext)
	{
		pt1 = pEle->GetPoint(FALSE);
		rt = pEle->Intersection(pEle->m_pNext,pt1,ptint,ele);
		if(rt == 1)
		{
			pEle->SetPoint(ptint,FALSE);
			pEle->m_pNext->SetPoint(ptint,TRUE);
		}
		else if(rt == 2)
		{
			pEle->SetPoint(ptint,FALSE);
			pEle->m_pNext->SetPoint(ptint,TRUE);
		}
		pEle = pEle->m_pNext;
		pt1 = pEle->GetPoint();
	}
	if(pOff->IsClosed() == TRUE)
	{
		CDraw * pFirst = pOff->GetHead();
		pt1 = pEle->GetPoint(FALSE);
		rt = pEle->Intersection(pFirst,pt1,ptint,ele);
		if(rt == 1)
		{
			pEle->SetPoint(ptint,FALSE);
			pFirst->SetPoint(ptint,TRUE);
		}
		else if(rt == 2)
		{
			pEle->SetPoint(ptint,FALSE);
			pFirst->SetPoint(ptint,TRUE);
		}
	}
	pOff->SetRect();
	return pOff;
}

void CPolyLine::OffsetSelf(double OffDist)
{
	CDraw * pEle;
	pEle = GetHead();
	while(pEle)
	{
		switch(pEle->GetShapeType())
		{
			case ENT_LINE:((CLine*)pEle)->OffsetSelf(OffDist);break;
			case ENT_ARC:((CArc*)pEle)->OffsetSelf(OffDist);break;
		}
		pEle = pEle->m_pNext;
	}

	pEle = GetHead();
	int rt;
	CDPoint pt1,ptint;
	ELEMENT ele;
	while(pEle->m_pNext)
	{
		pt1 = pEle->GetPoint(FALSE);
		rt = pEle->Intersection(pEle->m_pNext,pt1,ptint,ele);
		if(rt == 1)
		{
			pEle->SetPoint(ptint,FALSE);
			pEle->m_pNext->SetPoint(ptint,TRUE);
		}
		else if(rt == 2)
		{
			pEle->SetPoint(ptint,FALSE);
			pEle->m_pNext->SetPoint(ptint,TRUE);
		}
		pEle = pEle->m_pNext;
		pt1 = pEle->GetPoint();
	}
	if(IsClosed() == TRUE)
	{
		CDraw * pFirst = GetHead();
		pt1 = pEle->GetPoint(FALSE);
		rt = pEle->Intersection(pFirst,pt1,ptint,ele);
		if(rt == 1)
		{
			pEle->SetPoint(ptint,FALSE);
			pFirst->SetPoint(ptint,TRUE);
		}
		else if(rt == 2)
		{
			pEle->SetPoint(ptint,FALSE);
			pFirst->SetPoint(ptint,TRUE);
		}
	}
	SetRect();
	return;
}

CDraw * CPolyLine::Offset(CDPoint ptBase,double OffDist)
{
	double lng,ang,ang1;
	CDPoint pt1;
	CDraw * pEle,* pIndi;
	pEle = FindPerpendicular(ptBase,pt1,lng);
	if(pEle == NULL) return NULL;
	CPolyLine *pOff;
	pOff = new CPolyLine();
	memcpy(&pOff->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	pOff->m_nFlag = this->m_nFlag;
	ang1 = pt1.Angle(ptBase);
	if(pEle->GetShapeType() == ENT_ARC)
	{
		lng = pEle->GetCenterPoint().Length(ptBase);
		if(lng > ((CArc*)pEle)->GetRadius())
		{
			if(((CArc*)pEle)->GetDir() == DIR_CCW)
			{
				OffDist = 0 - OffDist;
			}
		}
		else
		{
			if(((CArc*)pEle)->GetDir() == DIR_CW)
			{
				OffDist = 0 - OffDist;
			}
		}
	}
	else
	{
		ang = pEle->GetAngle();
		ang = g_BetweenAng(ang,ang1);
		if(ang > PI)
			OffDist = -OffDist;
	}
	pEle = GetHead();
	pt1 = pEle->IsPtOnLine(ptBase,pt1,ang);
	while(pEle)
	{
		pIndi = pEle->Offset(OffDist);
		pOff->AddVertex(pIndi);
		pEle = pEle->m_pNext;
	}

	pEle = pOff->GetHead();
	int rt;
	CDPoint ptint;
	ELEMENT ele;
	while(pEle->m_pNext)
	{
		pt1 = pEle->GetPoint(FALSE);
		rt = pEle->Intersection(pEle->m_pNext,pt1,ptint,ele);
/*		if(rt == 1)
		{
			pEle->SetPoint(ptint,FALSE);
			pEle->m_pNext->SetPoint(ptint,TRUE);
		}
		else if(rt == 2)
		{
			pEle->SetPoint(ptint,FALSE);
			pEle->m_pNext->SetPoint(ptint,TRUE);
		}
*/
		pEle->SetPoint(ptint,FALSE);
		pEle->m_pNext->SetPoint(ptint,TRUE);
		pEle = pEle->m_pNext;
		pt1 = pEle->GetPoint();
	}
	if(pOff->IsClosed() == TRUE)
	{
		CDraw * pFirst = pOff->GetHead();
		pt1 = pEle->GetPoint(FALSE);
		rt = pEle->Intersection(pFirst,pt1,ptint,ele);
/*		if(rt == 1)
		{
			pEle->SetPoint(ptint,FALSE);
			pFirst->SetPoint(ptint,TRUE);
		}
		else if(rt == 2)
		{
			pEle->SetPoint(ptint,FALSE);
			pFirst->SetPoint(ptint,TRUE);
		}
*/
		pEle->SetPoint(ptint,FALSE);
		pFirst->SetPoint(ptint,TRUE);
	}
	pOff->SetRect();
	return pOff;
}

void CPolyLine::ResetLink(CDraw * pStart,CDraw * pEnd)
{
	CDraw * pTail,*pHead;
	pHead = m_pHead;
	m_pHead = pStart;
	m_pHead->m_pPre = NULL;
	pTail = pStart;
	while(pTail->m_pNext)
	{
		if(pTail->m_pNext == pEnd)
			break;
		pTail = pTail->m_pNext;
	}
	if(pTail->m_pNext == NULL)
	{
		pTail->m_pNext = pHead;
		pHead->m_pPre = pTail;
		m_pTail = pEnd;
		m_pTail->m_pNext = NULL;
	}
	else
	{
		m_pTail = pEnd;
		m_pTail->m_pNext = NULL;
	}
}

bool CPolyLine::Fillet(CDraw * pEle,CDPoint pt,double rad)
{
	bool rt=true;
	CDPoint s,e;
	s = pEle->GetPoint();
	e = pEle->GetPoint(FALSE);
	CDraw * p2nd,*pFil;
	if(pt.Length(s) < pt.Length(e))
	{
		p2nd = pEle->m_pPre;
		if(p2nd == NULL)
		{
			if(IsClosed() == TRUE)
				p2nd = m_pTail;
			else
				return false;
		}
		s = pEle->GetPointLength(rad/10,TRUE);
		e = p2nd->GetPointLength(rad/10,FALSE);
		pFil = p2nd->Fillet(pEle,e,s,rad);
		if(pFil)
			Insert(p2nd,pFil);
		else
			rt = false;
	}
	else
	{
		p2nd = pEle->m_pNext;
		if(p2nd == NULL)
		{
			if(IsClosed() == TRUE)
				p2nd = m_pHead;
			else
				return false;
		}
		s = pEle->GetPointLength(rad/10,FALSE);
		e = p2nd->GetPointLength(rad/10,TRUE);
		pFil = pEle->Fillet(p2nd,s,e,rad);
		if(pFil)
			Insert(pEle,pFil);
		else
			rt = false;
	}
	return rt;
}

void CPolyLine::Extract(CDraw * pExt)
{
	CDraw * pPre;
	pPre = pExt->m_pPre;

	if(!pPre && !pExt->m_pNext)
	{  // single node
		m_pHead = m_pTail = NULL;
	}
	else if(!pPre)
	{  // first node
		pPre = pExt->m_pNext;
		m_pHead = pPre;
		m_pHead->m_pPre = NULL;
	}
	else if(!pExt->m_pNext)
	{ // first node
		pPre->m_pNext = NULL;
		m_pTail = pPre;
	}
	else
	{  // middle node
		pPre->m_pNext = pExt->m_pNext;
		pPre->m_pNext->m_pPre = pPre;
	}
	pExt->m_pNext = NULL;
	pExt->m_pPre = NULL;
}


void CPolyLine::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	CDraw * pEle = ((CPolyLine*)pDraw)->m_pHead;
	CDraw * pNew;
	m_nVertex = ((CPolyLine*)pDraw)->m_nVertex;
	while(pEle)
	{
		pNew = pEle->CreateEle();

		AddData(pNew);
		pEle = pEle->m_pNext;
	}
	m_nFlag = ((CPolyLine*)pDraw)->m_nFlag;
	SetRect();
}

void CPolyLine::Convert_LWPLine(CLWPolyLine * pline)
{
	pline->GetPolyLine()->nVertex = m_nVertex;
	pline->GetPolyLine()->Elevation = 0.;
	pline->GetPolyLine()->Flag = m_nFlag;
	CDraw * pDraw;
	CDPoint pt;
	pDraw = GetHead();
	while(pDraw)
	{
		pt = pDraw->GetPoint();
		pline->AddVertexPoint(&pt);
		pDraw = pDraw->m_pNext;
	}
}

void CPolyLine::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{
		int size = GetSize();
		CDraw * pDraw;
		ar << m_nVertex;
		ar << m_nFlag;
		pDraw = GetHead();
#ifdef _DEBUG
		if(size != m_nVertex)
		{
			CString str;
			str.Format(_T("PolyLine nothing %d"),pDraw->GetShapeType());
			AfxMessageBox(str);
		}
#endif
		while(pDraw)
		{
			ar << pDraw->GetShapeType();
#ifdef _DEBUG
			if((pDraw->GetShapeType() == ENT_POLYLINE) || (pDraw->GetShapeType() == ENT_LWPOLYLINE))
			{
					CString str;
					str.Format(_T("PolyLine nothing %d"),pDraw->GetShapeType());
					AfxMessageBox(str);
			}
#endif
			pDraw->Serialize(ar);
			pDraw = pDraw->m_pNext;
		}
	}
	else
	{
		// TODO: add loading code here
		int type;
		ar >> m_nVertex;
		ar >> m_nFlag;
		int size = GetSize();
		for(UINT i=0; i < m_nVertex;i++)
		{
			CDraw * pDraw;
			ar >> type;
TRACE(_T("<<<<<<<Polyline No %d Entity type =%d\n"),i,type);
			switch(type)
			{
				case ENT_SOLID: pDraw = new CSolid(); break;
				case ENT_POINT: pDraw = new CLinePoint(); break;
				case ENT_LINE:
					pDraw = new CLine(); 
					break;
				case ENT_ARC: 
					pDraw = new CArc(); 
					break;
				case ENT_TEXT: pDraw = new CMyText(); break;
				case ENT_MTEXT: pDraw = new CMyMText(); break;
				case ENT_INSERT: pDraw = new CInsert(); break;
				case ENT_SPLINE: pDraw = new CSpline_NURBS(); break;
				default:
					CString str;
					str.Format(_T("PolyLine nothing %d"),type);
					AfxMessageBox(str);
				break;
			}
			pDraw->Serialize(ar);
			AddData(pDraw);
		}
		SetRect();
	}
}


void CPolyLine::SetVertex(LPVOID pEntityData)
{
	int i;
	CDraw * pVertex;
	double x1, y1,bulge;
	double x2, y2;
	int size = ((PENTPOLYLINE)pEntityData)->nVertex;
	m_nFlag = ((PENTPOLYLINE)pEntityData)->Flag;
	for(i=size-1; i>0; i--)
	{
		bulge = ((PENTPOLYLINE)pEntityData)->pVertex[i].Bulge;
		if(bulge == 0)
		{
			x1 = ((PENTPOLYLINE)pEntityData)->pVertex[i].Point.x;
			x2 = ((PENTPOLYLINE)pEntityData)->pVertex[i-1].Point.x;
			y1 = ((PENTPOLYLINE)pEntityData)->pVertex[i].Point.y;
			y2 = ((PENTPOLYLINE)pEntityData)->pVertex[i-1].Point.y;
			pVertex = new CLine(CDPoint(x1,y1),CDPoint(x2,y2));
			pVertex->SetColor(this->GetColorNo());
			AddData(pVertex);
		}
		else
		{ // Bulge is greater than zero
			short int dir;
			double a1, d1, a2, sa,ea,mx,my,rad;
			CDPoint cx;
			x2 = ((PENTPOLYLINE)pEntityData)->pVertex[i].Point.x;
			x1 = ((PENTPOLYLINE)pEntityData)->pVertex[i-1].Point.x;
			y2 = ((PENTPOLYLINE)pEntityData)->pVertex[i].Point.y;
			y1 = ((PENTPOLYLINE)pEntityData)->pVertex[i-1].Point.y;
			g_MiddlePoint(x1,y1,x2,y2,mx,my);
			a1= g_vector(x2,y2,mx,my);
			d1 = g_dist(x2,y2,mx,my);
			a2 = (PI/2.) - (atan(bulge) * 2);
			rad= d1 / cos(a2);
			a2 += a1;
			g_polarRad(x2,y2,a2,rad,cx.x,cx.y);
			sa = cx.Angle(CDPoint(x2,y2));
			ea = cx.Angle(CDPoint(x1,y1));

			if(bulge > 0)
				dir = 1;
			else 
				dir = 0;
			pVertex = new CArc(this->GetColorNo(),0,cx,fabs(rad),sa,ea,dir);

/*
		if(bulge < 0)
//				g_swap(sa,ea,sa,ea);
	if(d1 > 9999.)
TRACE(_T("PlotLine cx(%0.3f,%0.3f),(mx(%0.3f,%0.3f),sa=%0.3f,ea=%0.3f,rad=%0.3f\n"),cx.x,cx.y,mx,my,sa,ea,d1);
			pVertex = new CArc(0,0,cx,fabs(d1),sa,ea,1);
*/
			AddData(pVertex);
		}
		pVertex->SetRect();
	}
	if(m_nFlag & POLYLINE_CLOSED)
	{
		double bulge = ((PENTPOLYLINE)pEntityData)->pVertex[i].Bulge;
		if(bulge ==0 )
		{
			double x1, y1;
			double x2, y2;
			x2 = ((PENTPOLYLINE)pEntityData)->pVertex[size-1].Point.x;
			x1 = ((PENTPOLYLINE)pEntityData)->pVertex[0].Point.x;
			y2 = ((PENTPOLYLINE)pEntityData)->pVertex[size-1].Point.y;
			y1 = ((PENTPOLYLINE)pEntityData)->pVertex[0].Point.y;
			pVertex = new CLine(CDPoint(x1,y1),CDPoint(x2,y2));
			pVertex->SetColor(this->GetColorNo());
			AddData(pVertex);
		}
		else
		{ // Bulge is greater than zero
			short int dir;
			double a1, d1, a2, sa,ea,mx,my;
			CDPoint cx;
			x2 = ((PENTPOLYLINE)pEntityData)->pVertex[0].Point.x;
			x1 = ((PENTPOLYLINE)pEntityData)->pVertex[size-1].Point.x;
			y2 = ((PENTPOLYLINE)pEntityData)->pVertex[0].Point.y;
			y1 = ((PENTPOLYLINE)pEntityData)->pVertex[size-1].Point.y;
			g_MiddlePoint(x1,y1,x2,y2,mx,my);
			a1= g_vector(x2,y2,mx,my);
			d1 = g_dist(x2,y2,mx,my);
			a2 = (PI/2.) - (atan(bulge) * 2);
			d1 = d1 / cos(a2);
			a2 += a1;
			g_polarRad(x2,y2,a2,d1,cx.x,cx.y);
			sa = cx.Angle(CDPoint(x2,y2));
			ea = cx.Angle(CDPoint(x1,y1));
			if(bulge > 0)
				dir = 1;
			else 
				dir = 0;
			pVertex = new CArc(0,0,cx,fabs(d1),sa,ea,dir);
			pVertex->SetColor(this->GetColorNo());
			AddData(pVertex);
		}
	}
	else
		m_nVertex--;

	SetRect();
}

BOOL CPolyLine::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	// Count vertices: each segment contributes start point, plus the tail end point
	int nVtx = 0;
	CDraw * p = GetHead();
	while(p) { nVtx++; p = p->m_pNext; }
	nVtx++; // tail endpoint

	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("LWPOLYLINE"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbPolyline"));
	_ftprintf( pFile, _T("%d\n%d\n"), 90, nVtx);
	_ftprintf( pFile, _T("%d\n%d\n"), 70, (GetFlag() & 1));
	_ftprintf( pFile, _T("%d\n%s\n"), 43, _T("0.0"));

	CDraw * pVertex = GetHead();
	while(pVertex)
	{
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 10,
			pVertex->GetPoint().x);
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, pVertex->GetPoint().y);
		if(pVertex->GetShapeType() == ENT_ARC)
		{
			double theta = ((CArc*)pVertex)->GetBetweenAng();
			double bulge = tan(theta/4.);
			if(((CArc*)pVertex)->GetDir() == 0)
				bulge = 0 - bulge;
			_ftprintf( pFile, _T("%d\n%0.16f\n"), 42, bulge);
		}
		pVertex = pVertex->m_pNext;
	}
	pVertex = GetTail();
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, pVertex->GetPoint(FALSE).x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, pVertex->GetPoint(FALSE).y);

	return TRUE;
}

void CPolyLine::AddGroup(CDrawLinkGroup * pGrp)
{
	m_pHead = pGrp->GetHead();
	m_pTail = pGrp->GetTail();
	SetCount();
}

void CPolyLine::SetTail(CDraw * pDraw)
{
	if(pDraw == NULL)
	{
		if(m_pHead == NULL)
			m_pTail = NULL;
	}
	else
	{
		m_pTail = pDraw;
		m_pTail->m_pNext = NULL;
	}
}

void CPolyLine::SetHead(CDraw * pDraw)
{
	m_pHead = pDraw;
	if(m_pHead)
		m_pHead->m_pPre = NULL;
}


void CPolyLine::SetHeadMerge()
{
	CDraw * pDraw;
	pDraw = m_pHead;
	pDraw->m_pPre = m_pTail;
	m_pTail->m_pNext = pDraw;
	m_pHead = NULL;
	SetCount();
}

void CPolyLine::AddData(CDraw * pDraw,BOOL bSplit)
{
	pDraw->m_pNext = NULL;
	if((pDraw->GetShapeType() == ENT_POLYLINE) && (bSplit == TRUE))
	{
		CDraw * pHead,* pTail;
		pHead = ((CPolyLine*)pDraw)->GetAt(0);
		pTail = ((CPolyLine*)pDraw)->GetTail();
		if(m_pHead == NULL)
		{
			m_pHead = pHead;
			m_pHead->m_pPre = NULL;
		}
		else
		{
			m_pTail->m_pNext = pHead;
			pHead->m_pPre = m_pTail;
		}
		m_pTail = pTail;
		((CPolyLine*)pDraw)->m_pHead = NULL;
		((CPolyLine*)pDraw)->m_pTail = NULL;
		SetCount();
		m_nVertex--;
		delete pDraw;
	}
	else if((pDraw->GetShapeType() == ENT_ELLIPSE)&& (bSplit == TRUE))
	{
		CDraw * pHead,* pTail;
		pHead = ((CEllipse*)pDraw)->GetPolyLine()->GetAt(0);
		pTail = ((CEllipse*)pDraw)->GetPolyLine()->GetTail();
		if(m_pHead == NULL)
		{
			m_pHead = pHead;
			m_pHead->m_pPre = NULL;
		}
		else
		{
			m_pTail->m_pNext = pHead;
			pHead->m_pPre = m_pTail;
		}
		m_pTail = pTail;
		pHead = ((CEllipse*)pDraw)->GetPolyLine()->m_pHead = NULL;
		pTail = ((CEllipse*)pDraw)->GetPolyLine()->m_pTail = NULL;
		SetCount();
		m_nVertex--;
		delete pDraw;
	}
	else
	{
		if(m_pHead == NULL)
		{
			m_pHead = pDraw;
			m_pHead->m_pPre = NULL;
		}
		else
		{
			m_pTail->m_pNext = pDraw;
			pDraw->m_pPre = m_pTail;
		}
		m_pTail = pDraw;
	}
}

void CPolyLine::AddVertex(CDraw * pDraw,BOOL bSplit)
{
//	pDraw->SetColor(GetColorNo());
	pDraw->m_pNext = NULL;
	AddData(pDraw,bSplit);
	m_nVertex++;
}

void CPolyLine::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
	CDraw * pEle;
	pEle = GetHead();
	UINT uFormat = 0;
	int orgcol = color;
	if(color == COLOR_INFO)
	{
		color = COLOR_REMOVE;
	}
	
	while(pEle)
	{
		pEle->plotEntityScreen(pView,pDC,color);
		pEle = pEle->m_pNext;
	}
	if(orgcol == COLOR_INFO)
	{
		pEle = GetHead();
		Sleep(100);
		while(pEle)
		{
			pEle->plotEntityScreen(pView,pDC,GetColorNo());
			pEle = pEle->m_pNext;
		}
	}
}
CDraw * CPolyLine::GetTail()
{
/*	CDraw * pEle;
	pEle = GetHead();
	ASSERT(pEle);
	while(pEle->m_pNext)
	{
		pEle = pEle->m_pNext;
	}
*/
	return m_pTail;
}

BOOL CPolyLine::isEachElementyViewable(CDraw * pDraw,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint ptdTL, ptdBR;
	CPoint ptTL, ptBR;
	ptdTL = pDraw->GetPointRectTopLeft();
	ptdTL = ptdTL.Rotate(CDPoint(0,0),Rotation);
	ptdTL = ptdTL.Scale(CDPoint(0,0),xScale,yScale,1);
	ptdTL.x += x;
	ptdTL.y += y;
	ptdBR = pDraw->GetPointRectButtomRight();
	ptdBR = ptdBR.Rotate(CDPoint(0,0),Rotation);
	ptdBR = ptdBR.Scale(CDPoint(0,0),xScale,yScale,1);
	ptdBR.x += x;
	ptdBR.y += y;

	ptTL = ptdTL.Real2Screen(pView);
	ptBR = ptdBR.Real2Screen(pView);

	if((ptBR.y <= pView->WindowTop) || 
		(ptTL.y >= pView->WindowBottom) ||
		(ptBR.x <= pView->WindowLeft) ||
		(ptTL.x >= pView->WindowRight))
		return FALSE;

	return TRUE;
}

void CPolyLine::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	pEle = GetHead();
 	while(pEle)
	{
		if(isEachElementyViewable(pEle,pView,x,y,xScale,yScale,Rotation,cx,cy))
		{
			if((GetColorNo() == 0) || (GetColorNo() == COLOR_WHITE))
				color = 0;
			else 
				color = GetColorRGB();
			pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth);
		}
		pEle = pEle->m_pNext;
	}
}

CPolyLine *  CPolyLine::SplitTextPoly(VIEW * pView,CDPoint pt,CPtrList * pList)
{
	CPolyLine * pSplit;
	CDraw * pDraw,* pNew;
	pDraw = GetHead();
	pSplit = new CPolyLine(pView);
	int nIndex = 0;
	while(pDraw)
	{
/*		if(pDraw->GetNoTextIndex() == nIndex)
		{
			pNew = pDraw->CreateEle();
			pNew->SetRect();
			pSplit->AddVertex(pNew);
		}
		else
*/
		{
			pList->AddTail(pSplit);
			pSplit = new CPolyLine(pView);
			pNew = pDraw->CreateEle();
			pNew->SetRect();
			pSplit->AddVertex(pNew);
			nIndex++;
		}
		pDraw = pDraw->m_pNext;
	}
	pSplit->Adjust(pt);
	pSplit->SetRect();
	pList->AddTail(pSplit);
	return pSplit;
}


CDPoint CPolyLine::FarPoint(CDPoint * pt, int &mode)
{
	CDPoint ptFar,pts,pte;
	pts = GetHead()->GetPoint();
	pte = GetTail()->GetPoint(FALSE);
	if(pt->Length(pts) > pt->Length(pte))
		ptFar = pts;
	else
		ptFar = pte;
	return ptFar;
}

CDPoint CPolyLine::NearPoint(CDPoint * pt, int &mode)
{
	CDPoint ptNear,pts,pte;

	pts = GetPoint(TRUE);
	pte = GetPoint(FALSE);
	if(pt->Length(pts) < pt->Length(pte))
	{
		ptNear = pts;
		mode = 0;
	}
	else
	{
		ptNear = pte;
		mode = 1;
	}
	return ptNear;
}

CDPoint CPolyLine::GetPoint(BOOL start)
{
	CDPoint pt;
	CDraw * pEle;
	if(start)
		pEle = GetHead();
	else
		pEle = GetTail();
	ASSERT(pEle);
	pt = pEle->GetPoint(start);
	return pt;
}

void CPolyLine::SetLayer(short lay,bool bChild)
{
	m_Header.Layer = lay;
	if(bChild == true)
	{
		CDraw * pEle;
		pEle = GetHead();
 		while(pEle)
		{
			pEle->SetLayer(lay,bChild);
			pEle = pEle->m_pNext;
		}
	}
}
void CPolyLine::SetLineType(int type,bool bChild)
{
	m_Header.LTypeObjhandle = type;
/*
	if(bChild == true)
	{
		CDraw * pEle;
		pEle = GetHead();
 		while(pEle)
		{
			pEle->SetLineType(type,bChild);
			pEle = pEle->m_pNext;
		}
	}
*/
}

void CPolyLine::SetColor(int col,bool bChild)
{
	m_Header.Color = col;
	if(bChild == true)
	{
		CDraw * pEle;
		pEle = GetHead();
 		while(pEle)
		{
			pEle->SetColor(col,bChild);
			pEle = pEle->m_pNext;
		}
	}
}

void CPolyLine::Translate(double x, double y, double xScale, double yScale, double Rotation,double cx,double cy,int Xmirror,int Ymirror)
{
	CDraw * pEle = GetHead();
	while(pEle)
	{
		pEle->Translate(x,y,xScale,yScale,Rotation,cx,cy,Xmirror,Ymirror);
		pEle = pEle->m_pNext;
	}
}

void CPolyLine::Adjust_Mirror()
{
		CDraw * pDraw;
		pDraw = GetHead();
		while(pDraw)
		{
			if(pDraw->GetShapeType() == ENT_ARC)
			{
				((CArc*)pDraw)->ReverseDir();
			}
			pDraw = pDraw->m_pNext;
		}
}

void CPolyLine::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
//		glCallList(m_ngenList);
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetSelected() == FALSE)
		glCallList(GetNoGenList());
	else
		glCallList(GetNoGenList()+1);


	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CPolyLine::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	pEle = GetHead();
//	Set_glDrawColor(rgbcolor);
//	glSetLineType(ltype,pView->ZoomLevel);
 	while(pEle)
	{
		pEle->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		pEle = pEle->m_pNext;
	}
	glDisable(GL_LINE_STIPPLE);
}
/*
void CPolyLine::DisplayArray(std::vector<double> &v,VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	int size = GetSize();
	size++;
	if(v.size() == 0)
	{
		v.reserve(size*3);
		CDPoint pt;
		pEle = GetHead();
		pt = pEle->GetPoint();
		v.push_back(pt.x);
		v.push_back(pt.y);
		v.push_back(pt.z);
 		while(pEle)
		{
			pt = pEle->GetPoint(FALSE);
			v.push_back(pt.x);
			v.push_back(pt.y);
			v.push_back(pt.z);
			pEle = pEle->m_pNext;
		}
	}
	glEnableClientState(GL_VERTEX_ARRAY);
	double * pa = &v[0];
	glVertexPointer(3, GL_DOUBLE, 0, pa);
	glDrawArrays(GL_LINE_STRIP, 0, size);
	glDisableClientState(GL_VERTEX_ARRAY);
	glDisable(GL_LINE_STIPPLE);
}
*/

void CPolyLine::DisplayRuler(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	pEle = GetAt(0);
	while(pEle)
	{
		pEle->Display_Matrix(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		pEle = pEle->m_pNext;
	} //while(pClDraw)
}


void CPolyLine::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	m_pEnt->Display(pView,rgbcolor,x,y,xScale,yScale,Rotation,cx,cy);
	CDraw * pEle;
	pEle = GetHead();
//	std::vector<double> v;
	if(GetNoGenList() == 0)				// create the GL display list only once on first draw
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		SetNoGenList(glGenLists(2));
		m_bDirty = true;
	}


	if(m_bDirty == true)
	{
		BeginList(GetNoGenList(),GL_COMPILE);
			Set_glDrawColor(rgbcolor);
//			glSetLineType(ltype,pView->ZoomLevel);
 			while(pEle)
			{
				pEle->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
				pEle = pEle->m_pNext;
			}
		EndList();

		BeginList(GetNoGenList()+1,GL_COMPILE);
			rgbcolor = CadColor[g_Color_Select()];
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
//			glSetLineType(ltype,pView->ZoomLevel);
			pEle = GetHead();
 			while(pEle)
			{
				pEle->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
				pEle = pEle->m_pNext;
			}
		EndList();
		glDisable(GL_LINE_STIPPLE);
		m_bDirty = false;
	}
	glSetLineType(ltype,pView->ZoomLevel);
	glCallList(GetNoGenList());
}
void CPolyLine::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
// Draw Text
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	CDraw * pEle;
	pEle = GetHead();
 	while(pEle)
	{
		if(isEachElementyViewable(pEle,pView,x,y,xScale,yScale,Rotation,cx,cy))
		{
			pEle->PlotEntity(pView,hdc,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
//			pEle->DrawRect(pView,hdc,RGB(0,128,0));
		}
		pEle = pEle->m_pNext;
	}
//	DrawRect(pView,hdc,rgbcolor);
}

BOOL CPolyLine::CL_Add(int color,CCl_Group * pGrp,CDPoint & ptOld)
{
	BOOL rt = TRUE;
	CDraw * pSub1st,* pSub_last;
	CCl_Ele * pLast;
	pLast = pGrp->GetTail();  //cl last element
	CCl_Ele* pDrawAdd;
	int mode;
	CDPoint pte,pts,pts_last;
	pSub1st = GetHead();
	pSub_last = GetTail();
	pte = pLast->GetPoint(FALSE);
	ptOld = pte;

	pts = pSub1st->GetPoint();
	pts_last = pSub_last->GetPoint(FALSE);
	if(pte.Length(pts) < ZERO_TOL)
	{
		while(pSub1st)
		{
			if((pSub1st->GetShapeType() == ENT_LINE) || (pSub1st->GetShapeType() == ENT_ARC))
			{
//				pSub1st->SetRect();
				pDrawAdd = new CCl_Ele(pSub1st);
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptOld,mode);
				pDrawAdd->SetColor(color);
				pGrp->Add(pDrawAdd);
			}
			pSub1st = pSub1st->m_pNext;
		}
	}
	else if(pte.Length(pts_last) < ZERO_TOL)
	{
		while(pSub_last)
		{
			if((pSub_last->GetShapeType() == ENT_LINE) || (pSub_last->GetShapeType() == ENT_ARC))
			{
//				pSub_last->SetRect();
				pDrawAdd = new CCl_Ele(pSub_last,true);
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptOld,mode);
				pDrawAdd->SetColor(color);
				pGrp->Add(pDrawAdd);
			}
			pSub_last = pSub_last->m_pPre;
		}
	}
	else
		rt = FALSE;

	return rt;
}

BOOL CPolyLine::CheckOffset(CWireData * pWireInfor,CDPoint ptCen)
{
	BOOL rvs = FALSE;
	CDraw * pOffLeft,* pOffRight;
	pOffLeft = Offset(0.1);
	pOffRight = Offset(-0.1);
	double arealeft,arearight;
	arealeft = ((CPolyLine*)pOffLeft)->GetArea(ptCen);
	arearight = ((CPolyLine*)pOffRight)->GetArea(ptCen);
	int dir = pWireInfor->GetOffsetDir(0);
	int type = pWireInfor->GetWaterPiercing();
//	if(pWireInfor->IsMarking() == FALSE)
	switch(type)
	{
		case SHEARING_PIERCING:
		{
			pWireInfor->SetColor(COLOR_YELLOW);
			if(arealeft < arearight)
			{
				pWireInfor->SetTurnType(TURN_LEFT);
				pWireInfor->SetOffsetDir(0,OFFSET_LEFT);
			}
			else
			{
				pWireInfor->SetTurnType(TURN_RIGHT);
				pWireInfor->SetOffsetDir(0,OFFSET_RIGHT);
			}
		}break;
		case SHEARING_BLANKING:
		{
			pWireInfor->SetColor(COLOR_GREEN);
			if(arealeft > arearight)
			{
				pWireInfor->SetTurnType(TURN_LEFT);
				pWireInfor->SetOffsetDir(0,OFFSET_LEFT);
			}
			else
			{
				pWireInfor->SetTurnType(TURN_RIGHT);
				pWireInfor->SetOffsetDir(0,OFFSET_RIGHT);
			}
		}break;
		case SHEARING_MARKING:
		{
			pWireInfor->SetAppNorLength(0,0);
			pWireInfor->SetColor(COLOR_CYAN);
			pWireInfor->SetTurnType(TURN_LEFT);
			pWireInfor->SetOffsetDir(0,OFFSET_ON);
			pWireInfor->SetWaterPiercing(SHEARING_MARKING);
		}break;
	}

	delete pOffLeft;
	delete pOffRight;
	return rvs;
/*
	CDraw * pFirst = GetHead();
	double ang;
	switch(pFirst->GetShapeType())
	{
		case ENT_LINE:
		{
			ang = pFirst->GetAngle();
			CDPoint ptLeft,ptRight;
			ptLeft = pFirst->GetPoint(TRUE).Rotate(ang+(PI/2),1);
			ptRight = pFirst->GetPoint(TRUE).Rotate(ang-(PI/2),1);
			if(dir == TURN_LEFT)
			{
				if(ptCen.Length(ptRight) < ptCen.Length(ptLeft))
				{
					rvs = TRUE;
					Reverse();
				}
			}
			else if(dir == TURN_RIGHT)
			{
				if(ptCen.Length(ptLeft) < ptCen.Length(ptRight))
				{
					rvs = TRUE;
					Reverse();
				}
			}
		}break;
		case ENT_ARC:
		{
			ang = ((CArc*)pFirst)->GetAngleTangent(TRUE);
			CDPoint ptLeft,ptRight,ptArcCen;
			ptArcCen = pFirst->GetPoint(TRUE);
			ptLeft = ptArcCen.Rotate(ang+(PI/2),1);
			ptRight = ptArcCen.Rotate(ang-(PI/2),1);
			if(dir == TURN_LEFT)
			{
				if(ptCen.Length(ptRight) < ptCen.Length(ptLeft))
				{
					rvs = TRUE;
					Reverse();
				}
			}
			else if(dir == TURN_RIGHT)
			{
				if(ptCen.Length(ptLeft) < ptCen.Length(ptRight))
				{
					rvs = TRUE;
					Reverse();
				}
			}
		}break;
	}
	return rvs;
*/
}

BOOL CPolyLine::Chain_Water(CCl_Group * pGrp,CDPoint ptStart,CDPoint ptSelect)
{
	BOOL rt = TRUE;
	CDraw * pHead;
	CDPoint ptNear,ptFar,ptEnd;
	CheckOffset(pGrp->GetCondition(),ptStart);
	pHead = GetHead();

	CDPoint ptOld = pHead->GetPoint(TRUE);;
	int color = pGrp->GetColor();
	CCl_Ele * pAdd;
	ptOld = ptNear;

	CDraw * pNext = pHead;
	while(pNext)
	{
		pAdd = new CCl_Ele(pNext);
		pAdd->SetColor(color);
		pGrp->Add(pAdd);
		pNext = pNext->m_pNext;
	}
	return rt;
}


BOOL CPolyLine::Chain(CCl_Group * pGrp,CDPoint ptStart,CDPoint ptSelect)
{
	BOOL rt = TRUE;
	BOOL bForward = TRUE;

	int ipath	= pGrp->GetCondition()->GetTurnType();
	CDraw * pHead,*pDrawStart,*pDrawEnd;
	pDrawStart=pDrawEnd=NULL;
	CDPoint ptNear,ptFar,ptEnd;
	double lng;
	pHead = FindPerpendicular(ptSelect,ptNear,lng);
/*	if(pGrp->GetCondition()->GetPathType() == PATH_PUNCH_JOIN)
	{
		pHead->GetPerpendicular(ptStart,ptNear,lng);
		double ang;
		CLine line;
		CDPoint ptInt;
		ELEMENT ele;
		line.SetPoint(ptStart);
		line.SetPoint(ptNear,FALSE);
		ang = fabs(g_GetAngleJoinCutApp());
		if(pGrp->GetCondition()->GetTurnType() == TURN_LEFT)
			ang = -ang;
		ang *= PI_RAD;

		line.Rotate(ptStart,ang);
		line.Intersection(pHead,ptNear,ptNear,ele);
	}
	else if(pHead->GetPerpendicular(ptStart,ptNear,lng) == FALSE)
		ptNear = pHead->GetMiddlePoint();
*/
	ASSERT(pHead);
	if(pHead->GetPerpendicular(ptStart,ptNear,lng) == FALSE)
		ptNear = pHead->GetMiddlePoint();

	if(pHead->GetShapeType() == ENT_LINE)
	{
		ptFar = ((CLine*)pHead)->GetDirectionTool(ipath,ptStart,ptNear,ptEnd);
		pDrawStart = pHead->CreateEle();
		pDrawStart->SetPoint(ptNear);
		pDrawStart->SetPoint(ptFar,FALSE);

		pDrawEnd = pHead->CreateEle();
		pDrawEnd->SetPoint(ptEnd);
		pDrawEnd->SetPoint(ptNear,FALSE);
	}
	else if(pHead->GetShapeType() == ENT_ARC)
	{
		BOOL bstart = ((CArc*)pHead)->GetDirectionTool(ipath,ptStart,ptNear,ptFar,ptEnd);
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
	if(pHead == GetHead())
		bFirst = TRUE;
	CDPoint ptOld;
	int Gtype;
	int color = pGrp->GetColor();
	CCl_Ele * pAdd;

	ptOld = ptNear;

	pAdd = new CCl_Ele(pDrawStart,ptOld);
	pAdd->SetColor(color);
	pAdd->SetMoveType();
  ptOld = pAdd->FarPoint(&ptOld,Gtype);
	pGrp->Add(pAdd);

	if(bForward)
	{ // forward direction
		CDraw * pNext = pHead->m_pNext;
		while(pNext)
		{
			pAdd = new CCl_Ele(pNext,ptOld);
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pNext = pNext->m_pNext;
		}
		pNext = GetHead();
		while(pNext != pHead)
		{
			pAdd = new CCl_Ele(pNext,ptOld);
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pNext = pNext->m_pNext;
		}
	}
	else
	{  // reverse direction
		CDraw * pPre = pHead->m_pPre;
		while(pPre)
		{
			pAdd = new CCl_Ele(pPre);
			pAdd->GetElement()->SwapData();
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pPre = pPre->m_pPre;
		}
		pPre = GetTail();
		while(pPre != pHead)
		{
			pAdd = new CCl_Ele(pPre);
			pAdd->GetElement()->SwapData();
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pPre = pPre->m_pPre;
		}
	}
	pAdd = new CCl_Ele(pDrawEnd);
	pAdd->SetColor(color);
	pAdd->SetMoveType();
  ptOld = pAdd->FarPoint(&ptOld,Gtype);
	pGrp->Add(pAdd);

	delete pDrawStart;
	delete pDrawEnd;
	return rt;
}

/*
	int mode;
 	ptFar = pDraw1st->FarPoint(&ptStart,mode);
	if(mode == 0)
		pDraw1st->SwapData();

// offset direction
	int diroff = OFFSET_ON;
	double lngoff;
	double lng = ptStart.Length(ptNear);;
	if(pDraw1st->GetShapeType() == ENT_LINE)
	{
		CDraw * pOff;
		pOff = ((CLine*)pDraw1st)->Offset(0.1);
		lngoff = ptStart.Length(pOff->GetPoint());
		if(lng < lngoff)
			diroff = OFFSET_RIGHT;
		else
			diroff = OFFSET_LEFT;
		delete pOff;
	}
	else
	{
		double rad = ((CArc*)pDraw1st)->GetRadius();
		((CArc*)pDraw1st)->Offset(ptStart,0.1,lngoff);
		if(rad < lngoff)
		{
			if(((CArc*)pDraw1st)->GetDir() == DIR_CW)
				diroff = OFFSET_LEFT;
			else
				diroff = OFFSET_RIGHT;
		}
		else
		{
			if(((CArc*)pDraw1st)->GetDir() == DIR_CW)
				diroff = OFFSET_RIGHT;
			else
				diroff = OFFSET_LEFT;
		}
	}
	pCl->GetCondition()->AdjustOFfsetDir(diroff);
/////////////
	if(pDraw2nd)
	{
		m_ptEnd = pDraw2nd->FarPoint(&ptEnd,mode);
		if(mode == 1)
			pDraw2nd->SwapData();
	}

*/

BOOL CPolyLine::ChainOpen(CCl_Group * pGrp,CDPoint ptStart,CDPoint ptSelect)
{
	BOOL rt = TRUE;
	BOOL bForward = TRUE;

	int ipath	= pGrp->GetCondition()->GetTurnType();
	CDraw * pHead,*pDrawStart,*pDrawEnd;
	pDrawStart=pDrawEnd=NULL;
	CDPoint ptNear,ptFar,ptEnd;
	double lng;
	ptNear = GetPoint();
	ptFar = GetPoint(FALSE);
	if(ptStart.Length(ptNear) < ptStart.Length(ptFar))
	{
		pHead = GetAt(0);
		lng = ptStart.Length(ptNear);;
	}
	else
	{
		pHead = GetTail();
		lng = ptStart.Length(ptFar);;
	}

	int diroff = OFFSET_ON;
	double lngoff;
	if(pHead->GetShapeType() == ENT_LINE)
	{
		CDraw * pOff;
		pOff = ((CLine*)pHead)->Offset(0.1);
		lngoff = ptSelect.Length(pOff->GetPoint());
		if(lng < lngoff)
			diroff = OFFSET_RIGHT;
		else
			diroff = OFFSET_LEFT;
		delete pOff;
	}
	else
	{
		double rad = ((CArc*)pHead)->GetRadius();
		((CArc*)pHead)->Offset(ptStart,0.1,lngoff);
		if(rad < lngoff)
		{
			if(((CArc*)pHead)->GetDir() == DIR_CW)
				diroff = OFFSET_LEFT;
			else
				diroff = OFFSET_RIGHT;
		}
		else
		{
			if(((CArc*)pHead)->GetDir() == DIR_CW)
				diroff = OFFSET_RIGHT;
			else
				diroff = OFFSET_LEFT;
		}
	}
	pGrp->GetCondition()->AdjustOFfsetDir_Taper(diroff);

	int Gtype;
	int color = pGrp->GetColor();
	CCl_Ele * pAdd;
	if(pHead->m_pNext)
	{
		while(pHead)
		{
			pAdd = new CCl_Ele(pHead);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pHead = pHead->m_pNext;
		}
	}
	else
	{
		while(pHead)
		{
			pAdd = new CCl_Ele(pHead);
			pAdd->GetElement()->SwapData();
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pHead = pHead->m_pPre;
		}
	}
	
	return TRUE;
	BOOL bFirst = FALSE;
	if(pHead == GetHead())
		bFirst = TRUE;
	CDPoint ptOld;

	ptOld = ptNear;
	pAdd = new CCl_Ele(pDrawStart,ptOld);
	pAdd->SetColor(color);
	pAdd->SetMoveType();
  ptOld = pAdd->FarPoint(&ptOld,Gtype);
	pGrp->Add(pAdd);

	if(bForward)
	{ // forward direction
		CDraw * pNext = pHead->m_pNext;
		while(pNext)
		{
			pAdd = new CCl_Ele(pNext,ptOld);
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pNext = pNext->m_pNext;
		}
		pNext = GetHead();
		while(pNext != pHead)
		{
			pAdd = new CCl_Ele(pNext,ptOld);
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pNext = pNext->m_pNext;
		}
	}
	else
	{  // reverse direction
		CDraw * pPre = pHead->m_pPre;
		while(pPre)
		{
			pAdd = new CCl_Ele(pPre);
			pAdd->GetElement()->SwapData();
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pPre = pPre->m_pPre;
		}
		pPre = GetTail();
		while(pPre != pHead)
		{
			pAdd = new CCl_Ele(pPre);
			pAdd->GetElement()->SwapData();
			pAdd->SetMoveType();
			ptOld = pAdd->FarPoint(&ptOld,Gtype);
			pAdd->SetColor(color);
			pGrp->Add(pAdd);
			pPre = pPre->m_pPre;
		}
	}
	pAdd = new CCl_Ele(pDrawEnd);
	pAdd->SetColor(color);
	pAdd->SetMoveType();
  ptOld = pAdd->FarPoint(&ptOld,Gtype);
	pGrp->Add(pAdd);

	delete pDrawStart;
	delete pDrawEnd;
	return rt;
}

double CPolyLine::GetArea(CDPoint & ptCen)
{
	double area;
	area = 0;
	double x1,y1,cx,cy;
	CDPoint pt1,pt2;
	cx = cy = 0;
/*
	while(pEle->m_pNext)
	{
		x1 = pEle->GetPoint().x;
		y1 = pEle->GetPoint().y;

		pt1 = pEle->GetPoint();
		pt2 = pEle->m_pNext->GetPoint();
		if(pt1.Length(pt2) > ZERO)
		{
			x2 = pEle->m_pNext->GetPoint().x;
			y2 = pEle->m_pNext->GetPoint().y;
		}
		else
		{
			x2 = pEle->m_pNext->GetPoint(FALSE).x;
			y2 = pEle->m_pNext->GetPoint(FALSE).y;
		}

		area += x1 * y2;
		area -= x2 * y1;
		cx += ((x1 + x2) * ((x1 * y2) - (x2 * y1)));
		cy += ((y1 + y2) * ((x1 * y2) - (x2 * y1)));
		pEle = pEle->m_pNext;
	}
	x1 = pEle->GetPoint().x;
	y1 = pEle->GetPoint().y;
	x2 = GetHead()->GetPoint().x;
	y2 = GetHead()->GetPoint().y;

	area += x1 * y2;
	area -= x2 * y1;
	cx += ((x1 + x2) * ((x1 * y2) - (x2 * y1)));
	cy += ((y1 + y2) * ((x1 * y2) - (x2 * y1)));
*/
	double factor;
	int size = GetSize();
//	int j;
	for(int i = 0;i<size;i++)
	{
//		j = (i+1) % size;
/*		x1 = GetAt(i)->GetPoint().x;
		y1 = GetAt(i)->GetPoint().y;
		x2 = GetAt(i)->GetPoint(FALSE).x;
		y2 = GetAt(i)->GetPoint(FALSE).y;

		factor = ((x1 * y2) - (x2 * y1));
		area += factor;
//		area += x1 * y2;
//		area -= y1 * x2;
		cx += (x1 + x2) * factor;
		cy += (y1 + y2) * factor;
*/
		area += GetAt(i)->GetWeightCenter(x1,y1);
		cx += x1;
		cy += y1;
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
int CPolyLine::FindAt(CDraw * pDraw)
{
	int no = 0;
	CDraw * pEle;
	pEle = GetHead();
	while(pEle)
	{
		if(pDraw == pEle)
			return no;
		no++;
		pEle = pEle->m_pNext;
	}
	return no;
}

BOOL CPolyLine::Insert(CDraw * p1st,CDraw * pIns)
{
	p1st->Insert(pIns);
	m_nVertex++;
	return TRUE;
}

BOOL CPolyLine::Insert(int no,CDraw * pIns)
{
	if(no == 0)
	{
		m_pHead = pIns;
		m_pTail = pIns;
	}
	else
	{
		CDraw * pBase = GetAt(no-1);
		if(pBase->m_pNext == NULL)
			m_pTail = pIns;
		pBase->Insert(pIns);
	}
	m_nVertex++;
	return TRUE;
}

double CPolyLine::GetLength()
{
	double lng=0;
	CDraw * pDraw;
	pDraw = GetHead();
	while(pDraw)
	{
		lng += pDraw->GetLength();
		pDraw = pDraw->m_pNext;
	}
	return lng;
}

void CPolyLine::SetCount()
{
	UINT cnt = 0;
	CDraw * pEle;
	pEle = GetHead();
	while(pEle)
	{
		cnt++;
		pEle = pEle->m_pNext;
	}
	m_nVertex = cnt;
}

CDraw * CPolyLine::GetAt(UINT no)
{
	UINT cnt = 0;
	CDraw * pEle;
	pEle = GetHead();
	while(pEle)
	{
		if(no == cnt)
			return pEle;
		cnt++;
		pEle = pEle->m_pNext;
	}
	return pEle;
}

CDraw * CPolyLine::Break(CDraw * pDraw)
{
	CDraw * pEle = GetAt(0);
	int rt,rt1,rt2;
	CDPoint ptInt,ip;
	ELEMENT ele;
	double lng;
	CDraw * pNew;
	while(pEle)
	{
		rt = pEle->Intersection(pDraw,pDraw->GetPoint(),ptInt,ele);
		if(rt > 0)
		{
			rt1 = pEle->IsPtOnLine(ele.Strp,ip,lng);
			rt2 = pDraw->IsPtOnLine(ele.Strp,ip,lng);
			if(rt1 && rt2)
			{
				pNew = pEle->CreateEle();
				pNew->SetPoint(ip);
				pEle->SetPoint(ip,FALSE);
				pEle->Insert(pNew);
				pEle = pEle->m_pNext;
			}
			else
			{
				rt1 = pEle->IsPtOnLine(ele.Endp,ip,lng);
				rt2 = pDraw->IsPtOnLine(ele.Endp,ip,lng);
				if(rt1 && rt2)
				{
					pNew = pEle->CreateEle();
					pNew->SetPoint(ip);
					pEle->SetPoint(ip,FALSE);
					pEle->Insert(pNew);
					pEle = pEle->m_pNext;
				}
			}
		}
		pEle = pEle->m_pNext;
	}
	return pEle; 
}

void CPolyLine::Adjust(CDPoint ptStart)
{
	double lng = 1e5;
	CDPoint ptEnd;
	CDraw * pEle;
	pEle = GetHead();
	if((pEle == NULL) || (pEle->m_pNext == NULL))
		return;
	if((pEle->GetPoint().Length(pEle->m_pNext->GetPoint()) <= 1e-3) || (pEle->GetPoint().Length(pEle->m_pNext->GetPoint(FALSE)) <= 1e-3))
		pEle->SwapData();

	ptEnd = pEle->GetPoint(FALSE);
	pEle = pEle->m_pNext;
	while(pEle)
	{
		if(pEle->GetPoint().Length(ptEnd) > pEle->GetPoint(FALSE).Length(ptEnd))
			pEle->SwapData();
		ptEnd = pEle->GetPoint(FALSE);
		pEle = pEle->m_pNext;
	}
	SetCountinue(TRUE);
	if(GetTail()->GetPoint(FALSE).Length(GetHead()->GetPoint()) < ZERO)
	{
		SetClosed();
	}
}

bool CPolyLine::Join()
{
	bool rt = true;
	double lng = 1e5;
	CDraw * pEle;
	CDPoint ptint,ptEnd;
	ELEMENT ele;
	pEle = GetHead();
	int ii;
	while(pEle->m_pNext)
	{
		ptEnd = pEle->GetPoint(FALSE);
		ii = pEle->IntersectionBOth(pEle->m_pNext,ptEnd,ptint);
		if(ii != 0)
		{
			pEle->SetPoint(ptint,FALSE);
			pEle->m_pNext->SetPoint(ptint);
		}
		else
		{
			ii = pEle->Intersection(pEle->m_pNext,ptEnd,ptint,ele);
			if(ii != 0)
			{
				pEle->SetPoint(ptint,FALSE);
				pEle->m_pNext->SetPoint(ptint);
			}
			else
			{
				pEle->m_pNext->SetPoint(ptEnd);
				rt = false;
			}
		}
		pEle = pEle->m_pNext;
	}
	if(IsClosed())
	{
		if(GetHead() == GetTail())
		{
			rt = false;
			SetClosed(FALSE);
		}
		else
		{
			ptEnd = GetHead()->GetPoint();
			ii = GetTail()->IntersectionBOth(GetHead(),ptEnd,ptint);
			GetTail()->SetPoint(ptint,FALSE);
			GetHead()->SetPoint(ptint);
		}
	}
	return rt;
}

CDraw * CPolyLine::FindItemPoint(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,double & lng)
{
	double dDist;
	lng = 1e5;
	CDraw * pEle,* pSel;
	pSel = NULL;
	pEle = GetHead();
	UINT cnt = 0;
	while(pEle)
	{
		dDist = pEle->FindItem(snap,pView,gap,pt,ptPick,nMaxGap,NULL);
		if(dDist != -1)
		{
			if(dDist == 1)
			{
				lng = 1;
				return pEle;
			}
			else if((dDist <= nMaxGap) && (dDist > 0))
			{
				if((dDist > 0) && (dDist < lng))
				{
					lng = dDist;
					pSel = pEle;
				}
			}
		}
		pEle = pEle->m_pNext;
	}
	return pSel;
}

CDraw * CPolyLine::FindElement(CDPoint pt,CDPoint & ptPick,double & lng)
{
	double dDist;
	CDraw * pEle,* pNear;
	CDPoint ptNear;
	pNear = NULL;
	pEle = GetHead();
	lng = 1e5;
	UINT cnt = 0;
	BOOL bint;
	while(pEle)
	{
		bint = pEle->IsPtOnLine(pt,ptNear,dDist);
		if(bint == TRUE)
		{
			if(dDist <= lng)
			{
				ptPick = ptNear;
				lng = dDist;
				pNear = pEle;
			}
		}
		pEle = pEle->m_pNext;
	}
	return pNear;
}

double CPolyLine::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double lng,dDist;
	CDraw * pEle,* pTail;
	dDist = -1;
	pEle = FindItemPoint(snap,pView,gap,pt,ptPick,nMaxGap,lng);
	if(pEle)
	{
		ptPick = pEle->GetNearPoint(pt);
		dDist = 1.;
/*
		lng = pt.Length(ptPick);
		lng *= pView->ZoomLevel;
		if((int)lng <= gap)
			dDist = 1.;
		else if((lng <= nMaxGap) && (lng > gap))
			dDist = lng;
*/
		if(snap == FIND_CEN)
		{
			GetArea(ptPick);
		}
		else if(snap == FIND_END)
		{
			pEle = GetHead();
			pTail = GetTail();
			CDPoint pts,pte;
			pts = pEle->GetPoint(TRUE);
			pte = pTail->GetPoint(FALSE);
			if(pt.Length(pts) < pt.Length(pte))
			{
				ptPick = pts;
			}
			else
			{
				ptPick = pte;
			}
		}
	}
/*	pEle = GetHead();
	dDist = 1e5;
	UINT cnt = 0;
	while(pEle)
	{
		dDist = pEle->FindItem(0,pView,gap,pt,ptPick,nMaxGap);
		if(dDist < 0)
			dDist = lng;
		if((dDist <= 1) && (dDist > 0))
			return 1;
		else if((dDist <= nMaxGap) && (dDist > gap))
		{
			if((lng > 0) && (dDist < lng))
				lng = dDist;
			else if(lng < 0)
				lng = dDist;
		}
		pEle = pEle->m_pNext;
	}
*/
	return dDist;
}

CString CPolyLine::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CDPoint ptCen,sx,ex;
//	double area = GetArea(ptCen);
	double lng = GetLength();
	sx = GetPoint();
	ex = GetPoint(FALSE);
	CString str,strinfo,sztype,szclose;
	sztype = _T("POLYLINE");
	szclose = IsClosed() ? _T("Closed") : _T("Opened");
	str.LoadString(g_hInstance,IDS_MESSAGE_POLYLINE);
	strinfo.Format(str,GetColorNo(),GetLayer(),GetSize(),lng,sztype,szclose,sx.x,sx.y,ex.x,ex.y);
	return strinfo;
}

BOOL CPolyLine::IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type)
{
	BOOL rt = FALSE;
	BOOL rt1;
	double lngmin;
	int type_dir;
	lng = 1.e10;
	CDraw * pFind = NULL;
	CDPoint pt;
	CDraw * pDraw = m_pHead;
	while(pDraw)
	{
		rt1 = pDraw->IsPerpendicular(pTar,pt,lngmin,type_dir);
		if(rt1 == TRUE)
		{
			if(lngmin < lng)
			{
				ip = pt;
				lng = lngmin;
				type = type_dir;
				rt = TRUE;
			}
		}
		pDraw = pDraw->m_pNext;
	}
	return rt;
}

CDraw * CPolyLine::FindPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	double tol;
	lng = 1.e10;
	CDraw * pFind = NULL;
	CDPoint pt;
	CDraw * pDraw = m_pHead;
	while(pDraw)
	{
		if(pDraw->GetPerpendicular(v,pt,tol))
		{
			if(tol < lng)
			{
				ip = pt;
				pFind = pDraw;
				lng = tol;
			}
		}
		pDraw = pDraw->m_pNext;
	}
	return pFind;
}

BOOL CPolyLine::IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng)
{
	BOOL rt = FALSE;
	CDPoint pt;
	CDraw * pEle;
	pEle = GetHead();
	double dist;
	lng = DBL_MAX;
	while(pEle)
	{
		if(pEle->IsColseFind(ptStart,pt,dist))
		{
			if((dist < lng) && (dist > 0))
			{
				lng = dist;
				ptNear = pt;
				rt = TRUE;
			}
		}
		pEle = pEle->m_pNext;
	}
	if(rt == FALSE)
		lng = -1;
	return rt;
}

BOOL CPolyLine::GetPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = -1;
	CDPoint pt;
	CDraw * pEle;
	pEle = GetHead();
	double dist;
	lng = DBL_MAX;
	int i =0;
	while(pEle)
	{
		if(pEle->GetPerpendicular(v,pt,dist))
		{
			if((dist < lng) && (dist > 0))
			{
				lng = dist;
				ip = pt;
				rt = i;
			}
		}
		i++;
		pEle = pEle->m_pNext;
	}
	if(rt == -1)
	{
		lng = -1;
		rt = FALSE;
	}
	return rt;
}

void CPolyLine::SetParentType(int type)
{
	type = type << 16;
	m_nFlag |= type;
}

int CPolyLine::GetParentType()
{
	int type = m_nFlag;
	type =	type >> 16;
	return type;
}

CDPoint CPolyLine::GetMiddlePoint()
{
	CDPoint pt;
	double lng = GetLength() / 2;
	double sum = 0;
	double lg;
	CDraw * pEle;
	pEle = GetHead();
	while(pEle)
	{
		lg = pEle->GetLength();
		if(lng > (sum + lg))
			sum += lg;
		else
			break;
		pEle = pEle->m_pNext;
	}
	lg = lng - sum;
	switch(GetParentType())
	{
		case ENT_ELLIPSE:
		case ENT_SPLINE:
		{
			pt = pEle->GetPoint(FALSE);
		}break;
		default:
			pt = pEle->GetPointLength(lg);
		break;
	}
	return pt;
}

void CPolyLine::Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo)
{
	CDraw * pEle,*pNew;
	pEle = GetHead();
	unsigned short	EntityType;	
	int color = this->GetColorNo();
	while(pEle)
	{
		EntityType = pEle->GetShapeType();
		pNew = pEle->CreateEle();
		ASSERT(pNew);
//		color = pEle->GetColorNo();
		pNew->SetEntityHeader(this->GetEntityHeader());
//		pNew->SetColor(color);
		pNew->SetColor(color);
		pNew->SetShapeType(EntityType);
		if(pNew->GetShapeType() == ENT_ARC)
		{
			if(((CArc*)pNew)->GetDir() == DIR_CW)
			{
				((CArc*)pNew)->SwapAngle();
			}
		}
		pNew->SetRect();
		pAdd->Add(pNew);
		pUndo->AddUndo(pNew);

		pEle = pEle->m_pNext;
	}
}

void CPolyLine::Explode_InPLine()
{
	CDraw * pEle;
	pEle = GetHead();
	while(pEle)
	{
		switch(pEle->GetShapeType())
		{
			case ENT_POLYLINE:
			{
				CDraw * pPre,*pNext,*pHead,*pTail,* pDel;

				pDel = pEle;

				pHead = ((CPolyLine*)pEle)->GetHead();
				pTail = ((CPolyLine*)pEle)->GetTail();
				pPre = pEle->m_pPre;
				pNext = pEle->m_pNext;

				pHead->m_pPre = pPre;
				pPre->m_pNext = pHead;
				pTail->m_pNext = pNext;
				pNext->m_pPre = pTail;

				pEle = pEle->m_pNext;

				((CPolyLine*)pDel)->m_pHead = NULL;
				((CPolyLine*)pDel)->m_pTail = NULL;
				pDel->m_pNext = NULL;
				pDel->m_pPre = NULL;
				
				delete pDel;

			}break;
			case ENT_ELLIPSE:
			{
				CDraw * pPre,*pNext,*pHead,*pTail,* pDel;
				CPolyLine *pLine;

				pDel = pEle;

				pLine = ((CEllipse*)pEle)->GetPolyLine();
				pHead = pLine->GetHead();
				pTail = pLine->GetTail();
				pPre = pEle->m_pPre;
				pNext = pEle->m_pNext;

				pHead->m_pPre = pPre;
				pPre->m_pNext = pHead;
				pTail->m_pNext = pNext;
				pNext->m_pPre = pTail;

				pEle = pEle->m_pNext;

				pDel->m_pNext = NULL;
				pDel->m_pPre = NULL;
				pLine->m_pHead = NULL;
				pLine->m_pTail = NULL;
				delete pDel;

			}break;
			default :
			{
				pEle = pEle->m_pNext;
			}break;
		}
	}
}

#if 0
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
//SearchNear_NEWS_DrawGroupCClLinkList_Thread
// find nearest element
//////////////////////////////////////////////////////
BOOL CPolyLine::SearchNear_Perpendicular_PolyLine(double gap,CDPoint * ptCursor,CDrawLinkGroup * pDrawGroup ,DOUBLELNG4 & lng_news,CDraw ** pFind)
{
	ELEMENT ele;
	BOOL rt,rt1;
	CDraw * pSelArr[8];
	memset(pSelArr,0,sizeof(pSelArr));
	CLine bnd;
	CDraw * pPolyMoveEnt,* pArray;
	CPolyLine * pPolyMove;
	pPolyMove = this;
	CDPoint ptInt,pttmp;
	double lng,ang,lng1;
	int type_dir;
//	int dir = 0;
	BOOL rtint,bGroupFollow;
	rt = rt1 = FALSE;
//////////////////////////////////////////////////////////////
//// part processing section
//////////////////////////////////////////////////////////////
	ELEMENT ele1;
	memset(&ele,0,sizeof(ELEMENT));
	bGroupFollow = FALSE;
	pPolyMoveEnt = pPolyMove->GetHead();

//	if(pPolyMove->IsRectNearLength(gap,pPolyArray) == FALSE)
//		return FALSE;

	while(pPolyMoveEnt)
	{
/*		if(pFind[3] != NULL)
		{
			if(pPolyMoveEnt == pFind[3])
			{
				goto SKIP;
			}
		}
*/		
#ifdef _DEBUG
//		pPolyMoveEnt->glPlotEntity(g_hdcDrawView, g_gl_hRC,g_pDrawView,RGB(0,255,0));
#endif
		pArray = pDrawGroup->GetHead();
		while(pArray)
		{
			if(pArray->GetShapeType() == ENT_POINT)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			rtint = pArray->IsPerpendicular(pPolyMoveEnt,ptInt,lng,type_dir);
			bGroupFollow = FALSE;
			if(rtint == TRUE)
			{
				if((lng < gap) && (lng > ZERO) && (lng < lng_news.length[0]-ZERO))
				{
					lng_news.length[0] = lng;
					pFind[0] = pArray;
					pFind[1] = pPolyMoveEnt;
					lng_news.type =  POLY_TO_ARRAY;
					rt = TRUE;
				}
			}
			pArray = pArray->m_pNext;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
	}
//	return rt;
//////////////////////////////////////////////////////////////
//// array duplication handling
//////////////////////////////////////////////////////////////
	pPolyMoveEnt = pPolyMove->GetHead();
	while(pPolyMoveEnt)
	{
		pArray = pDrawGroup->GetHead();
		while(pArray)
		{
			if(pArray->GetShapeType() == ENT_POINT)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			rtint = pPolyMoveEnt->IsPerpendicular(pArray,ptInt,lng,type_dir);
			bGroupFollow = TRUE;
			if(rtint == TRUE)
			{
				if((lng < gap) && (lng > ZERO) && (lng < lng_news.length[0]-ZERO))
				{
					lng_news.length[0] = lng;
					pFind[0] = pArray;
					pFind[1] = pPolyMoveEnt;
					if(type_dir == NEARPOINT_CENTER)
						lng_news.type =  POLY_TO_ARRAY;
					else
						lng_news.type = ARRAY_TO_POLY;
					rt1 = TRUE;
				}
			}
			pArray = pArray->m_pNext;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
	}
	return rt || rt1;
}
#endif
////////////////////////////////////////////////////////////////
//////////Search_Nearest_Follow_Element
// find nearest follow element
////////////////////////////////////////////////////////////////
BOOL CPolyLine::Search_Nearest_Follow_Element(double gap,CDraw * pFollow,CDraw * p1stMove, CDrawLinkGroup * pDrawGroup,double & mx,double & my)
{
	ELEMENT ele;
	BOOL rt,rt1;
	CDraw * pSelArr[8];
	memset(pSelArr,0,sizeof(pSelArr));
	CLine bnd;
	CDraw * pPolyMoveEnt,* pArray, * pTar,* pFollowMove,* pPolyEle;
	CDraw * pAttachMove,* pAttachArray;
	CPolyLine * pPolyMove;
	pPolyMove = this;
	CDPoint ptInt,ptv,ptmove,ptbase,pt,ptOrg;
	double lng,lngmin,ang;
	lngmin = 1.e10;
	int no,dir,i,j;
	BOOL rtint,bOff;
	rt = rt1 = FALSE;
	bOff = FALSE;
	BOOL bint = FALSE;
	pTar = pAttachMove = pAttachArray = NULL;
	switch(pFollow->GetShapeType())
	{
		case ENT_LINE:pFollowMove = new CLine();break;
		case ENT_ARC:pFollowMove = new CArc();break;
		case ENT_CIRCLE:pFollowMove = new CCircle();break;
	}
	pFollowMove->Duplicate(pFollow);

	if(p1stMove->GetShapeType() == ENT_LINE)
	{
		pFollow->IsPerpendicular(p1stMove,ptOrg,lng,no);
		if(no == NEARPOINT_CENTER)
		{ // center point: remove.
			delete pFollowMove;
			pFollowMove = new CLine();
			pFollowMove->Duplicate(p1stMove);
		}
	}
	else
	{
		CDPoint pt;
		pFollow->IsPerpendicular(p1stMove,pt,lng,no);
		if(no == NEARPOINT_CENTER)
		{
			ptOrg = p1stMove->GetCenterPoint();
			if(pFollowMove->GetShapeType() != ENT_LINE)
			{
				if(ptOrg.Length(pFollowMove->GetCenterPoint()) < pFollowMove->GetRadius())
					((CArc*)pFollowMove)->SetRadius(((CArc*)pFollowMove)->GetRadius() - ((CArc*)p1stMove)->GetRadius());
				else
					((CArc*)pFollowMove)->SetRadius(((CArc*)pFollowMove)->GetRadius() + ((CArc*)p1stMove)->GetRadius());
			}
			else
				ptOrg = pt;
		}
		else
			ptOrg = pt;
	}
	//////////////////////////////////////////////////////////////
//// part processing section
//////////////////////////////////////////////////////////////
	ELEMENT ele1;
	memset(&ele,0,sizeof(ELEMENT));
	pPolyMoveEnt = pPolyMove->GetHead();
	i = 0;
	lng = 1.e10;
	ptbase = ptOrg;
	while(pPolyMoveEnt)
	{
		ptbase = ptOrg;
		if(pPolyMoveEnt->GetShapeType() == ENT_LINE)
			ptv = pPolyMoveEnt->GetPoint() - ptbase;
		else
			ptv = pPolyMoveEnt->GetCenterPoint() - ptbase;
		pFollowMove->Move(ptv);
		ptbase += ptv;
#ifdef _DEBUG
//		ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//		pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif

		pArray = pDrawGroup->GetHead();
		j = 0;
		while(pArray)
		{
			if((pArray->GetShapeType() != ENT_LINE) &&
				(pArray->GetShapeType() != ENT_ARC) &&
				(pArray->GetShapeType() != ENT_CIRCLE))
			{
				pArray = pArray->m_pNext;
				continue;
			}
			if(pArray == pFollow)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			switch(pPolyMoveEnt->GetShapeType())
			{ 
				case ENT_LINE:
				{ // poly move: line
					switch(pFollowMove->GetShapeType())
					{ 
						case ENT_LINE:
						{ // match: line
							lng = ((CLine*)pPolyMoveEnt)->Magnetic_FollowLine_Line(pFollowMove,pArray,p1stMove,ptbase,ptInt);
							TRACE(_T("LINE_LINE length = %0.3f dx= %0.3f,dy= %0.3f\n"),lng,ptInt.x,ptInt.y);
						}break;
						case ENT_CIRCLE:
						case ENT_ARC:
						{// match: arc
							lng = ((CLine*)pPolyMoveEnt)->Magnetic_FollowLine_Arc(pFollowMove,pArray,p1stMove,ptbase,ptInt);
							TRACE(_T("LINE_ARC length = %0.3f dx= %0.3f,dy= %0.3f\n"),lng,ptInt.x,ptInt.y);
						}break;
					}
					if((lng < gap) && (lng < lngmin))
					{
						lngmin = lng;
						mx = ptInt.x; 
						my = ptInt.y; 
						pAttachMove = pPolyMoveEnt;
						pAttachArray = pArray;
#ifdef _DEBUG
	pAttachMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
	pAttachArray->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
						rt = TRUE;
					}
				}break;
				case ENT_ARC:
				{  // poly move: arc
					switch(pFollowMove->GetShapeType())
					{
						case ENT_LINE:
						{
							lng = ((CArc*)pPolyMoveEnt)->Magnetic_FollowArc_Line(pFollowMove,pArray,p1stMove,ptbase,ptInt);
						}break;
						case ENT_ARC:
						case ENT_CIRCLE:
						{
							lng = ((CArc*)pPolyMoveEnt)->Magnetic_FollowArc_Arc(pFollowMove,pArray,p1stMove,ptbase,ptInt);
						}break;
					}
					if((lng < gap) && (lng < lngmin))
					{
						TRACE(_T("i%d,j%d,dmove->array short length = %0.3f move ltype = %d array ltype = %d\n"),i,j,lng,pPolyMoveEnt->GetShapeType(),pArray->GetShapeType());
						lngmin = lng;
						mx = ptInt.x; 
						my = ptInt.y; 
//						mx = pPolyMoveEnt->GetCenterPoint().x - ptInt.x; 
//						my = pPolyMoveEnt->GetCenterPoint().y - ptInt.y; 
						pAttachMove = pPolyMoveEnt;
						pAttachArray = pArray;
						rt = TRUE;
					}
				}break;
			}
			if(pTar)
			{
				delete pTar;
				pTar = NULL;
			}
			pArray = pArray->m_pNext;
			j++;
		}
//		ptbase -= ptv;
		pFollowMove->Move(-ptv.x,-ptv.y);
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
		i++;
	}
//////////////////////////////////////////////////////////////
//// array duplication handling
//////////////////////////////////////////////////////////////
#if 0
	pTar = NULL;
	CDPoint p1,p2;
	double l1,l2;
	int i1,i2;
	pFollowMove->Duplicate(pFollow);
	if(p1stMove->GetShapeType() == ENT_LINE)
	{
		pFollow->IsPerpendicular(p1stMove,ptbase,lng,no);
		if(pFollowMove->GetShapeType() != ENT_LINE)
		{
			pFollowMove->SetOriginPoint(ptbase);
			ptbase = pFollow->GetCenterPoint();
		}
	}
	else
	{
		CDPoint pt;
		pFollow->IsPerpendicular(p1stMove,pt,lng,no);
		if(no == NEARPOINT_CENTER)
		{
			ptbase = p1stMove->GetCenterPoint();
			if(pFollowMove->GetShapeType() != ENT_LINE)
			{
				if(ptbase.Length(pFollowMove->GetCenterPoint()) < pFollowMove->GetRadius())
					((CArc*)pFollowMove)->SetRadius(((CArc*)pFollowMove)->GetRadius() - ((CArc*)p1stMove)->GetRadius());
				else
					((CArc*)pFollowMove)->SetRadius(((CArc*)pFollowMove)->GetRadius() + ((CArc*)p1stMove)->GetRadius());
#ifdef _DEBUG
//			pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
			}
			else
				ptbase = pt;
		}
		else
			ptbase = pt;
	}
#ifdef _DEBUG
			ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
	pPolyMoveEnt = pPolyMove->GetHead();
	i = 0;
	lng = 1.e10;
	ptbase = ptOrg;
	while(pPolyMoveEnt)
	{
		ptbase = ptOrg;
		if(pPolyMoveEnt->GetShapeType() == ENT_LINE)
			ptv = pPolyMoveEnt->GetPoint() - ptbase;
		else
			ptv = pPolyMoveEnt->GetCenterPoint() - ptbase;
		pFollowMove->Move(ptv);
		ptbase += ptv;
#ifdef _DEBUG
		ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
		pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif

		pArray = pDrawGroup->GetHead();
		j = 0;
		while(pArray)
		{
			if((pArray->GetShapeType() != ENT_LINE) &&
				(pArray->GetShapeType() != ENT_ARC) &&
				(pArray->GetShapeType() != ENT_CIRCLE))
			{
				pArray = pArray->m_pNext;
				continue;
			}
			if(pArray == pFollow)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			switch(pPolyMoveEnt->GetShapeType())
			{ 
				case ENT_LINE:
				{ // poly move: line
					switch(pFollowMove->GetShapeType())
					{ 
						case ENT_LINE:
						{ // match: line
							lng = ((CLine*)pPolyMoveEnt)->Magnetic_FollowLine_Line_to_Array(pArray,pFollowMove,p1stMove,ptbase,ptInt);
							TRACE(_T("LINE_LINE length = %0.3f dx= %0.3f,dy= %0.3f\n"),lng,ptInt.x,ptInt.y);
						}break;
						case ENT_CIRCLE:
						case ENT_ARC:
						{// match: arc
							lng = ((CLine*)pPolyMoveEnt)->Magnetic_FollowLine_Arc(pArray,pFollowMove,p1stMove,ptbase,ptInt);
							TRACE(_T("LINE_ARC length = %0.3f dx= %0.3f,dy= %0.3f\n"),lng,ptInt.x,ptInt.y);
						}break;
					}
					if((lng < gap) && (lng < lngmin))
					{
						lngmin = lng;
						mx = -ptInt.x; 
						my = -ptInt.y; 
						pAttachMove = pPolyMoveEnt;
						pAttachArray = pArray;
						rt = TRUE;
					}
				}break;
				case ENT_ARC:
				{  // poly move: arc
					switch(pFollowMove->GetShapeType())
					{
						case ENT_LINE:
						{
							lng = ((CArc*)pPolyMoveEnt)->Magnetic_FollowArc_Line(pArray,pFollowMove,p1stMove,ptbase,ptInt);
						}break;
						case ENT_ARC:
						case ENT_CIRCLE:
						{
							lng = ((CArc*)pPolyMoveEnt)->Magnetic_FollowArc_Arc(pArray,pFollowMove,p1stMove,ptbase,ptInt);
						}break;
					}
					if((lng < gap) && (lng < lngmin))
					{
						TRACE(_T("i%d,j%d,dmove->array short length = %0.3f move ltype = %d array ltype = %d\n"),i,j,lng,pPolyMoveEnt->GetShapeType(),pArray->GetShapeType());
						lngmin = lng;
						mx = -ptInt.x; 
						my = -ptInt.y; 
//						mx = pPolyMoveEnt->GetCenterPoint().x - ptInt.x; 
//						my = pPolyMoveEnt->GetCenterPoint().y - ptInt.y; 
						pAttachMove = pPolyMoveEnt;
						pAttachArray = pArray;
						rt = TRUE;
					}
				}break;
			}
			pArray = pArray->m_pNext;
			j++;
		}
//		ptbase -= ptv;
		pFollowMove->Move(-ptv.x,-ptv.y);
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
		i++;
	}
#endif
	pTar = NULL;
	CDPoint p1,p2;

	double l1,l2;
	int i1,i2;
	pFollowMove->Duplicate(pFollow);
	if(p1stMove->GetShapeType() == ENT_LINE)
	{
		pFollow->IsPerpendicular(p1stMove,ptbase,lng,no);
		if(pFollowMove->GetShapeType() != ENT_LINE)
		{
			pFollowMove->SetOriginPoint(ptbase);
			ptbase = pFollow->GetCenterPoint();
		}
	}
	else
	{
		CDPoint pt;
		pFollow->IsPerpendicular(p1stMove,pt,lng,no);
		if(no == NEARPOINT_CENTER)
		{
			ptbase = p1stMove->GetCenterPoint();
			if(pFollowMove->GetShapeType() != ENT_LINE)
			{
				if(ptbase.Length(pFollowMove->GetCenterPoint()) < pFollowMove->GetRadius())
					((CArc*)pFollowMove)->SetRadius(((CArc*)pFollowMove)->GetRadius() - ((CArc*)p1stMove)->GetRadius());
				else
					((CArc*)pFollowMove)->SetRadius(((CArc*)pFollowMove)->GetRadius() + ((CArc*)p1stMove)->GetRadius());
//				((CArc*)pFollowMove)->Offset(p1stMove->GetCenterPoint(),p1stMove->GetRadius(),l1);
//				((CArc*)pFollowMove)->SetRadius(l1);
//				pFollowMove->Move((ptbase.x-pt.x),(ptbase.y-pt.y));
#ifdef _DEBUG
//			pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
			}
			else
				ptbase = pt;
		}
		else
			ptbase = pt;
	}
#ifdef _DEBUG
			ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
	pPolyMoveEnt = pPolyMove->GetHead();
	i=0;
	lng = 1.e10;
	while(pPolyMoveEnt)
	{
		pArray = pDrawGroup->GetHead();
		j=0;
		while(pArray)
		{
			if((pArray->GetShapeType() != ENT_LINE) &&
				(pArray->GetShapeType() != ENT_ARC) &&
				(pArray->GetShapeType() != ENT_CIRCLE))
			{
				pArray = pArray->m_pNext;
				continue;
			}
			if(pArray == pFollow)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			switch(pPolyMoveEnt->GetShapeType())
			{
				case ENT_LINE:
				case ENT_ARC:
					{
/*					if(pArray->GetShapeType() == ENT_ARC)
					{ // arc: compute from center
						ptv = pArray->GetCenterPoint() - ptbase;
						ptbase += ptv;
						pFollowMove->Move(ptv);
						pTar = pPolyMoveEnt->Offset(ptbase,0);
						i1 = pFollowMove->Intersection(pArray,ptbase,p1,ele);
						l1 = ptbase.Length(p1);
						i2 = pFollowMove->Intersection(pTar,ptbase,p2,ele);
						l2 = ptbase.Length(p2);
#ifdef _DEBUG
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				pTar->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,0,255));
//				ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//				p1.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
//				p2.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
						if((pArray->IsPtOn(p1) == TRUE) && (pTar->IsPtOn(p2) == TRUE))
						{
							i1 = 0;l1 = 1.e10;
							ptbase = p1;
//							goto NEXT;
						}
						else 
							delete pTar;
					}
*/
				i1 = pPolyMoveEnt->IsPerpendicular(pArray,p1,lng,no);
				if((pPolyMoveEnt == pAttachMove)	
					&& (pArray == pAttachArray)
					&& (pArray->GetShapeType() == ENT_ARC)
					&& (pPolyMoveEnt->GetShapeType() == ENT_ARC)
					)
				{ //first element of the part
					bint = FALSE;
				}
				else
				{
					if(pPolyMoveEnt->IsPtOn(p1) == TRUE)
					{
						CDPoint ptEnd;
						pTar = pPolyMoveEnt->Offset(ptbase,0);
						bint = TRUE;
						ptv = p1 - ptbase;
						ptbase += ptv;
						pFollowMove->Move(ptv);
						if(no == NEARPOINT_START)
							ptEnd = pArray->GetPoint();
						else
							ptEnd = pArray->GetPoint(FALSE);
						pTar->OffsetSelf(ptEnd,lng);
						i1 = pFollowMove->Intersection(pTar,ptbase,ptInt,ele);
					}
					else
						bint = FALSE;
				}
//NEXT:
				}break;
/*				case ENT_ARC:
				{
					ptv = pPolyMoveEnt->GetCenterPoint() - ptbase;
					ptbase += ptv;
					pFollowMove->Move(ptv);
//					pTar = new CCircle(pArray->GetPoint(),pPolyMoveEnt->GetRadius());
					pTar = pPolyMoveEnt->Offset(pArray->GetPoint(),0);
					pTar->Move(pArray->GetPoint().x-pPolyMoveEnt->GetCenterPoint().x,pArray->GetPoint().y-pPolyMoveEnt->GetCenterPoint().y);
					i1 = pFollowMove->Intersection(pTar,ptbase,p1,ele);
					l1 = ptbase.Length(p1);

					ptv = pArray->GetPoint(FALSE) - pArray->GetPoint();
					pTar->Move(ptv);

					i2 = pFollowMove->Intersection(pTar,ptbase,p2,ele);
					l2 = ptbase.Length(p2);
	#ifdef _DEBUG

///					pArray->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//					pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//					pTar->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//					p1.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,0,255));
//					p2.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
	#endif
					if((i1 != 0) && (i2 != 0))
					{
						bint = TRUE;
						if(l1 < l2)
						{
//							pTar->Move(-ptv.x,-ptv.y);
							ptInt = p1;
						}
						else
						{
							ptInt = p2;
						}
					}
					else if(i1 != 0)
					{
						bint = TRUE;
//						pTar->Move(-ptv.x,-ptv.y);
						ptInt = p1;
					}
					else if(i2 != 0)
					{
						bint = TRUE;
						ptInt = p2;
					}
					else
						bint = FALSE;
				}break;
*/
			}
			if((bint == TRUE) && (pTar != NULL))
			{
				if(pTar->IsPtOn(ptInt) == TRUE)
				{
					lng = ptbase.Length(ptInt);
					if((lng < gap) && (lng < lngmin))
					{
TRACE(_T("i%d,j%d,array->dmove short length = %0.3f move ltype = %d array ltype = %d\n"),i,j,lng,pPolyMoveEnt->GetShapeType(),pArray->GetShapeType());
						lngmin = lng;
//						mx = ptbase.x - ptInt.x; 
//						my = ptbase.y - ptInt.y; 
						mx = ptInt.x - ptbase.x; 
						my = ptInt.y - ptbase.y; 
						rt = TRUE;
					}
				}
			}
			if(pTar)
			{
				delete pTar;
				pTar = NULL;
			}
			pArray = pArray->m_pNext;
			j++;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
		i++;
	}
	delete pFollowMove;
	return rt || rt1;
}
#if 0
BOOL CPolyLine::Search_Nearest_Follow_Element(double gap,CDraw * pFollow,CDraw * p1stMove, CDrawLinkGroup * pDrawGroup,double & mx,double & my)
{
	ELEMENT ele;
	BOOL rt,rt1;
	CDraw * pSelArr[8];
	memset(pSelArr,0,sizeof(pSelArr));
	CLine bnd;
	CDraw * pPolyMoveEnt,* pArray, * pFollowMove,* pPolyEle;
	CPolyLine * pPolyMove;
	pPolyMove = this;
	CDPoint ptInt,ptv,ptmove,ptbase,pt,ptOrg;
	double lng,lngmin,ang;
	lngmin = 1.e10;
	int no,dir;
	BOOL rtint;
	rt = rt1 = FALSE;
	BOOL bint = FALSE;
	switch(pFollow->GetShapeType())
	{
		case ENT_LINE:pFollowMove = new CLine();break;
		case ENT_ARC:pFollowMove = new CArc();break;
		case ENT_CIRCLE:pFollowMove = new CCircle();break;
	}
	pFollowMove->Duplicate(pFollow);

	if(p1stMove->GetShapeType() == ENT_LINE)
		pFollow->IsPerpendicular(p1stMove,ptbase,lng,no);
	else
	{
		CDPoint pt;
		pFollow->IsPerpendicular(p1stMove,pt,lng,no);
		if(no == NEARPOINT_CENTER)
		{
			ptbase = p1stMove->GetCenterPoint();
			if(pFollowMove->GetShapeType() != ENT_LINE)
				pFollowMove->Move((ptbase.x-pt.x),(ptbase.y-pt.y));
			else
				ptbase = pt;
		}
		else
			ptbase = pt;
	}
	ptOrg = ptbase;
#ifdef _DEBUG
//		ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//		pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
//////////////////////////////////////////////////////////////
//// part processing section
//////////////////////////////////////////////////////////////
	ELEMENT ele1;
	memset(&ele,0,sizeof(ELEMENT));
	pPolyMoveEnt = pPolyMove->GetHead();
	while(pPolyMoveEnt)
	{
		pArray = pDrawGroup->GetHead();
		while(pArray)
		{
			if(pArray->GetShapeType() == ENT_POINT)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			if(pArray == pFollow)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			switch(pPolyMoveEnt->GetShapeType())
			{
				case ENT_LINE:
				{
					ptv = pPolyMoveEnt->GetPoint() - ptbase;
					ptbase += ptv;
					bint = ((CLine*)pPolyMoveEnt)->MagneticMovePolyLine(pFollowMove,pArray,ptv,ptbase,ptInt);
				}break;
				case ENT_ARC:
				{
					ptv = pPolyMoveEnt->GetCenterPoint() - ptbase;
					ptbase += ptv;
					bint = ((CArc*)pPolyMoveEnt)->MagneticMovePolyLine(pFollowMove,pArray,ptv,ptbase,ptInt);
				}break;
			}
			if(bint == TRUE)
			{
				lng = ptbase.Length(ptInt);
				if((lng < gap) && (lng < lngmin))
				{
#ifdef _DEBUG
		ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
		ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
					lngmin = lng;
					mx = ptInt.x - ptbase.x; 
					my = ptInt.y - ptbase.y; 
					rt = TRUE;
				}
			}
			pArray = pArray->m_pNext;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
	}
	//////////////////////////////////////////////////////////////
//// array duplication handling
//////////////////////////////////////////////////////////////
#if 0
	CDPoint p1,p2;
	double l1,l2;
	int i1,i2;
	pFollowMove->Duplicate(pFollow);
	if(p1stMove->GetShapeType() == ENT_LINE)
	{
		pFollow->IsPerpendicular(p1stMove,ptbase,lng,no);
		if(pFollowMove->GetShapeType() != ENT_LINE)
		{
			pFollowMove->SetOriginPoint(ptbase);
			ptbase = pFollow->GetCenterPoint();
		}
	}
	else
	{
		CDPoint pt;
		pFollow->IsPerpendicular(p1stMove,pt,lng,no);
		if(no == NEARPOINT_CENTER)
		{
			ptbase = p1stMove->GetCenterPoint();
			if(pFollowMove->GetShapeType() != ENT_LINE)
			{
				((CArc*)pFollowMove)->Offset(p1stMove->GetCenterPoint(),p1stMove->GetRadius(),l1);
				((CArc*)pFollowMove)->SetRadius(l1);
//				pFollowMove->Move((ptbase.x-pt.x),(ptbase.y-pt.y));
#ifdef _DEBUG
//			pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
			}
			else
				ptbase = pt;
		}
		else
			ptbase = pt;
	}
#ifdef _DEBUG
//			ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
	pPolyMoveEnt = pPolyMove->GetHead();
	while(pPolyMoveEnt)
	{
		pArray = pDrawGroup->GetHead();
		while(pArray)
		{
			if(pArray->GetShapeType() == ENT_POINT)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			if(pArray == pFollow)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			switch(pPolyMoveEnt->GetShapeType())
			{
				case ENT_LINE:
//				case ENT_ARC:
				{
					ptv = pArray->GetPoint() - ptbase;
					ptbase += ptv;
					bint = ((CLine*)pPolyMoveEnt)->MagneticMoveArrayLine(pFollowMove,pArray,ptv,ptbase,ptInt);
				}break;
				case ENT_ARC:
				{
					ptv = pPolyMoveEnt->GetCenterPoint() - ptbase;
					ptbase += ptv;
					bint = ((CArc*)pPolyMoveEnt)->MagneticMoveArrayLine(pFollowMove,pArray,ptv,ptbase,ptInt);
				}break;
			}
			if(bint == TRUE)
			{
				lng = ptbase.Length(ptInt);
				if((lng < gap) && (lng < lngmin))
				{
					lngmin = lng;
					mx = ptbase.x - ptInt.x; 
					my = ptbase.y - ptInt.y; 
					rt = TRUE;
				}
			}
			pArray = pArray->m_pNext;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
	}
#endif
	delete pFollowMove;
	return rt || rt1;
}
#endif
////////////////////////////////////////////////////////////////
//////////SearchNear_Perpendicular_PolyLine_Follow
////////////////////////////////////////////////////////////////
BOOL CPolyLine::SearchNear_Perpendicular_PolyLine_Follow(double gap,CDPoint * ptCursor,CDrawLinkGroup * pDrawGroup ,DOUBLELNG4 & lng_news,CDraw ** pFind)
{
	ELEMENT ele;
	BOOL rt,rt1;
	CDraw * pSelArr[8];
	memset(pSelArr,0,sizeof(pSelArr));
	CLine bnd;
	CDraw * pPolyMoveEnt,* pArray, * pBase,* pMove,* pPolyEle;
	CPolyLine * pPolyMove;
	pPolyMove = this;
	CDPoint ptInt,pttmp;
	double lng,ang,lng1;
	int type_dir = 0;
	BOOL rtint,bEdgeArc;
	rt = rt1 = FALSE;
	pMove = pBase = NULL;
	pBase = pFind[2];
	pMove = pFind[3];
//////////////////////////////////////////////////////////////
//// part processing section
//////////////////////////////////////////////////////////////
	ELEMENT ele1;
	memset(&ele,0,sizeof(ELEMENT));
	bEdgeArc = FALSE;
	pPolyMoveEnt = pPolyMove->GetHead();

//	if(pPolyMove->IsRectNearLength(gap,pPolyArray) == FALSE)
//		return FALSE;

	while(pPolyMoveEnt)
	{
		if(pBase != NULL)
		{
			if(pPolyMoveEnt == pBase)
			{
				pPolyMoveEnt = pPolyMoveEnt->m_pNext;
				continue;
			}
		}
		pArray = pDrawGroup->GetHead();
		while(pArray)
		{
			if(pBase != NULL)
			{
				if(pArray == pBase)
				{
					pArray = pArray->m_pNext;
					continue;
				}
			}
			if(pMove != NULL)
			{
				if(pArray == pMove)
				{
					pArray = pArray->m_pNext;
					continue;
				}
			}
			if(pArray->GetShapeType() == ENT_POINT)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			if(pArray->GetShapeType() == ENT_POLYLINE)
			{
				BOOL rt2;
				pPolyEle = ((CPolyLine*)pArray)->GetHead();
				while(pPolyEle)
				{
					rt2 = pPolyEle->IsPerpendicular(pPolyMoveEnt,ptInt,lng,type_dir);
					if((rt2 == TRUE) && (lng < gap) && (lng < lng_news.length[0]-ZERO))
					{
						lng_news.length[0] = lng;
						pFind[0] = pPolyEle;
						pFind[1] = pPolyMoveEnt;
						lng_news.type =  POLY_TO_ARRAY;
						rt = TRUE;
					}
					pPolyEle = pPolyEle->m_pNext;
				}
			}
			else
			{
				rtint = pArray->IsPerpendicular(pPolyMoveEnt,ptInt,lng,type_dir);
				if(rtint == TRUE)
				{
					if((lng < gap) && (lng > ZERO) && (lng < lng_news.length[0]-ZERO))
					{
						lng_news.length[0] = lng;
						pFind[0] = pArray;
						pFind[1] = pPolyMoveEnt;
						lng_news.type =  POLY_TO_ARRAY;
						rt = TRUE;
					}
				}
			}
			pArray = pArray->m_pNext;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
	}
//////////////////////////////////////////////////////////////
//// array duplication handling
//////////////////////////////////////////////////////////////
	pPolyMoveEnt = pPolyMove->GetHead();
	while(pPolyMoveEnt)
	{
		if(pBase != NULL)
		{
			if(pPolyMoveEnt == pBase)
			{
				pPolyMoveEnt = pPolyMoveEnt->m_pNext;
				continue;
			}
		}
/*		if(pMove != NULL)
		{
			if(pPolyMoveEnt == pMove)
			{

				pPolyMoveEnt = pPolyMoveEnt->m_pNext;
				continue;
			}
		}
*/
		pArray = pDrawGroup->GetHead();
		while(pArray)
		{
			if(pBase != NULL)
			{
				if(pArray == pBase)
				{
					pArray = pArray->m_pNext;
					continue;
				}
			}
			if(pMove != NULL)
			{
				if(pArray == pMove)
				{

					pArray = pArray->m_pNext;
					continue;
				}
			}
			if(pArray->GetShapeType() == ENT_POINT)
			{
				pArray = pArray->m_pNext;
				continue;
			}
			if(pArray->GetShapeType() == ENT_POLYLINE)
			{
				BOOL rt2;
				pPolyEle = ((CPolyLine*)pArray)->GetHead();
				while(pPolyEle)
				{
					rt2 = pPolyMoveEnt->IsPerpendicular(pPolyEle,ptInt,lng,type_dir);
					if((rt2 == TRUE) && (lng < gap) && (lng < lng_news.length[0]-ZERO))
					{
						lng_news.length[0] = lng;
						pFind[1] = pPolyEle;
						pFind[0] = pPolyMoveEnt;
						lng_news.type =  ARRAY_TO_POLY;
						rt = TRUE;
					}
					pPolyEle = pPolyEle->m_pNext;
				}
			}
			else
			{
				rtint = pPolyMoveEnt->IsPerpendicular(pArray,ptInt,lng,type_dir);
				if(rtint == TRUE)
				{
					if((lng < gap) && (lng > ZERO) && (lng < lng_news.length[0]-ZERO))
					{
						lng_news.length[0] = lng;
						pFind[1] = pArray;
						pFind[0] = pPolyMoveEnt;
						lng_news.type = ARRAY_TO_POLY;
						rt1 = TRUE;
					}
				}
			}
			pArray = pArray->m_pNext;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
	}
	return rt || rt1;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
//SearchNear_NEWS_DrawGroupCClLinkList_Thread
// find nearest element
//////////////////////////////////////////////////////
BOOL CPolyLine::SearchNear_Perpendicular_PolyLine_Thread(double gap,CDPoint * ptCursor,CDrawLinkGroup * pDrawGroup ,DOUBLELNG4 & lng_news,CDraw ** pFind)
{
	ELEMENT ele;
	BOOL rt,rt1,rt2;
	CDraw * pSelArr[8];
	memset(pSelArr,0,sizeof(pSelArr));
	CLine bnd;
	CDraw * pPolyMoveEnt,* pArray;
	CPolyLine * pPolyMove;
	pPolyMove = this;
	CDPoint ptInt,pttmp;
	double lng,ang,lng1;
	int type_dir = 0;
	BOOL rtint,bEdgeArc;
	rt = rt1 = FALSE;
//////////////////////////////////////////////////////////////
//// part processing section
//////////////////////////////////////////////////////////////
	ELEMENT ele1;
	memset(&ele,0,sizeof(ELEMENT));
	bEdgeArc = FALSE;
	pPolyMoveEnt = pPolyMove->GetHead();

//	if(pPolyMove->IsRectNearLength(gap,pPolyArray) == FALSE)
//		return FALSE;

	while(pPolyMoveEnt)
	{
		pArray = pDrawGroup->GetHead();
		while(pArray)
		{
			rtint = pArray->IsPerpendicular(pPolyMoveEnt,ptInt,lng,type_dir);
			if(rtint == TRUE)
			{
				if((lng < gap) && (lng > ZERO) && (lng < lng_news.length[0]-ZERO))
				{
					lng_news.length[0] = lng;
					if(pArray->GetShapeType() == ENT_POLYLINE)
					{
						pFind[0] = ((CPolyLine*)pArray)->FindPerpendicular(ptInt,pttmp,lng1);
					}
					else
						pFind[0] = pArray;
					pFind[1] = pPolyMoveEnt;
					lng_news.type =  POLY_TO_ARRAY;
					rt = TRUE;
				}
			}
			pArray = pArray->m_pNext;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
	}
//	return rt;
//////////////////////////////////////////////////////////////
//// array duplication handling
//////////////////////////////////////////////////////////////
	pPolyMoveEnt = pPolyMove->GetHead();
	while(pPolyMoveEnt)
	{
		pArray = pDrawGroup->GetHead();
		while(pArray)
		{
			rtint = pPolyMoveEnt->IsPerpendicular(pArray,ptInt,lng,type_dir);
			if(rtint == TRUE)
			{
				if((lng < gap) && (lng > ZERO) && (lng < lng_news.length[0]-ZERO))
				{
					lng_news.length[0] = lng;
					if(pArray->GetShapeType() == ENT_POLYLINE)
					{
						pFind[0] = ((CPolyLine*)pArray)->FindPerpendicular(ptInt,pttmp,lng1);
					}
					else
						pFind[0] = pArray;
					pFind[1] = pPolyMoveEnt;
					if(type_dir == NEARPOINT_CENTER)
						lng_news.type = POLY_TO_ARRAY;
					else
						lng_news.type = ARRAY_TO_POLY;
					rt1 = TRUE;
				}
			}
			pArray = pArray->m_pNext;
		}
		pPolyMoveEnt = pPolyMoveEnt->m_pNext;
	}
	return rt || rt1;
}


BOOL CPolyLine::SearchNear_Perpendicular_DrawGroup_Thread(double gap,CDPoint * ptCursor,CDrawLinkGroup * pDrawGrop,DOUBLELNG4 & lng_news,CDraw ** pFind)
{
	BOOL rtint,rt=FALSE;
	ELEMENT ele;
	CDPoint ptInt,pttmp;
	CDraw * pDraw,* pPolyEnt,*pDrawHead;
	double lng,ang;
	memset(&ele,0,sizeof(ELEMENT));
	pPolyEnt = GetHead();
	pDrawHead = pDrawGrop->GetHead();
	while(pPolyEnt)
	{
		pDraw = pDrawHead;
		while(pDraw)
		{
			if(pFind[2] == NULL)
				ele.no = 1;
			else
				pDraw->Intersection(pFind[2],CDPoint(0,0),pttmp,ele);

			if(ele.no != 0)
			{
				switch(pPolyEnt->GetShapeType())
				{
					case ENT_LINE:
					{
						pDraw->GetPerpendicular(pPolyEnt->GetPoint(),ptInt,lng);
						rtint = pDraw->IsPtOn(ptInt);
					}break;
					case ENT_ARC:
					{
						pDraw->GetPerpendicular(pPolyEnt->GetCenterPoint(),ptInt,lng);
						rtint = pDraw->IsPtOn(ptInt);
						if(rtint == TRUE)
						{
							ang = pPolyEnt->GetCenterPoint().Angle(ptInt);
							pttmp = pPolyEnt->GetCenterPoint().Rotate(ang,pPolyEnt->GetRadius());
							rtint = pPolyEnt->IsPtOn(pttmp);
							if(rtint == TRUE)
							{
								lng -= pPolyEnt->GetRadius();
								lng = fabs(lng);
							}
						}
						else
						{
							pDraw->GetPerpendicular(pPolyEnt->GetPoint(),ptInt,lng);
							rtint = pDraw->IsPtOn(ptInt);
						}
					}break;
				}
				if(rtint == TRUE)
				{
					if((lng < gap) && (lng > ZERO) && (lng < lng_news.length[0]-ZERO))
					{
						lng_news.length[0] = lng;
						pFind[0] = pDraw;
						pFind[1] = pPolyEnt;
						lng_news.type = 0;
						rt = TRUE;
					}
				}
			}
			pDraw = pDraw->m_pNext;
		}
		pPolyEnt = pPolyEnt->m_pNext;
	}
	return rt;
}

CDPoint  CPolyLine::GetRectTranslate(CDPoint & lb,CDPoint &rt,double & wd,double & ht)
{
	CDPoint ptlb,ptlt,ptrb,ptrt,ptCen;
	ptlb.x = ptlt.x = m_pRect->left;
	ptrb.x = ptrt.x = m_pRect->right;
	ptlb.y = ptrb.y = m_pRect->bottom;
	ptlt.y = ptrt.y = m_pRect->top;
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
	wd = rt.x - lb.x;
	ht = rt.y - lb.y;
	ptCen.x = lb.x + (wd/2);
	ptCen.y = lb.y + (ht/2);
	return ptCen;
}

BOOL CPolyLine::ReorderStart(CDPoint pt)
{
	if (!IsClosed())
		return FALSE;
	CDraw * pTemp,*pEle,* pNear;
	int no=0;
	double lng,lngn;
	lngn = 1e10;
	pNear = NULL;
	pEle = m_pHead;
	while(pEle)
	{
		lng = pt.Length(pEle->GetPoint());
		if(lng < lngn)
		{
			lngn = lng;
			pNear = pEle;
		}
		pEle = pEle->GetNext();
	}
	if(pNear == m_pHead)
		return FALSE;
	pTemp = m_pHead;
	m_pTail->m_pNext = pTemp;
	pTemp->m_pPre = m_pTail;
	m_pTail = pNear->m_pPre;
	m_pTail->m_pNext = NULL;
	m_pHead = pNear;
	m_pHead->m_pPre = NULL;
	return TRUE;
}

BOOL CPolyLine::ReorderStart(int no)
{
	if (!IsClosed())
		return FALSE;

	int N = (int)m_nVertex;
	if (no <= 0 || no >= N)
		return FALSE;

	CDraw** arr = new CDraw*[N];
	CDraw* pEle = m_pHead;
	for (int i = 0; i < N; i++)
	{
		arr[i] = pEle;
		pEle = pEle->m_pNext;
	}

	m_pHead = arr[no];
	m_pHead->m_pPre = NULL;

	CDraw* pPre = m_pHead;
	for (int i = 1; i < N; i++)
	{
		CDraw* pCur = arr[(no + i) % N];
		pPre->m_pNext = pCur;
		pCur->m_pPre = pPre;
		pPre = pCur;
	}
	pPre->m_pNext = NULL;
	m_pTail = pPre;

	delete[] arr;
	SetRect();
	return TRUE;
}
