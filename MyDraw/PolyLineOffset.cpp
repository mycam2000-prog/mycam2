// PolyLineOffset.cpp : CPolyLine 오프셋 + 간섭제거 구현
// VS2010 / C++03 / CP949 / MFC
#include "stdafx.h"
#include "PolyLineOffset.h"
#include "PolyLine.h"
#include "arc.h"
#include "line.h"
#include "global_draw.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 세부 추적 로그.
// 필요할 때만 아래 1 로 바꾼다. 평소에는 출력창이 너무 길어지고
// Debug 빌드 속도에도 부담이 된다.
#define OFFSET_TRACE_DETAIL  0

#if defined(_DEBUG) && OFFSET_TRACE_DETAIL
  #define OFFTRACE  TRACE
#else
  #define OFFTRACE  __noop
#endif

static const double OFF_EPS = 1e-9;

// ===========================================================================
CPolyLineOffset::CPolyLineOffset(void)
{
	m_CornerType   = CORNER_ARC;
	m_dTol         = 1e-6;
	m_dMarginRate  = 0.02;
	m_dMiterLimit  = 1.0;
	m_dMinPieceWidth = 0.0;	// 0 = 사용 안 함
	m_dMinSegRate  = 0.25;
	m_bRemoveInter = TRUE;
	m_nRemoved     = 0;
	m_bUseDistCheck = TRUE;		// 기본 ON (샘플링 방식으로 교체됨)
	m_nSkippedDist = 0;
	m_nSkippedLoop = 0;
	m_nDropped     = 0;
	m_nSplitFail   = 0;
	m_nRmDegen     = 0;
	m_nRmDist      = 0;
	m_nRmLoop      = 0;
	m_nColor       = 0;
	m_nLayer       = 0;
}

CPolyLineOffset::~CPolyLineOffset(void)
{
}

void CPolyLineOffset::DeleteAt(COffArray& eles, int nIndex)
{
	CDraw* p = eles[nIndex].p;
	if(p)
	{
		p->m_pNext = NULL;
		p->m_pPre  = NULL;
		delete p;
	}
	eles.erase(eles.begin() + nIndex);
	m_nRemoved++;
}

void CPolyLineOffset::ClearArray(COffArray& eles)
{
	while(eles.size() > 0) DeleteAt(eles, 0);
}

// ===========================================================================
// 1단계 : 요소별 독립 오프셋 (원본 요소 포인터를 함께 보관)
// ===========================================================================
BOOL CPolyLineOffset::BuildOffsetElements(CPolyLine* pSrc, double d, COffArray& eles)
{
	eles.clear();

	CDraw* pEle = pSrc->GetHead();
	while(pEle)
	{
		CDraw* pOff = pEle->Offset(d);
		if(pOff != NULL)
		{
			// CArc::Offset() 은 m_rad - OffDist 를 그대로 넣으므로
			// 반지름이 0 이하(음수 포함)가 될 수 있다.
			// 이런 요소를 코너 연결에 참여시키면 끝점이 뒤집혀 형상이 망가지므로
			// 여기서 바로 버린다.
			BOOL bBad = FALSE;
			if(pOff->GetShapeType() == ENT_ARC && ((CArc*)pOff)->GetRadius() < m_dTol) bBad = TRUE;

			if(bBad)
			{
				delete pOff;
				m_nRemoved++;
			}
			else
			{
				pOff->m_pNext = NULL;
				pOff->m_pPre  = NULL;
				eles.push_back(COffEle(pOff, pEle));
			}
		}
		pEle = pEle->m_pNext;
	}
	return (eles.size() > 0);
}

// ===========================================================================
// 코너 꼭지점 : eles[i] 의 원본 요소 끝점을 그대로 쓴다 (역산하지 않음)
// ===========================================================================
BOOL CPolyLineOffset::GetCornerVertex(COffArray& eles, int i, CDPoint& ptVertex)
{
	int n = (int)eles.size();
	if(eles[i].pOrg != NULL)
	{
		ptVertex = eles[i].pOrg->GetPoint(FALSE);	// 원본 요소의 끝점
		return TRUE;
	}
	// 삽입된 요소라면 다음 요소의 원본 시작점으로 대신한다
	int j = (i + 1) % n;
	if(eles[j].pOrg != NULL)
	{
		ptVertex = eles[j].pOrg->GetPoint(TRUE);
		return TRUE;
	}
	return FALSE;
}

// ===========================================================================
// 2단계 : 모서리 처리
// ===========================================================================
BOOL CPolyLineOffset::GetElementIntersect(CDraw* pA, CDraw* pB, CDPoint ptPick, CDPoint& ptInt,
										  EIntMode nMode, BOOL* pbExtended,
										  CDPoint* pExclude, double dExclude)
{
	// 주의 : CDraw::Intersection() 의 반환값은 "교점 개수" 다.
	//   직선-직선은 L2LInt() 의 무한직선 교점,
	//   원호가 끼면 IntSL2C()/IntSC2C() 의 무한직선-완전원 교점 개수(1 또는 2).
	// 즉 반환값만으로는 그 교점이 두 요소 "위" 에 있는지 알 수 없다.
	// 요소 위 여부는 여기서 IsPtOn() 으로 직접 판정한다.
	ELEMENT ele;
	CDPoint pt1;
	int rt = pA->Intersection(pB, ptPick, pt1, ele);

	if(pbExtended) *pbExtended = FALSE;
	if(rt == 0) return FALSE;

	// 교점이 2개면 ele.Strp / ele.Endp 두 후보를 모두 본다.
	// (Intersection() 은 ptPick 에 가까운 쪽을 골라주지만,
	//  요소 위에 있는 쪽은 반대편일 수 있다)
	CDPoint cand[3];
	int nCand = 0;
	cand[nCand++] = pt1;
	if(rt >= 2)
	{
		cand[nCand++] = ele.Strp;
		cand[nCand++] = ele.Endp;
	}

	// 1순위 : 두 요소 위에 모두 놓인 교점
	int  iBest = -1;
	double dBest = 0;
	for(int i = 0; i < nCand; i++)
	{
		// 연결점처럼 미리 제외하기로 한 지점은 후보에서 뺀다.
		// (인접한 두 요소는 연결점에서 항상 만나므로, 그 점을 빼지 않으면
		//  초승달 루프를 만드는 두 번째 교점을 영영 볼 수 없다)
		if(pExclude != NULL && cand[i].Length(*pExclude) < dExclude) continue;

		if(!pA->IsPtOn(cand[i])) continue;
		if(!pB->IsPtOn(cand[i])) continue;

		double dd = ptPick.Length(cand[i]);
		if(iBest < 0 || dd < dBest) { iBest = i; dBest = dd; }
	}

	if(iBest >= 0)
	{
		ptInt = cand[iBest];
		return TRUE;
	}

	// 요소 위에는 없다 = 연장선 교점
	if(pbExtended) *pbExtended = TRUE;
	if(nMode == INT_ON) return FALSE;

	ptInt = pt1;
	return TRUE;
}

// ---------------------------------------------------------------------------
// CArc::SetPoint() 는 중심에서 그 점까지의 각도를 그대로 대입한다.
// 원호 위에 없는 점을 넣으면 회전각이 엉뚱하게 커져 거의 원이 되어 버린다.
// 원호일 때는 그 점이 실제로 원주 위에 있는지 확인하고 설정한다.
// ---------------------------------------------------------------------------
BOOL CPolyLineOffset::SafeSetPoint(CDraw* p, CDPoint pt, BOOL bStart, BOOL bAllowExtend)
{
	if(p->GetShapeType() != ENT_ARC)
	{
		p->SetPoint(pt, bStart);
		return TRUE;
	}

	CArc*  pArc = (CArc*)p;
	double r    = fabs(pArc->GetRadius());

	// (1) 그 점이 원주 위에 있어야 한다.
	//     CArc::SetPoint() 은 중심에서의 각도를 그대로 대입하므로
	//     원주 밖의 점을 넣으면 회전각이 엉뚱하게 바뀐다.
	double dd = fabs(pArc->GetCenterPoint().Length(pt) - r);
	if(dd > r * 0.01 + m_dTol)
	{
		OFFTRACE(_T("    SafeSetPoint reject: not on circle (err=%.6f, r=%.4f)\n"), dd, r);
		return FALSE;
	}

	// (2) 반대쪽 끝점과 같은 지점이면 회전각이 0 이 된다.
	//     CArc::GetLength() 은 회전각 0 을 완전한 원으로 해석하므로
	//     이 경우 원호가 원이 되어 버린다. 절대 허용하지 않는다.
	CDPoint ptOpp = pArc->GetPoint(bStart ? FALSE : TRUE);
	if(pt.Length(ptOpp) < r * 0.001 + m_dTol)
	{
		OFFTRACE(_T("    SafeSetPoint reject: same as opposite end (r=%.4f)\n"), r);
		return FALSE;
	}

	// (3) 트림은 원호를 짧게 만들 뿐, 길게 만들 수 없다.
	double swOld = pArc->GetBetweenAng();

	double angNew = pArc->GetCenterPoint().Angle(pt);
	double sa = (bStart) ? angNew : pArc->GetAngleStart();
	double ea = (bStart) ? pArc->GetAngleEnd() : angNew;

	double swNew;
	if(pArc->GetDir() == DIR_CCW) swNew = ea - sa;
	else                          swNew = sa - ea;
	while(swNew < 0)      swNew += (PI + PI);
	while(swNew >= PI+PI) swNew -= (PI + PI);

	if(bAllowExtend)
	{
		// 연장 : 길어지는 것을 허용하되, 한 바퀴 도는 것은 막는다
		if(swNew > swOld + PI * 0.5)
		{
			OFFTRACE(_T("    SafeSetPoint reject: extend too much (%.2f -> %.2f deg)\n"),
				  swOld * 180.0 / PI, swNew * 180.0 / PI);
			return FALSE;
		}
	}
	else
	{
		// 트림 : 원호를 짧게 만들 뿐, 길게 만들 수 없다
		if(swOld > 1e-9 && swNew > swOld + 1e-6)
		{
			OFFTRACE(_T("    SafeSetPoint reject: trim would lengthen (%.2f -> %.2f deg)\n"),
				  swOld * 180.0 / PI, swNew * 180.0 / PI);
			return FALSE;
		}
	}

	pArc->SetPoint(pt, bStart);
	return TRUE;
}

void CPolyLineOffset::JoinCorners(COffArray& eles, double d, BOOL bClosed, BOOL bAllowArc)
{
	double r = fabs(d);

	int i = 0;
	while(TRUE)
	{
		int n = (int)eles.size();
		int nJoin = bClosed ? n : n - 1;
		if(i >= nJoin) break;

		int j = (i + 1) % n;
		CDraw* pA = eles[i].p;
		CDraw* pB = eles[j].p;

		CDPoint ptA = pA->GetPoint(FALSE);
		CDPoint ptB = pB->GetPoint(TRUE);

		if(ptA.Length(ptB) < m_dTol) { i++; continue; }		// 이미 연결됨

		// 이 코너를 어떻게든 반드시 닫는다.
		// 어느 방법도 실패하면 마지막에 직선으로 잇는다.
		// (예전에는 코너 원호 검증에 실패하면 그냥 빠져나가 틈이 남았다)
		CDPoint ptInt;
		BOOL    bExt    = FALSE;
		BOOL    bHasInt = GetElementIntersect(pA, pB, ptA, ptInt, INT_ANY, &bExt);

		// (1) 두 요소 위의 실제 교점 = 안쪽 모서리. 교점까지 트림.
		if(bHasInt && !bExt)
		{
			if(SafeSetPoint(pA, ptInt, FALSE) && SafeSetPoint(pB, ptInt, TRUE))
			{
				i++;
				continue;
			}
		}

		// (2) 연장 교점이 아주 가까우면 코너가 아니라 변곡점이다.
		//     이 경우 두 요소를 교점까지 연장하는 것이 옳다.
		//     코너 원호를 넣으면 없던 홈이 생긴다.
		if(bHasInt && bExt)
		{
			double mLimit = r * m_dMiterLimit;
			if(ptInt.Length(ptA) < mLimit && ptInt.Length(ptB) < mLimit)
			{
				if(SafeSetPoint(pA, ptInt, FALSE, TRUE) &&
				   SafeSetPoint(pB, ptInt, TRUE,  TRUE))
				{
					i++;
					continue;
				}
			}
		}

		// (3) 바깥 모서리 : 코너 원호 삽입
		BOOL bDone = FALSE;

		// CORNER_SHARP + arc-line: forward miter (runs even when bAllowArc=FALSE)
		if(!bDone && m_CornerType == CORNER_SHARP && r > m_dTol)
		{
			if(pA->GetShapeType() != ENT_ARC && pB->GetShapeType() == ENT_ARC)
			{
				CDPoint lineDir = ptA - pA->GetPoint(TRUE);
				CDPoint arcCen  = pB->GetCenterPoint();
				double  arcRad  = fabs(pB->GetRadius());
				double  lenSq   = lineDir.x*lineDir.x + lineDir.y*lineDir.y;
				CDPoint ptMiter;  BOOL bMit = FALSE;
				if(lenSq > m_dTol*m_dTol)
				{
					CDPoint q  = ptA - arcCen;
					double a   = lenSq;
					double b2  = q.x*lineDir.x + q.y*lineDir.y;
					double c   = q.x*q.x + q.y*q.y - arcRad*arcRad;
					double disc = b2*b2 - a*c;
					if(disc >= 0.0)
					{
						double sqD = sqrt(disc);
						double t1  = (-b2 - sqD) / a,  t2 = (-b2 + sqD) / a;
						double tM  = 1e300;
						if(t1 >= -m_dTol && t1 < tM) tM = t1;
						if(t2 >= -m_dTol && t2 < tM) tM = t2;
						if(tM < r * 20.0 + m_dTol)
						{ ptMiter = ptA + lineDir * tM;  bMit = TRUE; }
					}
				}
				if(bMit)
				{
					double ddA = fabs(pB->GetCenterPoint().Length(ptMiter) - arcRad);
					if(ddA <= arcRad * 0.02 + m_dTol)
					{
						CArc* pArcB = (CArc*)(pB);
						double angM = pB->GetCenterPoint().Angle(ptMiter);
						double ea   = pArcB->GetAngleEnd();
						double swN;
						if(pArcB->GetDir() == DIR_CCW) swN = ea - angM;
						else                           swN = angM - ea;
						while(swN < 0)       swN += 2*PI;
						while(swN >= 2*PI)   swN -= 2*PI;
						if(swN < PI)
						{
							pB->SetPoint(ptMiter, TRUE);
							SafeSetPoint(pA, ptMiter, FALSE, TRUE);
							i++;  bDone = TRUE;
						}
					}
				}
			}
			else if(pA->GetShapeType() == ENT_ARC && pB->GetShapeType() != ENT_ARC)
			{
				CDPoint lineDir = ptB - pB->GetPoint(FALSE);
				CDPoint arcCen  = pA->GetCenterPoint();
				double  arcRad  = fabs(pA->GetRadius());
				double  lenSq   = lineDir.x*lineDir.x + lineDir.y*lineDir.y;
				CDPoint ptMiter;  BOOL bMit = FALSE;
				if(lenSq > m_dTol*m_dTol)
				{
					CDPoint q  = ptB - arcCen;
					double a   = lenSq;
					double b2  = q.x*lineDir.x + q.y*lineDir.y;
					double c   = q.x*q.x + q.y*q.y - arcRad*arcRad;
					double disc = b2*b2 - a*c;
					if(disc >= 0.0)
					{
						double sqD = sqrt(disc);
						double t1  = (-b2 - sqD) / a,  t2 = (-b2 + sqD) / a;
						double tM  = 1e300;
						if(t1 >= -m_dTol && t1 < tM) tM = t1;
						if(t2 >= -m_dTol && t2 < tM) tM = t2;
						if(tM < r * 20.0 + m_dTol)
						{ ptMiter = ptB + lineDir * tM;  bMit = TRUE; }
					}
				}
				if(bMit)
				{
					double ddA = fabs(pA->GetCenterPoint().Length(ptMiter) - arcRad);
					if(ddA <= arcRad * 0.02 + m_dTol)
					{
						CArc* pArcA = (CArc*)(pA);
						double angM = pA->GetCenterPoint().Angle(ptMiter);
						double sa   = pArcA->GetAngleStart();
						double swN;
						if(pArcA->GetDir() == DIR_CCW) swN = angM - sa;
						else                           swN = sa - angM;
						while(swN < 0)       swN += 2*PI;
						while(swN >= 2*PI)   swN -= 2*PI;
						if(swN < PI)
						{
							pA->SetPoint(ptMiter, FALSE);
							SafeSetPoint(pB, ptMiter, TRUE, TRUE);
							i++;  bDone = TRUE;
						}
					}
				}
			}
		}

		// Corner arc: CORNER_ARC mode or CORNER_SHARP fallback (requires bAllowArc)
		if(!bDone && bAllowArc && r > m_dTol &&
		   (m_CornerType == CORNER_ARC || pA->GetShapeType() == ENT_ARC || pB->GetShapeType() == ENT_ARC))
		{
			CDPoint ptV;
			if(GetCornerVertex(eles, i, ptV))
			{
				double e1 = fabs(ptV.Length(ptA) - r);
				double e2 = fabs(ptV.Length(ptB) - r);
				double eLimit = r * 0.05 + m_dTol;
				if(e1 <= eLimit && e2 <= eLimit)
				{
					double sa = ptV.Angle(ptA);
					double ea = ptV.Angle(ptB);
					double swCCW = ea - sa;  while(swCCW < 0) swCCW += 2*PI;  while(swCCW >= 2*PI) swCCW -= 2*PI;
					double swCW  = sa - ea;  while(swCW  < 0) swCW  += 2*PI;  while(swCW  >= 2*PI) swCW  -= 2*PI;
					double swMin = (swCCW <= swCW) ? swCCW : swCW;
					if(swMin > 1e-5 && swMin <= PI)
					{
						int dir = (swCCW <= swCW) ? DIR_CCW : DIR_CW;
						CArc* pArc = new CArc(m_nColor, m_nLayer, ptV, r, sa, ea, dir);
						pArc->m_pNext = NULL;
						pArc->m_pPre  = NULL;
						eles.insert(eles.begin() + j, COffEle((CDraw*)pArc, NULL));
						i += 2;
						bDone = TRUE;
					}
				}
			}
		}
		if(bDone) continue;

		// (4) 연장선 교점까지 연장해서 잇는다
		if(bHasInt)
		{
			if(SafeSetPoint(pA, ptInt, FALSE, TRUE) && SafeSetPoint(pB, ptInt, TRUE, TRUE))
			{
				i++;
				continue;
			}
		}


		// (5) 마지막 수단 : 직선으로 잇는다.
		//     짧더라도 반드시 넣어야 형상이 끊기지 않는다.
		CLine* pLn = new CLine(ptA, ptB);
		pLn->m_pNext = NULL;
		pLn->m_pPre  = NULL;
		eles.insert(eles.begin() + j, COffEle((CDraw*)pLn, NULL));
		i += 2;
	}
}

// ===========================================================================
// 3단계-A : 소멸 요소 제거
// ===========================================================================
void CPolyLineOffset::RemoveDegenerate(COffArray& eles)
{
	int i = 0;
	while(i < (int)eles.size())
	{
		CDraw* p = eles[i].p;
		BOOL bDel = FALSE;

		if(p->GetLength() < m_dTol) bDel = TRUE;
		if(!bDel && p->GetShapeType() == ENT_ARC && ((CArc*)p)->GetRadius() < m_dTol) bDel = TRUE;

		if(bDel) DeleteAt(eles, i);
		else     i++;
	}
}

// ===========================================================================
// 3단계-B : 자기교차 루프 제거 (실제 교점 rt==1 만 인정)
// ===========================================================================
// ---------------------------------------------------------------------------
// 첫 번째 자기교차를 찾는다.
// ---------------------------------------------------------------------------
BOOL CPolyLineOffset::FindFirstCrossing(COffArray& eles, BOOL bClosed,
										int& iOut, int& jOut, CDPoint& ptOut)
{
	int n = (int)eles.size();
	if(n < 2) return FALSE;

	double dTouch = m_dTol * 100.0;

	for(int i = 0; i < n - 1; i++)
	{
		CDraw* pA = eles[i].p;
		for(int j = i + 1; j < n; j++)
		{
			CDraw* pB = eles[j].p;
			CDPoint ptInt;

			CDPoint  ptJoin   = pA->GetPoint(FALSE);
			CDPoint* pExclude = (j == i + 1) ? &ptJoin : NULL;

			CDPoint ptSeam;
			if(bClosed && i == 0 && j == n - 1)
			{
				ptSeam   = pB->GetPoint(FALSE);
				pExclude = &ptSeam;
			}

			if(!GetElementIntersect(pA, pB, pA->GetPoint(FALSE), ptInt,
									INT_ON, NULL, pExclude, dTouch)) continue;

			// 기존 연결점이면 교차가 아니다
			if(ptInt.Length(pA->GetPoint(FALSE)) < dTouch &&
			   ptInt.Length(pB->GetPoint(TRUE))  < dTouch) continue;

			// 요소의 끝에 너무 붙은 교점은 트림 결과가 0 길이가 되므로 무시
			if(ptInt.Length(pA->GetPoint(TRUE))  < dTouch) continue;
			if(ptInt.Length(pB->GetPoint(FALSE)) < dTouch) continue;

			iOut = i; jOut = j; ptOut = ptInt;
			return TRUE;
		}
	}
	return FALSE;
}

// ---------------------------------------------------------------------------
// 요소 복제
// ---------------------------------------------------------------------------
CDraw* CPolyLineOffset::CloneElement(CDraw* p)
{
	CDraw* pNew = p->CreateEle();
	if(pNew == NULL) return NULL;
	pNew->Duplicate(p);
	pNew->m_pNext = NULL;
	pNew->m_pPre  = NULL;
	return pNew;
}

// ---------------------------------------------------------------------------
// 조각이 유효한지 : 원본을 파고든 요소가 절반을 넘으면 버린다
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 조각의 실질 폭 : 2 * 면적 / 둘레
//   원이면 반지름, 가늘고 긴 띠면 폭의 절반에 가까운 값이 나온다.
//   면적은 요소 끝점을 이은 다각형으로 근사한다(원호는 현으로 본다).
// ---------------------------------------------------------------------------
double CPolyLineOffset::GetPieceWidth(COffArray& eles)
{
	int n = (int)eles.size();
	if(n < 2) return 0.0;

	double area = 0.0;
	double peri = 0.0;

	for(int i = 0; i < n; i++)
	{
		CDPoint p1 = eles[i].p->GetPoint(TRUE);
		CDPoint p2 = eles[i].p->GetPoint(FALSE);

		area += (p1.x * p2.y - p2.x * p1.y);
		peri += eles[i].p->GetLength();
	}
	area = fabs(area) * 0.5;

	if(peri < 1e-9) return 0.0;
	return 2.0 * area / peri;
}

BOOL CPolyLineOffset::IsPieceValid(COffArray& eles, CPolyLine* pSrc, double d)
{
	if(eles.size() == 0) return FALSE;

	// 너무 가느다란 조각은 소멸해야 할 찌꺼기로 본다.
	// 얇은 띠가 사라질 때 끝에 남는 작은 고리가 여기서 걸러진다.
	if(m_dMinPieceWidth > 1e-9)
	{
		double w = GetPieceWidth(eles);
		if(w < m_dMinPieceWidth)
		{
			OFFTRACE(_T("  -> piece too thin (w=%.4f < %.4f), dropped\n"),
				  w, m_dMinPieceWidth);
			return FALSE;
		}
	}

	double margin = fabs(d) * m_dMarginRate;
	if(margin < m_dTol * 10.0) margin = m_dTol * 10.0;
	double dLimit = fabs(d) - margin;

	int nBad = 0;
	for(int k = 0; k < (int)eles.size(); k++)
	{
		if(CountInvalidSamples(eles[k].p, pSrc, dLimit, 4) > 2) nBad++;
	}
	return (nBad * 2 > (int)eles.size()) ? FALSE : TRUE;
}

// ---------------------------------------------------------------------------
// 자기교차를 기준으로 형상을 조각으로 나눈다.
//
//   교차점 P 에서 요소 i 와 요소 j 가 만나면 형상은 두 개의 닫힌 고리가 된다.
//     고리1 : i의 뒷부분(P 이후) + i+1 .. j-1 + j의 앞부분(P 까지)
//     고리2 : i의 앞부분(P 까지) + j의 뒷부분(P 이후) + j+1 .. n-1 + 0 .. i-1
//   각 고리를 다시 검사해서 더 나눌 수 있으면 나누고,
//   원본을 파고든 고리는 버린다.
//
//   eles 의 소유권은 이 함수가 가져간다. 결과는 out 에 쌓인다.
// ---------------------------------------------------------------------------
void CPolyLineOffset::SplitLoops(COffArray& eles, BOOL bClosed, CPolyLine* pSrc, double d,
								 std::vector<COffArray>& out, std::vector<int>& outClosed, int nDepth)
{
	if(eles.size() == 0) return;

	if(nDepth > 32)		// 안전장치
	{
		out.push_back(eles);
		outClosed.push_back(bClosed ? 1 : 0);
		return;
	}

	int i, j;
	CDPoint ptInt;
	if(!FindFirstCrossing(eles, bClosed, i, j, ptInt))
	{
		OFFTRACE(_T("  SplitLoops[d=%d] no crossing, %d elements\n"), nDepth, (int)eles.size());
		// 더 나눌 수 없다. 유효하면 남기고 아니면 버린다.
		if(IsPieceValid(eles, pSrc, d))
		{
			OFFTRACE(_T("  -> valid, kept as piece\n"));
			out.push_back(eles);
			outClosed.push_back(bClosed ? 1 : 0);
		}
		else
		{
			OFFTRACE(_T("  -> invalid (inside source), dropped\n"));
			m_nDropped++;
			ClearArray(eles);
		}
		return;
	}

	OFFTRACE(_T("  SplitLoops[d=%d] crossing i=%d j=%d pt(%.4f,%.4f)\n"),
		  nDepth, i, j, ptInt.x, ptInt.y);

	int n = (int)eles.size();

	CDraw* pA = eles[i].p;
	CDraw* pB = eles[j].p;

	// 교점이 요소의 끝점과 일치하면 그 요소는 쪼갤 필요가 없다.
	// 억지로 쪼개면 길이 0 짜리 조각이 생겨 거부당한다.
	double dTouch = m_dTol * 100.0;

	BOOL bAheadEmpty = (ptInt.Length(pA->GetPoint(TRUE))  < dTouch);	// pA 전체가 뒷부분
	BOOL bAtailEmpty = (ptInt.Length(pA->GetPoint(FALSE)) < dTouch);	// pA 전체가 앞부분
	BOOL bBheadEmpty = (ptInt.Length(pB->GetPoint(TRUE))  < dTouch);	// pB 전체가 뒷부분
	BOOL bBtailEmpty = (ptInt.Length(pB->GetPoint(FALSE)) < dTouch);	// pB 전체가 앞부분

	CDraw* pAhead = NULL;	// pA 시작 ~ P
	CDraw* pAtail = NULL;	// P ~ pA 끝
	CDraw* pBhead = NULL;	// pB 시작 ~ P
	CDraw* pBtail = NULL;	// P ~ pB 끝

	BOOL bOk = TRUE;

	if(!bAheadEmpty)
	{
		pAhead = CloneElement(pA);
		if(pAhead == NULL) bOk = FALSE;
		else if(!bAtailEmpty && !SafeSetPoint(pAhead, ptInt, FALSE))
		{ OFFTRACE(_T("    split: Ahead failed\n")); bOk = FALSE; }
	}
	if(bOk && !bAtailEmpty)
	{
		pAtail = CloneElement(pA);
		if(pAtail == NULL) bOk = FALSE;
		else if(!bAheadEmpty && !SafeSetPoint(pAtail, ptInt, TRUE))
		{ OFFTRACE(_T("    split: Atail failed\n")); bOk = FALSE; }
	}
	if(bOk && !bBheadEmpty)
	{
		pBhead = CloneElement(pB);
		if(pBhead == NULL) bOk = FALSE;
		else if(!bBtailEmpty && !SafeSetPoint(pBhead, ptInt, FALSE))
		{ OFFTRACE(_T("    split: Bhead failed\n")); bOk = FALSE; }
	}
	if(bOk && !bBtailEmpty)
	{
		pBtail = CloneElement(pB);
		if(pBtail == NULL) bOk = FALSE;
		else if(!bBheadEmpty && !SafeSetPoint(pBtail, ptInt, TRUE))
		{ OFFTRACE(_T("    split: Btail failed\n")); bOk = FALSE; }
	}

	if(!bOk)
	{
		TRACE(_T("    -> split FAILED (clone or trim rejected)\n"));
		m_nSplitFail++;

		if(pAhead) delete pAhead;
		if(pAtail) delete pAtail;
		if(pBhead) delete pBhead;
		if(pBtail) delete pBtail;

		if(IsPieceValid(eles, pSrc, d))
		{
			out.push_back(eles);
			outClosed.push_back(bClosed ? 1 : 0);
		}
		else ClearArray(eles);
		return;
	}

	// --- 고리1 : pA 뒷부분 + i+1..j-1 + pB 앞부분 ---
	COffArray loop1;
	if(pAtail) loop1.push_back(COffEle(pAtail, eles[i].pOrg));
	for(int k = i + 1; k < j; k++) loop1.push_back(eles[k]);
	if(pBhead) loop1.push_back(COffEle(pBhead, eles[j].pOrg));

	// --- 고리2 : pB 뒷부분 + j+1.. + ..i-1 + pA 앞부분 ---
	COffArray loop2;
	if(pBtail) loop2.push_back(COffEle(pBtail, eles[j].pOrg));
	for(int k = j + 1; k < n; k++) loop2.push_back(eles[k]);
	for(int k = 0; k < i; k++)     loop2.push_back(eles[k]);
	if(pAhead) loop2.push_back(COffEle(pAhead, eles[i].pOrg));

	// 원래의 i, j 요소는 복제본으로 대체됐으므로 삭제
	pA->m_pNext = NULL; pA->m_pPre = NULL; delete pA;
	pB->m_pNext = NULL; pB->m_pPre = NULL; delete pB;
	eles.clear();

	// 고리1(교차점 사이 구간)은 항상 닫힌 고리다.
	// 고리2는 원래 형상의 닫힘 여부를 그대로 물려받는다.
	SplitLoops(loop1, TRUE,    pSrc, d, out, outClosed, nDepth + 1);
	SplitLoops(loop2, bClosed, pSrc, d, out, outClosed, nDepth + 1);
}

// ===========================================================================
// 3단계-C : 원본에 파고든 요소 제거
// ===========================================================================
// ---------------------------------------------------------------------------
// 요소 위를 일정 간격으로 샘플링해서 원본까지의 최단거리를 잰다.
// 유효한 오프셋 점은 원본에서 정확히 |d| 떨어져 있다.
// 그보다 뚜렷하게 가까운 점이 있으면 그 구간은 원본을 파고든 것이다.
// ---------------------------------------------------------------------------
int CPolyLineOffset::CountInvalidSamples(CDraw* p, CPolyLine* pSrc, double dLimit, int nSample)
{
	int nBad = 0;
	CDPoint ps = p->GetPoint(TRUE);
	CDPoint pe = p->GetPoint(FALSE);

	for(int k = 0; k <= nSample; k++)
	{
		double t = (double)k / (double)nSample;

		CDPoint pt;
		if(p->GetShapeType() == ENT_ARC)
		{
			CArc*  pArc = (CArc*)p;
			double sw   = pArc->GetBetweenAng();
			if(sw >= (PI + PI) - 1e-9) sw = 0.0;		// 원으로 해석된 경우는 건너뛴다

			double sa = pArc->GetAngleStart();
			double a  = (pArc->GetDir() == DIR_CCW) ? (sa + sw * t) : (sa - sw * t);
			double r  = fabs(pArc->GetRadius());

			pt.x = pArc->GetCenterPoint().x + r * cos(a);
			pt.y = pArc->GetCenterPoint().y + r * sin(a);
			pt.z = 0;
		}
		else
		{
			pt.x = ps.x + (pe.x - ps.x) * t;
			pt.y = ps.y + (pe.y - ps.y) * t;
			pt.z = 0;
		}

		CDPoint ptFoot;
		CDraw*  pNear = FindNearestElement(pSrc, pt, ptFoot);
		if(pNear == NULL) continue;

		if(pt.Length(ptFoot) < dLimit) nBad++;
	}
	return nBad;
}

// ---------------------------------------------------------------------------
// 요소 위의 매개변수 t (0~1) 지점 좌표
// ---------------------------------------------------------------------------
CDPoint CPolyLineOffset::GetPointAt(CDraw* p, double t)
{
	CDPoint pt;

	if(p->GetShapeType() == ENT_ARC)
	{
		CArc*  pArc = (CArc*)p;
		double sw   = pArc->GetBetweenAng();
		if(sw >= (PI + PI) - 1e-9) sw = 0.0;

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

// 그 지점이 원본에서 dLimit 이상 떨어져 있는가 (유효한 오프셋 점인가)
BOOL CPolyLineOffset::IsPointValid(CDraw* p, double t, CPolyLine* pSrc, double dLimit)
{
	CDPoint pt = GetPointAt(p, t);

	CDPoint ptFoot;
	CDraw*  pNear = FindNearestElement(pSrc, pt, ptFoot);
	if(pNear == NULL) return TRUE;

	return (pt.Length(ptFoot) >= dLimit) ? TRUE : FALSE;
}

// 유효/무효가 바뀌는 경계를 이분법으로 좁힌다
double CPolyLineOffset::FindBoundary(CDraw* p, double tValid, double tBad,
									 CPolyLine* pSrc, double dLimit)
{
	for(int k = 0; k < 12; k++)
	{
		double tm = (tValid + tBad) * 0.5;
		if(IsPointValid(p, tm, pSrc, dLimit)) tValid = tm;
		else                                  tBad   = tm;
	}
	return tValid;
}

// ---------------------------------------------------------------------------
// 원본을 파고든 구간을 잘라낸다.
//
//   예전에는 요소를 통째로 지웠다. 그래서 요소의 일부만 침범해도
//   성한 부분까지 함께 사라졌고, 뾰족한 끝 영역이 비는 원인이 됐다.
//   이제는 요소 위를 샘플링해서 유효한 구간만 남기고 자른다.
//   잘라낸 자리의 틈은 뒤따르는 JoinCorners 가 메운다.
// ---------------------------------------------------------------------------
void CPolyLineOffset::RemoveByDistance(COffArray& eles, CPolyLine* pSrc, double d)
{
	if(!m_bUseDistCheck) return;

	double margin = fabs(d) * m_dMarginRate;
	if(margin < m_dTol * 10.0) margin = m_dTol * 10.0;

	double dLimit = fabs(d) - margin;
	if(dLimit <= 0.0) return;

	const int nSample = 16;

	// 잘라낸 조각의 최소 길이.
	// 침범 경계에 걸친 자투리가 미세 세그먼트로 남는 것을 막는다.
	double dMinSeg = fabs(d) * m_dMinSegRate;
	if(dMinSeg < m_dTol * 10.0) dMinSeg = m_dTol * 10.0;

	COffArray out;
	for(int i = 0; i < (int)eles.size(); i++)
	{
		CDraw* p = eles[i].p;

		// 샘플링
		BOOL bValid[nSample + 1];
		int  nBad = 0;
		for(int k = 0; k <= nSample; k++)
		{
			bValid[k] = IsPointValid(p, (double)k / (double)nSample, pSrc, dLimit);
			if(!bValid[k]) nBad++;
		}

		if(nBad == 0)			// 전부 유효 : 그대로 둔다
		{
			out.push_back(eles[i]);
			continue;
		}
		if(nBad > nSample)		// 전부 무효 : 통째로 버린다
		{
			p->m_pNext = NULL; p->m_pPre = NULL;
			delete p;
			m_nRemoved++;
			continue;
		}

		// 유효한 구간(연속된 valid 묶음)만 잘라서 남긴다
		int nKept = 0;
		int k = 0;
		while(k <= nSample)
		{
			if(!bValid[k]) { k++; continue; }

			int kS = k;
			while(k <= nSample && bValid[k]) k++;
			int kE = k - 1;

			double tS = (double)kS / (double)nSample;
			double tE = (double)kE / (double)nSample;

			// 경계를 이분법으로 정밀화
			if(kS > 0)       tS = FindBoundary(p, tS, (double)(kS - 1) / (double)nSample, pSrc, dLimit);
			if(kE < nSample) tE = FindBoundary(p, tE, (double)(kE + 1) / (double)nSample, pSrc, dLimit);

			// 너무 짧은 조각은 버린다.
			// 침범 경계에 걸쳐 남는 자투리가 여기서 걸러진다.
			if(tE - tS < 1e-4) continue;
			if(p->GetLength() * (tE - tS) < dMinSeg) continue;

			CDraw* pNew = CloneElement(p);
			if(pNew == NULL) continue;

			BOOL bOk = TRUE;
			if(tS > 1e-9)       { if(!SafeSetPoint(pNew, GetPointAt(p, tS), TRUE))  bOk = FALSE; }
			if(bOk && tE < 1.0 - 1e-9) { if(!SafeSetPoint(pNew, GetPointAt(p, tE), FALSE)) bOk = FALSE; }

			if(!bOk || pNew->GetLength() < m_dTol) { delete pNew; continue; }

			out.push_back(COffEle(pNew, eles[i].pOrg));
			nKept++;
		}

		OFFTRACE(_T("    dist: element %d trimmed (%d bad of %d) -> %d part(s), minseg=%.4f\n"),
			  i, nBad, nSample + 1, nKept, dMinSeg);

		p->m_pNext = NULL; p->m_pPre = NULL;
		delete p;
		if(nKept == 0) m_nRemoved++;
	}

	eles.swap(out);
}

// ===========================================================================
// 최근접 요소 탐색
// ===========================================================================
CDraw* CPolyLineOffset::FindNearestElement(CPolyLine* pSrc, CDPoint ptPick, CDPoint& ptFoot)
{
	CDraw*  pBest = NULL;
	double  dBest = 0;
	CDPoint ptBest;

	const int nSample = 12;

	CDraw* pEle = pSrc->GetHead();
	while(pEle)
	{
		// 수선의 발이 요소 위에 떨어지면 그게 최단점이다
		CDPoint ip;
		double  lng = 0;
		if(pEle->GetPerpendicular(ptPick, ip, lng) && pEle->IsPtOn(ip))
		{
			double d = ptPick.Length(ip);
			if(pBest == NULL || d < dBest) { pBest = pEle; dBest = d; ptBest = ip; }
			pEle = pEle->m_pNext;
			continue;
		}

		// 없으면 요소 위를 샘플링한다.
		// 끝점만 보면 긴 요소의 중간이 가까운 경우를 놓친다.
		for(int k = 0; k <= nSample; k++)
		{
			CDPoint ptS = GetPointAt(pEle, (double)k / (double)nSample);
			double  d   = ptPick.Length(ptS);
			if(pBest == NULL || d < dBest) { pBest = pEle; dBest = d; ptBest = ptS; }
		}
		pEle = pEle->m_pNext;
	}

	if(pBest == NULL) return NULL;

	// 최단점이 요소 끝점과 겹치면 방향 판정이 흔들리므로 중점 쪽으로 살짝 민다
	if(ptBest.Length(pBest->GetPoint(TRUE))  < m_dTol ||
	   ptBest.Length(pBest->GetPoint(FALSE)) < m_dTol)
	{
		CDPoint ptMid = pBest->GetMiddlePoint();
		ptBest.x = ptBest.x + (ptMid.x - ptBest.x) * 1e-3;
		ptBest.y = ptBest.y + (ptMid.y - ptBest.y) * 1e-3;
	}

	ptFoot = ptBest;
	return pBest;
}


// ===========================================================================
// 결과 생성
// ===========================================================================
CPolyLine* CPolyLineOffset::MakePolyLine(CPolyLine* pSrc, COffArray& eles, BOOL bClosed)
{
	CPolyLine* pOff = new CPolyLine();
	pOff->SetEntityHeader(pSrc->GetEntityHeader());
	pOff->SetFlag(pSrc->GetFlag());
	pOff->SetClosed(bClosed);

	for(int i = 0; i < (int)eles.size(); i++)
		pOff->AddVertex(eles[i].p, FALSE);

	eles.clear();		// 소유권이 CPolyLine 으로 넘어갔다
	pOff->SetCount();
	pOff->SetRect();
	return pOff;
}

// ===========================================================================
// 방향 결정
// ===========================================================================
BOOL CPolyLineOffset::GetSignedDistance(CPolyLine* pSrc, double OffDist, CDPoint ptPick, double& dOut)
{
	if(pSrc == NULL || pSrc->GetHead() == NULL) return FALSE;

	CDPoint ptFoot;
	CDraw*  pEle = FindNearestElement(pSrc, ptPick, ptFoot);
	if(pEle == NULL) return FALSE;

	double d = fabs(OffDist);

	if(pEle->GetShapeType() == ENT_ARC)
	{
		double lngCen = pEle->GetCenterPoint().Length(ptPick);
		double rad    = ((CArc*)pEle)->GetRadius();
		if(lngCen > rad)
		{
			if(((CArc*)pEle)->GetDir() == DIR_CCW) d = -d;
		}
		else
		{
			if(((CArc*)pEle)->GetDir() == DIR_CW)  d = -d;
		}
	}
	else
	{
		double ang  = pEle->GetAngle();
		double ang1 = ptFoot.Angle(ptPick);
		double da   = g_BetweenAng(ang, ang1);
		if(da > PI) d = -d;
	}

	dOut = d;
	return TRUE;
}

// ===========================================================================
// 실행
// ===========================================================================
// ---------------------------------------------------------------------------
// 조각 여러 개를 돌려주는 본체.
// 자기교차로 형상이 갈라지면 조각 수가 2개 이상이 된다.
// ---------------------------------------------------------------------------
int CPolyLineOffset::ExecuteMulti(CPolyLine* pSrc, double OffDist, CPtrArray& arrOut)
{
	m_strErr.Empty();
	m_nRemoved = 0;
	m_nRmDegen = m_nRmDist = m_nRmLoop = 0;
	m_nSkippedDist = m_nSkippedLoop = 0;
	m_nDropped = m_nSplitFail = 0;

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	if(fabs(OffDist) < OFF_EPS)
	{ m_strErr = _T("Offset distance is zero."); return 0; }

	m_nColor = pSrc->GetColorNo();
	m_nLayer = (int)pSrc->GetLayer();

	BOOL bClosed = pSrc->IsClosed();

	COffArray eles;
	if(!BuildOffsetElements(pSrc, OffDist, eles))
	{ m_strErr = _T("Failed to build offset elements."); ClearArray(eles); return 0; }

	JoinCorners(eles, OffDist, bClosed, TRUE);

	if(!m_bRemoveInter)
	{
		OFFTRACE(_T("ExecuteMulti : interference removal OFF, returning RAW\n"));
		arrOut.Add(MakePolyLine(pSrc, eles, bClosed));
		return 1;
	}

	OFFTRACE(_T("ExecuteMulti : interference removal ON, %d elements\n"), (int)eles.size());

	int nBase = m_nRemoved;
	RemoveDegenerate(eles);
	m_nRmDegen = m_nRemoved - nBase;   nBase = m_nRemoved;

	// 자기교차를 기준으로 조각을 나눈다.
	// 유효한 조각만 살아남는다.
	std::vector<COffArray> pieces;
	std::vector<int>       pieceClosed;
	SplitLoops(eles, bClosed, pSrc, OffDist, pieces, pieceClosed, 0);
	eles.clear();
	m_nRmLoop = m_nRemoved - nBase;   nBase = m_nRemoved;

	for(int i = 0; i < (int)pieces.size(); i++)
	{
		BOOL bPieceClosed = (pieceClosed[i] != 0);

		RemoveDegenerate(pieces[i]);
		RemoveByDistance(pieces[i], pSrc, OffDist);
		JoinCorners(pieces[i], OffDist, bPieceClosed, FALSE);

		if(pieces[i].size() == 0) continue;

		arrOut.Add(MakePolyLine(pSrc, pieces[i], bPieceClosed));
	}
	m_nRmDist = m_nRemoved - nBase;

	if(arrOut.GetSize() == 0)
		m_strErr = _T("Shape vanished after interference removal.");

	return (int)arrOut.GetSize();
}

// ---------------------------------------------------------------------------
// 조각이 하나뿐일 때를 위한 간편 버전.
// 여러 조각이 나오면 가장 긴 것 하나만 돌려주고 나머지는 버린다.
// 조각이 갈라질 수 있는 형상에서는 ExecuteMulti() 를 쓸 것.
// ---------------------------------------------------------------------------
CPolyLine* CPolyLineOffset::Execute(CPolyLine* pSrc, double OffDist)
{
	CPtrArray arr;
	if(ExecuteMulti(pSrc, OffDist, arr) == 0) return NULL;

	int    iBest = 0;
	double dBest = 0;
	for(int i = 0; i < arr.GetSize(); i++)
	{
		CPolyLine* p = (CPolyLine*)arr.GetAt(i);
		double lng = p->GetLength();
		if(i == 0 || lng > dBest) { iBest = i; dBest = lng; }
	}

	CPolyLine* pRet = (CPolyLine*)arr.GetAt(iBest);
	for(int i = 0; i < arr.GetSize(); i++)
	{
		if(i != iBest) delete (CPolyLine*)arr.GetAt(i);
	}
	return pRet;
}

CPolyLine* CPolyLineOffset::Execute(CPolyLine* pSrc, double OffDist, CDPoint ptPick)
{
	m_strErr.Empty();

	double d = 0;
	if(!GetSignedDistance(pSrc, OffDist, ptPick, d))
	{ m_strErr = _T("Cannot determine offset side from pick point."); return NULL; }

	return Execute(pSrc, d);
}

int CPolyLineOffset::ExecuteMulti(CPolyLine* pSrc, double OffDist, CDPoint ptPick, CPtrArray& arrOut)
{
	m_strErr.Empty();

	double d = 0;
	if(!GetSignedDistance(pSrc, OffDist, ptPick, d))
	{ m_strErr = _T("Cannot determine offset side from pick point."); return 0; }

	return ExecuteMulti(pSrc, d, arrOut);
}

BOOL CPolyLineOffset::ExecuteSelf(CPolyLine* pSrc, double OffDist)
{
	CPolyLine* pNew = Execute(pSrc, OffDist);
	if(pNew == NULL) return FALSE;

	pSrc->RemoveAll();

	CDraw* pEle = pNew->GetHead();
	while(pEle)
	{
		CDraw* pNext = pEle->m_pNext;
		pEle->m_pNext = NULL;
		pEle->m_pPre  = NULL;
		pSrc->AddVertex(pEle, FALSE);
		pEle = pNext;
	}
	pNew->SetHead(NULL);
	pNew->SetTail(NULL);
	delete pNew;

	pSrc->SetCount();
	pSrc->SetRect();
	return TRUE;
}

BOOL CPolyLineOffset::ExecuteSelf(CPolyLine* pSrc, double OffDist, CDPoint ptPick)
{
	double d = 0;
	if(!GetSignedDistance(pSrc, OffDist, ptPick, d))
	{ m_strErr = _T("Cannot determine offset side from pick point."); return FALSE; }

	return ExecuteSelf(pSrc, d);
}
