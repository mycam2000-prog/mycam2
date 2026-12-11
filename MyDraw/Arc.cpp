
#include "stdafx.h"
#include <vector>
#include "global_draw.h"

#include "draw.h"

#include "line.h"
#include "circle.h"
#include "lwpolyline.h"
#include "polyline.h"
#include "arc.h"

#include "cl_ele.h"

using namespace std;

/////////////////////////////////////////////////////////////////////////////
// CLine 
/////////////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CArc,CObject,1)
CArc::CArc() : CDraw()
{
	m_angStart = m_angEnd = m_rad = 0.;
	m_dir = 1;
	SetShapeType(ENT_ARC);
}
CArc::CArc(int col,int layer,int ltype,double wdt,CDPoint ptCen,double rad,double angstart,double angend,int dir)
{
	SetShapeType(ENT_ARC);
	m_rad = rad;
	SetOriginPoint(ptCen);
	SetAngle(angstart,angend);
	SetColor(col);
	SetLayer(layer);
	SetLineType(ltype);
	m_Header.Thickness = wdt;
	m_dir = dir;
	SetRect();
}

CArc::CArc(int col,int layer,CDPoint ptCen,double rad,double angstart,double angend,int dir)
{
	SetShapeType(ENT_ARC);
	m_rad = rad;
	SetOriginPoint(ptCen);
	SetColor(col);
	SetLayer(layer);
	SetAngle(angstart,angend);
	m_dir = dir;
	SetRect();
}

CArc::CArc(int col,int layer,int ltype,double wdt,CDPoint ptCen,double rad, CDPoint pts,CDPoint pte,int dir)
{
	double sa,ea;
	SetShapeType(ENT_ARC);
	SetColor(col);
	SetLayer(layer);
	m_rad = rad;
	SetOriginPoint(ptCen);
	sa = ptCen.Angle(pts);
	ea = ptCen.Angle(pte);
	SetAngle(sa,ea);
	SetLineType(ltype);
	m_Header.Thickness = wdt;
	m_dir = dir;
	SetRect();
}

CArc::CArc(PENTARC pArc)
{
	SetShapeType(ENT_ARC);
	m_ptOrigin = &pArc->Point0;
	m_rad = pArc->Radius;
	m_angStart = pArc->StartAngle*PI_RAD;
	m_angEnd = pArc->EndAngle*PI_RAD;
	SetAngle(m_angStart,m_angEnd);
	m_dir = 1;
	SetRect();
}

CArc::CArc(CDPoint ptCen,double rad,double angstart,double angend,int dir)
{
	SetShapeType(ENT_ARC);
	m_rad = rad;
	SetOriginPoint(ptCen);
	SetAngle(angstart,angend);
	m_dir = dir;
	SetRect();
}

CArc::CArc(VIEW * pView,CDPoint ptCen,double rad,double angstart,double angend,int dir)
{
	SetShapeType(ENT_ARC);
	m_rad = rad;
	SetOriginPoint(ptCen);
	SetAngle(angstart,angend);
	m_dir = dir;
	SetProperty(pView);
	SetRect();
}

CArc::CArc(int col,int layer,CDPoint ptCen,double rad, CDPoint pts,CDPoint pte,int dir)
{
	double sa,ea;
	SetShapeType(ENT_ARC);
	SetColor(col);
	SetLayer(layer);
	m_rad = rad;
	SetOriginPoint(ptCen);
	sa = ptCen.Angle(pts);
	ea = ptCen.Angle(pte);
	m_angStart = sa;
	m_angEnd = ea;
	m_dir = dir;
	SetLineType(1);
	m_Header.Thickness = 1;
	SetRect();
}

CArc::~CArc()
{
}

UINT CArc::GetShapeTypeBits()
{
	return MY_ARC;
}


void CArc::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{
		ar << m_rad;
		ar << m_angStart;
		ar << m_angEnd;
		ar << m_dir;
	}
	else
	{
		// TODO: add loading code here
		ar >> m_rad;
		ar >> m_angStart;
		ar >> m_angEnd;
		ar >> m_dir;
	}
}

void CArc::Set(int col,int layer,CDPoint ptCen,double rad,double angstart,double angend,int dir)
{
	SetShapeType(ENT_ARC);
	m_rad = rad;
	m_ptOrigin = ptCen;
	m_angStart = angstart;
	m_angEnd = angend;
	SetColor(col);
	SetLayer(layer);
	m_dir = dir; 
	SetRect();
}
static const double ARC_PI  = 3.14159265358979323846;
static const double ARC_2PI = 6.28318530717958647692;

static double NormRad(double a)          // [0, 2π)
{
    a = fmod(a, ARC_2PI);
    if (a < 0.0) a += ARC_2PI;
    return a;
}

BOOL CArc::ApplyExtrusionArc()
{
    double N[3];
    memcpy(N, m_Header.ExtrusionDirection, sizeof(N));
    if (Vec3IsDefault(N)) return TRUE;

    // 원래 sweep (OCS, CCW, 라디안)
    double sweep = NormRad(m_angEnd - m_angStart);
    if (sweep < 1e-12) sweep = ARC_2PI;          // 전체 원

    // ---- (0,0,±1) : X 미러 ----
    if (fabs(N[0]) < 1e-9 && fabs(N[1]) < 1e-9)
    {
        if (N[2] > 0.0) return TRUE;

        m_ptOrigin.x = -m_ptOrigin.x;
        m_ptOrigin.z = -m_ptOrigin.z;

        m_angStart = NormRad(ARC_PI - m_angEnd);  // 미러 + 방향 반전
        m_angEnd   = m_angStart + sweep;          // 항상 end > start
        SetRect();
        return TRUE;
    }

    // ---- 일반 법선 : 끝점을 WCS로 보내서 atan2 ----
    double Ax[3], Ay[3];
    ArbitraryAxis(N, Ax, Ay);

    double ox = m_ptOrigin.x, oy = m_ptOrigin.y, oz = m_ptOrigin.z;
    m_ptOrigin.x = ox*Ax[0] + oy*Ay[0] + oz*N[0];
    m_ptOrigin.y = ox*Ax[1] + oy*Ay[1] + oz*N[1];
    m_ptOrigin.z = ox*Ax[2] + oy*Ay[2] + oz*N[2];

    double sa = m_angStart, ea = m_angEnd;        // 이미 라디안
    double ws = atan2(cos(sa)*Ax[1] + sin(sa)*Ay[1],
                      cos(sa)*Ax[0] + sin(sa)*Ay[0]);
    double we = atan2(cos(ea)*Ax[1] + sin(ea)*Ay[1],
                      cos(ea)*Ax[0] + sin(ea)*Ay[0]);

    if (N[2] < 0.0) { double t = ws; ws = we; we = t; }
    m_angStart = NormRad(ws);
    m_angEnd   = m_angStart + NormRad(we - ws);
    if (m_angEnd - m_angStart < 1e-12) m_angEnd = m_angStart + ARC_2PI;
    // 참고: N이 Z축과 평행하지 않으면 XY 투영은 타원 → CArc로는 근사일 뿐

    SetRect();
    return TRUE;
}

BOOL CArc::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("ARC"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbCircle"));
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, GetOriginPoint().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, GetOriginPoint().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, GetOriginPoint().z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 40, GetRadius());
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbArc"));
	if(GetDir() == DIR_CCW)
	{
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 50, GetAngleStart()*PI_DEG);
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 51, GetAngleEnd()*PI_DEG);
	}
	else
	{
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 50, GetAngleEnd()*PI_DEG);
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 51, GetAngleStart()*PI_DEG);
	}
	return TRUE;
}

void CArc::ReverseDir()
{
	SetDir(GetDir() ^ 1);
}
void  CArc::SwapData()
{
	SwapAngle();
}

void CArc::SwapAngleOnly()
{
	double ang;
	ang = m_angStart;
	m_angStart = m_angEnd;
	m_angEnd = ang;
}

void CArc::SwapAngle()
{
	double ang;
	ang = m_angStart;
	m_angStart = m_angEnd;
	m_angEnd = ang;
	ReverseDir();
}

double CArc::GetGapAngle(CDPoint pt,BOOL bStart)
{
	double ang = m_ptOrigin.Angle(pt);
	double ang1;
	if(bStart)
		ang1 = BetweenAng(m_angStart,ang);
	else
		ang1 = BetweenAng(ang,m_angEnd);

	return ang1;
}

BOOL CArc::IntersectExtend(BOOL st,double ang, CDraw * pDraw ,CDPoint ptPick,CDPoint & ptint, double & lngInt)
{
	BOOL rt,rt1,rt2;
	ELEMENT ele;
	CDPoint ptNear;
	int no;
	rt = FALSE;
	lngInt = 1.e7;
	no = this->Intersection(pDraw,ptPick,ptNear,ele);
	if(no == 0) return FALSE;
	rt1 = IsPtOn(ele.Strp);
	rt2 = IsPtOn(ele.Endp);
	if(rt1 || rt2)
		return FALSE;

	switch(pDraw->GetShapeType())
	{
		case ENT_LINE:
		{
			double a1,theta;
			ptint = ele.Strp;
			rt1 = pDraw->IsPtOn(ele.Strp);
			rt2 = pDraw->IsPtOn(ele.Endp);
			if(rt1 && rt2)
			{
				double a2,alpha;
				a1 = GetCenterPoint().Angle(ele.Strp);
				a2 = GetCenterPoint().Angle(ele.Endp);
				if(st == TRUE)
				{
					theta = BetweenAng(a1,ang);
					alpha = BetweenAng(a2,ang);
				}
				else
				{
					theta = BetweenAng(ang,a1);
					alpha = BetweenAng(ang,a2);
				}
				if(theta < alpha)
				{
					ptint = ele.Strp;
					lngInt = GetRadius() * theta;
				}
				else
				{
					ptint = ele.Endp;
					lngInt = GetRadius() * alpha;
				}
				rt = TRUE;
			}
			else if(rt1 || rt2)
			{
				if(rt1 == FALSE)
				{
					rt1 = pDraw->IsPtOn(ele.Endp);
					ptint = ele.Endp;
				}
				a1 = GetCenterPoint().Angle(ptint);
				if(st == TRUE)
					theta = BetweenAng(a1,ang);
				else
					theta = BetweenAng(ang,a1);
				lngInt = GetRadius() * theta;
				rt = TRUE;
			}
			else
				rt = FALSE;
		}break;
		case ENT_CIRCLE:
		case ENT_ARC:
		{
			double a1,theta;
			ptint = ele.Strp;
			rt1 = pDraw->IsPtOn(ele.Strp);
			rt2 = pDraw->IsPtOn(ele.Endp);
			if(rt1 && rt2)
			{
				double a2,alpha;
				a1 = GetCenterPoint().Angle(ele.Strp);
				a2 = GetCenterPoint().Angle(ele.Endp);
				if(st == TRUE)
				{
					theta = BetweenAng(a1,ang);
					alpha = BetweenAng(a2,ang);
				}
				else
				{
					theta = BetweenAng(ang,a1);
					alpha = BetweenAng(ang,a2);
				}
				if(theta < alpha)
				{
					ptint = ele.Strp;
					lngInt = GetRadius() * theta;
				}
				else
				{
					ptint = ele.Endp;
					lngInt = GetRadius() * alpha;
				}
				rt = TRUE;
			}
			else if(rt1 == TRUE)
			{
				rt1 = pDraw->IsPtOn(ele.Strp);
				ptint = ele.Strp;
				a1 = GetCenterPoint().Angle(ptint);
				if(st == TRUE)
					theta = BetweenAng(a1,ang);
				else
					theta = BetweenAng(ang,a1);
				lngInt = GetRadius() * theta;
				rt = TRUE;
			}
			else if(rt1 == TRUE)
			{
				rt1 = pDraw->IsPtOn(ele.Endp);
				ptint = ele.Endp;
				a1 = GetCenterPoint().Angle(ptint);
				if(st == TRUE)
					theta = BetweenAng(a1,ang);
				else
					theta = BetweenAng(ang,a1);
				lngInt = GetRadius() * theta;
				rt = TRUE;
			}
			else
				rt = FALSE;
		}break;
	}
	return rt;
}

CDPoint CArc::IntersectTrim(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
	CDPoint ptInt;
	lngInt = 0.;
	iNo = 0;
	int nIntNo = 0;
	double ang1stInt,angPick,ang2ndInt,angShout;
	angPick = GetGapAngle(ptPick,TRUE);
	ELEMENT ele;
	int intNo = Intersection(pDraw,ptPick,ptInt,ele);
	CDPoint ptTemp;
	if(intNo == 0)
	{
		if(ptPick.Length(this->GetPoint()) < (ptPick.Length(this->GetPoint(FALSE))))
		{
			ptInt = this->GetPoint();
		}
		else
		{
			ptInt = this->GetPoint(FALSE);
		}
		return ptInt;
	}
	angShout = 0.;
	BOOL bExist1st = (IsPtCrossOn(ele.Strp) & pDraw->IsPtOnTrim(ele.Strp,TRIM_TOL));
	BOOL bExist2nd =  (IsPtCrossOn(ele.Endp) & pDraw->IsPtOnTrim(ele.Endp,TRIM_TOL));
	if(bExist1st && bExist2nd)
	{
		ang1stInt = GetGapAngle(ele.Strp,TRUE);
		ang2ndInt = GetGapAngle(ele.Endp,TRUE);
		if((angPick < ang1stInt) && (angPick < ang2ndInt))
		{
			if(ang1stInt < ang2ndInt)
			{
				iNo = DIR_TO_START;
				angShout = BetweenAng(angPick,ang1stInt);
				ptInt = ele.Strp;
			}
			else
			{
				iNo = DIR_TO_START;
				angShout = BetweenAng(angPick,ang2ndInt);
				ptInt = ele.Endp;
			}
		}
		else if((angPick > ang1stInt) && (angPick > ang2ndInt))
		{  // ???콺 ????? ???? ??????
			if(ang1stInt < ang2ndInt)
			{
				iNo = DIR_TO_END;
				angShout = BetweenAng(ang2ndInt,angPick);
				ptInt = ele.Endp;
			}
			else
			{
				iNo = DIR_TO_END;
				angShout = BetweenAng(ang1stInt,angPick);
				ptInt = ele.Strp;
			}
		}
		else
		{
			iNo = DIR_TO_BOTH;
			if(bNear)
			{
				if(ang1stInt < ang2ndInt)
				{
					angShout = BetweenAng(ang1stInt,angPick);
					ptInt = ele.Strp;
				}
				else
				{
					angShout = BetweenAng(ang2ndInt,angPick);
					ptInt = ele.Endp;
				}
			}
			else
			{
				if(ang1stInt < ang2ndInt)
				{
					angShout = BetweenAng(angPick,ang2ndInt);
					ptInt = ele.Endp;
				}
				else
				{
					angShout = BetweenAng(angPick,ang1stInt);
					ptInt = ele.Strp;
				}
			}
		}
	}
	else if(bExist1st)
	{  // ele.Strp ????
		ang1stInt = GetGapAngle(ele.Strp,TRUE);
		if(angPick < ang1stInt)
		{
			iNo = DIR_TO_START;
			angShout = BetweenAng(angPick,ang1stInt);
			ptInt = ele.Strp;
		}
		else
		{
			iNo = DIR_TO_END;
			angShout = BetweenAng(ang1stInt,angPick);
			ptInt = ele.Strp;
		}
	}
	else if(bExist2nd)
	{  // ele.Strp ????
		ang2ndInt = GetGapAngle(ele.Endp,TRUE);
		if(angPick < ang2ndInt)
		{
			iNo = DIR_TO_START;
			angShout = BetweenAng(angPick,ang2ndInt);
			ptInt = ele.Endp;
		}
		else
		{
			iNo = DIR_TO_END;
			angShout = BetweenAng(ang2ndInt,angPick);
			ptInt = ele.Endp;
		}
	}
	else
		iNo = 0;

	lngInt = GetRadius() * angShout;
	return ptInt;
}

CDPoint CArc::Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
	lngInt = 0.;
	CDPoint ptInt = CDPoint(0,0);
	iNo = 0;
	int nIntNo = 0;
	double ang1stInt,angPick,ang2ndInt,angShout;
	angPick = GetGapAngle(ptPick,TRUE);
	ELEMENT ele;
	int intNo = Intersection(pDraw,ptPick,ptInt,ele);
	CDPoint ptTemp;
	if(intNo == 0)
	{
		if(ptPick.Length(this->GetPoint()) < (ptPick.Length(this->GetPoint(FALSE))))
		{
			ptInt = this->GetPoint();
		}
		else
		{
			ptInt = this->GetPoint(FALSE);
		}
		return ptInt;
	}
	angShout = 0.;
//	BOOL bExist1st = pDraw->IsPtOnLine(ele.Strp,ptTemp,lngInt) & IsPtOnLine(ele.Strp,ptTemp,lngInt);
//	BOOL bExist2nd = pDraw->IsPtOnLine(ele.Endp,ptTemp,lngInt) & IsPtOnLine(ele.Endp,ptTemp,lngInt);
	BOOL bExist1st = pDraw->IsPtOn(ele.Strp) & IsPtOn(ele.Strp);
	BOOL bExist2nd = pDraw->IsPtOn(ele.Endp) & IsPtOn(ele.Endp);
	if(bExist1st && bExist2nd)
	{
		ang1stInt = GetGapAngle(ele.Strp,TRUE);
		ang2ndInt = GetGapAngle(ele.Endp,TRUE);
		if((angPick < ang1stInt) && (angPick < ang2ndInt))
		{
			if(ang1stInt < ang2ndInt)
			{
				iNo = 1;
				angShout = BetweenAng(angPick,ang1stInt);
				ptInt = ele.Strp;
			}
			else
			{
				iNo = 1;
				angShout = BetweenAng(angPick,ang2ndInt);
				ptInt = ele.Endp;
			}
		}
		else if((angPick > ang1stInt) && (angPick > ang2ndInt))
		{  // ???콺 ????? ???? ??????
			if(ang1stInt < ang2ndInt)
			{
				iNo = 2;
				angShout = BetweenAng(ang2ndInt,angPick);
				ptInt = ele.Endp;
			}
			else
			{
				iNo = 2;
				angShout = BetweenAng(ang1stInt,angPick);
				ptInt = ele.Strp;
			}
		}
		else
		{
			iNo = 3;
			if(bNear)
			{
				if(ang1stInt < ang2ndInt)
				{
					angShout = BetweenAng(ang1stInt,angPick);
					ptInt = ele.Strp;
				}
				else
				{
					angShout = BetweenAng(ang2ndInt,angPick);
					ptInt = ele.Endp;
				}
			}
			else
			{
				if(ang1stInt < ang2ndInt)
				{
					angShout = BetweenAng(angPick,ang2ndInt);
					ptInt = ele.Endp;
				}
				else
				{
					angShout = BetweenAng(angPick,ang1stInt);
					ptInt = ele.Strp;
				}
			}
		}
	}
	else if(bExist1st)
	{  // ele.Strp ????
		ang1stInt = GetGapAngle(ele.Strp,TRUE);
		if(angPick < ang1stInt)
		{
			iNo = 1;
			angShout = BetweenAng(angPick,ang1stInt);
			ptInt = ele.Strp;
		}
		else
		{
			iNo = 2;
			angShout = BetweenAng(ang1stInt,angPick);
			ptInt = ele.Strp;
		}
	}
	else if(bExist2nd)
	{  // ele.Strp ????
		ang2ndInt = GetGapAngle(ele.Endp,TRUE);
		if(angPick < ang2ndInt)
		{
			iNo = 1;
			angShout = BetweenAng(angPick,ang2ndInt);
			ptInt = ele.Endp;
		}
		else
		{
			iNo = 2;
			angShout = BetweenAng(ang2ndInt,angPick);
			ptInt = ele.Endp;
		}
	}
	else
		iNo = 0;

	lngInt = GetRadius() * angShout;
	return ptInt;
}

BOOL CArc::IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt)
{
	BOOL rt = FALSE;;
	ELEMENT ele;
	int ii;
	ii = Intersection(pDraw,ptPick,ptInt,ele);
	if(ii != 0)
	{
		rt = (pDraw->IsPtOn(ptInt) & IsPtOn(ptInt));
		if(rt == FALSE)
		{
			rt = (pDraw->IsPtOn(ele.Strp) & IsPtOn(ele.Strp));
			if(rt == TRUE)
			{
				ptInt = ele.Strp;
			}
			else
			{
				rt = (pDraw->IsPtOn(ele.Endp) & IsPtOn(ele.Endp));
				if(rt == TRUE)
				{
					ptInt = ele.Strp;
				}
			}
		}
	}
	return rt;
}


int CArc::Intersection(ELEMENT * pTar,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	CDPoint ptint2;
	switch(pTar->style)
	{
	  case ENT_LINE:
		{
			rt = ele.no =IntSL2C(pTar->Strp,pTar->Endp, GetOriginPoint(), fabs(GetRadius()),ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
	  case ENT_CIRCLE:
		{
			rt = ele.no =IntSC2C(GetOriginPoint(), fabs(GetRadius()),pTar->Strp, pTar->r,ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}
	  case ENT_ARC:
		{
			rt = ele.no =IntSC2C(GetOriginPoint(), fabs(GetRadius()),pTar->Strp, pTar->r,ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
		default:
			rt = ele.no = 0;break;
	}
	return rt;
}
int CArc::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	CDPoint ptint2;
	switch(pDraw->GetShapeType())
	{
	  case ENT_LINE:
		{
			rt = ele.no =IntSL2C(pDraw->GetOriginPoint(), ((CLine*)pDraw)->GetEndPoint(), GetOriginPoint(), fabs(GetRadius()),ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
	  case ENT_CIRCLE:
		{
			rt = ele.no =IntSC2C(GetOriginPoint(), fabs(GetRadius()),pDraw->GetOriginPoint(), fabs(((CCircle*)pDraw)->GetRadius()),ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
	  case ENT_ARC:
		{
			rt = ele.no =IntSC2C(GetOriginPoint(), fabs(GetRadius()),pDraw->GetOriginPoint(), fabs(((CArc*)pDraw)->GetRadius()),ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
		case ENT_POLYLINE:
		case ENT_LWPOLYLINE:
		{
			rt = ((CLWPolyLine*)pDraw)->Intersection(this,ptPick,ptInt,ele);
		}break;
		default:
			rt = ele.no = 0;break;
	}
	return rt;
}

void CArc::SetRadius(double rad)
{
	m_rad  = rad;
}

int CArc::OffsetSide(CDPoint ptRef)
{
    double dx = ptRef.x - m_ptOrigin.x;
    double dy = ptRef.y - m_ptOrigin.y;
    double d  = sqrt(dx*dx + dy*dy);
    if (d < 1.0e-12) return OFF_LEFT;


    bool bOutside = (d >= m_rad);   // 기준점이 원호 바깥인가

    // CCW: 바깥=오른쪽(-1), 안=왼쪽(+1)
    // CW : 바깥=왼쪽(+1),  안=오른쪽(-1)
    if (m_dir == DIR_CCW) 
			return bOutside ? OFF_RIGHT : OFF_LEFT;
    else
			return bOutside ? OFF_LEFT : OFF_RIGHT;
}

int CArc::Offset(CDPoint ptBase,double OffDist,ELEMENT & ele)
{
	double lng = ele.Strp.Length(ptBase);
	if(lng > m_rad)
		ele.r += OffDist;
	else
		ele.r -= OffDist;
	return 0;
}
CDraw * CArc::Offset(CDPoint ptBase,double OffDist)
{
	CDraw * pEle;
	pEle = CreateEle();
	Offset(ptBase,OffDist,((CArc*)pEle)->m_rad);
	return pEle;
}
void CArc::Offset(CDPoint ptBase,double OffDist,CArc & arc)
{
	arc.Duplicate(this);
	Offset(ptBase,OffDist,arc.m_rad);
}

void  CArc::Offset(CDPoint ptBase,double OffDist,double & rad)
{
	double lng = GetCenterPoint().Length(ptBase);
	if(lng > m_rad)
		rad = m_rad + OffDist;
	else
		rad = m_rad - OffDist;
}

void CArc::OffsetSelf(CDPoint ptBase,double OffDist)
{
	double lng = GetCenterPoint().Length(ptBase);
	if(lng > m_rad)
		SetRadius(m_rad + OffDist);
	else
		SetRadius(m_rad - OffDist);
}

void CArc::OffsetSelf(double OffDist)
{
	if(GetDir() == DIR_CCW)
		SetRadius(m_rad - OffDist);
	else
		SetRadius(m_rad + OffDist);
}

CDraw * CArc::Offset(double OffDist)
{
	CDraw * pL;
	CDPoint pts,pte;
	pL = CreateEle();
	if(GetDir() == DIR_CCW)
		((CArc*)pL)->SetRadius(m_rad - OffDist);
	else
		((CArc*)pL)->SetRadius(m_rad + OffDist);
	return pL;
}


void CArc::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	m_angStart = ((CArc*)pDraw)->m_angStart;
	m_angEnd = ((CArc*)pDraw)->m_angEnd;
	m_rad = ((CArc*)pDraw)->m_rad;
	m_dir = ((CArc*)pDraw)->m_dir;
}

void CArc::Move(double x,double y,double z)
{
	m_ptOrigin = m_ptOrigin.Move(x,y,z);
}

void CArc::Move(CDPoint pt)
{
	m_ptOrigin = m_ptOrigin.Move(pt.x,pt.y,pt.z);
}


void CArc::operator=(CDraw * pDraw)
{
	Duplicate(pDraw);
	return;
}					


BOOL CArc::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	BOOL rt = FALSE;
	int n1st,n2nd,nOr;
	n1st = RectIn(min,max,GetStartPoint());
	n2nd = RectIn(min,max,GetEndPoint());
	nOr = n1st | n2nd;
	if((n1st == 1) && (n2nd == 1))
		return TRUE;
	CDPoint pt1,pt2,ptint,ip;
	double lng;
	CLine line;
	pt1 = CDPoint(min.x,max.y);
	pt2 = min;
	line.SetOriginPoint(pt2);
	line.SetEndPoint(pt1);
	int ii;
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if((IsPtOnLine(ele.Strp,ip,lng) && line.IsPtOnLine(ele.Strp,ip,lng)) ||
			(IsPtOnLine(ele.Endp,ip,lng) && line.IsPtOnLine(ele.Endp,ip,lng)))
			return TRUE;
	}
	pt1 = CDPoint(min.x,max.y);
	pt2 = max;
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if((IsPtOnLine(ele.Strp,ip,lng) && line.IsPtOnLine(ele.Strp,ip,lng)) ||
			(IsPtOnLine(ele.Endp,ip,lng) && line.IsPtOnLine(ele.Endp,ip,lng)))
			return TRUE;
	}

	pt1 = max;
	pt2 = CDPoint(max.x,min.y);
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if((IsPtOnLine(ele.Strp,ip,lng) && line.IsPtOnLine(ele.Strp,ip,lng)) ||
			(IsPtOnLine(ele.Endp,ip,lng) && line.IsPtOnLine(ele.Endp,ip,lng)))
			return TRUE;
	}
	pt1 = CDPoint(max.x,min.y);
	pt2 = min;
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if((IsPtOnLine(ele.Strp,ip,lng) && line.IsPtOnLine(ele.Strp,ip,lng)) ||
			(IsPtOnLine(ele.Endp,ip,lng) && line.IsPtOnLine(ele.Endp,ip,lng)))
			return TRUE;
	}
	return rt;
}


void CArc::Duplicate(ELEMENT & ele)
{
	ele.style = ENT_ARC;
	ele.Strp = GetOriginPoint();
	ele.Endp.x = m_angStart;
	ele.Endp.y = m_angEnd;
	ele.r = m_rad;
}

CDraw * CArc::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CArc();
	pDraw->Duplicate(this);
	return pDraw;
}

CDraw * CArc::Create_ClEle(CDPoint pt,bool bstart)
{
	CDraw * pDraw;
	pDraw = CreateEle();
	if(bstart == true)
		pDraw->SetPoint(pt);
	else
		pDraw->SetPoint(pt,false);
	return pDraw;
}

CDraw * CArc::Create_ClEle()
{
	CDraw * pDraw;
	pDraw = CreateEle();
	pDraw->Duplicate(this);
	return pDraw;
}

BOOL CArc::Extrusion(double * pExt)
{
	return ApplyExtrusionArc();
	BOOL rt = TRUE;
	double ex,ey,ez;
	ex = pExt[0];
	ey = pExt[1];
	ez = pExt[2];
	if((fabs(ex - 0) < ZERO_UCS) && (fabs(ey - 0) < ZERO_UCS) && (ez >= 0))
	{
		rt =TRUE;
	}
	else if((fabs(ex - 0) < ZERO_UCS) && (fabs(ey - 0) < ZERO_UCS) && (ez < 0))
	{
		Mirror(CDPoint(0,0),CDPoint(0,10));
		SwapAngle();
		SetRect();
		rt =TRUE;
	}
	else
	{
		CDPoint ptCen;
		ptCen = GetOriginPoint().EyeCoordi(ex,ey,ez);
		SetRect();
	}
	return rt;
}


CDraw * CArc::CopyAndRepleaceAngle(double sa,double ea,double rad)
{
	CArc * pDraw;
	pDraw = new CArc();
	pDraw->Duplicate(this);
	pDraw->SetAngle(sa,ea);
	if(rad != 0.)
		pDraw->SetRadius(rad);
	return pDraw;
}

void CArc::Mirror(CDPoint pt1,CDPoint pt2)
{
/*	CDPoint ptS,ptE;
	ptS = GetStartPoint().Mirror(pt1,pt2);
	ptE = GetEndPoint().Mirror(pt1,pt2);
	m_ptOrigin = GetOriginPoint().Mirror(pt1,pt2);
	m_angStart = m_ptOrigin.Angle(ptE);
	m_angEnd = m_ptOrigin.Angle(ptS);
//	ReverseDir();
*/
	m_ptOrigin = GetOriginPoint().Mirror(pt1,pt2);
	double ang,sa,ea;
	ang = pt1.Angle(pt2);
	sa = m_angStart - ang - (PI + PI);
	sa = -sa + ang;

	ea = m_angEnd - ang - (PI + PI);
	ea = -ea + ang;
	m_angStart = sa;
	m_angEnd = ea;
	if(m_angStart > (PI + PI))
		m_angStart -= (PI + PI);
	if(m_angEnd > (PI + PI))
		m_angEnd -= (PI + PI);
	ReverseDir();
	return;
}

void CArc::Scale(CDPoint ptbase,double sx,double sy)
{
  CDPoint ptS,ptE,ptCen;
  ptS = GetStartPoint();
	ptS.x = (ptS.x - ptbase.x) * fabs(sx) + ptbase.x;
	ptS.y = (ptS.y - ptbase.y) * fabs(sy) + ptbase.y;
  ptE = GetEndPoint();
	ptE.x = (ptE.x - ptbase.x) * fabs(sx) + ptbase.x;
	ptE.y = (ptE.y - ptbase.y) * fabs(sy) + ptbase.y;
	if(sx > sy)
	  m_rad *= sx;
	else
	  m_rad *= sy;

	m_ptOrigin.x = (m_ptOrigin.x - ptbase.x) * fabs(sx) + ptbase.x;
	m_ptOrigin.y = (m_ptOrigin.y - ptbase.y) * fabs(sy) + ptbase.y;
  m_angStart = m_ptOrigin.Angle(ptS);
  m_angEnd = m_ptOrigin.Angle(ptE);
	return;
}

void CArc::SetAngleStart(double sa)
{
	m_angStart = sa;
	if(m_angStart > (PI+PI))
	{
		m_angStart -= (PI+PI);
		SetAngleStart(m_angStart);
	}
	else if(m_angStart < 0.)
	{
		m_angStart += (PI+PI);
		SetAngleStart(m_angStart);
	}
}
void CArc::SetAngleEnd(double ea)
{
	m_angEnd = ea;
	if(m_angEnd > (PI+PI))
	{
		m_angEnd -= (PI+PI);
		SetAngleEnd(m_angEnd);
	}
	else if(m_angEnd < 0.)
	{
		m_angEnd += (PI+PI);
		SetAngleEnd(m_angEnd);
	}
}
void CArc::SetAngle(double sa,double ea)
{
	SetAngleStart(sa);
	SetAngleEnd(ea);
}

void CArc::Translate(double x, double y, double xScale, double yScale, double Rotation,double cx,double cy,int Xmirror,int Ymirror)
{
	CDPoint pts,pte;
	pts = GetPoint();
	pte = GetPoint(FALSE);
	ConvertMatrix(m_ptOrigin,m_ptOrigin.x,m_ptOrigin.y,m_ptOrigin.z);
	ConvertMatrix(pts,pts.x,pts.y,pts.z);
	ConvertMatrix(pte,pte.x,pte.y,pte.z);
	double sa,ea;
	sa = m_ptOrigin.Angle(pts);
	ea = m_ptOrigin.Angle(pte);
	SetAngle(sa,ea);
	int dir = m_dir;
	if(Xmirror == 1)
	{
		dir = dir ^ 1;
	}
	if(Ymirror == 1)
	{
		dir = dir ^ 1;
	}
	m_dir = dir;
}

void CArc::Rotate(CDPoint ptCen,double ang)
{
	if(ang != 0.)
	{
		m_ptOrigin = m_ptOrigin.Rotate(ptCen,ang);
		double sa,ea;
		sa = m_angStart + ang;
		ea = m_angEnd + ang;
		SetAngle(sa,ea);
/*		if(m_angStart >= (PI + PI))
				 m_angStart =  m_angStart - (PI + PI);
		else if(m_angStart < 0)
				 m_angStart +=  (PI + PI);

		if(m_angEnd >= (PI + PI))
				 m_angEnd =  m_angEnd - (PI + PI);
		else if(m_angEnd < 0)
				 m_angEnd +=  (PI + PI);
*/
	}
}


void CArc::DuplicateTrim(CDraw * pDraw,CDPoint ptClick,CDPoint ptInt,CDPoint ptCen)
{
	Duplicate(pDraw);
	if(GetDir() == DIR_CW)
	{
		SwapAngle();
	}
	double arcInt = GetCenterPoint().Angle(ptCen);
	double arc3 = GetCenterPoint().Angle(ptInt);
	double arc4 = GetCenterPoint().Angle(ptClick);

	/*	double angBtwInt,angBtwMse;
	angBtwInt = BetweenAng(arcInt,m_angStart);
	angBtwMse = BetweenAng(arcInt,m_angEnd);
	if(angBtwInt < angBtwMse)
		m_angStart = arc3;
	else
			m_angEnd = arc3;
*/
	if(IsPtOn(ptCen))
	{
		double angBtwInt,angBtwMse;
		angBtwInt = BetweenAng(m_angStart,arcInt);
		angBtwMse = BetweenAng(m_angStart,arc4);
		if(angBtwInt > angBtwMse)
			m_angEnd = arc3;
		else
			m_angStart = arc3;
	}
	else
	{
		if(ptCen.Length(GetPoint()) < ptCen.Length(GetPoint(FALSE)))
			m_angStart = arc3;
		else
			m_angEnd = arc3;
	}
}

BOOL CArc::IsPtOnLineLaser(CDPoint v,CDPoint & ip,double & lng)
{
	return IsPtOnLine(v,ip,lng);
}

BOOL CArc::IsPtOnCross(CDPoint pt)
{
	double tol = ZERO;
	BOOL rt = FALSE;
	double lng = GetCenterPoint().Length(pt);
	if(fabs(lng-m_rad) > tol)
		rt = FALSE;
	else
	{
		double ang = GetCenterPoint().Angle(pt);
		if((fabs(ang-m_angStart) < tol) || (fabs(ang-m_angEnd) < tol))
			return TRUE;
		double ba = GetBetweenAng();
		double b1,b2;
		if(GetDir() == 1)
		{
			b1 = BetweenAng(m_angStart,ang);
			b2 = BetweenAng(ang,m_angEnd);
		}
		else
		{
			b1 = BetweenAng(ang,m_angStart);
			b2 = BetweenAng(m_angEnd,ang);
		}
		b1 += b2;
		if(ba + (tol / m_rad) > b1)
			rt = TRUE;
		else
			rt = FALSE;
	}
	return rt;
/*	BOOL bok = TRUE;
	double lng = m_ptOrigin.Length(pt);
	if(fabs(lng-m_rad) > ZERO)
		bok = FALSE;
	else
	{
		double ang = GetGapAngle(pt,TRUE);
		if((ang+ZERO) > (PI + PI))
			ang = 0.;
		if(ang > GetBetweenAng())
			bok = FALSE;
	}
	return bok;
*/
}


static double NormAngle(double a)
{
    while (a < 0)        a += 2.0 * PI;
    while (a >= 2.0*PI)  a -= 2.0 * PI;

    const double EPS = 1e-6;
    if (a >= 2.0 * PI - EPS || a <= EPS)
        a = 0.0;
    return a;
}
BOOL CArc::IsPtOn(CDPoint v)
{
	BOOL rt = FALSE;
  double dx = v.x - GetCenterPoint().x;
  double dy = v.y - GetCenterPoint().y;
  double dist = sqrt(dx*dx + dy*dy);
  if (fabs(dist - GetRadius()) > ZERO)
      return false;                 // 원 위에 없음

  double ang = NormAngle(atan2(dy, dx));
  double s = NormAngle(m_angStart);
  double e = NormAngle(m_angEnd);

	if (GetDir() == DIR_CCW) 
	{
    // 반시계: s 에서 e 까지 증가 방향
    double sweep = NormAngle(e - s);       // 호의 전체 각
    double rel   = NormAngle(ang - s);     // s 기준 점의 각
    return (rel <= sweep + ZERO) ? TRUE : FALSE;
	} 
	else 
	{
    // 시계: s 에서 e 까지 감소 방향
    double sweep = NormAngle(s - e);
    double rel   = NormAngle(s - ang);
    return (rel <= sweep + ZERO) ? TRUE : FALSE;
}

	return rt;
}
/*
BOOL CArc::IsPtOn(CDPoint v)
{
	BOOL rt = FALSE;
	double lng = GetCenterPoint().Length(v);
	if(fabs(lng-m_rad) > ZERO)
		rt = FALSE;
	else
	{
		double ang = GetCenterPoint().Angle(v);
		double ba = GetBetweenAng();
		double b1,b2;
		if(GetDir() == 1)
		{
			b1 = BetweenAng(m_angStart,ang);
			b2 = BetweenAng(ang,m_angEnd);
		}
		else
		{
			b1 = BetweenAng(ang,m_angStart);
			b2 = BetweenAng(m_angEnd,ang);
		}
		b1 += b2;
		if(ba + (ZERO / m_rad) > b1)
			rt = TRUE;
		else
			rt = FALSE;
	}
	return rt;
}
*/
BOOL CArc::IsPtCrossOn(CDPoint v)
{
/*#ifdef _DEBUG
	v.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
*/
	BOOL rt = FALSE;
	double tol = ZERO;
	double lng = GetCenterPoint().Length(v);
	if(fabs(lng-m_rad) > tol)
		rt = FALSE;
	else
	{
		double ang = GetCenterPoint().Angle(v);
		if((fabs(ang-m_angStart) < tol) || (fabs(ang-m_angEnd) < tol))
			return FALSE;
		double ba = GetBetweenAng();
		double b1,b2;
		if(GetDir() == DIR_CCW)
		{
			b1 = BetweenAng(m_angStart,ang);
			b2 = BetweenAng(ang,m_angEnd);
		}
		else
		{
			b1 = BetweenAng(ang,m_angStart);
			b2 = BetweenAng(m_angEnd,ang);
		}
		b1 += b2;
		if(ba + (tol / m_rad) > b1)
			rt = TRUE;
		else
			rt = FALSE;
	}
	return rt;
}

BOOL CArc::IsPtOnTrim(CDPoint v,double tol)
{
	BOOL rt = FALSE;
	double lng = GetCenterPoint().Length(v);
	if(fabs(lng-m_rad) > tol)
		rt = FALSE;
	else
	{
		double ang = GetCenterPoint().Angle(v);
		if((fabs(ang-m_angStart) < tol) || (fabs(ang-m_angEnd) < tol))
			return TRUE;
		double ba = GetBetweenAng();
		double b1,b2;
		if(GetDir() == 1)
		{
			b1 = BetweenAng(m_angStart,ang);
			b2 = BetweenAng(ang,m_angEnd);
		}
		else
		{
			b1 = BetweenAng(ang,m_angStart);
			b2 = BetweenAng(m_angEnd,ang);
		}
		b1 += b2;
		if(ba + (tol / m_rad) > b1)
			rt = TRUE;
		else
			rt = FALSE;
	}
	return rt;
}


BOOL CArc::IsPtOnTrimIn(CDPoint v,double tol)
{
	BOOL rt = FALSE;
	double lng = GetCenterPoint().Length(v);
	if(fabs(lng-m_rad) > tol)
		rt = FALSE;
	else
	{
		double ang = GetCenterPoint().Angle(v);
		if((fabs(ang-m_angStart) < tol) || (fabs(ang-m_angEnd) < tol))
			return FALSE;
		double ba = GetBetweenAng();
		double b1,b2;
		if(GetDir() == 1)
		{
			b1 = BetweenAng(m_angStart,ang);
			b2 = BetweenAng(ang,m_angEnd);
		}
		else
		{
			b1 = BetweenAng(ang,m_angStart);
			b2 = BetweenAng(m_angEnd,ang);
		}
		b1 += b2;
		if(ba + (tol / m_rad) > b1)
			rt = TRUE;
		else
			rt = FALSE;
	}
	return rt;
}

void CArc::DrawOffsetArrow(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor)
{
	double lng = 5. / pView->ZoomLevel;
	double ang;
	CArc arc;
	arc = this;
	CDPoint ptMid = arc.GetMiddlePoint();
	arc.SetPoint(ptMid,FALSE);

	if(dir == OFFSET_LEFT)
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

	arc.DisplaySub(pView,rgbcolor);
	DrawFilledTriangle(arc.GetPoint(FALSE),pView,rgbcolor,TRUE);
}

void CArc::DrawOffsetArrowOn(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor)
{
	double lng = 5. / pView->ZoomLevel;
	double ang,rad_pt,l;
	CArc arc;
	BOOL dir_ar;
	arc = this;
	CDPoint ptMid = arc.GetMiddlePoint();
	arc.SetPoint(ptMid,FALSE);
	ptMid = arc.GetMiddlePoint();
	arc.SetPoint(ptMid,FALSE);
	l = GetCenterPoint().Length(pt);
	rad_pt = (l < GetRadius()) ? -lng : lng;
	arc.SetRadius(GetRadius() + rad_pt);


	
	CDPoint pts,pte;
	double a1;
	ang = GetCenterPoint().Angle(pt);
	pts = GetCenterPoint().Rotate(ang,GetRadius());
	a1 = arc.GetLength() / arc.GetRadius();
	if(dir == TURN_LEFT)
	{
		if(rad_pt < 0)
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang+a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CCW);
			dir_ar = FALSE;
		}
		else
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang-a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CW);
			dir_ar = TRUE;
		}
	}
	else
	{
		if(rad_pt > 0)
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang+a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CCW);
			dir_ar = FALSE;
		}
		else
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang-a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CW);
			dir_ar = TRUE;
		}
	}

#ifdef _DEBUG
//pts.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//pte.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
	pts = GetCenterPoint().Rotate(ang,arc.GetRadius());
	Set_glDrawColor(rgbcolor);
	glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(pt.x,pt.y,pt.z);
		glVertex3d(pts.x,pts.y,pts.z);
	glEnd();

	arc.DisplaySub(pView,rgbcolor);
	arc.DrawFilledTriangle(arc.GetPoint(FALSE),pView,rgbcolor,dir_ar);
}

void CArc::DrawFilledTriangle(CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs)
{
//	DisplaySub(pView,rgbcolor,GetLineType());
	double ang;
	ang = GetCenterPoint().Angle(pt);
	if(GetDir() == DIR_CCW)
		ang += (PI / 2.);
	else
		ang -= (PI / 2.);

	glPushMatrix();
		glTranslated(pt.x,pt.y,pt.z);
		glRotated(ang*PI_DEG,0,0,1);		
//		glScaled(20.f,20.f,1.0f);
		glScaled(SIZE_ARROW/pView->ZoomLevel,SIZE_ARROW/pView->ZoomLevel,1.0f);

		Set_glDrawColor(rgbcolor);
    glBegin(GL_TRIANGLES);
			glVertex3d(-0.5,0.12,0);
			glVertex3d(0,0,0);
			glVertex3d(-0.5,-0.12,0);
    glEnd();

	glPopMatrix();
}



int CArc::IsNear_Point_StorEnd(CDPoint v)
{
	int rt;
	if(GetPoint().Length(v) <= GetPoint(FALSE).Length(v))
		rt = NEAR_START;
	else
		rt  = NEAR_END;
	return rt;
}


CDPoint CArc::GetNear_Point_StorEnd(CDPoint v,BOOL brvs)
{
	CDPoint pt;
	if(brvs == TRUE)
	{
		if(GetPoint().Length(v) <= GetPoint(FALSE).Length(v))
			pt = GetPoint(FALSE);
		else
			pt = GetPoint();
	}
	else
	{
		if(GetPoint().Length(v) <= GetPoint(FALSE).Length(v))
			pt = GetPoint();
		else
			pt = GetPoint(FALSE);
	}
	return pt;
}

CDPoint CArc::GetNearPoint(CDPoint v)
{
	CDPoint ptNear;
 if(GetCenterPoint().Length(v) < ZERO)
	{
	   ptNear = GetMiddlePoint();
     return ptNear;
	}
	CDPoint ptInt1,ptInt2;
	int noInt = IntSL2C(GetCenterPoint(),v,GetCenterPoint(),m_rad,ptInt1,ptInt2);
	BOOL b1 = IsPtOn(ptInt1);
	BOOL b2 = IsPtOn(ptInt2);
	if(b1&b2)
	{
		if(v.Length(ptInt1) <=  v.Length(ptInt2))
			ptNear = ptInt1;
		else
			ptNear = ptInt2;
	}
	else if(b1)
		ptNear = ptInt1;
	else if(b2)
		ptNear = ptInt2;
	else 
		ptNear = ptInt1;
//		ptNear = GetPoint(FALSE);
	return ptNear;
}

BOOL CArc::GetDirectionTool(int dir,CDPoint ptStart,CDPoint ptOn,CDPoint & ptFar,CDPoint & ptEnd)  // dir 0=???? 1=?????????? ??????
{
	BOOL rt;
	CDPoint ptNear;
	double angStart,angEnd,rad;
	angStart = GetAngleStart();
	angEnd = GetAngleEnd();
	rad = GetRadius();

	double angVec = GetCenterPoint().Angle(ptOn);
  CDPoint ptMid = GetCenterPoint().Rotate(angVec,rad);  // ????? ??????? ??´?.
  CDPoint ptMinus = GetCenterPoint().Rotate(angVec,(m_rad-0.01));  // ????? ??????? ??´?.
	if(ptStart.Length(ptMinus) < ptStart.Length(ptMid))
	{ //???????? ?????????? ??????
		if(GetDir() == 1)
		{
			ptFar = GetPoint(FALSE);
			ptEnd = GetPoint();
			rt = 1;
		}
		else
		{  //cw
			ptFar = GetPoint();
			ptEnd = GetPoint(FALSE);
			rt = 1;
		}
	}
	else
	{
		if(GetDir() == 1)
		{
			ptFar = GetPoint();
			ptEnd = GetPoint(FALSE);
			rt = 0;
		}
		else
		{
			ptFar = GetPoint(FALSE);
			ptEnd = GetPoint();
			rt = 0;
		}
	}
	if(dir == TURN_RIGHT)
	{
		CDPoint ptTemp;
		ptTemp = ptFar;
		ptFar = ptEnd;
		ptEnd = ptTemp;
		rt = rt ^ 1;
	}
	return rt;
}

BOOL CArc::IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng)
{
	BOOL rt;
	rt = GetPerpendicular(ptStart,ptNear,lng);
	if(rt == TRUE)
	{
		double a1,a2,d1;
		d1 = GetLength();
		a1 = GetLength(TRUE,ptNear);
		a2 = GetLength(FALSE,ptNear);
		if((fabs(d1-a1) < 0.05) || (fabs(d1-a2) < 0.05))
		{
			ptNear = GetMiddlePoint();
			rt = FALSE;
		}
	}
	else
		ptNear = GetMiddlePoint();
	return rt;
}

BOOL CArc::IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type)
{
	BOOL rt = FALSE;
	BOOL rts,rte;
	CDPoint ptl,pts,pte;
	switch(pTar->GetShapeType())
	{
		case ENT_LINE:
		{
			ptl = pTar->GetNearPoint(this->GetCenterPoint());
			rt = pTar->IsPtOn(ptl);
			if(rt == TRUE)
			{
				double ang = this->GetCenterPoint().Angle(ptl);
				ip = this->GetCenterPoint().Rotate(ang,this->GetRadius());
				lng = ip.Length(ptl);
				rt = IsPtOn(ip);
				if(rt == TRUE)
				{
					type = NEARPOINT_CENTER;
					return rt;
				}
			}
			pts = this->GetNearPoint(pTar->GetPoint());
			pte = this->GetNearPoint(pTar->GetPoint(FALSE));
			rts = this->IsPtOn(pts);
			rte = this->IsPtOn(pte);
			if(rts && rte)
			{
				rt = TRUE;
				double l1,l2;
				l1 = pTar->GetPoint().Length(pts);
				l2 = pTar->GetPoint(FALSE).Length(pte);
				if(l1 < l2)
				{
					type = NEARPOINT_START;
					ip = pts;
					lng = l1; 
				}
				else 
				{
					type = NEARPOINT_END;
					ip = pte;
					lng = l2;
				}
			}
			else if(rts == TRUE)
			{
				rt = TRUE;
				type = NEARPOINT_START;
				lng = pTar->GetPoint().Length(pts);
				ip = pts;
			}
			else if(rte == TRUE)
			{
				rt = TRUE;
				type = NEARPOINT_END;
				lng = pTar->GetPoint(FALSE).Length(pte);
				ip = pte;
			}
		}break;
		case ENT_ARC:
		{
			CDPoint pttmp = this->GetCenterPoint();
			ptl = pTar->GetNearPoint(pttmp);
			rt = pTar->IsPtOn(ptl);
			if(rt == TRUE)
			{
				double ang = this->GetCenterPoint().Angle(ptl);
				ip = this->GetCenterPoint().Rotate(ang,this->GetRadius());
				lng = ip.Length(ptl);
				rt = IsPtOn(ip);
				if(rt == TRUE)
				{
					type = NEARPOINT_CENTER;
					return rt;
				}
			}
			pts = this->GetNearPoint(pTar->GetPoint());
			pte = this->GetNearPoint(pTar->GetPoint(FALSE));
			rts = this->IsPtOn(pts);
			rte = this->IsPtOn(pte);
			if(rts && rte)
			{
				rt = TRUE;
				double l1,l2;
				l1 = pTar->GetPoint().Length(pts);
				l2 = pTar->GetPoint(FALSE).Length(pte);
				if(l1 < l2)
				{
					type = NEARPOINT_START;
					ip = pts;
					lng = l1; 
				}
				else 
				{
					type = NEARPOINT_END;
					ip = pte;
					lng = l2;
				}
			}
			else if(rts == TRUE)
			{
				type = NEARPOINT_START;
				rt = TRUE;
				lng = pTar->GetPoint().Length(pts);
				ip = pts;
			}
			else if(rte == TRUE)
			{
				type = NEARPOINT_END;
				rt = TRUE;
				lng = pTar->GetPoint(FALSE).Length(pte);
				ip = pte;
			}
		}break;
		case ENT_CIRCLE:
		{
			ptl = pTar->GetNearPoint(this->GetCenterPoint());
			rt = pTar->IsPtOn(ptl);
			if(rt == TRUE)
			{
				double ang = this->GetCenterPoint().Angle(ptl);
				ip = this->GetCenterPoint().Rotate(ang,this->GetRadius());
				lng = ip.Length(ptl);
				rt = IsPtOn(ip);
				if(rt == TRUE)
				{
					type = NEARPOINT_CENTER;
					return rt;
				}
			}
		}break;
		case ENT_POLYLINE:
		{
			rt = pTar->IsPerpendicular(this,ptl,lng,type);
			if(rt == TRUE)
			{
				rt = GetPerpendicular(ptl,ip,lng);
			}
		}break;
	}
	return rt;
}
#if 0
			switch(pPolyMoveEnt->GetShapeType())
				case ENT_LINE:
				{
					ptv = pPolyMoveEnt->GetPoint() - ptbase;
					ptbase += ptv;
					pFollowMove->Move(ptv);
					pTar = pArray->Offset(ptbase,0);
					no = pFollowMove->Intersection(pTar,ptbase,ptInt,ele);
				}break;
				case ENT_ARC:
				{
					ptv = pPolyMoveEnt->GetCenterPoint() - ptbase;
					ptbase += ptv;
					pFollowMove->Move(ptv);
					pTar = pArray->Offset(ptbase,pPolyMoveEnt->GetRadius());
					ptInt = pArray->GetNearPoint(pPolyMoveEnt->GetCenterPoint());
#ifdef _DEBUG
//				pTar->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
					ang = pPolyMoveEnt->GetCenterPoint().Angle(ptInt);
					ptInt = pPolyMoveEnt->GetCenterPoint().Rotate(ang,pPolyMoveEnt->GetRadius());
#ifdef _DEBUG
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
					if(pPolyMoveEnt->IsPtOn(ptInt) == TRUE)
					{
					no = pFollowMove->Intersection(pTar,ptInt,ptInt,ele);
#ifdef _DEBUG
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
					}
					else /*if(pPolyMoveEnt->IsPtOn(ptInt) == FALSE)*/
					{
						bOff = FALSE;
						pFollowMove->Move(-ptv.x,-ptv.y);
						ptbase -= ptv;
						ptv = pPolyMoveEnt->GetPoint() - ptbase;
						ptbase += ptv;
						pFollowMove->Move(ptv);
						delete pTar;
						pTar = pArray->Offset(ptbase,0);
						no = pFollowMove->Intersection(pTar,ptbase,ptInt,ele);
#ifdef _DEBUG
//			ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//			pTar->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//			pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
					}
				}break;
#endif
BOOL CArc::GetPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = FALSE;
	CDPoint ptInt1,ptInt2;
	int noInt = IntSL2C(GetCenterPoint(),v,GetCenterPoint(),m_rad,ptInt1,ptInt2);
	BOOL b1 = IsPtOn(ptInt1);
	BOOL b2 = IsPtOn(ptInt2);

	if(b1&b2)
	{
		if(v.Length(ptInt1) <=  v.Length(ptInt2))
			ip = ptInt1;
		else
			ip = ptInt2;
	}
	else if(b1)
		ip = ptInt1;
	else if(b2)
		ip = ptInt2;
	rt = b1 || b2;
	if(rt == TRUE)
		lng = v.Length(ip);
	else
		lng = 1.e10;
	return rt;
}
/*
BOOL CArc::GetPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	double ang = GetCenterPoint().Angle(v);
	lng = fabs(GetCenterPoint().Length(v) - m_rad);
	ip.x = GetCenterPoint().x + cos(ang) * m_rad;
	ip.y = GetCenterPoint().y + sin(ang) * m_rad;
	return TRUE;
}
*/

BOOL CArc::IsPtOnLine(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = FALSE;
	double ang = GetCenterPoint().Angle(v);
	lng = fabs(GetCenterPoint().Length(v) - m_rad);
	ip.x = GetCenterPoint().x + cos(ang) * m_rad;
	ip.y = GetCenterPoint().y + sin(ang) * m_rad;
	double ba = GetBetweenAng();
	double b1,b2;
	if(GetDir() == 1)
	{
		 b1 = BetweenAng(m_angStart,ang);
		 b2 = BetweenAng(ang,m_angEnd);
	}
	else
	{
		 b1 = BetweenAng(m_angEnd,ang);
		 b2 = BetweenAng(ang,m_angStart);
	}

	b1 += b2;
	if(ba + (ZERO / m_rad) > b1)
	{
		double lngbw;
		lngbw = fabs(GetCenterPoint().Length(ip) - m_rad);
		if(lngbw < ZERO)
		{
			rt = TRUE;
		}
	}
	return rt;
}

double CArc::GetLength(BOOL bStart,CDPoint pt)
{
	double ang = m_ptOrigin.Angle(pt);
	double dtheta;
	if(m_dir == DIR_CCW)
	{
		if(bStart)
			dtheta = BetweenAng(m_angStart,ang);
		else
			dtheta = BetweenAng(ang,m_angEnd);
	}
	else
	{
		if(bStart)
			dtheta = BetweenAng(ang,m_angStart);
		else
			dtheta = BetweenAng(m_angEnd,ang);
	}
	return m_rad * dtheta;
}

double CArc::GetLength()
{
	double dtheta = GetBetweenAng();
	double lng;
	if(dtheta == 0)
		dtheta = PI + PI;
	lng = m_rad * dtheta;
	return lng;
}


int CArc::SamePtStartEnd(CDPoint pt)
{
	int mode;
		double lngS,lngE;
		lngS = GetLength(true,pt);
		lngE = GetLength(false,pt);
		if(lngS < lngE)
		{
			mode = 3;
		}
		else
		{
			mode = 2;
		}
	return mode;
}

CDPoint CArc::NearPoint(CDPoint * pt, int &mode)
{
	CDPoint ptNear,ptS,ptE;
	ptS = GetStartPoint();
	ptE = GetEndPoint();
	if(pt->Length(ptS) >= pt->Length(ptE))
	{
		ptNear = ptE;
		mode = 1;
	}
	else
	{
		ptNear = ptS;
		mode = 0;
	}
	return ptNear;
}

CDPoint CArc::FarPoint(CDPoint * pt, int &mode)
{
	CDPoint ptFar,ptS,ptE;
	ptS = GetStartPoint();
	ptE = GetEndPoint();
	if(GetLength() <= 0.001)
	{
		mode = SamePtStartEnd(ptS);
		return ptS;
	}

	if(pt->Length(ptS) <= pt->Length(ptE))
	{
		ptFar = ptE;
		mode = 1;
	}
	else
	{
		ptFar = ptS;
		mode = 0;
	}
	return ptFar;
}


BOOL CArc::IsSamePosition(CDraw * pDraw)
{
	BOOL bok = TRUE; 
	if(pDraw->GetShapeType() != ENT_ARC)
		return FALSE;
	if(m_dir != ((CArc*)pDraw)->m_dir)
		return FALSE;
	if(m_ptOrigin.Length(pDraw->GetCenterPoint()) > g_GetIngore_EntLength())
		return FALSE;
	if(fabs(m_rad - ((CArc*)pDraw)->m_rad) > ZERO_SAME)
		return FALSE;
	if(fabs(m_angStart - ((CArc*)pDraw)->m_angStart) > ZERO_SAME)
		return FALSE;
	if(fabs(m_angEnd - ((CArc*)pDraw)->m_angEnd) > ZERO_SAME)
		return FALSE;
	return bok;
}

BOOL CArc::IsSamePositionLaser(CDraw * pTar,CDPoint & pt1st,CDPoint & pt2nd,int & mode,double tol)
{
	BOOL rt = FALSE;
	if(pTar->GetShapeType() != ENT_ARC) return FALSE;
	mode = 0;
	CDPoint ptNear,t1,t2,o1,o2;
	BOOL b1,b2;
	double lng;
	if(GetOriginPoint().Length(((CArc*)pTar)->GetOriginPoint()) > ZERO)
		return FALSE;
	if(fabs(GetRadius() - ((CArc*)pTar)->GetRadius()) > ZERO)
		return FALSE;

	b1 = IsPtOnLineLaser(pTar->GetPoint(TRUE),t1,lng);
	b2 = IsPtOnLineLaser(pTar->GetPoint(FALSE),t2,lng);
	if(b1 && b2)
	{ // ???? ???? ???? ???? ??? ??????
		if(fabs(GetLength()-pTar->GetLength()) < ZERO)
			mode = LASER_TAR_HIDDEN;
		else
		{
//			mode = IsSamePosition_onlyOne(pTar,pt1st);
		}
		rt = TRUE;
	}
	else if(b1 == TRUE)
	{// ???? ????? ???????? ???? ??? ??????
		BOOL bb1,bb2;
		bb1 = pTar->IsPtOnLineLaser(GetOriginPoint(),o1,lng);
		bb2 = pTar->IsPtOnLineLaser(GetEndPoint(),o2,lng);
		if(bb1 && bb2)
		{
			if((bb1 == TRUE) && (t1.Length(o1) > LASER_JOIN))
			{
				pt1st = o1;
				mode = LASER_CHANGE_NEXT;
				rt = TRUE;
			}
			else if((bb2 == TRUE) && (t1.Length(o2) > LASER_JOIN))
			{
				pt1st = o2;
				mode = LASER_CHANGE_NEXT;
				rt = TRUE;
			}
		}
		else if(bb1 || bb2)
		{
			if((bb1 == TRUE) && (t1.Length(o1) > LASER_JOIN))
			{
				pt1st = o1;
				mode = LASER_CHANGE_NEXT_BOTH;
				rt = TRUE;
			}
			else if((bb2 == TRUE) && (t1.Length(o2) > LASER_JOIN))
			{
				pt1st = o2;
				mode = LASER_CHANGE_NEXT_BOTH;
				rt = TRUE;
			}
		}
		else
		{
			mode = LASER_NON_CHANGE;
			rt = FALSE;
		}
	}
	else if(b2 == TRUE)
	{ // ???? ????? ?????? ???? ??? ??????
		BOOL bb1,bb2;
		bb1 = pTar->IsPtOnLineLaser(GetOriginPoint(),o1,lng);
		bb2 = pTar->IsPtOnLineLaser(GetEndPoint(),o2,lng);
		if(bb1 && bb2)
		{
			if((bb1 == TRUE) && (t2.Length(o1) > LASER_JOIN))
			{
				pt1st = o1;
				mode = LASER_CHANGE_PRE_END;
				rt = TRUE;
			}
			else if((bb2 == TRUE) && (t2.Length(o2) > LASER_JOIN))
			{
				pt1st = o2;
				mode = LASER_CHANGE_PRE_END;
				rt = TRUE;
			}
		}
		else  if(bb1 || bb2)
		{
			if((bb1 == TRUE) && (t2.Length(o1) > LASER_JOIN))
			{
				pt1st = o1;
				mode = LASER_CHANGE_PRE_BOTH;
				rt = TRUE;
			}
			else if((bb2 == TRUE) && (t2.Length(o2) > LASER_JOIN))
			{
				pt1st = o2;
				mode = LASER_CHANGE_PRE_BOTH;
				rt = TRUE;
			}
		}
		else
		{
			mode = LASER_NON_CHANGE;
			rt = FALSE;
		}
	}
	else
	{
		b1 = pTar->IsPtOnLineLaser(GetOriginPoint(),t1,lng);
		b2 = pTar->IsPtOnLineLaser(GetEndPoint(),t2,lng);
		if(b1 && b2)
		{ // ???? ???? ???? ???? ??? ??????
			pt1st = t1;
			pt2nd = t2;
			mode = LASER_ENT_SPLIT;
			rt = TRUE;
		}
	}
	return rt;
}

CDPoint CArc::GetPointAngle(double ang)
{
	CDPoint pt;
	pt.x = cos(ang)*m_rad + GetCenterPoint().x;
	pt.y = sin(ang)*m_rad + GetCenterPoint().y;
	pt.z = GetCenterPoint().z;
	return pt;
}

CDPoint CArc::GetPointAngleInc(double ang,double & ang1)
{
	CDPoint pt;
	if(GetDir() == 1)
		ang1 = m_angStart + ang;
	else
		ang1 = m_angStart - ang;
	pt.x = cos(ang1)*m_rad + GetCenterPoint().x;
	pt.y = sin(ang1)*m_rad + GetCenterPoint().y;
	pt.z = GetCenterPoint().z;
	return pt;
}

void CArc::SetPoint(CDPoint pt,BOOL start)
{
	if(start)
		m_angStart = GetCenterPoint().Angle(pt);
	else
		m_angEnd = GetCenterPoint().Angle(pt);
}

CDPoint CArc::GetPoint(BOOL start)
{
	CDPoint pt;
	if(start)
		pt = GetStartPoint();
	else
		pt = GetEndPoint();
	return pt;
}

double CArc::GetRadius()
{
	return m_rad;
}

CDPoint CArc::GetStartPoint()
{
	CDPoint pt;
	pt.x = cos(m_angStart)*m_rad + m_ptOrigin.x;
	pt.y = sin(m_angStart)*m_rad + m_ptOrigin.y;
	pt.z = GetCenterPoint().z;
	return pt;
}

void CArc::SetAngle(double sa,int bstart)
{
	if(bstart)
		SetAngleStart(sa);
	else
		SetAngleEnd(sa);
}

void CArc::SetAngle(CDPoint pts,CDPoint pte)
{
	m_angStart = GetCenterPoint().Angle(pts);
	m_angEnd = GetCenterPoint().Angle(pte);
}

CDPoint CArc::GetEndPoint()
{
	CDPoint pt;
	pt.x = cos(m_angEnd)*m_rad + GetCenterPoint().x;
	pt.y = sin(m_angEnd)*m_rad + GetCenterPoint().y;
	pt.z = GetCenterPoint().z;
	return pt;
}

CDPoint CArc::GetPointSplit(double lng,double & remain,BOOL bstart)
{
	CDPoint pt = GetPointLength(lng,bstart);
	remain = GetLength() - lng;
	return pt;
}

CDPoint CArc::GetPointLength(double lng,BOOL bstart)
{
	CDPoint pt;
	double ang = lng / GetRadius();
	if(m_dir == 1)
	{
		if(bstart)
		{
			pt.x = cos(GetAngleStart() + ang) * GetRadius() + GetOriginPoint().x;
			pt.y = sin(GetAngleStart() + ang) * GetRadius() + GetOriginPoint().y;
		}
		else
		{
			pt.x = cos(GetAngleEnd() - ang) * GetRadius() + GetOriginPoint().x;
			pt.y = sin(GetAngleEnd() - ang) * GetRadius() + GetOriginPoint().y;
		}
	}
	else
	{
		if(bstart)
		{
			pt.x = cos(GetAngleStart() - ang) * GetRadius() + GetOriginPoint().x;
			pt.y = sin(GetAngleStart() - ang) * GetRadius() + GetOriginPoint().y;
		}
		else
		{
			pt.x = cos(GetAngleEnd() + ang) * GetRadius() + GetOriginPoint().x;
			pt.y = sin(GetAngleEnd() + ang) * GetRadius() + GetOriginPoint().y;
		}
	}
	return pt;
}

/// ??? ??????? ??,???????? ?迭 ???? ??? ???.
BOOL CArc::MagneticMovePolyLine(CDraw * pFollowMove,CDraw * pArray,CDPoint ptv,CDPoint & ptbase,CDPoint & ptInt)
{
	BOOL rt = FALSE;
	BOOL b1;
	ELEMENT ele,eleOff;
	memset(&eleOff,0,sizeof(ELEMENT));
	double ang;
	int no;
	pFollowMove->Move(ptv);
	switch(pArray->GetShapeType())
	{
		case ENT_LINE:
		{
			eleOff.style = ENT_LINE;
			eleOff.Strp = pArray->GetPoint();
			eleOff.Endp = pArray->GetPoint(FALSE);
		}break;
		case ENT_CIRCLE:
		{
			eleOff.style = ENT_CIRCLE;
			eleOff.Strp = ((CCircle*)pArray)->GetCenterPoint();
			eleOff.r = ((CCircle*)pArray)->GetRadius();
		}break;
		case ENT_ARC:
		{
			eleOff.style = ENT_ARC;
			eleOff.Strp = ((CArc*)pArray)->GetCenterPoint();
			eleOff.Endp.x = ((CArc*)pArray)->GetAngleStart();
			eleOff.Endp.y = ((CArc*)pArray)->GetAngleEnd();
			eleOff.r = ((CArc*)pArray)->GetRadius();
			eleOff.no = ((CArc*)pArray)->GetDir();
		}break;
	}
	pArray->Offset(ptbase,this->GetRadius(),eleOff);
	ptInt = pArray->GetNearPoint(this->GetCenterPoint());
	b1 = pArray->IsPtOn(ptInt);
	if(b1 == FALSE)
		return FALSE;
#ifdef _DEBUG
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
	ang = this->GetCenterPoint().Angle(ptInt);
	ptInt = this->GetCenterPoint().Rotate(ang,this->GetRadius());
#ifdef _DEBUG
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
	if((this->IsPtOn(ptInt) == TRUE) && (b1 == TRUE))
	{
		rt = TRUE;
		no = pFollowMove->Intersection(&eleOff,ptInt,ptInt,ele);
		if(no == 0)
			return FALSE;
#ifdef _DEBUG
//	pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//	ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//	ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif
	}
	else /*if(pPolyMoveEnt->IsPtOn(ptInt) == FALSE)*/
	{
		rt = TRUE;
		pFollowMove->Move(-ptv.x,-ptv.y);
#ifdef _DEBUG
//  pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
		ptbase -= ptv;
		ptv = this->GetPoint() - ptbase;
		ptbase += ptv;
		pFollowMove->Move(ptv);
#ifdef _DEBUG
//  pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
		no = pFollowMove->Intersection(pArray,ptbase,ptInt,ele);
		if(no == 0)
			return FALSE;

#ifdef _DEBUG
//		ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//		ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
	}
	return rt;
}

double CArc::Magnetic_FollowArc_Line(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove)
{
	BOOL bint;
	int no;
	CDPoint ptm,ptb,ptold_b,ptInt;
	double lng = 1.e10;
	CDraw * pTar;
	ELEMENT ele;
	pTar = pArray->Offset(ptbase,this->GetRadius());
	bint = pFollowMove->Intersection(pTar,this->GetCenterPoint(),ptInt,ele);
	if(ele.no > 0)
		lng = this->GetCenterPoint().Length(ptInt);
	ptMove = ptInt - ptbase;
#ifdef _DEBUG
//	pTar->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//	pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,128,0));
//	this->GetCenterPoint().glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//	ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,255,0));
#endif
	delete pTar;
	return lng;
}
double CArc::Magnetic_FollowArc_Arc(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove)
{
	BOOL bint;
	int no;
	CDPoint ptm,ptb,ptold_b,ptInt;
	double lng = 1.e10;
	CDraw * pTar;
	ELEMENT ele;
	pTar = pArray->Offset(ptbase,this->GetRadius());
	bint = pFollowMove->Intersection(pTar,this->GetCenterPoint(),ptInt,ele);
	if(ele.no > 0)
		lng = this->GetCenterPoint().Length(ptInt);
	ptMove = ptInt - ptbase;
#ifdef _DEBUG
//	pTar->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//	pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,128,0));
//	this->GetCenterPoint().glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//	ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,255,0));
#endif
	delete pTar;
	return lng;
}
/// ??? ??????? ??,???????? ?迭 ???? ??? ???.
BOOL CArc::MagneticMoveArrayLine(CDraw * pFollowMove,CDraw * pArray,CDPoint ptv,CDPoint & ptbase,CDPoint & ptInt)
{
	BOOL rt = TRUE;
	BOOL b1,b2;
	ELEMENT ele,eleOff;
	memset(&eleOff,0,sizeof(ELEMENT));
	double l1,l2;
	int i1,i2;
	CDPoint p1,p2;
	pFollowMove->Move(ptv);
	eleOff.style = ENT_ARC;
	eleOff.Strp = pArray->GetPoint();
	eleOff.Endp.x = this->GetAngleStart();
	eleOff.Endp.y = this->GetAngleEnd();
	eleOff.r = this->GetRadius();
	eleOff.no = this->GetDir();

	i1 = pFollowMove->Intersection(&eleOff,ptbase,p1,ele);
	l1 = ptbase.Length(p1);
	b1 = IsPtOnArc(eleOff.Strp,eleOff.r,eleOff.Endp.x,eleOff.Endp.y,eleOff.no,p1);
	ptv = pArray->GetPoint(FALSE) - pArray->GetPoint();
	eleOff.Strp += ptv;
	i2 = pFollowMove->Intersection(&eleOff,ptbase,p2,ele);
	l2 = ptbase.Length(p2);
	b2 = IsPtOnArc(eleOff.Strp,eleOff.r,eleOff.Endp.x,eleOff.Endp.y,eleOff.no,p2);
#ifdef _MYDEBUG
//		pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//		pArray->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//		p1.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//		p2.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
	if((b1 == TRUE) && (b2 == TRUE))
	{
		if(l1 < l2)
			ptInt = p1;
		else
			ptInt = p2;
	}
	else if(b1 == TRUE)
		ptInt = p1;
	else if(b2 == TRUE)
		ptInt = p2;
	else
		rt = FALSE;

#ifdef _DEBUG
//		ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//		ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
	return rt;
}

BOOL CArc::DetectRectIn(CDPoint min,CDPoint max)
{
	BOOL rt = FALSE;
	CDPoint pt;
	pt = GetPoint();
	rt = g_DetectRectIn(min.x,min.y,max.x,max.y,pt.x,pt.y);
	if(rt == TRUE)
	{
		pt = GetPoint(FALSE);
		rt = g_DetectRectIn(min.x,min.y,max.x,max.y,pt.x,pt.y);
	}
	if(rt == TRUE)
	{
		pt = GetMiddlePoint();
		rt = g_DetectRectIn(min.x,min.y,max.x,max.y,pt.x,pt.y);
	}
	return rt;
}


CDPoint CArc::GetMiddlePoint()
{
	double ang = GetBetweenAng()/2.;
	if(m_dir == 1)
		ang += m_angStart;
	else
		ang += m_angEnd;

	CDPoint pt;
	pt.x = cos(ang)*m_rad + GetCenterPoint().x;
	pt.y = sin(ang)*m_rad + GetCenterPoint().y;
	pt.z = GetCenterPoint().z;
	return pt;
}

CDPoint CArc::BreakPoint(double lng,BOOL bst)
{
	CDPoint pt;
	double ang = lng / m_rad;
	if(bst)
		ang = m_angEnd - ang;
	else
		ang += m_angStart;
	pt.x = cos(ang)*m_rad + GetCenterPoint().x;
	pt.y = sin(ang)*m_rad + GetCenterPoint().y;
	pt.z = GetCenterPoint().z;
	return pt;
}

BOOL CArc::Add(CDraw * pDraw,CDPoint pt)
{
	BOOL bTail;
	bTail = Append(pDraw);
	double ang = GetCenterPoint().Angle(pt);
	m_angEnd = ang;
	((CArc*)pDraw)->m_angStart = ang;
	return bTail;
}

CDPoint CArc::FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt,CDPoint * ptBase)
{
	CDPoint ptPick;
	double lng;
	ELEMENT ele;
	switch(snap)
	{
		case FIND_END:
		{
			if(pt.Length(GetOriginPoint()) < pt.Length(GetEndPoint()))
				ptPick = GetOriginPoint();
			else
				ptPick = GetEndPoint();
		}break;
		case FIND_CEN:
			ptPick = GetCenterPoint();break;
		case FIND_MID:
			ptPick = GetMiddlePoint();break;
		case FIND_NEAREST:
		case FIND_NEAR:
			IsPtOnLine(pt,ptPick,lng);break;
		case FIND_INT:
		{
			if(pFirst)
				Intersection(pFirst,pt,ptPick,ele);
		}break;
	}
	return ptPick;
}

BOOL CArc::FindItem(CDPoint pt,double ZoomLevel,double gap,double & min)
{
	BOOL rt = TRUE;
	min = 1.e10;
	double rad = pt.Length(m_ptOrigin);
	double lng = fabs(rad-m_rad);
	lng *= ZoomLevel;
	if(lng <= gap) 
	{
		double a1 = GetBetweenAng();
    if(a1 <= 0.1e-10) 
			a1 = PI + PI;
		double a2 = GetBetweenAng(m_ptOrigin.Angle(pt));
		if(a1 >= a2)
		{
			double a11 = GetBetweenAng();
			double a12 = GetBetweenAng(m_ptOrigin.Angle(pt));
			min = 0.1e-3;
		}
		else
		{
			CDPoint pt1 = GetStartPoint();
			if(pt1.Length(pt)*ZoomLevel <= (double)gap)
			{
				min = 0.1e-3;
			}
			else 
			{
				pt1 = GetEndPoint();
				if(pt1.Length(pt)*ZoomLevel <= (double)gap)
					min = 0.1e-3;
			}
		}
	}
	else
		rt = FALSE;
	return rt;
}

double CArc::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double dDist = -1.;
	double rad = pt.Length(m_ptOrigin);
	double lng = fabs(rad-m_rad);
	lng *= pView->ZoomLevel;
	double ba = GetBetweenAng();
	if(lng <= gap) 
	{
    if(ba <= 0.1e-10) 
			ba = PI + PI;
		double a2 = GetBetweenAng(m_ptOrigin.Angle(pt));
		if(ba >= a2)
		{
			dDist = 1.;
		}
		else
		{
			CDPoint pt1 = GetStartPoint();
			dDist = pt1.Length(pt)*pView->ZoomLevel;
			if(dDist <= (double)gap)
			{
				dDist = 1.;
			}
			else 
			{
				pt1 = GetEndPoint();
				dDist = pt1.Length(pt)*pView->ZoomLevel;
				if(dDist <= (double)gap)
					dDist = 1.;
			}
		}
	}
	else	if(lng < nMaxGap)  // ???????
	{
		double aa = m_ptOrigin.Angle(pt);
		double a2 = GetBetweenAng(aa);
		if(ba <= 0.1e-7)
			dDist = lng;
		else if(ba >= a2)
			dDist = lng;
		else
		{
			CDPoint pt1 = GetStartPoint();
			dDist = pt1.Length(pt)*pView->ZoomLevel;
			if(dDist > (double)nMaxGap)
			{
				pt1 = GetEndPoint();
				dDist = pt1.Length(pt)*pView->ZoomLevel;
				if(dDist > (double)nMaxGap)
					dDist = -1;
			}
		}
	}
	if(dDist < 0)
		return -1;

	CDPoint ptOld;
	double snaplng,snaplngold;
	snaplng = snaplngold = DBL_MAX;
	CDPoint Spt,Ept;
	Spt = GetStartPoint();
	Ept = GetEndPoint();
	int bit = 0;
	int nfind;
	for(int i=0; i < NO_FIND_SNAP; i++)
	{
		bit = 1 << i;
		nfind = snap & bit;
		switch(nfind)
		{
			case FIND_END:
			{
				if(pt.Length(Spt) < pt.Length(Ept))
					ptOld = Spt;
				else
					ptOld = Ept;
				snaplng = pt.Length(ptOld);
				if(snaplng < snaplngold)
				{
					snaplngold = snaplng;
					ptPick = ptOld;
				}
			}	break;
			case FIND_MID:
			{
				ptOld = GetMiddlePoint();
				snaplng = pt.Length(ptOld);
				if(snaplng < snaplngold)
				{
					snaplngold = snaplng;
					ptPick = ptOld;
				}
			}break;
			case FIND_CEN:
			{
				ptOld = GetCenterPoint();
				snaplng = pt.Length(ptOld);
				if(snaplng < snaplngold)
				{
					snaplngold = snaplng;
					ptPick = ptOld;
				}
			}break;
			case FIND_QRT:
			{
				double lng=1e10;
				double ang,lg;
				CDPoint ptTemp;
				for(int i=0;i < 4; i++)
				{
					ang = (PI/2) * i;
					ptTemp.x = GetCenterPoint().x + cos(ang) * GetRadius();
					ptTemp.y = GetCenterPoint().y + sin(ang) * GetRadius();
					lg = pt.Length(ptTemp);
					if(lg < lng)
					{
						lng = lg;
						ptPick = ptTemp;
					}
				}
			}break;
			case FIND_TAN:
			case FIND_NEAREST:
			{
				if((int)lng > gap)
						dDist = -1.;
			}break;
			case FIND_NEAR:
				ptPick = GetNearPoint(pt);break;
		}
	}
return dDist;
}

double CArc::GetAngleStart(){return m_angStart;}
double CArc::GetAngleEnd(){return m_angEnd;}
CString CArc::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	double cx,cy;
	cx = GetOriginPoint().x-ptOrg.x;
	cy = GetOriginPoint().y-ptOrg.y;
	if(mode == MODE_MSG_FULL)
	{
		str.LoadStringW(g_hInstance,IDS_MESSAGE_ARC);
		strinfo.Format(str,GetColorNo(),GetLayer(),
			cx,cy,GetOriginPoint().z,GetRadius(),GetLength(),
			cx+(cos(GetAngleStart())*GetRadius()),cy+(sin(GetAngleStart())*GetRadius()),
			cx+(cos(GetAngleEnd())*GetRadius()),cy+(sin(GetAngleEnd())*GetRadius()),
			GetAngleStart()*PI_DEG,GetAngleEnd()*PI_DEG,
			(GetDir() == 1 ? _T("CCW") : _T("CW")));
	}
	else if(mode == MODE_MSG_POSI)
	{
		str.LoadStringW(g_hInstance,IDS_MESSAGE_ARC_POSI);
		strinfo.Format(str,
			cx,cy,GetRadius(),
			cx+(cos(GetAngleStart())*GetRadius()),cy+(sin(GetAngleStart())*GetRadius()),
			cx+(cos(GetAngleEnd())*GetRadius()),cy+(sin(GetAngleEnd())*GetRadius()),
			GetAngleStart()*PI_DEG,GetAngleEnd()*PI_DEG,
			(GetDir() == 1 ? _T("CCW") : _T("CW")));
	}
	return strinfo;
}


double CArc::GetBetweenAng()
{
	double ang;
	if(m_dir == DIR_CCW)
		ang = m_angEnd - m_angStart;
	else
		ang = m_angStart - m_angEnd;
	if(ang < 0.)
		ang = ang + PI + PI;
	if(fabs(ang) < 1e-10) 
		ang = PI + PI;
	return ang;
}

double CArc::GetWeightCenter(double & cx,double & cy)
{
	double x1,x2,y1,y2,factor,ang,bang,area,ang1;
	cx = cy = 0.;
	CDPoint pt;
	area = 0.;
	bang = GetBetweenAng() / 4.;
	x1 = GetPoint().x;
	y1 = GetPoint().y;
	ang = 0;
	for(int i =0 ; i < 4; i++)
	{
		ang += bang;
		pt = GetPointAngleInc(ang,ang1);
		x2 = pt.x;
		y2 = pt.y;
		factor = ((x1 * y2) - (x2 * y1));
		area += factor;
		cx += (x1 + x2) * factor;
		cy += (y1 + y2) * factor;
		x1 = x2;
		y1 = y2;
	}
		return area;
}


double CArc::GetBetweenAng(double ang2)
{
	double ang;
	if(m_dir == 1)
		ang = m_angEnd - ang2;
	else
		ang = m_angStart - ang2;
	if(ang < 0.)
		ang = ang + PI + PI;
	if(ang > (PI + PI))
		ang = ang - PI - PI;
	return ang;
}

double CArc::GetTolerance2Length(double tol)
{
	double ang = g_GetTolerance(GetRadius(),tol);
	return ang * GetRadius();
}
double CArc::GetAngle(BOOL bForward)
{
	double ang;
	if(bForward == FALSE)
		ang = GetAngleEnd();
	else
		ang = GetAngleStart();
	return ang;
}

double CArc::GetAngleTangent(BOOL bForward)
{
	double ang;
	ang = GetAngle(bForward);
	if(GetDir() == DIR_CCW)
		ang += (PI/2);
	else
		ang -= (PI/2);
	if(ang >= (PI + PI))
		ang -= (PI + PI);
	else if(ang < 0)
		ang += (PI + PI);
	return ang;
}

double CArc::GetAngleTangentUnderCut(BOOL bForward)
{
	double ang;
	ang = GetAngle(bForward);
	if(GetDir() == DIR_CCW)
		ang += (PI/2);
	else
		ang -= (PI/2);
	if(ang >= (PI + PI))
		ang -= (PI + PI);
	else if(ang < 0)
		ang += (PI + PI);

	if(fabs(ang - (PI + PI)) < ZERO)
		ang = 0.;
	return ang;
}


void CArc::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CPen pen,* pOldPen;
	GetPenStyle(color,ltype,penwidth,pen,TRUE);
	pOldPen = pDC->SelectObject(&pen);

	double scale = ptBase.z;

	CDPoint old_pt;
	double incAng = g_GetTolerance(GetRadius(),0.02);
	double ang ,angEnd;
	if(GetDir() == DIR_CCW)
	{
		ang = m_angStart;
		angEnd = GetBetweenAng() + m_angStart;
	}
	else
	{
		ang = m_angEnd;
		angEnd = GetBetweenAng() + m_angEnd;
	}

	CDPoint ptPrintPageCenter = CDPoint(pInfo->m_rectDraw.right/2.,fabs(pInfo->m_rectDraw.top/2.));
	CDPoint ptOrg = ptBase;
	ptOrg *= CDPoint(METRIC_SCALE,METRIC_SCALE);

	std::vector<CPoint> pt;
	if(incAng > 0.0)
	{
		int nEst = (int)(GetBetweenAng() / incAng) + 4;
		if(nEst > 0 && nEst < 1000000) pt.reserve(nEst);
	}

	while (ang < angEnd)
	{
		old_pt = GetOriginPoint().Rotate(ang, m_rad);
		ConvertMatrix(old_pt, old_pt.x, old_pt.y, old_pt.z);
		old_pt = old_pt.Scale(ptBase, scale, scale);
		old_pt *= CDPoint(METRIC_SCALE, METRIC_SCALE);
		old_pt += (ptPrintPageCenter - ptOrg);

		pt.push_back(CPoint((int)old_pt.x, (int)old_pt.y));
		ang += incAng;
	}
	old_pt = GetOriginPoint().Rotate(angEnd, m_rad);
	ConvertMatrix(old_pt, old_pt.x, old_pt.y, old_pt.z);
	old_pt = old_pt.Scale(ptBase, scale, scale);
	old_pt *= CDPoint(METRIC_SCALE, METRIC_SCALE);
	old_pt += (ptPrintPageCenter - ptOrg);
	pt.push_back(CPoint((int)old_pt.x, (int)old_pt.y));

	if(pt.size() >= 2)
		pDC->Polyline(&pt[0], (int)pt.size());
	pDC->SelectObject(pOldPen);	
}

CDraw * CArc::Fillet(CDraw * pNext,CDPoint pt1st,CDPoint pt2nd,double rad)
{
	BOOL b;
	ELEMENT ele;
	CDraw * off1,* off2, * pFil;
	pFil = NULL;
	CDPoint ptCen,ptInt1,ptInt2;
	double lng,ang;
	b = Intersection(pNext,pt1st,ptCen,ele);
	if(b == 1)
	{
		if((GetShapeType() + pNext->GetShapeType()) != 2)
			return NULL;
	}
	off1 = Offset(pt2nd,rad);
	off2 = pNext->Offset(pt1st,rad);
	b = off1->Intersection(off2,pt1st,ptCen,ele);
	if(b > 0)
	{
		IsPtOnLine(ptCen,ptInt1,lng);
		pNext->IsPtOnLine(ptCen,ptInt2,lng);
		pFil = new CArc(0,0,ptCen,rad,ptInt1,ptInt2,0);
		ang = ((CArc*)pFil)->GetBetweenAng();
		if(ang > PI)
			((CArc*)pFil)->SetDir(!((CArc*)pFil)->GetDir());
		SetPoint(ptInt1,FALSE);
		pNext->SetPoint(ptInt2,TRUE);
	}
	delete off1;
	delete off2;
	return pFil;
}


void CArc::SetRect()
{
	m_pRect->bottom = m_pRect->left = DBL_MAX;
	m_pRect->right = m_pRect->top = -DBL_MAX;
	CDPoint pt;

	pt = GetPoint();
	m_pRect->top = __max(m_pRect->top, pt.y);
	m_pRect->bottom = __min(m_pRect->bottom, pt.y);
	m_pRect->left = __min(m_pRect->left,pt.x);
	m_pRect->right = __max(m_pRect->right, pt.x);
	pt = GetMiddlePoint();
	m_pRect->top = __max(m_pRect->top, pt.y);
	m_pRect->bottom = __min(m_pRect->bottom, pt.y);
	m_pRect->left = __min(m_pRect->left,pt.x);
	m_pRect->right = __max(m_pRect->right, pt.x);
	pt = GetPoint(FALSE);
	m_pRect->top = __max(m_pRect->top, pt.y);
	m_pRect->bottom = __min(m_pRect->bottom, pt.y);
	m_pRect->left = __min(m_pRect->left,pt.x);
	m_pRect->right = __max(m_pRect->right, pt.x);

/*
	double incAng = g_GetTolerance(GetRadius(),0.1);
	double i,angEnd;
	if(GetDir() == DIR_CCW)
	{
		i = m_angStart;
		angEnd = GetBetweenAng() + m_angStart;
	}
	else
	{
		i = m_angEnd;
		angEnd = GetBetweenAng() + m_angEnd;
	}
	pt.x = GetOriginPoint().x + cos(GetAngleStart()) * GetRadius();
	pt.y = GetOriginPoint().y + sin(GetAngleStart()) * GetRadius();
	m_pRect->top = pt.y;
	m_pRect->bottom = pt.y;
	m_pRect->left = pt.x;
	m_pRect->right = pt.x;

	while (i <= angEnd)
	{
		pt.x = GetOriginPoint().x + cos(i) * GetRadius();
		pt.y = GetOriginPoint().y + sin(i) * GetRadius();
		m_pRect->top = __max(m_pRect->top, pt.y);
		m_pRect->left = __min(m_pRect->left, pt.x);
		m_pRect->bottom = __min(m_pRect->bottom, pt.y);
		m_pRect->right = __max(m_pRect->right, pt.x);
		i += incAng;
	}
		pt.x = GetOriginPoint().x + cos(GetAngleEnd()) * GetRadius();
		pt.y = GetOriginPoint().y + sin(GetAngleEnd()) * GetRadius();
		m_pRect->top = __max(m_pRect->top, pt.y);
		m_pRect->left = __min(m_pRect->left, pt.x);
		m_pRect->bottom = __min(m_pRect->bottom, pt.y);
		m_pRect->right = __max(m_pRect->right, pt.x);
*/
}

CString CArc::PrintMessage(HWND hwnd,CDPoint * ptOrg)
{
	CString str;
	str.Format(_T("<Arc> Sel %d<Ele Sp(X%0.3f Y%0.3f)->Ep(X%0.3f Y%0.3f)> R(%0.3f)")
		,GetSelected(),GetPoint(TRUE).x-ptOrg->x,GetPoint(TRUE).y-ptOrg->x,
		GetPoint(FALSE).x-ptOrg->x,GetPoint(FALSE).y-ptOrg->y,GetRadius());
	::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
	str.ReleaseBuffer();
	return str;
}

BOOL CArc::isInViewableArea(VIEW * pView)
{
	BOOL rt = TRUE;
	CPoint ptTL, ptBR;
	ptTL = GetPointRectTopLeft().Real2Screen(pView);
	ptBR = GetPointRectButtomRight().Real2Screen(pView);

/*
int wx1,wy1,wx2,wy2;
	wx1 = MARGIN_CLIPPER;
	wy1 = MARGIN_CLIPPER;
	wx2 = pView->WindowRight-MARGIN_CLIPPER;
	wy2 = pView->WindowBottom-MARGIN_CLIPPER;
	CDPoint cpt1,cpt2;

	if((GetShapeType() == ENT_INSERT) 
		||(GetShapeType() == ENT_TEXT) 
		||	(GetShapeType() == ENT_POLYLINE))
		rt = RectInWindow(wx1,wy1,wx2,wy2,ptTL.x,ptTL.y,ptBR.x,ptBR.y);
	else 
		rt = DetectLine2In(wx1,wy1,wx2,wy2,ptTL.x,ptTL.y,ptBR.x,ptBR.y,cpt1,cpt2);
*/
	
	if(ptBR.y <= pView->WindowTop)
		return FALSE;
	if(ptTL.y >= pView->WindowBottom)
		return FALSE;
	if(ptBR.x <= pView->WindowLeft)
		return FALSE;
	if(ptTL.x >= pView->WindowRight)
		return FALSE;
//	 || (ptBR.x >= pView->WindowLeft) || (ptTL.x <= pView->WindowRight))
//	   return TRUE;

	return rt;
}



void CArc::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);

	if((GetNoGenList() == 0) || (m_bDirty == true))
	{
		if(s_bInListCompile) return;
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else
		DefineDisplay();

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CArc::glPlotTrace(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);

	DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

UINT CArc::AddRenderVertex(CPtrList * pList)
{
	UINT cnt = 0;
	double sa =  GetAngleStart();
	double bwang = GetBetweenAng();
	double ang = 0;
	double rad = GetRadius();
	double Incang;
	CDPoint ptCen, new_pt;
	ptCen = GetCenterPoint();
	Incang = 0.05;

	if(GetDir() == 1)
	{
		while (ang <= bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			double * dt = new double[3];
			CDPoint pt;
			dt[0] = new_pt.x;
			dt[1] = new_pt.y;
			dt[2] = new_pt.z;
			pList->AddTail(dt);
			ang += Incang;
			cnt++;
		}
	}
	else
	{
		bwang = 0 - bwang;
		while (ang > bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			double * dt = new double[3];
			CDPoint pt;
			dt[0] = new_pt.x;
			dt[1] = new_pt.y;
			dt[2] = new_pt.z;
			pList->AddTail(dt);
			ang -= Incang;
			cnt++;
		}
	}
	new_pt = ptCen.Rotate(GetAngleEnd(),GetRadius());
	double * dt = new double[3];
	CDPoint pt;
	dt[0] = new_pt.x;
	dt[1] = new_pt.y;
	dt[2] = new_pt.z;
	pList->AddTail(dt);
	cnt++;
	return cnt;
}

BOOL CArc::Change2Vertex(ENT_LW_VERTEX * pVertex)
{
		double theta = this->GetBetweenAng();
		double bulge = tan(theta/4.);
		if(this->GetDir() == 0)
			bulge = 0 - bulge;
		CDPoint pts = this->GetStartPoint();
		pVertex->Point.x = pts.x;
		pVertex->Point.y = pts.y;
		pVertex->Flag = 0;
		pVertex->Bulge = bulge;
		return TRUE;
}


UINT CArc::AddVertex(UINT size,CPtrArray * parr)
{
	UINT cnt = 0;
	double sa =  GetAngleStart();
	double bwang = GetBetweenAng();
	double ang = 0;
	double rad = GetRadius();
	double Incang;
	CDPoint ptCen, new_pt;
	ptCen = GetCenterPoint();
	if(size <= 1)
		Incang = PI_RAD;
	else
	{
		Incang = bwang / size;
	}

	if(GetDir() == 1)
	{
		while (ang <= bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			double * dt = new double[3];
			CDPoint pt;
			dt[0] = new_pt.x;
			dt[1] = new_pt.y;
			dt[2] = new_pt.z;
			parr->Add(dt);
			ang += Incang;
			cnt++;
		}
	}
	else
	{
		bwang = 0 - bwang;
		while (ang > bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			double * dt = new double[3];
			CDPoint pt;
			dt[0] = new_pt.x;
			dt[1] = new_pt.y;
			dt[2] = new_pt.z;
			parr->Add(dt);
			ang -= Incang;
			cnt++;
		}
	}
	new_pt = ptCen.Rotate(GetAngleEnd(),GetRadius());
	double * dt = new double[3];
	CDPoint pt;
	dt[0] = new_pt.x;
	dt[1] = new_pt.y;
	dt[2] = new_pt.z;
	parr->Add(dt);
	cnt++;
	return cnt;
}


void CArc::DisplayArrow(VIEW * pView, COLORREF rgbcolor,BOOL rvs)
{
	CDPoint pt;
	double ang;
	if(rvs == FALSE)
	{
		pt = GetPoint(FALSE);
		ang = GetAngle(FALSE);
		ang += PI_HARF;
	}
	else
	{
		pt = GetPoint(TRUE);
		ang = GetAngle(TRUE);
		ang -= PI_HARF;
	}

/*
	if(GetDir() == DIR_CCW)
		ang += PI_HARF;
	else
		ang -= PI_HARF;
*/
	glPushMatrix();
		glTranslated(pt.x,pt.y,pt.z);
		glRotated(ang*PI_DEG,0,0,1);		//haven,t yet found out any other method
		glScaled(SIZE_ARROW/pView->ZoomLevel,SIZE_ARROW/pView->ZoomLevel,1.0f);

	glBegin(GL_TRIANGLES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(-0.5,0.12,0);
		glVertex3d(0,0,0);
		glVertex3d(-0.5,-0.12,0);
	glEnd();

	glPopMatrix();
}

void CArc::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	double rad = GetRadius();
	double lng = GetLength();
//	lng *= pView->ZoomLevel;
//	rad *= pView->ZoomLevel;
	CDPoint ptCen;
	ptCen = GetCenterPoint();
	if(GetNoGenList() == 0)
	{
		if(s_bInListCompile) return;
		SetNoGenList(glGenLists(2));
		if(m_ngenGeom == 0)
			m_ngenGeom = glGenLists(1);
    m_bDirty = true;
	}
	// tessellate the geometry only once; colour is supplied by the wrapper lists below
	if(m_bDirty == true)
	{
		glNewList(m_ngenGeom,GL_COMPILE);
			glSetLineType(ltype,pView->ZoomLevel);
			DisplayArc(pView,GetDir(),ptCen,rad,GetAngleStart(),GetAngleEnd());
		EndList();

		BeginList(GetNoGenList(),GL_COMPILE);
			Set_glDrawColor(rgbcolor);
			glCallList(m_ngenGeom);
		EndList();

		BeginList(GetNoGenList()+1,GL_COMPILE);
			Set_glDrawColor(CadColor[g_Color_Select()]);
			glCallList(m_ngenGeom);
		EndList();
    m_bDirty = false;
	}
	glCallList(GetNoGenList());

/*	CDPoint new_pt;
//			CDPoint * pPt;
	double angInc;
	angInc= g_GetTolerance(rad,0.01);
//	angInc = 0.05;
	double sa =  GetAngleStart();
	double bwang = GetBetweenAng();
	double ang = 0;

	int sum = (int)(bwang / angInc);
	if(sum < 5)
	{
		angInc /= 3;
		sum = (int)(bwang / angInc);
	}
	if(angInc > 0.0 && bwang/angInc > 1996.0) angInc = bwang/1996.0;   // cap tessellation to g_pVertex_arr capacity
	sum += 2;
	sum *= 3;
	if(sum < 0)
	{
		sum = 3;
	}
	int size = 0;
	if(GetDir() == 1)
	{
		while (ang <= bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
			g_pVertex_arr[size++]=new_pt.x;
			g_pVertex_arr[size++]=new_pt.y;
			g_pVertex_arr[size++]=new_pt.z;
			ang += angInc;
		}
	}
	else
	{
		bwang = 0 - bwang;
		while (ang > bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
			g_pVertex_arr[size++]=new_pt.x;
			g_pVertex_arr[size++]=new_pt.y;
			g_pVertex_arr[size++]=new_pt.z;
			ang -= angInc;
		}
	}
	new_pt = ptCen.Rotate(GetAngleEnd(),GetRadius());
	ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
	g_pVertex_arr[size++]=new_pt.x;
	g_pVertex_arr[size++]=new_pt.y;
	g_pVertex_arr[size++]=new_pt.z;

	glEnableClientState(GL_VERTEX_ARRAY);

	m_ngenList = glGenLists(2);
	BeginList(m_ngenList,GL_COMPILE);
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);
	glVertexPointer(3, GL_DOUBLE, 0, g_pVertex_arr);
	glDrawArrays(GL_LINE_STRIP, 0, size / 3);
	EndList();
	glCallList(m_ngenList);

	rgbcolor = CadColor[g_Color_Select()];
	BeginList(m_ngenList+1,GL_COMPILE);
		glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
		glVertexPointer(3, GL_DOUBLE, 0, g_pVertex_arr);
		glDrawArrays(GL_LINE_STRIP, 0, size / 3);
	EndList();

	glDisableClientState(GL_VERTEX_ARRAY);
	glDisable(GL_LINE_STIPPLE);
*/
}

void CArc::Display_Matrix(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	Display(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
//#if 0
	double rad = GetRadius();
	double lng = GetLength();
//	lng *= pView->ZoomLevel;
//	rad *= pView->ZoomLevel;
	CDPoint ptCen;
	ptCen = GetCenterPoint();
	CDPoint new_pt;
//			CDPoint * pPt;
	double angInc;
	angInc= g_GetTolerance(rad,GetCircleTolerance());
//	angInc = 0.05;
	double sa;
	sa = GetLength();
	sa =  GetAngleStart();
	double bwang = GetBetweenAng();
	double ang = 0;

	int sum = (int)(bwang / angInc);
	if(sum < 5)
	{
		angInc = bwang / 5;
		sum = (int)(bwang / angInc);
	}
	sum += 2;
	sum *= 3;
	if(sum < 0)
	{
		sum = 3;
	}
	if(angInc <= 0.0) angInc = 0.01;   // avoid infinite loop on degenerate tolerance/radius
	std::vector<double> v;
	if(GetDir() == 1)
	{
		while (ang <= bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
			v.push_back(new_pt.x);
			v.push_back(new_pt.y);
			v.push_back(new_pt.z);
			ang += angInc;
		}
	}
	else
	{
		bwang = 0 - bwang;
		while (ang > bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
			v.push_back(new_pt.x);
			v.push_back(new_pt.y);
			v.push_back(new_pt.z);
			ang -= angInc;
		}
	}
	new_pt = ptCen.Rotate(GetAngleEnd(),GetRadius());
	ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
	v.push_back(new_pt.x);
	v.push_back(new_pt.y);
	v.push_back(new_pt.z);

	glEnableClientState(GL_VERTEX_ARRAY);
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);
	glVertexPointer(3, GL_DOUBLE, 0, &v[0]);
	glDrawArrays(GL_LINE_STRIP, 0, (GLsizei)(v.size() / 3));
	glDisableClientState(GL_VERTEX_ARRAY);
	glDisable(GL_LINE_STIPPLE);
//#endif
}

void CArc::glPlotEntity_Direct(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);
	DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}


void CArc::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	double rad = GetRadius();
	CDPoint ptCen;
	ptCen = GetCenterPoint();
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);
	DisplayArc(pView,GetDir(),ptCen,rad,GetAngleStart(),GetAngleEnd());
}

#if 0
void CArc::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	double rad = GetRadius();
	double lng = GetLength();
//	lng *= pView->ZoomLevel;
//	rad *= pView->ZoomLevel;
	CDPoint ptCen;
	ptCen = GetCenterPoint();
	CDPoint new_pt;
//			CDPoint * pPt;
	double angInc;
	angInc= g_GetTolerance(rad,0.01);
//	angInc = 0.05;
	double sa;
	sa = GetLength();
	sa =  GetAngleStart();
	double bwang = GetBetweenAng();
	double ang = 0;

	vector<GLdouble > v;

	int sum = (int)(bwang / angInc);
	if(sum < 5)
	{
		angInc = bwang / 5;
		sum = (int)(bwang / angInc);
	}
	sum += 2;
	sum *= 3;
	if(sum < 0)
	{
		sum = 3;
	}
	if(angInc > 0.0 && bwang/angInc > 1996.0) angInc = bwang/1996.0;
	if(sum > NO_VERTEX_ARR) sum = NO_VERTEX_ARR;   // cap reserve
	v.reserve(sum);

	int size = 0;
	if(GetDir() == 1)
	{
		while (ang <= bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
			v.push_back(new_pt.x);
			v.push_back(new_pt.y);
			v.push_back(new_pt.z);
			ang += angInc;
		}
	}
	else
	{
		bwang = 0 - bwang;
		while (ang > bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,GetRadius());
			ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
			v.push_back(new_pt.x);
			v.push_back(new_pt.y);
			v.push_back(new_pt.z);
			ang -= angInc;
		}
	}
	new_pt = ptCen.Rotate(GetAngleEnd(),GetRadius());
	ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
	v.push_back(new_pt.x);
	v.push_back(new_pt.y);
	v.push_back(new_pt.z);
	GLdouble * pa = &v[0];
	glEnableClientState(GL_VERTEX_ARRAY);
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);
	glVertexPointer(3, GL_DOUBLE, 0, pa);
	glDrawArrays(GL_LINE_STRIP, 0, sum / 3);
	glDisableClientState(GL_VERTEX_ARRAY);
	glDisable(GL_LINE_STIPPLE);
}
#endif

void CArc::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
/*	ix1 = U2PXROT(m_ptOrigin.x,m_ptOrigin.y);
	iy1 = U2PYROT(m_ptOrigin.x,m_ptOrigin.y);
	ix2 = U2PXROT(m_pt.x,m_pt.y);
	iy2 = U2PYROT(m_pt.x,m_pt.y);
*/ 
#if 0
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	CPen pen;
	HPEN hpen,pOldPen;
	GetPenStyle(rgbcolor,pen);
	hpen = (HPEN)pen;
	CDPoint ptCenter,ptStart,ptEnd;
	BOOL rt;

	ptCenter = GetCenterPoint();
	ptStart = GetStartPoint();
	ptEnd = GetEndPoint();

	ptCenter = ptCenter.Rotate(CDPoint(cx,cy),Rotation);
	ptStart = ptStart.Rotate(CDPoint(cx,cy),Rotation);
	ptEnd = ptEnd.Rotate(CDPoint(cx,cy),Rotation);

	ptCenter = ptCenter.Scale(CDPoint(cx,cy),xScale,yScale,1);
	ptStart = ptStart.Scale(CDPoint(cx,cy),xScale,yScale,1);
	ptEnd = ptEnd.Scale(CDPoint(cx,cy),xScale,yScale,1);

	double sa = ptCenter.Angle(ptStart);
	ptCenter.x += x;
	ptCenter.y += y;
	ptStart.x += x;
	ptStart.y += y;
	ptEnd.x += x;
	ptEnd.y += y;

	ptCenter = ptCenter.Real2Screen(pView);
	ptStart = ptStart.Real2Screen(pView);
	ptEnd = ptEnd.Real2Screen(pView);
	int rad = (int)ptCenter.Length(ptStart);
	pOldPen = (HPEN)SelectObject(hdc,hpen);
	MoveToEx(hdc,(int)ptStart.x, (int)ptStart.y,NULL);
	rt = AngleArc(hdc,ptCenter.x,ptCenter.y,rad,(float)sa*PI_DEG
		,(float)GetBetweenAng()*PI_DEG);
	SelectObject(hdc,pOldPen);
	DeleteObject(pen);
#endif

/*
	CPen pen;
	HPEN hpen,pOldPen;
	GetPenStyle(rgbcolor,pen);
	hpen = (HPEN)pen;

	BOOL rt;
	CDPoint ptCenter,ptStart,ptEnd;
	ptCenter = GetCenterPoint().Real2Screen(pView);
	ptStart = GetStartPoint().Real2Screen(pView);
	ptEnd = GetEndPoint().Real2Screen(pView);
	int rad = (int)ptCenter.Length(ptStart);
	pOldPen = (HPEN)SelectObject(hdc,hpen);
	rt = Arc(hdc,ptCenter.x - rad,ptCenter.y - rad,ptCenter.x + rad,ptCenter.y + rad,
								(int)ptStart.x,(int)ptStart.y,(int)ptEnd.x,(int)ptEnd.y);
//	rt = pDC->AngleArc(ptCenter.x,ptCenter.y,rad,GetAngleStart()*180/PI,90);
	SelectObject(hdc,pOldPen);
	DeleteObject(pen);
//	CDC::DeleteTempMap(); 
*/
/*
HDC hdc = ::GetDC(hWnd);   
CDC *pDC = CDC::FromHandle(hdc);  
HDC hdc = ::GetDC(this->m_hWnd); 
*/

// #if 0
	CPen pen;
	HPEN hpen,pOldPen;
	GetPenStyle(rgbcolor,ltype,pen);
	hpen = (HPEN)pen;
	pOldPen = (HPEN)SelectObject(hdc,hpen);

	double rad = GetRadius();
	rad *= pView->ZoomLevel;
	double angInc;
	angInc= g_GetTolerance(rad,0.01);
	if(angInc < 0.01)
		angInc = 0.01;
	CDPoint ptCen;
	ptCen = GetCenterPoint();
	if(Rotation != 0)
		ptCen = ptCen.Rotate(CDPoint(cx,cy),Rotation);
	ptCen.x += x;
	ptCen.y += y;
	double sa,angEnd;

	if(GetDir() == DIR_CCW)
	{
		sa =  GetAngleStart() + Rotation;
		angEnd = GetAngleEnd() + Rotation - sa;
	}
	else
	{
		sa =  GetAngleEnd() + Rotation;
		angEnd = GetAngleStart() + Rotation - sa;
	}

	if(angEnd <= 0.)
		angEnd = PI + PI + angEnd;
	angEnd += sa; 

	CDPoint old_pt,new_pt;
	if(rad <= 0.1)
	{
		SetPixel(hdc,(int)old_pt.x,(int)old_pt.y,rgbcolor);
	}
/*	else if(rad < 15)
	{
		old_pt = ptCen.Rotate(sa,GetRadius());
		new_pt = ptCen.Rotate(angEnd,GetRadius());
		DrawLine(pView,hdc,rgbcolor,ltype,old_pt,new_pt);
	}
*/	else
	{
			old_pt = ptCen.Rotate(sa,GetRadius());
			while (sa <= angEnd)
			{
				new_pt = ptCen.Rotate(sa,GetRadius());
				DrawLine(pView,hdc,rgbcolor,ltype,old_pt,new_pt);
				old_pt = new_pt;
				sa += angInc;
			}
			new_pt = ptCen.Rotate(angEnd,GetRadius());
			DrawLine(pView,hdc,rgbcolor,ltype,old_pt,new_pt);
	}
	SelectObject(hdc,pOldPen);
	DeleteObject(pen);

// #endif
#if 0
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	double x1,y1,x2,y2,sy,sx,ex,ey;
	x1 = m_ptOrigin.x-GetRadius();
	y1 = m_ptOrigin.y-GetRadius();
	x2 = m_ptOrigin.x+GetRadius();
	y2 = m_ptOrigin.y+GetRadius();
	sx = GetStartPoint().x;
	sy = GetStartPoint().y;
	ex = GetEndPoint().x;
	ey = GetEndPoint().y;
	if((m_pLtype == NULL) || (m_pLtype->PatternLength==0))	
	{ // Solid Line
		double ii = GetTolerance(GetRadius()*pView->ZoomLevel,0.01);
		CDPoint old_pt,new_pt;
		old_pt = GetPoint();
		double i = GetAngleStart();
		double angEnd = GetAngleEnd() - i;
		if(angEnd <= 0.)
			 angEnd = PI + PI + angEnd;
		angEnd = i + angEnd;
		while (i <= angEnd)
		{
			new_pt = m_ptOrigin.Rotate(i,GetRadius());
			DrawLine(pView,hdc,rgbcolor,old_pt,new_pt);
			old_pt = new_pt;
			i = i + ii;
		}
		new_pt = GetPoint(FALSE);
		DrawLine(pView,hdc,rgbcolor,old_pt,new_pt);
	}
	else
	{ // Line has Pattern
		double scale = GetLineTypeScale();
		double primeter = 2*PI*GetRadius()*xScale;

		if((primeter<m_pLtype->PatternLength*scale) || (m_pLtype->PatternLength*scale * pView->PPU*pView->ZoomLevel<5))
		{
			HPEN		pen, oldpen;
			pen = CreatePen(PS_SOLID, 0, rgbcolor);
			oldpen = (HPEN)SelectObject(hdc, pen);
			CPoint s1,s2,s3,s4;
			s1 = CDPoint(x1,y1).Real2Screen(pView);
			s2 = CDPoint(x2,y2).Real2Screen(pView);
			s3 = CDPoint(sx,sy).Real2Screen(pView);
			s4 = CDPoint(ex,ey).Real2Screen(pView);
	//		Arc(hdc,x1,y1,x2,y2,sx,sy,ex,ey);
			Arc(hdc,s1.x,s1.y,s2.x,s2.y,s3.x,s3.y,s4.x,s4.y);
			SelectObject(hdc, oldpen);
			DeleteObject(pen);
		}
		else
		{
				double n, alpha;
				double x11, y11;
				double x21, y21;
				double PatternStartPoint=0;
				double len = 0;

				scale = primeter/ceil(primeter/(m_pLtype->PatternLength*scale))/m_pLtype->PatternLength;
				n = ceil((primeter*pView->ZoomLevel*pView->PPU) / 5);
				if(n<8)	n = 8;
				if(n>100)
					n=100;
				alpha = GetBetweenAng();
				alpha = alpha/n;

				x21 = GetOriginPoint().x + GetRadius();
				y21 = GetOriginPoint().y;
				for(int i=1; i<=n; i++)
				{
					x11 = x21;
					y11 = y21;
					x21 = GetOriginPoint().x + GetRadius()*cos(alpha*double(i));
					y21 = GetOriginPoint().y + GetRadius()*sin(alpha*double(i));
					len = sqrt((x11-x21)*(x11-x21)+(y11-y21)*(y11-y21));
					DrawDashLine(pView, hdc, *m_pLtype, x11, y11, x21, y21, rgbcolor, scale, PatternStartPoint, x, y, xScale, yScale, Rotation);
					PatternStartPoint = fmod(PatternStartPoint+len,m_pLtype->PatternLength*scale);
//TRACE("CArc::PlotEntity %0.3f,%0.3f\n",x21,y21);
				}
		}
	}
#endif
//	DrawRect(pView,hdc,rgbcolor);
}

/*
	double ii = GetTolerance(radius*G_Scale,G_initial[2]);

	old_pt = pt1.Rotate(angS,radius);
	double i = angS;
	double angEnd = angE - angS;
	if(angEnd <= 0.)
		 angEnd = PI + PI + angEnd;
	angEnd = angS + angEnd;
	while (i <= angEnd)
	{
		new_pt = pt1.Rotate(i,radius);
		DrawLine01UCS(old_pt,new_pt,Color,nMode,pDC);
		old_pt = new_pt;
		i = i + ii;
	}
	new_pt = pt1.Rotate(angE,radius);
	DrawLine01UCS(old_pt,new_pt,Color,nMode,pDC);
*/


/*
////////////////////////////////////////////////////////////////////////
//// CCl_Arc
///////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CCl_Arc,CObject,1)
CCl_Arc::CCl_Arc() : CArc()
{
	Init_CLProperty(&m_Property);
	SetShapeType(ENT_CL_ARC;
	m_pDraw4Axis = NULL;
}

CCl_Arc::~CCl_Arc()
{
	if(m_pDraw4Axis)
		delete m_pDraw4Axis;
}


void CCl_Arc::Serialize(CArchive& ar)
{
	CArc::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << m_Property.K;
		ar << m_Property.Rad;
		ar << m_Property.Rad4;
		ar << m_Property.strComment;
		ar << m_Property.strMisc;
		ar << m_Property.dir;
		ar << m_Property.ptXY.x <<  m_Property.ptXY.y <<  m_Property.ptXY.z;
		ar << m_Property.ptCen.x <<  m_Property.ptCen.y <<  m_Property.ptCen.z;
		ar << m_Property.ptIJ.x <<  m_Property.ptIJ.y <<  m_Property.ptIJ.z;
		for(int i = 0; i < NO_GCODE_GGROUP; i++)
				ar << m_Property.G_Code[i];

		ar << m_Property.dTaperAngle;
		ar << m_Property.dZvalueMove;
		ar << m_Property.dSpindle;
		ar << m_Property.dFeedrate;
		ar << m_Property.dEDMCond;
		ar << m_Property.OffClearance;
		ar << m_Property.Height;
		ar << m_Property.DirOff;
		ar << m_Property.DirTaper;
		ar << m_Property.DirPath;
	}
	else
	{
		// TODO: add loading code here
		ar >> m_Property.K;
		ar >> m_Property.Rad;
		ar >> m_Property.Rad4;
		ar >> m_Property.strComment;
		ar >> m_Property.strMisc;
		ar >> m_Property.dir;
		ar >> m_Property.ptXY.x >>  m_Property.ptXY.y >>  m_Property.ptXY.z;
		ar >> m_Property.ptCen.x >>  m_Property.ptCen.y >>  m_Property.ptCen.z;
		ar >> m_Property.ptIJ.x >>  m_Property.ptIJ.y >>  m_Property.ptIJ.z;
		for(int i = 0; i < NO_GCODE_GGROUP; i++)
				ar >> m_Property.G_Code[i];

		ar >> m_Property.dTaperAngle;
		ar >> m_Property.dZvalueMove;
		ar >> m_Property.dSpindle;
		ar >> m_Property.dFeedrate;
		ar >> m_Property.dEDMCond;
		ar >> m_Property.OffClearance;
		ar >> m_Property.Height;
		ar >> m_Property.DirOff;
		ar >> m_Property.DirTaper;
		ar >> m_Property.DirPath;
	}
}
*/

BOOL CArc::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("ARC"));
    dxfSaveHeaderAC1014(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, GetOriginPoint().x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, GetOriginPoint().y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 30, GetOriginPoint().z);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 40, GetRadius());
    if(GetDir() == DIR_CCW) {
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 50, GetAngleStart()*PI_DEG);
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 51, GetAngleEnd()*PI_DEG);
    } else {
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 50, GetAngleEnd()*PI_DEG);
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 51, GetAngleStart()*PI_DEG);
    }
    return TRUE;
}