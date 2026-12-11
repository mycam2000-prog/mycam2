// PolyLineHoleSplit.cpp
// VS2010 / C++03 / CP949 / MFC
#include "stdafx.h"
#include "PolyLineHoleSplit.h"
#include "PolyLine.h"
#include "Line.h"
#include "arc.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define HSP_EPS		1e-9

// ===========================================================================
CPolyLineHoleSplit::CPolyLineHoleSplit(void)
{
	m_dTol       = 1e-6;
	m_nRegion    = 0;
	m_dCutAngle  = -1.0;		// 자동
	m_dUsedAngle = 0.0;
	m_nColor     = 0;
	m_nLayer     = 0;
}

CPolyLineHoleSplit::~CPolyLineHoleSplit(void)
{
}

// ===========================================================================
// 보조
// ===========================================================================
CDraw* CPolyLineHoleSplit::CloneEle(CDraw* p)
{
	if(p == NULL) return NULL;

	CDraw* pNew = p->CreateEle();
	if(pNew == NULL) return NULL;

	pNew->Duplicate(p);
	pNew->m_pNext = NULL;
	pNew->m_pPre  = NULL;
	return pNew;
}

// 요소 위의 점. t = 0 이면 시작점, 1 이면 끝점.
CDPoint CPolyLineHoleSplit::PointOn(CDraw* p, double t)
{
	CDPoint pt;

	if(p->GetShapeType() == ENT_ARC)
	{
		CArc*  pArc = (CArc*)p;
		double sw   = pArc->GetBetweenAng();
		if(sw >= (PI + PI) - HSP_EPS) sw = 0.0;

		double sa = pArc->GetAngleStart();
		double a  = (pArc->GetDir() == DIR_CCW) ? (sa + sw * t) : (sa - sw * t);
		double r  = fabs(pArc->GetRadius());

		pt.x = pArc->GetCenterPoint().x + r * cos(a);
		pt.y = pArc->GetCenterPoint().y + r * sin(a);
		pt.z = 0;
	}
	else
	{
		CDPoint ps = p->GetPoint(TRUE);
		CDPoint pe = p->GetPoint(FALSE);
		pt.x = ps.x + (pe.x - ps.x) * t;
		pt.y = ps.y + (pe.y - ps.y) * t;
		pt.z = 0;
	}
	return pt;
}

// 요소의 [t0, t1] 구간만 남긴 복제본
CDraw* CPolyLineHoleSplit::CutEle(CDraw* p, double t0, double t1)
{
	if(t1 - t0 < 1e-6) return NULL;

	CDraw* pNew = CloneEle(p);
	if(pNew == NULL) return NULL;

	// 끝을 먼저 자른다. 시작을 먼저 자르면 t1 의 기준이 달라진다.
	if(t1 < 1.0 - HSP_EPS) pNew->SetPoint(PointOn(p, t1), FALSE);
	if(t0 > HSP_EPS)       pNew->SetPoint(PointOn(p, t0), TRUE);

	if(pNew->GetLength() < m_dTol * 10.0) { delete pNew; return NULL; }
	return pNew;
}

// 부호있는 넓이. 원호의 불룩한 부분까지 반영하려고 샘플링한다.
double CPolyLineHoleSplit::GetSignedArea(const std::vector<CDraw*>& ele)
{
	const int NS = 24;

	double  area  = 0.0;
	CDPoint first, prev;
	BOOL    bInit = FALSE;

	for(int i = 0; i < (int)ele.size(); i++)
	{
		if(!bInit)
		{
			prev  = PointOn(ele[i], 0.0);
			first = prev;
			bInit = TRUE;
		}
		for(int k = 1; k <= NS; k++)
		{
			CDPoint pt = PointOn(ele[i], (double)k / (double)NS);
			area += (prev.x * pt.y - pt.x * prev.y);
			prev = pt;
		}
	}
	if(!bInit) return 0.0;

	area += (prev.x * first.y - first.x * prev.y);
	return area * 0.5;
}

// ===========================================================================
// 경계까지 가장 가까운 방향
// ===========================================================================
double CPolyLineHoleSplit::FindNearestAngle(const std::vector<CDraw*>& ele, CDPoint ptCen)
{
	const int NS = 64;

	double  dBest = -1.0;
	CDPoint ptBest;

	for(int i = 0; i < (int)ele.size(); i++)
	{
		for(int k = 0; k <= NS; k++)
		{
			CDPoint pt = PointOn(ele[i], (double)k / (double)NS);
			double  dd = ptCen.Length(pt);
			if(dBest < 0.0 || dd < dBest) { dBest = dd; ptBest = pt; }
		}
	}
	if(dBest < 0.0) return 0.0;

	return atan2(ptBest.y - ptCen.y, ptBest.x - ptCen.x);
}

// ===========================================================================
// 중심에서 ang 방향 반직선이 경계와 처음 만나는 곳
// ===========================================================================
BOOL CPolyLineHoleSplit::ShootRay(const std::vector<CDraw*>& ele, CDPoint ptCen,
								  double rad, double ang, CHit& hit)
{
	// 요소를 촘촘히 훑어, 반직선 위에 있으면서 중심에서 가장 가까운 점을 찾는다.
	// 교점 계산 대신 샘플링으로 찾은 뒤 이분법으로 다듬는다.
	// 원호·직선을 가리지 않고, 형상이 오목해도 "첫 교점" 을 제대로 집는다.
	double ux = cos(ang), uy = sin(ang);

	double  dBest = -1.0;
	int     iBest = -1;
	double  tBest = 0.0;

	const int NS = 256;

	for(int i = 0; i < (int)ele.size(); i++)
	{
		double sPrev = 0.0, dPrev = 0.0;
		BOOL   bHave = FALSE;

		for(int k = 0; k <= NS; k++)
		{
			double  t  = (double)k / (double)NS;
			CDPoint pt = PointOn(ele[i], t);

			double vx = pt.x - ptCen.x, vy = pt.y - ptCen.y;
			double along = vx * ux + vy * uy;		// 반직선 방향 성분
			double side  = vx * (-uy) + vy * ux;	// 반직선에서 벗어난 양

			if(bHave && along > rad && (side * sPrev) <= 0.0)
			{
				// sPrev 와 side 사이에서 부호가 바뀐다 -> 그 사이에 교점
				double t0 = (double)(k - 1) / (double)NS;
				double t1 = t;

				for(int it = 0; it < 40; it++)
				{
					double  tm = (t0 + t1) * 0.5;
					CDPoint pm = PointOn(ele[i], tm);
					double  sm = (pm.x - ptCen.x) * (-uy) + (pm.y - ptCen.y) * ux;
					if((sm * sPrev) <= 0.0) t1 = tm;
					else                  { t0 = tm; sPrev = sm; }
				}

				double  tm = (t0 + t1) * 0.5;
				CDPoint pm = PointOn(ele[i], tm);
				double  dm = ptCen.Length(pm);

				if(dm > rad && (dBest < 0.0 || dm < dBest))
				{
					dBest = dm;  iBest = i;  tBest = tm;
				}
			}

			sPrev = side;  dPrev = along;  bHave = TRUE;
		}
	}

	if(iBest < 0) return FALSE;

	hit.nEle = iBest;
	hit.t    = tBest;
	hit.pt   = PointOn(ele[iBest], tBest);
	return TRUE;
}

// ===========================================================================
// hFrom 에서 hTo 까지 경계를 따라 전진
// ===========================================================================
void CPolyLineHoleSplit::WalkBoundary(const std::vector<CDraw*>& ele,
									  const CHit& hFrom, const CHit& hTo,
									  std::vector<CDraw*>& out)
{
	int n = (int)ele.size();
	if(n == 0) return;

	// 같은 요소 안에서 끝나는 경우
	if(hFrom.nEle == hTo.nEle && hTo.t > hFrom.t)
	{
		CDraw* p = CutEle(ele[hFrom.nEle], hFrom.t, hTo.t);
		if(p) out.push_back(p);
		return;
	}

	// 시작 요소의 뒷부분
	{
		CDraw* p = CutEle(ele[hFrom.nEle], hFrom.t, 1.0);
		if(p) out.push_back(p);
	}

	// 중간 요소들 (원본 순서대로, 끝을 지나면 처음으로 되돌아간다)
	int i = (hFrom.nEle + 1) % n;
	int nGuard = 0;
	while(i != hTo.nEle && nGuard++ <= n)
	{
		CDraw* p = CloneEle(ele[i]);
		if(p) out.push_back(p);
		i = (i + 1) % n;
	}

	// 끝 요소의 앞부분
	{
		CDraw* p = CutEle(ele[hTo.nEle], 0.0, hTo.t);
		if(p) out.push_back(p);
	}
}

// ===========================================================================
// 한 영역 만들기
//   chain   : 바깥 경계 구간 (angFrom 쪽 점에서 시작해 angTo 쪽 점에서 끝남)
//   그 뒤에 절단선 -> 도피원 원호 -> 절단선 순으로 닫는다
// ===========================================================================
CPolyLine* CPolyLineHoleSplit::BuildRegion(CPolyLine* pSrc, std::vector<CDraw*>& chain,
										   CDPoint ptCen, double rad,
										   double angFrom, double angTo, int nDir)
{
	if(chain.size() == 0) return NULL;

	CDPoint ptC1, ptC2;
	ptC1.x = ptCen.x + rad * cos(angFrom);	ptC1.y = ptCen.y + rad * sin(angFrom);	ptC1.z = 0;
	ptC2.x = ptCen.x + rad * cos(angTo);	ptC2.y = ptCen.y + rad * sin(angTo);	ptC2.z = 0;

	CDPoint ptEnd   = chain[chain.size() - 1]->GetPoint(FALSE);	// 경계 끝
	CDPoint ptStart = chain[0]->GetPoint(TRUE);					// 경계 시작

	CPolyLine* pOut = new CPolyLine();
	pOut->SetEntityHeader(pSrc->GetEntityHeader());
	pOut->SetFlag(pSrc->GetFlag());
	pOut->SetClosed(TRUE);

	for(int i = 0; i < (int)chain.size(); i++)
		pOut->AddVertex(chain[i], FALSE);
	chain.clear();		// 소유권 이전

	// 경계 끝 -> 원 (절단선)
	if(ptEnd.Length(ptC2) > m_dTol * 10.0)
	{
		CLine* pL = new CLine(ptEnd, ptC2);
		pL->m_pNext = NULL;  pL->m_pPre = NULL;
		pOut->AddVertex((CDraw*)pL, FALSE);
	}

	// 도피원 경계 원호
	{
		CArc* pA = new CArc(m_nColor, m_nLayer, ptCen, rad, angTo, angFrom, nDir);
		pA->m_pNext = NULL;  pA->m_pPre = NULL;
		pOut->AddVertex((CDraw*)pA, FALSE);
	}

	// 원 -> 경계 시작 (절단선)
	if(ptC1.Length(ptStart) > m_dTol * 10.0)
	{
		CLine* pL = new CLine(ptC1, ptStart);
		pL->m_pNext = NULL;  pL->m_pPre = NULL;
		pOut->AddVertex((CDraw*)pL, FALSE);
	}

	pOut->SetCount();
	pOut->SetRect();
	return pOut;
}

BOOL CPolyLineHoleSplit::GetInsidePoint(int nRegion, CDPoint& ptOut) const
{
	if(nRegion < 0 || nRegion >= m_nRegion) return FALSE;
	ptOut = m_ptIn[nRegion];
	return TRUE;
}

// ===========================================================================
// 실행
// ===========================================================================
int CPolyLineHoleSplit::Execute(CPolyLine* pSrc, CDPoint ptCen, double rad,
								CPtrArray& arrOut)
{
	m_strErr.Empty();
	m_nRegion = 0;

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	if(rad < m_dTol)
	{ m_strErr = _T("Escape radius is zero."); return 0; }

	m_nColor = pSrc->GetColorNo();
	m_nLayer = (int)pSrc->GetLayer();

	// 요소를 배열로 모은다
	std::vector<CDraw*> ele;
	for(CDraw* p = pSrc->GetHead(); p != NULL; p = p->m_pNext) ele.push_back(p);
	if(ele.size() == 0)
	{ m_strErr = _T("Source has no element."); return 0; }

	// 도피원이 형상 안에 온전히 들어가는지 본다
	{
		const int NS = 64;
		for(int i = 0; i < (int)ele.size(); i++)
		{
			for(int k = 0; k <= NS; k++)
			{
				CDPoint pt = PointOn(ele[i], (double)k / (double)NS);
				if(ptCen.Length(pt) < rad)
				{
					m_strErr = _T("Escape circle crosses the boundary.");
					return 0;
				}
			}
		}
	}

	// 절단 방향
	double ang = (m_dCutAngle >= 0.0)
				 ? (m_dCutAngle * PI / 180.0)
				 : FindNearestAngle(ele, ptCen);
	m_dUsedAngle = ang * 180.0 / PI;

	CHit h1, h2;
	if(!ShootRay(ele, ptCen, rad, ang, h1))
	{ m_strErr = _T("Cut ray missed the boundary."); return 0; }

	if(!ShootRay(ele, ptCen, rad, ang + PI, h2))
	{ m_strErr = _T("Opposite cut ray missed the boundary."); return 0; }

	if(h1.nEle == h2.nEle && fabs(h1.t - h2.t) < 1e-6)
	{ m_strErr = _T("Two cuts landed on the same point."); return 0; }

	// --- 영역 A : h1 -> h2 로 전진하는 경계 ---
	std::vector<CDraw*> chainA;
	WalkBoundary(ele, h1, h2, chainA);

	// --- 영역 B : h2 -> h1 로 전진하는 경계 ---
	std::vector<CDraw*> chainB;
	WalkBoundary(ele, h2, h1, chainB);

	if(chainA.size() == 0 || chainB.size() == 0)
	{
		for(int i = 0; i < (int)chainA.size(); i++) delete chainA[i];
		for(int i = 0; i < (int)chainB.size(); i++) delete chainB[i];
		m_strErr = _T("Failed to walk the boundary.");
		return 0;
	}

	// 도피원 원호의 회전 방향.
	//
	// 두 영역은 원을 반씩 나눠 가진다. 각 영역에서 그 원호는 안쪽으로
	// 파인 경계이므로, 바깥 경계를 도는 방향과 반대로 돌아야 영역이
	// 왼쪽에 남는다. 원본이 CCW 면 CW, CW 면 CCW 다.
	//
	// 두 영역 모두 같은 값을 쓴다. 서로 반대쪽 반원을 담당하므로
	// 합치면 원 한 바퀴가 된다.
	int nDir = (GetSignedArea(ele) >= 0.0) ? DIR_CW : DIR_CCW;

	CPolyLine* pA = BuildRegion(pSrc, chainA, ptCen, rad, ang,      ang + PI, nDir);
	CPolyLine* pB = BuildRegion(pSrc, chainB, ptCen, rad, ang + PI, ang,      nDir);

	if(pA == NULL || pB == NULL)
	{
		if(pA) delete pA;
		if(pB) delete pB;
		m_strErr = _T("Failed to build regions.");
		return 0;
	}

	// 각 영역 안쪽의 점.
	//
	// 영역 A 는 ang 에서 ang+PI 로 가는 쪽 반원을 품는다.
	// 그 반원의 중점은 ang + PI/2 방향이고, 거기서 바깥으로(반지름이
	// 커지는 쪽으로) 조금 나가면 영역 A 안이다. B 는 반대쪽이다.
	//
	// 원본이 CW 면 전진 방향이 반대라 두 영역이 맞바뀐다.
	double dOut = rad * 0.05;
	if(dOut < m_dTol * 100.0) dOut = m_dTol * 100.0;

	double aMid = (nDir == DIR_CW) ? (ang + PI * 0.5) : (ang - PI * 0.5);

	m_ptIn[0].x = ptCen.x + (rad + dOut) * cos(aMid);
	m_ptIn[0].y = ptCen.y + (rad + dOut) * sin(aMid);
	m_ptIn[0].z = 0;

	m_ptIn[1].x = ptCen.x + (rad + dOut) * cos(aMid + PI);
	m_ptIn[1].y = ptCen.y + (rad + dOut) * sin(aMid + PI);
	m_ptIn[1].z = 0;

	m_nRegion = 2;

	arrOut.Add(pA);
	arrOut.Add(pB);

	TRACE(_T("HoleSplit : cut %.2f deg, hit1 ele=%d t=%.3f, hit2 ele=%d t=%.3f, dir=%d\n"),
		  m_dUsedAngle, h1.nEle, h1.t, h2.nEle, h2.t, nDir);
	return 2;
}
