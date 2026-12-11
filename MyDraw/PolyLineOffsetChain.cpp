// PolyLineOffsetChain.cpp
// VS2010 / C++03 / CP949 / MFC
#include "stdafx.h"
#include "PolyLineOffsetChain.h"
#include "PolyLine.h"
#include "arc.h"
#include "line.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 경로 탐색 세부 로그. 필요할 때만 1 로 바꾼다.
#define OFFSET_TRACE_DETAIL  0

#if defined(_DEBUG) && OFFSET_TRACE_DETAIL
  #define OFFTRACE  TRACE
#else
  #define OFFTRACE  __noop
#endif

// ===========================================================================
CPolyLineOffsetChain::CPolyLineOffsetChain(void)
{
	m_bHasStart = FALSE;
	m_dTol      = 1e-6;
	m_pOuter    = NULL;
	m_dMaxLink  = 0.0;
	m_bDropLongLink = TRUE;
	m_pSer          = NULL;
	m_nSkippedLink  = 0;
	m_ptStart.x = m_ptStart.y = m_ptStart.z = 0;
}

CPolyLineOffsetChain::~CPolyLineOffsetChain(void)
{
	Clear();
}

void CPolyLineOffsetChain::Clear(void)
{
	for(int i = 0; i < (int)m_Segs.size(); i++)
	{
		if(m_Segs[i].p)
		{
			m_Segs[i].p->m_pNext = NULL;
			m_Segs[i].p->m_pPre  = NULL;
			delete m_Segs[i].p;
		}
	}
	m_Segs.clear();
	m_pOuter = NULL;
}

CDraw* CPolyLineOffsetChain::GetSegAt(int i) const
{
	if(i < 0 || i >= (int)m_Segs.size()) return NULL;
	return m_Segs[i].p;
}

CPolyLineOffsetChain::ELinkType CPolyLineOffsetChain::GetSegType(int i) const
{
	if(i < 0 || i >= (int)m_Segs.size()) return LINK_NONE;
	return m_Segs[i].type;
}

// ===========================================================================
// 보조
// ===========================================================================
CDraw* CPolyLineOffsetChain::CloneEle(CDraw* p)
{
	if(p == NULL) return NULL;
	CDraw* pNew = p->CreateEle();		// CreateEle 내부에서 Duplicate 까지 한다
	if(pNew == NULL) return NULL;
	pNew->m_pNext = NULL;
	pNew->m_pPre  = NULL;
	return pNew;
}

void CPolyLineOffsetChain::AddLine(CDPoint p1, CDPoint p2, ELinkType type)
{
	if(p1.Length(p2) < m_dTol) return;

	CLine* pLn = new CLine(p1, p2);
	pLn->m_pNext = NULL;
	pLn->m_pPre  = NULL;
	m_Segs.push_back(CSeg((CDraw*)pLn, type));
}

void CPolyLineOffsetChain::AddClone(CDraw* p, ELinkType type)
{
	CDraw* pNew = CloneEle(p);
	if(pNew == NULL) return;
	if(pNew->GetLength() < m_dTol) { delete pNew; return; }
	m_Segs.push_back(CSeg(pNew, type));
}

// pPoly 위에서 pt 에 가장 가까운 점
CDraw* CPolyLineOffsetChain::FindNearestOn(CPolyLine* pPoly, CDPoint pt, CDPoint& ptNear)
{
	CDraw*  pBest = NULL;
	double  dBest = 0;
	CDPoint ptBest;

	const int nSample = 12;

	CDraw* p = pPoly->GetHead();
	while(p)
	{
		// 수선의 발이 요소 위에 떨어지면 그게 최단점이다
		CDPoint ip;
		double  lng = 0;
		if(p->GetPerpendicular(pt, ip, lng) && p->IsPtOn(ip))
		{
			double d = pt.Length(ip);
			if(pBest == NULL || d < dBest) { pBest = p; dBest = d; ptBest = ip; }
			p = p->m_pNext;
			continue;
		}

		// 수선의 발이 없으면 요소 위를 샘플링해서 최단점을 찾는다.
		// 끝점만 보면 긴 요소의 중간이 가까운 경우를 놓쳐,
		// 실제보다 훨씬 큰 거리가 나온다.
		for(int k = 0; k <= nSample; k++)
		{
			CDPoint ptS = GetPointOn(p, (double)k / (double)nSample);
			double  d   = pt.Length(ptS);
			if(pBest == NULL || d < dBest) { pBest = p; dBest = d; ptBest = ptS; }
		}
		p = p->m_pNext;
	}

	if(pBest == NULL) return NULL;
	ptNear = ptBest;
	return pBest;
}

// 요소 위의 매개변수 t (0~1) 지점
CDPoint CPolyLineOffsetChain::GetPointOn(CDraw* p, double t)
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


// ===========================================================================
// 패스 한 바퀴
//   ptEnter 에서 가장 가까운 지점부터 시작해 닫힌 경로를 한 바퀴 돈다.
//   들어온 자리로 돌아와 끝나므로 ptOut 은 사실상 진입점과 같다.
// ===========================================================================
BOOL CPolyLineOffsetChain::EmitLoop(CPolyLine* pPoly, CDPoint ptEnter, CDPoint& ptOut)
{
	if(pPoly == NULL || pPoly->GetHead() == NULL) return FALSE;

	CDPoint ptOn;
	CDraw*  pStart = FindNearestOn(pPoly, ptEnter, ptOn);
	if(pStart == NULL) return FALSE;

	// 진입 요소를 ptOn 에서 둘로 나눠, 뒷부분부터 돌고 마지막에 앞부분을 붙인다.
	CDraw* pTail = CloneEle(pStart);
	CDraw* pHead = CloneEle(pStart);

	BOOL bSplit = TRUE;
	if(pTail == NULL || pHead == NULL) bSplit = FALSE;

	if(bSplit)
	{
		// 진입점이 요소 끝에 거의 붙어 있으면 나누지 않는다
		if(ptOn.Length(pStart->GetPoint(TRUE))  < m_dTol * 100.0 ||
		   ptOn.Length(pStart->GetPoint(FALSE)) < m_dTol * 100.0)
		{
			bSplit = FALSE;
		}
	}

	if(bSplit)
	{
		pTail->SetPoint(ptOn, TRUE);	// ptOn ~ 요소 끝
		pHead->SetPoint(ptOn, FALSE);	// 요소 시작 ~ ptOn

		if(pTail->GetLength() < m_dTol || pHead->GetLength() < m_dTol) bSplit = FALSE;
	}

	if(!bSplit)
	{
		if(pTail) delete pTail;
		if(pHead) delete pHead;
		pTail = pHead = NULL;
	}

	// 한 바퀴
	if(pTail) { m_Segs.push_back(CSeg(pTail, LINK_NONE)); }
	else      { AddClone(pStart, LINK_NONE); }

	CDraw* p = pStart->m_pNext;
	while(p && p != pStart) { AddClone(p, LINK_NONE); p = p->m_pNext; }

	// 닫힌 형상이면 머리로 돌아온다
	p = pPoly->GetHead();
	while(p && p != pStart) { AddClone(p, LINK_NONE); p = p->m_pNext; }

	if(pHead) m_Segs.push_back(CSeg(pHead, LINK_NONE));

	ptOut = ptOn;
	return TRUE;
}

// ===========================================================================
// 이미 가공된 패스를 따라 되짚어 간다
//   ptFrom 과 ptTo 가 모두 pPoly 위에 있다고 보고, 짧은 쪽으로 돈다.
// ===========================================================================
BOOL CPolyLineOffsetChain::EmitTrace(CPolyLine* pPoly, CDPoint ptFrom, CDPoint ptTo)
{
	if(pPoly == NULL || pPoly->GetHead() == NULL) return FALSE;

	CDPoint ptA, ptB;
	CDraw*  pA = FindNearestOn(pPoly, ptFrom, ptA);
	CDraw*  pB = FindNearestOn(pPoly, ptTo,   ptB);
	if(pA == NULL || pB == NULL) return FALSE;

	if(pA == pB)
	{
		AddLine(ptA, ptB, LINK_TRACE);
		return TRUE;
	}

	// pA 다음부터 pB 까지 정방향으로 훑는다
	AddLine(ptA, pA->GetPoint(FALSE), LINK_TRACE);

	CDraw* p = pA->m_pNext;
	int nGuard = 0;
	while(p && p != pB && nGuard++ < 10000)
	{
		AddClone(p, LINK_TRACE);
		p = p->m_pNext;
		if(p == NULL) p = pPoly->GetHead();		// 닫힌 형상이면 되돌아온다
	}

	AddLine(pB->GetPoint(TRUE), ptB, LINK_TRACE);
	return TRUE;
}

// ===========================================================================
// 가장 깊은 노드
// ===========================================================================
int CPolyLineOffsetChain::FindDeepest(CPolyLineOffsetSeries& ser, int iNode)
{
	const CPolyLineOffsetSeries::CPassNode* pNd = ser.GetNode(iNode);
	if(pNd == NULL) return -1;
	if(pNd->child.size() == 0) return iNode;

	// 자식이 여럿이면 첫 번째를 따라간다
	return FindDeepest(ser, pNd->child[0]);
}

// ===========================================================================
// 트리 순회
//   자식(더 안쪽)을 먼저 모두 깎고, 마지막에 자기 자신을 깎는다.
//   그래야 안에서 바깥으로 나오는 순서가 된다.
// ===========================================================================
// pPoly 위에서 pt 에 가장 가까운 거리
double CPolyLineOffsetChain::GetNearDist(CPolyLine* pPoly, CDPoint pt)
{
	if(pPoly == NULL) return 1e30;

	CDPoint ptOn;
	if(FindNearestOn(pPoly, pt, ptOn) == NULL) return 1e30;
	return pt.Length(ptOn);
}

// 그 노드 아래(자신 포함)에서 pt 에 가장 가까운 거리
double CPolyLineOffsetChain::GetSubtreeNearDist(CPolyLineOffsetSeries& ser, int iNode, CDPoint pt)
{
	const CPolyLineOffsetSeries::CPassNode* pNd = ser.GetNode(iNode);
	if(pNd == NULL) return 1e30;

	double dBest = GetNearDist(pNd->pPoly, pt);
	for(int i = 0; i < (int)pNd->child.size(); i++)
	{
		double dd = GetSubtreeNearDist(ser, pNd->child[i], pt);
		if(dd < dBest) dBest = dd;
	}
	return dBest;
}

// 그 노드 아래(자신 포함)에서 pt 에 가장 가까운 "지점" 을 찾는다
BOOL CPolyLineOffsetChain::FindSubtreeNearPoint(CPolyLineOffsetSeries& ser, int iNode,
												CDPoint pt, CDPoint& ptOut)
{
	const CPolyLineOffsetSeries::CPassNode* pNd = ser.GetNode(iNode);
	if(pNd == NULL) return FALSE;

	BOOL    bFound = FALSE;
	double  dBest  = 0;
	CDPoint ptBest;

	if(pNd->pPoly)
	{
		CDPoint ptOn;
		if(FindNearestOn(pNd->pPoly, pt, ptOn) != NULL)
		{
			bFound = TRUE; dBest = pt.Length(ptOn); ptBest = ptOn;
		}
	}

	for(int i = 0; i < (int)pNd->child.size(); i++)
	{
		CDPoint ptCh;
		if(!FindSubtreeNearPoint(ser, pNd->child[i], pt, ptCh)) continue;

		double d = pt.Length(ptCh);
		if(!bFound || d < dBest) { bFound = TRUE; dBest = d; ptBest = ptCh; }
	}

	if(bFound) ptOut = ptBest;
	return bFound;
}

// 현재 위치에서 가까운 순으로 자식 순서를 정한다 (삽입 정렬)
void CPolyLineOffsetChain::SortChildren(CPolyLineOffsetSeries& ser,
										const std::vector<int>& src, CDPoint pt,
										std::vector<int>& out)
{
	out.clear();
	std::vector<double> dist;

	for(int i = 0; i < (int)src.size(); i++)
	{
		double d = GetSubtreeNearDist(ser, src[i], pt);

		int k = (int)out.size();
		while(k > 0 && dist[k - 1] > d) k--;

		out.insert(out.begin() + k, src[i]);
		dist.insert(dist.begin() + k, d);
	}
}

// 다음 진입점까지 간다.
//   가까우면 바로 연결 절삭, 멀면 이미 깎인 패스를 되짚어 간다.
// 두 지점 모두에 가까운 패스를 트리 전체에서 찾는다.
//   A -> B 이동은 이 패스를 따라간다.
//   "가장 최근 패스" 나 "부모 패스" 만 보면, 그 패스가 A 나 B 중
//   한쪽에서 멀 때 길을 못 찾고 직선으로 질러가게 된다.
CPolyLine* CPolyLineOffsetChain::FindViaPass(CDPoint ptA, CDPoint ptB)
{
	if(m_pSer == NULL) return NULL;

	double dDirect = ptA.Length(ptB);

	CPolyLine* pBest = NULL;
	double     dBest = 0;

	int n = m_pSer->GetNodeCount();
	for(int i = 0; i < n; i++)
	{
		const CPolyLineOffsetSeries::CPassNode* pNd = m_pSer->GetNode(i);
		if(pNd == NULL || pNd->pPoly == NULL) continue;

		double dA = GetNearDist(pNd->pPoly, ptA);
		double dB = GetNearDist(pNd->pPoly, ptB);
		if(dA > 1e29 || dB > 1e29) continue;

		double dSum = dA + dB;
		if(pBest == NULL || dSum < dBest) { pBest = pNd->pPoly; dBest = dSum; }
	}

	if(pBest == NULL) return NULL;

	// 진입/이탈 거리 합이 직선 거리의 절반보다 작으면 쓸 만한 길이다.
	// 고정 임계값(m_dMaxLink)으로 거르면, 거리 측정이 수선의 발 대신
	// 끝점 폴백으로 떨어졌을 때 멀쩡한 패스까지 탈락한다.
	if(dBest > dDirect * 0.5)
	{
		OFFTRACE(_T("Chain : no via pass (best=%.2f, direct=%.2f)\n"), dBest, dDirect);
		return NULL;
	}

	OFFTRACE(_T("Chain : via pass found (enter+exit=%.2f, direct=%.2f)\n"), dBest, dDirect);
	return pBest;
}



void CPolyLineOffsetChain::GotoPoint(CDPoint& ptCur, CDPoint ptTo, CPolyLine* pVia)
{
	// 가까우면 그냥 연결 절삭
	if(ptCur.Length(ptTo) <= m_dMaxLink)
	{
		AddLine(ptCur, ptTo, LINK_CUT);
		ptCur = ptTo;
		return;
	}

	// 따라갈 패스를 고른다.
	//   1) 호출측이 지정한 것  2) 양쪽에 모두 가까운 패스  3) 가장 최근 패스
	CPolyLine* pUse = NULL;

	double dDirect = ptCur.Length(ptTo);

	if(pVia != NULL &&
	   (GetNearDist(pVia, ptCur) + GetNearDist(pVia, ptTo)) < dDirect * 0.5) pUse = pVia;

	if(pUse == NULL) pUse = FindViaPass(ptCur, ptTo);

	if(pUse == NULL && m_pOuter != NULL &&
	   (GetNearDist(m_pOuter, ptCur) + GetNearDist(m_pOuter, ptTo)) < dDirect * 0.5)
		pUse = m_pOuter;

	if(pUse != NULL)
	{
		CDPoint ptOnA, ptOnB;
		if(FindNearestOn(pUse, ptCur, ptOnA) != NULL &&
		   FindNearestOn(pUse, ptTo,  ptOnB) != NULL)
		{
			if(ptCur.Length(ptOnA) > m_dTol * 100.0)
				AddLine(ptCur, ptOnA, LINK_CUT);

			EmitTrace(pUse, ptOnA, ptOnB);

			if(ptOnB.Length(ptTo) > m_dTol * 100.0)
				AddLine(ptOnB, ptTo, LINK_CUT);

			ptCur = ptTo;
			return;
		}
	}

	// 따라갈 길이 없다
	if(m_bDropLongLink)
	{
		TRACE(_T("Chain : link skipped (dist=%.2f > %.2f)\n"),
			  ptCur.Length(ptTo), m_dMaxLink);
		m_nSkippedLink++;
	}
	else AddLine(ptCur, ptTo, LINK_CUT);

	ptCur = ptTo;
}





// ===========================================================================
// 트리 순회
//   자식(더 안쪽)을 먼저 모두 깎고, 마지막에 자기 자신을 깎는다.
//   자식이 여럿이면 현재 위치에서 가까운 영역부터 간다.
// ===========================================================================
void CPolyLineOffsetChain::WalkNode(CPolyLineOffsetSeries& ser, int iNode,
									CDPoint& ptCur, BOOL& bFirst)
{
	const CPolyLineOffsetSeries::CPassNode* pNd = ser.GetNode(iNode);
	if(pNd == NULL) return;

	if(pNd->child.size() > 0)
	{
		std::vector<int> order;
		if(pNd->child.size() == 1) order = pNd->child;
		else                       SortChildren(ser, pNd->child, ptCur, order);

		for(int i = 0; i < (int)order.size(); i++)
		{
			// 가지가 갈라지는 자리에서는, 그 영역으로 들어가기 전에
			// 영역 입구(그 가지에서 현재 위치와 가장 가까운 지점)까지
			// 한 번만 이동한다.
			// 패스마다 따로 건너뛰면 영역을 가로지르는 긴 선이 생긴다.
			if(!bFirst && order.size() > 1)
			{
				// 영역 사이를 잇는 길은 두 영역을 감싸는 "부모 패스" 다.
				// 방금 돌던 안쪽 패스(m_pOuter)를 따라가 봐야 다른 영역에
				// 닿지 않으므로, 결국 한가운데를 가로지르는 직선이 된다.
				CDPoint ptGate;
				if(FindSubtreeNearPoint(ser, order[i], ptCur, ptGate))
					GotoPoint(ptCur, ptGate, pNd->pPoly);
			}
			WalkNode(ser, order[i], ptCur, bFirst);
		}
	}

	if(pNd->pPoly == NULL) return;

	CDPoint ptOn;
	if(FindNearestOn(pNd->pPoly, bFirst && m_bHasStart ? m_ptStart : ptCur, ptOn) == NULL)
		return;

	if(bFirst)
	{
		CDPoint ptFrom = m_bHasStart ? m_ptStart : ptOn;
		AddLine(ptFrom, ptOn, LINK_CUT);		// 시작홀에서 진입
		ptCur  = ptOn;
		bFirst = FALSE;
	}
	else
	{
		GotoPoint(ptCur, ptOn, NULL);
	}

	CDPoint ptOut;
	if(EmitLoop(pNd->pPoly, ptCur, ptOut)) ptCur = ptOut;

	m_pOuter = pNd->pPoly;		// 가장 최근(= 가장 바깥) 패스
}

// ===========================================================================
// 실행
// ===========================================================================
int CPolyLineOffsetChain::Build(CPolyLineOffsetSeries& ser)
{
	Clear();
	m_strErr.Empty();
	m_nSkippedLink = 0;
	m_pSer = &ser;

	// 연결 절삭으로 바로 건너뛸 수 있는 최대 거리.
	// 이웃한 패스 사이는 간격 하나만큼이므로 그 두세 배면 충분하다.
	// 그보다 멀면 이미 깎인 경로를 되짚어 간다.
	if(m_dMaxLink <= 0.0) m_dMaxLink = ser.GetStep() * 2.5;

	int iRoot = ser.GetRootNode();
	if(iRoot < 0)
	{ m_strErr = _T("No pass tree. Call OffsetsSegmentTree() first."); return 0; }

	CDPoint ptCur = m_bHasStart ? m_ptStart : CDPoint();
	BOOL    bFirst = TRUE;

	WalkNode(ser, iRoot, ptCur, bFirst);

	if(m_Segs.size() == 0) m_strErr = _T("No path generated.");
	return (int)m_Segs.size();
}

CPolyLine* CPolyLineOffsetChain::MakePath(void)
{
	if(m_Segs.size() == 0) return NULL;

	CPolyLine* pPath = new CPolyLine();
	pPath->SetClosed(FALSE);

	for(int i = 0; i < (int)m_Segs.size(); i++)
	{
		if(m_Segs[i].p == NULL) continue;
		pPath->AddVertex(m_Segs[i].p, FALSE);
		m_Segs[i].p = NULL;		// 소유권 이전
	}
	m_Segs.clear();

	pPath->SetCount();
	pPath->SetRect();
	return pPath;
}
