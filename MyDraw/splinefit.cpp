#include "StdAfx.h"
#include "Spline_NURBS.h"
#include "Line.h"
#include "Arc.h"
#include "lwpolyline.h"
#include <math.h>
#include "global_draw.h"

// ---------------------------------------------------------------------------
// 공차 상수
// SPL_FIT_TOL : DxfSplineToPolyline 의 dTol 과 같은 값으로 맞출 것
//               좌표계 단위가 크면 그에 비례해서 키울 것
//SPL_FIT_TOL 조정 기준:
//
//결과가 너무 많이 쪼개지면 -> 0.2~0.5로 키우세요
//오차가 크면 -> 0.05로 줄이세요
// ---------------------------------------------------------------------------

#define SPL_FIT_TOL       0.01     // 기본 공차 (dTol 의 100배 정도)
#define SPL_ARC_MINPTS    3       // 호 최소 점 개수
#define SPL_ARC_MAXR      1.0e8   // 반지름 상한 (이상이면 직선으로 처리)
#define SPL_ARC_MIN_SWEEP 2.0     // 호 최소 중심각(도)
 
 
// ---------------------------------------------------------------------------
// 기초 계산
// ---------------------------------------------------------------------------
static double Dist2D(const CDPoint& a, const CDPoint& b)
{
    double dx = a.x-b.x, dy = a.y-b.y;
    return sqrt(dx*dx + dy*dy);
}
 
static double DistPtToSeg(const CDPoint& p,
                          const CDPoint& a, const CDPoint& b)
{
    double dx = b.x-a.x, dy = b.y-a.y;
    double len = sqrt(dx*dx + dy*dy);
    if (len < 1.0e-12) return Dist2D(p, a);
    return fabs((p.x-a.x)*dy - (p.y-a.y)*dx) / len;
}
 
// 3점으로 원 피팅
static bool CircleFrom3(const CDPoint& p1,
                        const CDPoint& p2,
                        const CDPoint& p3,
                        double& cx, double& cy, double& r)
{
    double ax = p2.x-p1.x, ay = p2.y-p1.y;
    double bx = p3.x-p1.x, by = p3.y-p1.y;
    double D  = 2.0*(ax*by - ay*bx);
    if (fabs(D) < 1.0e-10) return false;
    double ux = (by*(ax*ax+ay*ay) - ay*(bx*bx+by*by)) / D;
    double uy = (ax*(bx*bx+by*by) - bx*(ax*ax+ay*ay)) / D;
    cx = p1.x+ux; cy = p1.y+uy;
    r  = sqrt(ux*ux + uy*uy);
    return (r > 1.0e-6 && r < SPL_ARC_MAXR);
}
 
// 최소자승 원 피팅 (모든 점을 고르게 반영)
static bool CircleLSQ(const CArray<CDPoint,CDPoint>& pts,
                      int from, int to,
                      double& cx, double& cy, double& r)
{
    // Kasa method
    int n = to - from + 1;
    double sumX=0, sumY=0, sumX2=0, sumY2=0;
    double sumXY=0, sumX3=0, sumY3=0, sumX2Y=0, sumXY2=0;
 
    for (int i = from; i <= to; i++)
    {
        double x = pts[i].x, y = pts[i].y;
        double x2 = x*x, y2 = y*y;
        sumX  += x;   sumY  += y;
        sumX2 += x2;  sumY2 += y2;
        sumXY += x*y;
        sumX3 += x2*x; sumY3 += y2*y;
        sumX2Y += x2*y; sumXY2 += x*y2;
    }
 
    double C = (double)n * sumX2  - sumX*sumX;
    double D = (double)n * sumXY  - sumX*sumY;
    double E = (double)n * sumX3  + (double)n * sumXY2
               - (sumX2 + sumY2) * sumX;
    double G = (double)n * sumY2  - sumY*sumY;
    double H = (double)n * sumX2Y + (double)n * sumY3
               - (sumX2 + sumY2) * sumY;
 
    double denom = C*G - D*D;
    if (fabs(denom) < 1.0e-10) return false;
 
    cx = (E*G - H*D) / (2.0*denom);
    cy = (C*H - D*E) / (2.0*denom);
 
    r = 0.0;
    for (int i = from; i <= to; i++)
    {
        double dx = pts[i].x - cx, dy = pts[i].y - cy;
        r += sqrt(dx*dx + dy*dy);
    }
    r /= (double)n;
 
    return (r > 1.0e-6 && r < SPL_ARC_MAXR);
}
 
static double Atan2Deg(double y, double x)
{
    double a = atan2(y, x) * 180.0 / PI;
    return (a < 0.0) ? a+360.0 : a;
}
 
static double SweepAngle(double angS, double angE, bool bCCW)
{
    double sw = bCCW ? (angE-angS) : (angS-angE);
    while (sw < 0.0)   sw += 360.0;
    while (sw > 360.0) sw -= 360.0;
    return sw;
}
 
static bool IsCCW(const CDPoint& s, const CDPoint& m, const CDPoint& e)
{
    return ((m.x-s.x)*(e.y-s.y) - (m.y-s.y)*(e.x-s.x)) > 0.0;
}
 
// ---------------------------------------------------------------------------
// 직선 판정
// ---------------------------------------------------------------------------
static bool CheckLine(const CArray<CDPoint,CDPoint>& pts,
                      int from, int to, double tol)
{
    const CDPoint& a = pts[from];
    const CDPoint& b = pts[to];
    for (int i = from+1; i < to; i++)
        if (DistPtToSeg(pts[i], a, b) > tol) return false;
    return true;
}
 
// ---------------------------------------------------------------------------
// 호 판정 (최소자승 피팅)
// ---------------------------------------------------------------------------
static bool CheckArc(const CArray<CDPoint,CDPoint>& pts,
                     int from, int to, double tol,
                     double& cx, double& cy, double& r,
                     double& angS, double& angE, bool& bCCW)
{
    int n = to - from + 1;
    if (n < SPL_ARC_MINPTS) return false;
 
    // 최소자승 원 피팅
    if (!CircleLSQ(pts, from, to, cx, cy, r)) return false;
 
    // 절대 공차 + 반지름 대비 상대 공차 (둘 다 만족해야 함)
    double arcTol = tol;                        // 절대 공차
    double relTol = r * 0.005;                  // 반지름의 0.5%
    double useTol = arcTol > relTol ? arcTol : relTol;
 
    for (int i = from; i <= to; i++)
    {
        double d = fabs(sqrt((pts[i].x-cx)*(pts[i].x-cx) +
                             (pts[i].y-cy)*(pts[i].y-cy)) - r);
        if (d > useTol) return false;
    }
 
    // 방향 및 각도
    CDPoint ptMid = pts[(from+to)/2];
    bCCW = IsCCW(pts[from], ptMid, pts[to]);
    angS = Atan2Deg(pts[from].y-cy, pts[from].x-cx);
    angE = Atan2Deg(pts[to].y  -cy, pts[to].x  -cx);
 
    // 중심각 최소 체크
    if (SweepAngle(angS, angE, bCCW) < SPL_ARC_MIN_SWEEP) return false;
 
    return true;
}
 
// ===========================================================================
// CSpline_NURBS::ConvertToLineArc
// 호 우선 탐색 -> 실패 시 직선
// ===========================================================================
void CSpline_NURBS::ConvertToLineArc()
{
	static CLine line;
	static CArc arc;
  int total = (int)m_CurvePoints.GetSize();
  if (total < 2) return;
 
  int from = 0;
  int toMax = total - 1;
 
  // 점 간격의 평균으로 공차 자동 계산
  // (좌표계 단위가 달라도 적응적으로 동작)
  double sumDist = 0.0;
  for (int k = 1; k < total && k <= 20; k++)
      sumDist += Dist2D(m_CurvePoints[k-1], m_CurvePoints[k]);
  int nSample = (total-1 < 20) ? total-1 : 20;
  double avgStep = (nSample > 0) ? sumDist / nSample : 1.0;
 
  // 공차 = 평균 점간격의 SPL_FIT_TOL 배
  // 예) 점간격 10단위 -> 공차 1.0단위
  double fitTol = avgStep * SPL_FIT_TOL;
 
  while (from < toMax)
  {
      // ---- 최장 호 탐색 (호 우선) ----
      double bestCx=0, bestCy=0, bestR=0;
      double bestAngS=0, bestAngE=0;
      bool   bestCCW = true;
      int    arcEnd  = -1;
 
      for (int tryTo = from + SPL_ARC_MINPTS - 1; tryTo <= toMax; tryTo++)
      {
          double tcx, tcy, tr, tS, tE;
          bool   tCCW;
          if (!CheckArc(m_CurvePoints, from, tryTo, fitTol,
                        tcx, tcy, tr, tS, tE, tCCW))
              break;
          bestCx=tcx; bestCy=tcy; bestR=tr;
          bestAngS=tS; bestAngE=tE; bestCCW=tCCW;
          arcEnd = tryTo;
      }
 
      if (arcEnd > from)
      {
          // ---- CArc 생성 ----
          CDPoint ptCen;
          ptCen.x = bestCx;
          ptCen.y = bestCy;
          ptCen.z = m_CurvePoints[from].z;
 
          arc.Set(7,0,ptCen, bestR, bestAngS, bestAngE,bestCCW ? 1 : 0);
          m_pEnt->AddVertexDraw(&arc);
          from = arcEnd;
      }
      else
      {
          // ---- 호 실패 -> 직선 탐색 ----
          int lineEnd = from + 1;
          while (lineEnd < toMax &&
                  CheckLine(m_CurvePoints, from, lineEnd+1, fitTol))
              lineEnd++;
 
          // 마지막 점까지 한 번에 직선이 되는지 확인
          if (lineEnd < toMax &&
              CheckLine(m_CurvePoints, from, toMax, fitTol))
              lineEnd = toMax;
 
          line.SetData(m_CurvePoints[from], m_CurvePoints[lineEnd]);
          m_pEnt->AddVertexDraw(&line);
 
          // 무한루프 방지: 진행이 없으면 강제로 1 전진
          if (lineEnd <= from) from++;
          else                 from = lineEnd;
      }
  }
 
  // ---- 안전망: 마지막 점이 남아 있으면 직선으로 연결 ----
  if (from < toMax)
  {
      line.SetData(m_CurvePoints[from], m_CurvePoints[toMax]);
      m_pEnt->AddVertexDraw(&line);
  }
	TRACE(_T("[Line ] %0.3f,%0.3f => %0.3f,%0.3f\n"),line.GetPoint().x,line.GetPoint().y,line.GetPoint(FALSE).x,line.GetPoint(FALSE).y);
	TRACE(_T("[ConvertToLineArc ] m_CurvePoints cnt = %d m_pEnt cnt = %d\n"),m_CurvePoints.GetCount(),m_pEnt->GetSize());
}
 

void CSpline_NURBS::Convert_Spline_LineArc()
{
TRACE(_T("[Convert_Spline_LineArc]\n"));
	#define MINRADIUS 0.5
	#define MAXRADIUS 9999.
	#define ARC_MIN_LENGTH 0.5
	#define ARC_RAD_TOL 0.05

	int no,nostart,i;
	CLine line;
	CArc arc;
	CDPoint pt, pt1, pt2, pt3,ptOld,pt1st;
	CDPoint ptCen,ptCenOld,ptStart,ptLine;
	int size = (int)m_CurvePoints.GetSize();
	BOOL bLine = FALSE;
	no=0;
	double rad,radold,oldang;

	pt1st = m_CurvePoints[0];
AGAIN:
	if(size < 2)
		return;
	if(size == 2)
	{
		pt1 = m_CurvePoints[no++];
		pt2 = m_CurvePoints[no];
		GetPolyLine()->SetVertexSize(2);
		GetPolyLine()->AddVertexPoint(&pt1);
		GetPolyLine()->AddVertexPoint(&pt2);
		return;
	}
	pt1 = m_CurvePoints[no];
	no++;
	pt2 = m_CurvePoints[no];
	no++;
	ptOld = m_CurvePoints[no];;
	pt = m_CurvePoints[no];;
	pt3 = m_CurvePoints[no];
	no++;
	g_GetCircle3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt3.x,pt3.y,ptCenOld.x,ptCenOld.y,radold);
	if((radold < MINRADIUS) || (radold > MAXRADIUS))
	{
		bLine = TRUE;
		line.SetDataPoint(&pt1,&pt3);
//		pDraw = new CLine(col,0,*pt1,*pt3,TRUE);
		GetPolyLine()->AddVertexPoint(&pt1);
		oldang = pt1.Angle(pt3);
	}
	else
	{
		bLine = FALSE;
		Remake_Arc(&pt1,&pt2,&pt,&arc);
	}
	nostart = no;
	for(i = nostart; i < size; i++)
	{
 		pt = m_CurvePoints[i];
		if(bLine == TRUE)
		{  // line
			if((no + 1) == size)
			{ //점이 하나만 남았을때
				line.SetPoint(pt,FALSE);
				AddVertex(&line);
				bLine = -1;
				i++;
			}
			else
			{
				g_GetCircle3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt.x,pt.y,ptCen.x,ptCen.y,rad);
				if((rad > MINRADIUS) && (rad < MAXRADIUS))
				{ // 원호
					if(bLine == TRUE)
					{
				 		pt = m_CurvePoints[i-1];
						line.SetPoint(pt,FALSE);
					}
					AddVertex(&line);
					if(i == (size-1))
						break;
					no = i-1;
					goto AGAIN;
				}
				ptLine.x = pt.x;
				ptLine.y = pt.y;
				ptLine.z = pt.z;
			}
		}
		else
		{ // bline == false;
			g_GetCircle3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt.x,pt.y,ptCen.x,ptCen.y,rad);
			if(fabs(rad-radold) > ARC_RAD_TOL)
			{
				bLine = FALSE;
				if((no + 1) == size)
				{ //점이 하나만 남았을때
					pt = m_CurvePoints[i];
					Remake_Arc(&pt1,&pt2,&pt,&arc);
					AddVertex(&arc);
					bLine = -1;
					i++;
				}
				else
				{
					Remake_Arc(&pt1,&pt2,&ptOld,&arc);
					AddVertex(&arc);
					if(i == (size-1))
						break;
					no = i-1;
					goto AGAIN;
				}
			}
			else
			{
				ptOld = pt;
//					pDraw->SetPoint(*pt,FALSE);
			}
		}
		no = i;
	}
	if(bLine == TRUE)
	{
		line.SetPoint(pt,FALSE);
		AddVertex(&line);
//		GetPolyLine()->AddVertexPoint(&pt);
	}
	else if(bLine == 0)
	{
		BOOL bcir = FALSE;
		CDPoint ptTemp;
	 	pt = m_CurvePoints[size-1];
		if(pt1st.Length(pt) < ZERO)
		{
			bcir = TRUE;
			ptTemp = arc.GetMiddlePoint();
			double ang = arc.GetCenterPoint().Angle(ptTemp);
			double angend = arc.GetCenterPoint().Angle(pt);
			arc.SetAngleEnd(ang);
			GetPolyLine()->RepleaceBulge(&arc,&ptTemp,1);
			arc.SetAngle(ang,angend);
			AddVertex(&arc);
		}
		else
		{
			Remake_Arc(&pt1,&pt2,&pt,&arc);
			AddVertex(&arc);
		}
		GetPolyLine()->AddVertexPoint(&pt);
	}
	else
	{
	 	pt = m_CurvePoints[size-1];
		GetPolyLine()->AddVertexPoint(&pt);
	}
	m_pEnt->SetSize();
TRACE(_T("CSpline_NURBS Ssize (m_CurvePoints = %d  PolyLine = %d)\n"),(int)m_CurvePoints.GetSize(),m_pEnt->GetSize());
}

