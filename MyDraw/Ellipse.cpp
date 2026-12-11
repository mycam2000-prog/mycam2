#include "StdAfx.h"
#include "global_draw.h"
#include "polyline.h"

#include "Ellipse.h"
#include  "resource.h"


IMPLEMENT_SERIAL(CEllipse,CObject,1)
CEllipse::CEllipse(void)
{
	SetShapeType(ENT_ELLIPSE);
	m_pEnt = new CPolyLine();
	m_pArrDouble = NULL;
}

CEllipse::~CEllipse(void)
{
	delete m_pEnt;
	if(m_pArrDouble)
		delete [] m_pArrDouble;
}

CEllipse::CEllipse(int col,int layer,int ltype, float wdt, CDPoint ptCen, CDPoint ptMajor,double ratio,double angStart,double angEnd,double ang)
{
	m_pArrDouble = NULL;
	SetShapeType(ENT_ELLIPSE);
	SetLineType(ltype);
	SetColor(col);
	m_ptOrigin = ptCen;
	m_angRotate = ang;
	m_width = ptMajor.x/2;
	m_height = ptMajor.y/2;
	m_StartParam = angStart;
	m_EndParam = angEnd;
	m_MajorAxisEndPoint.x = m_width*cos(m_angRotate);
	m_MajorAxisEndPoint.y = m_height*sin(m_angRotate);
	m_MinorToMajorRatio = m_height / m_width;
	m_ang = m_MinorToMajorRatio * 10.;
	m_pEnt = new CPolyLine();
	SetLayer(layer);
	MakeEllipse();
}

/*
CEllipse::CEllipse(int col,int lay,CDPoint ptCen, CDPoint ptMajor,double ratio,double angStart,double angEnd,double dMirror)
{
	SetShapeType(ENT_ELLIPSE;
	CDraw * pDraw;
	SetOriginPoint(ptCen);
	m_angRotate = CDPoint(0.,0.).Angle(ptMajor);
	m_width = CDPoint(0.,0.).Length(ptMajor);
	m_height = m_width * ratio;
	m_ang = ratio * 10.;
	CDPoint pt1,pt2;
	if((m_width < 0.05) || (m_height < 0.05))
	{
		pt1.x = ptCen.x + cos(angStart) * m_width;
		pt1.y = ptCen.y + sin(angStart) * m_height;
		pt2.x = ptCen.x + cos(angEnd) * m_width;
		pt2.y = ptCen.y + sin(angEnd) * m_height;

		pt1 = ptCen.Rotate(pt1,m_angRotate);
		pt2 = ptCen.Rotate(pt2,m_angRotate);
		pDraw = new CLine(col,lay,pt1,pt2);
		m_pEnt->AddVertex(pDraw);
	}
	else
	{
		double angIntStart,angIntEnd;
		pt1.x = cos(angStart) * m_width;
		pt1.y = sin(angStart) * m_height;
		pt2.x = cos(angEnd) * m_width;
		pt2.y = sin(angEnd) * m_height;
		angIntStart = CDPoint(0.,0.).Angle(pt1);
		if(fabs(angIntStart - 0.001) < 0.001)
			angIntStart = 0.;
		angIntEnd = CDPoint(0.,0.).Angle(pt2);
		double bb;
		bb = fabs(angIntEnd);
		if(fabs(angIntEnd) < 0.001)
			angIntEnd = (PI + PI);
		MakeEllipse(m_angRotate,angStart,angEnd,angIntStart,angIntEnd);
	}
}
*/

CEllipse::CEllipse(VIEW * pView,CDPoint ptCen, CDPoint ptMajor,double ratio,double angStart,double angEnd,double ang)
{
	m_pArrDouble = NULL;
 	SetShapeType(ENT_ELLIPSE);
	m_ptOrigin = ptCen;
	m_angRotate = ang;
	m_width = ptMajor.x/2;
	m_height = ptMajor.y/2;
	m_MajorAxisEndPoint.x = m_width*cos(m_angRotate);
	m_MajorAxisEndPoint.y = m_height*sin(m_angRotate);
	m_MinorToMajorRatio = m_height / m_width;
	m_ang = m_MinorToMajorRatio * 10.;

	m_StartParam = angStart;
	m_EndParam = angEnd;
	m_pEnt = new CPolyLine();
	SetProperty(pView);
	MakeEllipse();
	if(ang != 0)
	{
		m_pEnt->Rotate(CDPoint(0,0),ang);
	}
	m_pEnt->Move(ptCen.x,ptCen.y);
	SetRect();
	SetData(m_pEnt);
}

void CEllipse::SetClosed(BOOL rt)
{
	GetPolyLine()->SetClosed(rt);
}

void CEllipse::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{
		ar << m_width << m_height << m_ang;
		ar << m_angRotate;
		ar << m_MajorAxisEndPoint.x << m_MajorAxisEndPoint.y << m_MajorAxisEndPoint.z;
		ar << m_MinorToMajorRatio;
		ar << m_StartParam;
		ar << m_EndParam;
		m_pEnt->Serialize(ar);
	}
	else
	{
		// TODO: add loading code here
		ar >> m_width >> m_height >> m_ang;
		ar >> m_angRotate;
		ar >> m_MajorAxisEndPoint.x >> m_MajorAxisEndPoint.y >> m_MajorAxisEndPoint.z;
		ar >> m_MinorToMajorRatio;
		ar >> m_StartParam;
		ar >> m_EndParam;
		m_pEnt->Serialize(ar);
	}
}
BOOL CEllipse::IsClosed()
{
	return GetPolyLine()->IsClosed();
}

void CEllipse::ConvertDXF(PENTELLIPSE pData)
{
	SetOriginPoint(pData->CenterPoint.x,pData->CenterPoint.y,pData->CenterPoint.z);
	m_MajorAxisEndPoint = CDPoint(pData->MajorAxisEndPoint.x,pData->MajorAxisEndPoint.y,pData->MajorAxisEndPoint.z);
	m_MinorToMajorRatio = pData->MinorToMajorRatio;
	m_StartParam = pData->StartParam;
	if(m_StartParam < 0)
	{
		m_StartParam += (PI + PI);
	}
	else if(m_StartParam > (PI+PI))
	{
		m_StartParam -= (PI + PI);
	}
	m_EndParam = pData->EndParam;
	if(m_EndParam < 0)
	{
		m_EndParam += (PI + PI);
	}
	else if(m_EndParam > (PI+PI))
	{
		m_EndParam -= (PI + PI);
	}
	m_angRotate = CDPoint(0.,0.).Angle(m_MajorAxisEndPoint);
	m_width = CDPoint(0.,0.).Length(m_MajorAxisEndPoint);
	m_height = m_width * m_MinorToMajorRatio;
	m_ang = m_MinorToMajorRatio * 10.;
	CDraw * pDraw;
	CDPoint pt1,pt2,ptStart;
	ptStart = GetOriginPoint() ;//+ m_MajorAxisEndPoint;
//	if(m_MinorToMajorRatio > 0.99999)
//	{
//		ptStart = GetOriginPoint() ;//+ m_MajorAxisEndPoint;
//	}
	if(m_MinorToMajorRatio < 0.1)
//	if((m_width < 0.05) || (m_height < 0.05))
	{
		pt1.x = ptStart.x + cos(m_StartParam) * m_width;
		pt1.y = ptStart.y + sin(m_StartParam) * m_height;
		pt2.x = ptStart.x + cos(m_EndParam) * m_width;
		pt2.y = ptStart.y + sin(m_EndParam) * m_height;
		if(pt1.Length(pt2) > 10)
		{
TRACE(_T("CEllipse::ConvertDXF(PENTELLIPSE pData) too rough\n"));
		}

		pt1 = pt1.Rotate(GetOriginPoint(),m_angRotate);
		pt2 = pt2.Rotate(GetOriginPoint(),m_angRotate);
		pDraw = new CLine(pt1,pt2);
		m_pEnt->AddVertex(pDraw);
		m_pEnt->SetRectAdd(pDraw);
		m_pEnt->SetRect();
	}
	else
	{
		MakeEllipse();
		if(fabs(m_StartParam - m_EndParam) > ZERO)
		{
			double ba = fabs(m_StartParam - m_EndParam);
			double ta = fabs(ba - (PI+PI));
			if(ta > ZERO)
				Trim();
		}
		if(fabs(m_angRotate) > ZERO)
		{
			GetPolyLine()->Rotate(CDPoint(0,0),m_angRotate);
		}
		GetPolyLine()->Move(GetOriginPoint());

	}
	((CPolyLine*)m_pEnt)->SetCount();

	m_pEnt->SetRect();
	SetRect();
}

BOOL CEllipse::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
/*
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("ELLIPSE"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, GetOriginPoint().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, GetOriginPoint().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, GetOriginPoint().z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 11, m_MajorAxisEndPoint.x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 21, m_MajorAxisEndPoint.y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 31, m_MajorAxisEndPoint.z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 40, m_MinorToMajorRatio);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 41, m_StartParam);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 42, m_EndParam);
*/
	m_pEnt->SetColor(GetColorNo(),TRUE);
	m_pEnt->dxfSaveLine(pFile,pLType);
	return TRUE;
}


void CEllipse::plotEntityScreen(VIEW * pView, CDC * pDC,int color,CDPoint pt)
{
	COLORREF col;
	col = GetColor(color);

	CPoint pt1,pt2;
	pt1 = GetOriginPoint(pt).Real2Screen(pView);
//	pt2 = GetEndPoint(pt).Real2Screen(pView);
//	pDC->SetROP2(R2_COPYPEN);
	CPen pen(PS_SOLID, 1, col), *pOldPen;
	pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(pt1.x,pt1.y);
	pDC->LineTo(pt2.x,pt2.y);
	if(color == COLOR_INFO)
	{
		Sleep(100);
		pen.DeleteObject();
		CPen pen(PS_SOLID, 1, CadColor[GetColorNo()]);
		pOldPen = pDC->SelectObject(&pen);
		pDC->MoveTo(pt1.x,pt1.y);
		pDC->LineTo(pt2.x,pt2.y);
	}
	pDC->SelectObject(pOldPen);
}
CDPoint CEllipse::GetPoint(BOOL start)
{
/*	CDPoint ptCen = GetOriginPoint();
	CDPoint pt1,pt2,pt;
	if(start)
	{
		pt1.x = ptCen.x + cos(m_StartParam) * m_width;
		pt1.y = ptCen.y + sin(m_StartParam) * m_height;
		pt = pt1.Rotate(ptCen,m_angRotate);
//		pt = ptCen.Rotate(pt1,m_angRotate);
	}
	else
	{
		pt2.x = ptCen.x + cos(m_EndParam) * m_width;
		pt2.y = ptCen.y + sin(m_EndParam) * m_height;
		pt = pt2.Rotate(ptCen,m_angRotate);
//		pt = ptCen.Rotate(pt2,m_angRotate);
	}
	return pt;
*/
	return GetPolyLine()->GetPoint(start);
}

BOOL CEllipse::Extrusion(double * pExt)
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
		CDPoint pt1;
		pt1.x = GetOriginPoint().x + cos(m_angRotate) * m_width;
		pt1.y = GetOriginPoint().y + sin(m_angRotate) * m_width;
		double ang = GetOriginPoint().Angle(pt1);
		Mirror(GetOriginPoint(),pt1);
		m_angRotate = m_angRotate - (m_angRotate - ang);
		rt =TRUE;
	}
	else
		rt =FALSE;
	return rt;
}
BOOL CEllipse::IsPtOn(CDPoint v)
{
	return m_pEnt->IsPtOn(v);
}


BOOL CEllipse::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	return m_pEnt->Intersection(pDraw,ptPick,ptInt,ele);
}

void CEllipse::Mirror(CDPoint pt1,CDPoint pt2)
{
	m_pEnt->Mirror(pt1,pt2);
}

void CEllipse::Rotate(CDPoint ptCen,double ang)
{
	m_pEnt->Rotate(ptCen,ang);
}
void CEllipse::Move(double x,double y,double z)
{
	m_ptOrigin.x += x;
	m_ptOrigin.y += y;
	m_ptOrigin.z += z;
	m_pEnt->Move(x,y,z);
	m_pEnt->MoveRect(x,y,z);
}
void CEllipse::Scale(CDPoint ptbase,double sx,double sy)
{
	m_pEnt->Scale(ptbase,sx,sy);
}

CDPoint CEllipse::GetQuart(CDPoint pt)
{
	CDPoint rt;
	double lng = 1e5;
	for(int i = 0;i < 4;i++)
	{ 
		CDPoint npt;
		npt.x = GetOriginPoint().x + cos((PI/2) * i) * m_width;
		npt.y = GetOriginPoint().y + sin((PI/2) * i) * m_height;
		npt = npt.Rotate(GetOriginPoint(),m_angRotate);
		double lg = pt.Length(npt);
		if(lg < lng)
		{
			rt = npt;
			lng = lg;
		}
	}
		return rt;
}

CDPoint CEllipse::FarPoint(CDPoint * pt, int &mode)
{
	CDPoint pts,pte,ptf;
	pts = GetPoint();
	pte = GetPoint(FALSE);
	if(pt->Length(pts) > pt->Length(pte))
	{
		ptf = pts;
		mode = 0;
	}
	else 
	{
		ptf =pte;
		mode = 1;
	}
	return  ptf;
//	return GetPolyLine()->FarPoint(pt,mode);
}
CDPoint CEllipse::NearPoint(CDPoint  * pt, int &mode)
{
	CDPoint pts,pte,ptn;
	pts = GetPoint();
	pte = GetPoint(FALSE);
	if(pt->Length(pts) < pt->Length(pte))
	{
		ptn = pts;
		mode = 0;
	}
	else
	{
		ptn =pte;
		mode = 1;
	}
	return  ptn;
}
double CEllipse::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double lng;
	lng = m_pEnt->FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
	return lng;
/*
 	if(lng > nMaxGap)
		return lng;
	else
	{
		if(snap == FIND_CEN)
			ptPick = GetOriginPoint();
		else if(snap == FIND_END)// && (m_pEnt->IsClosed() == FALSE))
		{
			CDPoint pts,pte;
			pts = GetPoint(TRUE);
			pte = GetPoint(FALSE);
			if(pt.Length(pts) < pt.Length(pte))
			{
				ptPick = pts;
			}
			else
			{
				ptPick = pte;
			}
			lng = pt.Length(ptPick);
		}
	}

	if(snap == FIND_CEN)
		ptPick = GetOriginPoint();
	else if(snap == FIND_END)// && (m_pEnt->IsClosed() == FALSE))
	{
		CDPoint pts,pte;
		pts = GetPoint(TRUE);
		pte = GetPoint(FALSE);
		if(pt.Length(pts) < pt.Length(pte))
		{
			ptPick = pts;
		}
		else
		{
			ptPick = pte;
		}
		lng = pt.Length(ptPick);
	}
	else if(snap == FIND_QRT)
	{
		ptPick = GetQuart(pt);
		lng = pt.Length(ptPick);
	}
	else
	{
		lng = m_pEnt->FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
	}
*/
	return lng;
}


CDPoint CEllipse::GetAng2Point(double ang)
{
	CDPoint pt;
	pt.x = GetOriginPoint().x + cos(ang) * m_width;
	pt.y = GetOriginPoint().y + sin(ang) * m_height;
	return pt;
}

double CEllipse::GetBetweenAng(double ang2)
{
	double ang;
		ang = m_EndParam - ang2;
	if(ang < 0.)
		ang = ang + PI + PI;
	return ang;
}


double CEllipse::GetBetweenAng()
{
	double ang;
		ang = m_EndParam - m_StartParam;
	if(ang < 0.)
		ang = ang + PI + PI;
	if(fabs(ang) < 1e-30) 
		ang = PI + PI;
	return ang;
}

BOOL CEllipse::IsSamePosition(CDraw * pDraw)
{
	if(pDraw->GetShapeType() != ENT_ELLIPSE)
		return FALSE;
	if(pDraw->GetOriginPoint().Length(GetOriginPoint()) > g_GetIngore_EntLength())
		return FALSE;
	if(fabs(((CEllipse*)pDraw)->m_MinorToMajorRatio-m_MinorToMajorRatio) > ZERO_SAME)
		return FALSE;
	if(fabs(((CEllipse*)pDraw)->m_StartParam-m_StartParam) > ZERO_SAME)
		return FALSE;
	if(fabs(((CEllipse*)pDraw)->m_EndParam-m_EndParam) > ZERO_SAME)
		return FALSE;
	if(fabs(((CEllipse*)pDraw)->m_angRotate-m_angRotate) > 0.001)
		return FALSE;
	if(((CEllipse*)pDraw)->m_MajorAxisEndPoint.Length(m_MajorAxisEndPoint) > 0.001)
		return FALSE;
	return TRUE;
}
#if 0
void CEllipse::Trim()
{
	CDPoint pt1,pt2;
	double angIntStart,angIntEnd,bang;

	pt1.x = cos(m_StartParam) * m_width;
	pt1.y = sin(m_StartParam) * m_height;
	pt2.x = cos(m_EndParam) * m_width;
	pt2.y = sin(m_EndParam) * m_height;
	angIntStart = CDPoint(0.,0.).Angle(pt1)+1e-5;
	angIntEnd = CDPoint(0.,0.).Angle(pt2)-1e-5;
	bang = angIntEnd - angIntStart;
	if(bang < 0)
	{
		bang += (PI + PI);
	}
	CDraw * pDraw,*pD,* pEnd,* pStart;
	pEnd = pStart = NULL;
	double a,b;
	pDraw = GetPolyLine()->GetHead();
	int no,cnt;
	no = cnt = 0;
 	while(pDraw)
	{
		pt1 = ((CArc*)pDraw)->GetEndPoint();
		a = CDPoint(0.,0.).Angle(pt1);
		b = angIntEnd - a;
		if(b < 0)
			b += (PI + PI);
		if(b < bang)
		{ // 끝점 포함
			pt1 = ((CArc*)pDraw)->GetStartPoint();
			a = CDPoint(0.,0.).Angle(pt1);
			b = angIntEnd - a;
			if(b < 0)
				b += (PI + PI);
			if(b > bang)
			{ // 시작점이 밖에 있을때
				pt1.x = cos(m_StartParam) * m_width;
				pt1.y = sin(m_StartParam) * m_height;
				a = pDraw->GetOriginPoint().Angle(pt1);
				((CArc*)pDraw)->SetAngle(a,TRUE);
				cnt++;
				pEnd = pDraw;
			}
			pDraw = pDraw->m_pNext;
		}
		else
		{ // 끝점이 밖에 있을떼
			pt1 = ((CArc*)pDraw)->GetStartPoint();
			a = CDPoint(0.,0.).Angle(pt1);
			b = angIntEnd - a;
			if(b < 0)
				b += (PI + PI);
			if(b < bang)
			{ // 시작점이 안에 있을때
				pt1.x = cos(m_EndParam) * m_width;
				pt1.y = sin(m_EndParam) * m_height;
				a = pDraw->GetOriginPoint().Angle(pt1);
				((CArc*)pDraw)->SetAngle(a,FALSE);
				pStart = pDraw;
				pDraw = pDraw->m_pNext;
				cnt++;
			}
			else
			{ // 모두 밖에 있을때
				pD = pDraw;
				pDraw = pDraw->m_pNext;
				GetPolyLine()->Extract(pD);
				delete pD;
			}
		}
		no++;
	}
	if(m_pEnt->GetHead() == NULL)
	{
		pt1.x = cos(m_StartParam) * m_width;
		pt1.y = sin(m_StartParam) * m_height;
		pt2.x = cos(m_EndParam) * m_width;
		pt2.y = sin(m_EndParam) * m_height;
/*		CDPoint pt3,ptCen,ptAng;
		pt3.x = cos(((m_StartParam + m_EndParam)/.2)) * m_width;
		pt3.y = sin(((m_StartParam + m_EndParam)/.2)) * m_height;

		double rad;
		g_GetCircle3Point(pt1.x,pt1.y,pt3.x,pt3.y,pt2.x,pt2.y,ptCen.x,ptCen.y,rad);

		ptAng.x = ptCen.Angle(pt2);
		ptAng.y = ptCen.Angle(pt1);
		pDraw = new CArc(0,0,ptCen,rad,ptAng.x,ptAng.y,DIR_CCW);
*/
		pDraw = new CLine(0,0,pt1,pt2);
		m_pEnt->AddData(pDraw);
		TRACE(_T("CEllipse::MakeEllipse() = m_pEnt->GetHead() == NULL\n"));
	}

	if(m_StartParam < m_EndParam)
	{
/*		pt1.x = cos(m_StartParam) * m_width;
		pt1.y = sin(m_StartParam) * m_height;
		pt2.x = cos(m_EndParam) * m_width;
		pt2.y = sin(m_EndParam) * m_height;
		CDPoint pt3,ptCen;
		double rad;
		pt3.x = cos(m_StartParam+(bang/2)) * m_width;
		pt3.y = sin(m_StartParam+(bang/2)) * m_height;
		g_GetCircle3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt3.x,pt3.y,ptCen.x,ptCen.y,rad);
		CDraw * pArc;
		pArc = new CArc(GetColorNo(),GetLayer(),ptCen,rad,pt1,pt2,1);
		GetPolyLine()->AddVertex(pArc);
*/		
		TRACE(_T("CEllipse::m_StartParam < m_EndParam = NULL\n"));
	}
	else
	{
		if((pStart != NULL) || (pEnd != NULL))
			GetPolyLine()->ResetLink(pStart,pEnd);//도형을 연속으로 이어줌
/*		double sa,ea;
		pDraw = GetPolyLine()->GetHead();
		while(pDraw)
		{
			if(pDraw->GetShapeType() == ENT_ARC)
			{
				sa = pDraw->GetAngle(TRUE);
				ea = pDraw->GetAngle(FALSE);
				if(fabs(sa-ea) < 1e-4)
				{
					pD = pDraw;
					pDraw = pDraw->m_pNext;
					GetPolyLine()->Extract(pD);
				}
				else
					pDraw = pDraw->m_pNext;
			}
			else
				pDraw = pDraw->m_pNext;
		}
*/
	}
	((CPolyLine*)m_pEnt)->SetClosed(FALSE);
}
#endif
void CEllipse::Trim()
{
	CDPoint pt1,pt2,pte,pts;
	double angIntStart,angIntEnd;
	CDraw * pDraw,*pD,* pEnd,* pStart;
	pEnd = pStart = NULL;
	double a;
	pDraw = GetPolyLine()->GetHead();
	if(m_EndParam > m_StartParam)
	{
		pt1.x = cos(m_StartParam) * m_width;
		pt1.y = sin(m_StartParam) * m_height;
		pt2.x = cos(m_EndParam) * m_width;
		pt2.y = sin(m_EndParam) * m_height;
		angIntStart = CDPoint(0.,0.).Angle(pt1)+1e-5;
		angIntEnd = CDPoint(0.,0.).Angle(pt2)-1e-5;
 		while(pDraw)
		{
			pte = ((CArc*)pDraw)->GetEndPoint();
			a = CDPoint(0.,0.).Angle(pte);
			if(a < angIntStart)
			{
				pD = pDraw;
				pDraw = pDraw->m_pNext;
				GetPolyLine()->Extract(pD);
				delete pD;
			}
			else if((a > angIntStart) && (a < angIntEnd))
			{
				pts = ((CArc*)pDraw)->GetStartPoint();
				a = CDPoint(0.,0.).Angle(pts);
				if(a < angIntStart)
				{ // 시작각에 걸침)
					pt1.x = cos(m_StartParam) * m_width;
					pt1.y = sin(m_StartParam) * m_height;
					a = pDraw->GetOriginPoint().Angle(pt1);
					((CArc*)pDraw)->SetAngle(a,TRUE);
					pStart = pDraw;
					pDraw = pDraw->m_pNext;
				}
				else
				{
					pDraw = pDraw->m_pNext;
				}
			}
			else if(a > angIntEnd)
			{
				pts = ((CArc*)pDraw)->GetStartPoint();
				a = CDPoint(0.,0.).Angle(pts);
				if(a < angIntEnd)
				{ // 시작각에 걸침)
					pt1.x = cos(m_EndParam) * m_width;
					pt1.y = sin(m_EndParam) * m_height;
					a = pDraw->GetOriginPoint().Angle(pt1);
					((CArc*)pDraw)->SetAngle(a,FALSE);
					pEnd = pDraw;
					pDraw = pDraw->m_pNext;
				}
				else
				{
					pD = pDraw;
					pDraw = pDraw->m_pNext;
					GetPolyLine()->Extract(pD);
					delete pD;
				}
			}
//			pDraw = pDraw->m_pNext;
		} // while
	}
	else
	{
		pt2.x = cos(m_StartParam) * m_width;
		pt2.y = sin(m_StartParam) * m_height;
		pt1.x = cos(m_EndParam) * m_width;
		pt1.y = sin(m_EndParam) * m_height;
		angIntStart = CDPoint(0.,0.).Angle(pt1)+1e-5;
		angIntEnd = CDPoint(0.,0.).Angle(pt2)-1e-5;
 		while(pDraw)
		{
			pte = ((CArc*)pDraw)->GetEndPoint();
			a = CDPoint(0.,0.).Angle(pte);
			if(a < angIntStart)
				pDraw = pDraw->m_pNext;
			else if((a > angIntStart) && (a < angIntEnd))
			{
				pts = ((CArc*)pDraw)->GetStartPoint();
				a = CDPoint(0.,0.).Angle(pts);
				if(a < angIntStart)
				{ // 시작각에 걸침)
					pt1.x = cos(m_EndParam) * m_width;
					pt1.y = sin(m_EndParam) * m_height;
					a = pDraw->GetOriginPoint().Angle(pt1);
					((CArc*)pDraw)->SetAngle(a,FALSE);
					pEnd = pDraw;
					pDraw = pDraw->m_pNext;
				}
				else
				{
					pD = pDraw;
					pDraw = pDraw->m_pNext;
					GetPolyLine()->Extract(pD);
					delete pD;
				}
			}
			else if(a > angIntEnd)
			{
				pts = ((CArc*)pDraw)->GetStartPoint();
				a = CDPoint(0.,0.).Angle(pts);
				if(a < angIntEnd)
				{ // 시작각에 걸침)
					pt1.x = cos(m_StartParam) * m_width;
					pt1.y = sin(m_StartParam) * m_height;
					a = pDraw->GetOriginPoint().Angle(pt1);
					((CArc*)pDraw)->SetAngle(a,TRUE);
					pStart = pDraw;
				}
				pDraw = pDraw->m_pNext;
			}
//			pDraw = pDraw->m_pNext;
		} // while
	}
	if(m_pEnt->GetHead() == NULL)
	{
		pt1.x = cos(m_StartParam) * m_width;
		pt1.y = sin(m_StartParam) * m_height;
		pt2.x = cos(m_EndParam) * m_width;
		pt2.y = sin(m_EndParam) * m_height;
		pDraw = new CLine(0,0,pt1,pt2);
		m_pEnt->AddData(pDraw);
		TRACE(_T("CEllipse::MakeEllipse() = m_pEnt->GetHead() == NULL\n"));
	}
	else if((pStart == NULL) || (pEnd == NULL))
	{
		m_pEnt->RemoveAll();
		pt1.x = cos(m_StartParam) * m_width;
		pt1.y = sin(m_StartParam) * m_height;
		pt2.x = cos(m_EndParam) * m_width;
		pt2.y = sin(m_EndParam) * m_height;
		pDraw = new CLine(0,0,pt1,pt2);
		m_pEnt->AddData(pDraw);
	}
	else
	{
		if(pStart == NULL)
		{
			ASSERT(pStart);
		}
		ASSERT(pStart);
		ASSERT(pEnd);
		GetPolyLine()->ResetLink(pStart,pEnd);//도형을 연속으로 이어줌
	}

	((CPolyLine*)m_pEnt)->SetClosed(FALSE);
}

void CEllipse::MakeEllipse()
{
	CDraw * pDraw;
	CDPoint ptCen2,ptCen3,ptStart;
	ptStart = CDPoint(0,0);  //GetOriginPoint();// + m_MajorAxisEndPoint;

	ptCen2 = ptStart;
	ptCen2.y += m_height;
	ptCen3 = ptStart;

	CDPoint pt1,pt2,ptAng;
	double ii = PI / 2.;
	double rad = 0.;
	m_ang = 10. * PI / 180.;
	CDrawLinkGroup * pGrp = new CDrawLinkGroup();
	do
	{
		ii = ii - m_ang;
		if(ii < 0.)
			ii = 0.;  
		pt1.x = ptStart.x + cos(ii) * m_width;
		pt1.y = ptStart.y + sin(ii) * m_height;
		pt2 = pt1.Mirror(ptCen2,ptCen3);
		g_GetCircle3Point(pt1.x,pt1.y,ptCen2.x,ptCen2.y,pt2.x,pt2.y,ptCen3.x,ptCen3.y,rad);
		if(rad != 0.)
		{
			ptAng.x = ptCen3.Angle(pt1);
			ptAng.y = ptCen3.Angle(ptCen2);
			pDraw = new CArc(0,0,ptCen3,rad,ptAng.x,ptAng.y,DIR_CCW);
			pDraw->SwapData();
 			pGrp->Add(pDraw);
			ptCen2 = pt1;
		}
	}
	while (ii > 0.);
//90-180
	CDraw * pArc1,* pArc2;
	CDrawLinkGroup * pGrpNew = new CDrawLinkGroup();
	pGrpNew->Copy(pGrp);
	pGrpNew->Mirror(ptStart,CDPoint(ptStart.x,ptStart.y+10));
	pGrp->Reverse();

	double sa;
// 끝과 처음을 한 요소로 만든다.
	pArc1 = pGrp->GetTail();
	 sa = ((CArc*)pArc1)->GetAngleStart();
	pGrp->RemoveAt(pArc1);
	pArc2 = pGrpNew->GetHead();
	((CArc*)pArc2)->SetAngleStart(sa);
	pGrp->AddGroup(0,pGrpNew);

	//180-360
	pGrpNew->Copy(pGrp);
	pGrpNew->Mirror(ptStart,CDPoint(ptStart.x+10,ptStart.y));
	pGrpNew->Reverse();

	pArc1 = pGrp->GetTail();
	sa = ((CArc*)pArc1)->GetAngleStart();
	pGrp->RemoveAt(pArc1);
	pArc2 = pGrpNew->GetHead();
	((CArc*)pArc2)->SetAngleStart(sa);

	pGrp->AddGroup(0,pGrpNew);

	pArc1 = pGrp->GetTail();
	sa = ((CArc*)pArc1)->GetAngleStart();
	pGrp->RemoveAt(pArc1);
	pArc2 = pGrp->GetHead();
	((CArc*)pArc2)->SetAngleStart(sa);


	m_pEnt->AddGroup(pGrp);
	m_pEnt->SetClosed(TRUE);
	pGrp->m_pHead = pGrp->m_pTail = NULL;

	delete pGrp;
	delete pGrpNew;
	return;

}

CDraw * CEllipse::Offset(CDPoint ptBase,double OffDist)
{
	CEllipse * pEll;
	pEll = new CEllipse();
	delete pEll->GetPolyLine();
	memcpy(&pEll->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	CDraw * pDraw = GetPolyLine()->Offset(ptBase,OffDist);
	pEll->SetData((CPolyLine*)pDraw);
	return pEll;
}

void CEllipse::SetDataParam(CDraw * pDraw)
{
	m_ang = ((CEllipse*)pDraw)->m_ang;
	m_width = ((CEllipse*)pDraw)->m_width;
	m_height = ((CEllipse*)pDraw)->m_height;
	m_angRotate = ((CEllipse*)pDraw)->m_angRotate;
	m_MajorAxisEndPoint = ((CEllipse*)pDraw)->m_MajorAxisEndPoint;
	m_MinorToMajorRatio  = ((CEllipse*)pDraw)->m_MinorToMajorRatio;
	m_StartParam  = ((CEllipse*)pDraw)->m_StartParam;
	m_EndParam  = ((CEllipse*)pDraw)->m_EndParam;
}

CDraw * CEllipse::MakeCircle()
{
	CDraw * pDraw = NULL;
	double min = fabs(1 - m_MinorToMajorRatio);
	if(min < ZERO)
	{
		double a1;
		a1 = fabs(m_StartParam-m_EndParam); 
		if(a1 < ZERO)
		{
			pDraw = new CCircle(GetOriginPoint(),m_width);
		}
		else if(fabs(a1-(PI+PI)) < ZERO)
			pDraw = new CCircle(GetOriginPoint(),m_width);
		else
		{
			CDPoint pt1,pt2;
			double angIntStart,angIntEnd;
			pt1.x = cos(m_StartParam) * m_width;
			pt1.y = sin(m_StartParam) * m_height;
			pt2.x = cos(m_EndParam) * m_width;
			pt2.y = sin(m_EndParam) * m_height;
			angIntStart = CDPoint(0.,0.).Angle(pt1);
			angIntEnd = CDPoint(0.,0.).Angle(pt2);
			angIntStart += m_angRotate;
			angIntEnd += m_angRotate;
			pDraw = new CArc(GetOriginPoint(),m_width,angIntStart,angIntEnd);
		}
	}
	return pDraw;
}

CDraw * CEllipse::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CEllipse();
	pDraw->Duplicate(this);
	return pDraw;
}


CDraw * CEllipse::Create_ClEle()
{
	CDraw * pDraw;
	pDraw = CreateEle();
//	pDraw->Duplicate(this);
	return pDraw;
}

BOOL CEllipse::Reverse()
{
	return m_pEnt->Reverse();
}

void CEllipse::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	SetDataParam(pDraw);
	m_pEnt->Duplicate(((CEllipse*)pDraw)->GetPolyLine());
}
double CEllipse::Area()
{
	double area = PI * m_width * m_height;
	return area;
}
double CEllipse::Length()
{
	double lng = (m_width+m_height)/4 - m_width*m_height/(m_width+m_height);
	lng *=  PI;
	return lng;
//	return PI * sqrt(2*((m_width * m_width) + (m_height*m_height)));
}

double CEllipse::GetLength()
{
	return m_pEnt->GetLength();
}

void CEllipse::SetRect()
{
	m_pEnt->SetRect();
	memcpy(m_pRect,m_pEnt->GetRect(),sizeof(REALRECT));
}

void CEllipse::Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo)
{
//	int lay = GetLayer();
//	m_pEnt->SetLayer(lay,true);
	m_pEnt->Explode(pAdd,pUndo);
}

void CEllipse::MoveRect(double x,double y,double z)
{
	m_pEnt->MoveRect(x,y,z);
	m_pRect->top += y;
	m_pRect->bottom += y;
	m_pRect->left += x;
	m_pRect->right += x;
}



CString CEllipse::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_ELLIPSE);
	strinfo.Format(str,GetColorNo(),GetLayer(),
		GetOriginPoint().x-ptOrg.x,GetOriginPoint().y-ptOrg.y,GetLengthLarge()*2
		,GetLengthShort()*2,GetAngleRotate()*180/PI,Length(),Area());
	return strinfo;
}

void CEllipse::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
		m_pEnt->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth);
}

void CEllipse::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);
  glDrawBuffer(GL_FRONT);

//  glPushAttrib(GL_ALL_ATTRIB_BITS);
//	glDisable(GL_DEPTH_TEST);
//	glEnable(GL_COLOR_LOGIC_OP);

/*  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
  glLoadIdentity();
	glOrtho(0, pView->WindowRight, 0, pView->WindowBottom, -1, 1);

  glViewport(-1, -1, pView->WindowRight + 2,  pView->WindowBottom + 2);

    
// save the current model view matrix
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();


// restore the old modelview and projection matrices
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
*/

	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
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
	glPopAttrib();
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CEllipse::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	double lng = GetLength();
	lng *= pView->ZoomLevel;

	glSetLineType(ltype,pView->ZoomLevel);
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));

	glSetLineType(ltype,pView->ZoomLevel);
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	m_pEnt->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
}

void CEllipse::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	double lng = GetLength();
	lng *= pView->ZoomLevel;

	glSetLineType(ltype,pView->ZoomLevel);
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));

	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		SetNoGenList(glGenLists(2));
		m_bDirty = true;
	}

	if(m_bDirty == true)
	{
		SetNoGenList(glGenLists(2));
		BeginList(GetNoGenList(),GL_COMPILE);
			glSetLineType(ltype,pView->ZoomLevel);
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
			m_pEnt->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		EndList();

		BeginList(GetNoGenList()+1,GL_COMPILE);
			rgbcolor = CadColor[g_Color_Select()];
			glSetLineType(ltype,pView->ZoomLevel);
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
			m_pEnt->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		EndList();
		m_bDirty = false;
	}
	glCallList(GetNoGenList());
	glDisable(GL_LINE_STIPPLE);
}


void CEllipse::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	m_pEnt->PlotEntity(pView,hdc,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
/*
	CDPoint pt,pt_old;
	CDraw * pDraw;
	pDraw = m_pEnt->GetAt(0);
	pt_old = pDraw->GetPoint();
	glVertex3d(pt.x,pt.y,pt.z);
	while(pDraw)
	{
		pt = pDraw->GetPoint(FALSE);
		PlotEntityLine(pView,hdc,rgbcolor,ltype,pt_old,pt);
		pt_old = pt;
		pDraw = pDraw->m_pNext;
	}
	CDPoint pt1,ptOld;
	double ang,inc;
	ang = inc = PI * 0.01;
	
	ptOld.x = m_ptOrigin.x + cos(0.) * m_width;
	ptOld.y = m_ptOrigin.y + sin(0.) * m_height;
	while(ang < (PI+PI))
	{
		pt1.x = m_ptOrigin.x + cos(ang) * (m_width);
		pt1.y = m_ptOrigin.y + sin(ang) * (m_height);
		PlotEntityLine(pView,hdc,rgbcolor,ptOld,pt1);
		ptOld = pt1;
		ang += inc;
	}
	pt1.x = m_ptOrigin.x + cos(0.) * m_width;
	pt1.y = m_ptOrigin.y + sin(0.) * m_height;
	PlotEntityLine(pView,hdc,rgbcolor,ptOld,pt1);
*/
}


void CEllipse::SetEntityHeader(ENTITYHEADER * pHeader)
{
	memcpy(&m_Header,pHeader,sizeof(ENTITYHEADER));
	memcpy(&m_pEnt->m_Header,pHeader,sizeof(ENTITYHEADER));
	return;
}

void CEllipse::SetLayer(short lay,bool bChild)
{
	m_Header.Layer = lay;
	m_pEnt->SetLayer(lay,bChild);
}

