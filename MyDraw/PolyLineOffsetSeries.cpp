// PolyLineOffsetSeries.cpp
// VS2010 / C++03 / CP949 / MFC
#include "stdafx.h"
#include "PolyLineOffsetSeries.h"
#include "PolyLine.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 단계별 진행 로그. 필요할 때만 1 로 바꾼다.
#define OFFSET_TRACE_DETAIL  0

#if defined(_DEBUG) && OFFSET_TRACE_DETAIL
  #define OFFTRACE  TRACE
#else
  #define OFFTRACE  __noop
#endif

// ===========================================================================
CPolyLineOffsetSeries::CPolyLineOffsetSeries(void)
{
	m_dStart       = 0.0;		// 0 이면 Run() 에서 m_dStep 으로 대체
	m_dStep        = 0.5;
	m_dMax         = 0.0;		// 제한 없음
	m_nMaxLevel    = 200;
	m_CornerType   = CPolyLineOffset::CORNER_ARC;
	m_bRemoveInter = TRUE;
	m_dMinWidthRate = 0.5;
	m_dCollapseRatio = 0.35;
	m_dMinSegRate    = 0.25;
	m_dMarginRate    = 0.02;
	m_dMiterLimit    = 1.0;
	m_bUseDistCheck  = TRUE;
}

CPolyLineOffsetSeries::~CPolyLineOffsetSeries(void)
{
//	DeleteAll();
}

void CPolyLineOffsetSeries::DeleteAll(void)
{
	for(int i = 0; i < (int)m_Levels.size(); i++)
	{
		CPtrArray* pArr = m_Levels[i].pArr;
		if(pArr == NULL) continue;

		for(int k = 0; k < pArr->GetSize(); k++)
		{
			CPolyLine* p = (CPolyLine*)pArr->GetAt(k);
			if(p) delete p;
		}
		pArr->RemoveAll();
		delete pArr;
	}
	m_Levels.clear();

	for(int k = 0; k < (int)m_Nodes.size(); k++)
	{
		if(m_Nodes[k].pPoly) delete m_Nodes[k].pPoly;
	}
	m_Nodes.clear();
}

void CPolyLineOffsetSeries::DetachAll(CPtrArray& arrOut)
{
	for(int i = 0; i < (int)m_Levels.size(); i++)
	{
		CPtrArray* pArr = m_Levels[i].pArr;
		if(pArr == NULL) continue;

		for(int k = 0; k < pArr->GetSize(); k++)
			arrOut.Add(pArr->GetAt(k));

		pArr->RemoveAll();
		delete pArr;
	}
	m_Levels.clear();
}

void CPolyLineOffsetSeries::DetachAll(CPtrList& lstOut)
{
	for(int i = 0; i < (int)m_Levels.size(); i++)
	{
		CPtrArray* pArr = m_Levels[i].pArr;
		if(pArr == NULL) continue;

		for(int k = 0; k < pArr->GetSize(); k++)
			lstOut.AddTail(pArr->GetAt(k));

		pArr->RemoveAll();
		delete pArr;
	}
	m_Levels.clear();
}

// ===========================================================================
// 한 방에 쓰는 함수
// ===========================================================================
int CPolyLineOffsetSeries::Offsets(CPolyLine* pSrc, double dStep, CDPoint ptPick,
								   CPtrArray& arrOut, int nMaxCount)
{
	SetStep(dStep);
	SetStart(dStep);
	if(nMaxCount > 0) SetMaxLevel(nMaxCount);

	if(Run(pSrc, ptPick) == 0) return 0;

	int nBefore = (int)arrOut.GetSize();
	DetachAll(arrOut);
	return (int)arrOut.GetSize() - nBefore;
}

int CPolyLineOffsetSeries::Offsets(CPolyLine* pSrc, double dStep, BOOL bInside,
								   CPtrArray& arrOut, int nMaxCount)
{
	SetStep(dStep);
	SetStart(dStep);
	if(nMaxCount > 0) SetMaxLevel(nMaxCount);

	if(Run(pSrc, bInside) == 0) return 0;

	int nBefore = (int)arrOut.GetSize();
	DetachAll(arrOut);
	return (int)arrOut.GetSize() - nBefore;
}

// ===========================================================================
// 보조
// ===========================================================================
// 부호 있는 면적. 부호가 회전 방향(CCW/CW)을 나타낸다.
// 원호는 현으로 근사한다. 방향 판정에는 충분하다.
void CPolyLineOffsetSeries::ApplyOffsetOptions(double dStep)
{
	m_Off.SetCornerType(m_CornerType);
	m_Off.SetRemoveInterference(m_bRemoveInter);
	m_Off.SetMinPieceWidth(dStep * m_dMinWidthRate);
	m_Off.SetMinSegRate(m_dMinSegRate);
	m_Off.SetDistanceMargin(m_dMarginRate);
	m_Off.SetMiterLimit(m_dMiterLimit);
	m_Off.SetUseDistanceCheck(m_bUseDistCheck);
}

double CPolyLineOffsetSeries::GetSignedArea(CPolyLine* pPoly)
{
	if(pPoly == NULL) return 0.0;

	double area = 0.0;
	CDraw* p = pPoly->GetHead();
	while(p)
	{
		CDPoint p1 = p->GetPoint(TRUE);
		CDPoint p2 = p->GetPoint(FALSE);
		area += (p1.x * p2.y - p2.x * p1.y);
		p = p->m_pNext;
	}
	return area * 0.5;
}

double CPolyLineOffsetSeries::GetTotalLength(CPtrArray& arr)
{
	double lng = 0;
	for(int i = 0; i < arr.GetSize(); i++)
	{
		CPolyLine* p = (CPolyLine*)arr.GetAt(i);
		if(p) lng += p->GetLength();
	}
	return lng;
}

// 소멸 경계인가?
//   패스가 정상적으로 안쪽으로 들어가면 둘레는 완만하게 줄어든다.
//   띠 폭의 절반에 패스가 정확히 걸리면 형상이 선분으로 축약되면서
//   둘레가 급격히 꺾인다. 그 패스는 찌꺼기이므로 버린다.
BOOL CPolyLineOffsetSeries::IsCollapsed(double lngNow, double lngPrev)
{
	if(lngPrev < 1e-9) return FALSE;
	if(m_dCollapseRatio <= 0.0) return FALSE;

	return (lngNow < lngPrev * m_dCollapseRatio) ? TRUE : FALSE;
}

// ===========================================================================
// 혼합 방식 : 갈라지기 전까지는 원본 기준, 갈라지면 조각을 새 원본으로
// ===========================================================================
const CPolyLineOffsetSeries::CPassNode* CPolyLineOffsetSeries::GetNode(int i) const
{
	if(i < 0 || i >= (int)m_Nodes.size()) return NULL;
	return &m_Nodes[i];
}

int CPolyLineOffsetSeries::AddNode(CPolyLine* p, double dDist, int nDepth, int nParent)
{
	CPassNode nd;
	nd.pPoly   = p;
	nd.dDist   = dDist;
	nd.nDepth  = nDepth;
	nd.nParent = nParent;

	m_Nodes.push_back(nd);
	int iNew = (int)m_Nodes.size() - 1;

	if(nParent >= 0) m_Nodes[nParent].child.push_back(iNew);
	return iNew;
}

// SegmentStep 과 같은 규칙으로 돌되, 결과를 트리로 쌓는다.
void CPolyLineOffsetSeries::SegmentStepTree(CPolyLine* pBase, double dSign,
											int nParent, int nDepth, int nMaxDepth)
{
	if(pBase == NULL) return;
	if(nDepth >= nMaxDepth) return;

	double dStart  = (nDepth == 0 && m_dStart > 1e-9) ? m_dStart : m_dStep;
	double lngPrev = pBase->GetLength();
	int    nCur    = nParent;

	for(int nLevel = 0; nLevel < m_nMaxLevel; nLevel++)
	{
		double dDist = dStart + m_dStep * (double)nLevel;
		if(m_dMax > 1e-9 && dDist > m_dMax + 1e-9) return;

		ApplyOffsetOptions(m_dStep);

		CPtrArray arrPiece;
		int n = m_Off.ExecuteMulti(pBase, dDist * dSign, arrPiece);
		if(n <= 0) return;

		double lngNow = GetTotalLength(arrPiece);
		if(lngNow > lngPrev * 1.05 || IsCollapsed(lngNow, lngPrev))
		{
			for(int k = 0; k < arrPiece.GetSize(); k++)
				delete (CPolyLine*)arrPiece.GetAt(k);
			return;
		}

		if(n == 1)
		{
			CPolyLine* p = (CPolyLine*)arrPiece.GetAt(0);
			nCur = AddNode(p, dDist, nDepth, nCur);
			lngPrev = lngNow;
			arrPiece.RemoveAll();
			continue;
		}

		// 갈라졌다. 각 조각을 새 원본으로 삼는다.
		for(int i = 0; i < arrPiece.GetSize(); i++)
		{
			CPolyLine* p = (CPolyLine*)arrPiece.GetAt(i);
			if(p == NULL) continue;

			int iNode = AddNode(p, dDist, nDepth, nCur);

			double dNext = dSign;
			if(GetSignedArea(pBase) * GetSignedArea(p) < 0.0) dNext = -dSign;

			SegmentStepTree(p, dNext, iNode, nDepth + 1, nMaxDepth);
		}
		arrPiece.RemoveAll();
		return;
	}
}

int CPolyLineOffsetSeries::OffsetsSegmentTree(CPolyLine* pSrc, double dStep,
											  CDPoint ptPick, int nMaxDepth)
{
	m_strErr.Empty();

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	double d = 0;
	if(!m_Off.GetSignedDistance(pSrc, 1.0, ptPick, d))
	{ m_strErr = _T("Cannot determine offset side from pick point."); return 0; }

	return OffsetsSegmentTree(pSrc, dStep, (d < 0) ? FALSE : TRUE, nMaxDepth);
}

int CPolyLineOffsetSeries::OffsetsSegmentTree(CPolyLine* pSrc, double dStep,
											  BOOL bInside, int nMaxDepth)
{
	m_strErr.Empty();
	DeleteAll();

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	double dS = fabs(dStep);
	if(dS < 1e-9) { m_strErr = _T("Offset step is zero."); return 0; }

	SetStep(dS);
	SegmentStepTree(pSrc, bInside ? 1.0 : -1.0, -1, 0, (nMaxDepth > 0) ? nMaxDepth : 32);

	if(m_Nodes.size() == 0)
		m_strErr = _T("Shape vanished at the first offset step.");

	return (int)m_Nodes.size();
}

void CPolyLineOffsetSeries::SegmentStep(CPolyLine* pBase, double dSign,
										CPtrArray& arrOut, int nDepth, int nMaxDepth)
{
	if(pBase == NULL) return;
	if(nDepth >= nMaxDepth) return;

	// 시작 거리는 최초 호출(깊이 0)에서만 적용한다.
	// 갈라진 조각은 이미 그 여유가 반영된 상태이므로,
	// 여기서 또 적용하면 간격이 어긋난다.
	double dStart  = (nDepth == 0 && m_dStart > 1e-9) ? m_dStart : m_dStep;
	double lngPrev = pBase->GetLength();

	for(int nLevel = 0; nLevel < m_nMaxLevel; nLevel++)
	{
		double dDist = dStart + m_dStep * (double)nLevel;
		if(m_dMax > 1e-9 && dDist > m_dMax + 1e-9) return;

		ApplyOffsetOptions(m_dStep);

		CPtrArray arrPiece;
		int n = m_Off.ExecuteMulti(pBase, dDist * dSign, arrPiece);
		if(n <= 0) return;						// 소멸

		// 방향 검증 : 안쪽이면 둘레가 줄어든다
		double lngNow = GetTotalLength(arrPiece);
		if(lngNow > lngPrev * 1.05)
		{
			OFFTRACE(_T("Segment : depth=%d level=%d grew (%.2f -> %.2f), stop\n"),
				  nDepth, nLevel, lngPrev, lngNow);
			for(int k = 0; k < arrPiece.GetSize(); k++)
				delete (CPolyLine*)arrPiece.GetAt(k);
			return;
		}

		if(IsCollapsed(lngNow, lngPrev))
		{
			OFFTRACE(_T("Segment : depth=%d level=%d collapsed, discarded\n"), nDepth, nLevel);
			for(int k = 0; k < arrPiece.GetSize(); k++)
				delete (CPolyLine*)arrPiece.GetAt(k);
			return;
		}

		OFFTRACE(_T("Segment : depth=%d level=%d dist=%.3f pieces=%d len=%.2f\n"),
			  nDepth, nLevel, dDist, n, lngNow);

		if(n == 1)
		{
			// 아직 안 갈라졌다. 결과만 담고 계속 원본 기준으로 진행한다.
			arrOut.Add(arrPiece.GetAt(0));
			lngPrev = lngNow;
			arrPiece.RemoveAll();
			continue;
		}

		// 갈라졌다. 각 조각을 새 원본으로 삼아 거리를 처음부터 다시 시작한다.
		for(int i = 0; i < arrPiece.GetSize(); i++)
		{
			CPolyLine* p = (CPolyLine*)arrPiece.GetAt(i);
			if(p == NULL) continue;

			arrOut.Add(p);

			// 조각의 회전 방향이 뒤집혔을 수 있다
			double dNext = dSign;
			if(GetSignedArea(pBase) * GetSignedArea(p) < 0.0) dNext = -dSign;

			SegmentStep(p, dNext, arrOut, nDepth + 1, nMaxDepth);
		}
		arrPiece.RemoveAll();
		return;		// 이 가지는 조각들에게 넘겼다
	}
}

int CPolyLineOffsetSeries::OffsetsSegment(CPolyLine* pSrc, double dStep, CDPoint ptPick,
										  CPtrArray& arrOut, int nMaxDepth)
{
	m_strErr.Empty();

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	double d = 0;
	if(!m_Off.GetSignedDistance(pSrc, 1.0, ptPick, d))
	{ m_strErr = _T("Cannot determine offset side from pick point."); return 0; }

	return OffsetsSegment(pSrc, dStep, (d < 0) ? FALSE : TRUE, arrOut, nMaxDepth);
}

int CPolyLineOffsetSeries::OffsetsSegment(CPolyLine* pSrc, double dStep, BOOL bInside,
										  CPtrArray& arrOut, int nMaxDepth)
{
	m_strErr.Empty();

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	double dS = fabs(dStep);
	if(dS < 1e-9) { m_strErr = _T("Offset step is zero."); return 0; }

	SetStep(dS);

	int nBefore = (int)arrOut.GetSize();
	SegmentStep(pSrc, bInside ? 1.0 : -1.0, arrOut, 0, (nMaxDepth > 0) ? nMaxDepth : 32);

	int nAdd = (int)arrOut.GetSize() - nBefore;
	if(nAdd == 0) m_strErr = _T("Shape vanished at the first offset step.");
	return nAdd;
}

// ===========================================================================
// 가지치기 방식 (깊이 우선)
// ===========================================================================
void CPolyLineOffsetSeries::BranchStep(CPolyLine* pCur, double dStep, double dSign,
									   CPtrArray& arrOut, int nDepth, int nMaxDepth)
{
	if(pCur == NULL) return;
	if(nDepth >= nMaxDepth) return;

	double lngPrev  = pCur->GetLength();
	double areaPrev = fabs(GetSignedArea(pCur));

	m_Off.SetCornerType(m_CornerType);
	m_Off.SetRemoveInterference(m_bRemoveInter);
	m_Off.SetMinPieceWidth(dStep * m_dMinWidthRate);
	m_Off.SetMinSegRate(m_dMinSegRate);
	m_Off.SetDistanceMargin(m_dMarginRate);
	m_Off.SetMiterLimit(m_dMiterLimit);
	m_Off.SetUseDistanceCheck(m_bUseDistCheck);

	// 안쪽 오프셋은 면적이 반드시 줄어든다.
	// 늘어났다면 방향이 틀린 것이므로 반대 부호로 다시 해본다.
	// 회전 방향을 미리 맞히려 들지 않고, 결과를 보고 판정한다.
	CPtrArray arrPiece;
	double    dUse = dSign;
	int       n    = 0;

	for(int nTry = 0; nTry < 2; nTry++)
	{
		arrPiece.RemoveAll();
		n = m_Off.ExecuteMulti(pCur, dStep * dUse, arrPiece);
		if(n <= 0) return;		// 이 가지는 소멸

		double areaNow = 0;
		for(int k = 0; k < arrPiece.GetSize(); k++)
			areaNow += fabs(GetSignedArea((CPolyLine*)arrPiece.GetAt(k)));

		if(areaPrev < 1e-9) break;					// 판정 불가. 그대로 간다
		if(areaNow <= areaPrev * 1.001) break;		// 정상 : 줄었다

		// 커졌다 -> 버리고 반대 방향으로 재시도
		OFFTRACE(_T("OffsetsBranch : depth=%d grew (%.2f -> %.2f), flip sign\n"),
			  nDepth, areaPrev, areaNow);

		for(int k = 0; k < arrPiece.GetSize(); k++)
			delete (CPolyLine*)arrPiece.GetAt(k);
		arrPiece.RemoveAll();
		n = 0;

		if(nTry == 1) break;	// 양쪽 다 실패
		dUse = -dUse;
	}

	if(n <= 0)
	{
		OFFTRACE(_T("OffsetsBranch : depth=%d both directions grew, branch stopped\n"), nDepth);
		return;
	}

	// 소멸 경계에 걸린 패스는 통째로 버리고 이 가지를 끝낸다
	if(IsCollapsed(GetTotalLength(arrPiece), lngPrev))
	{
		OFFTRACE(_T("OffsetsBranch : depth=%d collapsed, discarded\n"), nDepth);
		for(int k = 0; k < arrPiece.GetSize(); k++)
			delete (CPolyLine*)arrPiece.GetAt(k);
		arrPiece.RemoveAll();
		return;
	}

	OFFTRACE(_T("OffsetsBranch : depth=%d pieces=%d\n"), nDepth, n);

	// 검증을 통과한 조각만 결과에 넣고, 조각별로 더 파고든다
	for(int i = 0; i < arrPiece.GetSize(); i++)
	{
		CPolyLine* p = (CPolyLine*)arrPiece.GetAt(i);
		if(p == NULL) continue;

		arrOut.Add(p);
		BranchStep(p, dStep, dUse, arrOut, nDepth + 1, nMaxDepth);
	}
	arrPiece.RemoveAll();
}

int CPolyLineOffsetSeries::OffsetsBranch(CPolyLine* pSrc, double dStep, CDPoint ptPick,
										 CPtrArray& arrOut, int nMaxDepth)
{
	m_strErr.Empty();

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	double d = 0;
	if(!m_Off.GetSignedDistance(pSrc, 1.0, ptPick, d))
	{ m_strErr = _T("Cannot determine offset side from pick point."); return 0; }

	return OffsetsBranch(pSrc, dStep, (d < 0) ? FALSE : TRUE, arrOut, nMaxDepth);
}

int CPolyLineOffsetSeries::OffsetsBranch(CPolyLine* pSrc, double dStep, BOOL bInside,
										 CPtrArray& arrOut, int nMaxDepth)
{
	m_strErr.Empty();

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	double dS = fabs(dStep);
	if(dS < 1e-9) { m_strErr = _T("Offset step is zero."); return 0; }

	int nBefore = (int)arrOut.GetSize();
	BranchStep(pSrc, dS, bInside ? 1.0 : -1.0, arrOut, 0, (nMaxDepth > 0) ? nMaxDepth : 200);

	int nAdd = (int)arrOut.GetSize() - nBefore;
	if(nAdd == 0) m_strErr = _T("Shape vanished at the first offset step.");
	return nAdd;
}

// ===========================================================================
// 결과 접근
// ===========================================================================
int CPolyLineOffsetSeries::GetLevelCount(void) const
{
	return (int)m_Levels.size();
}

double CPolyLineOffsetSeries::GetDistanceAt(int nLevel) const
{
	if(nLevel < 0 || nLevel >= (int)m_Levels.size()) return 0.0;
	return m_Levels[nLevel].dDist;
}

int CPolyLineOffsetSeries::GetPieceCount(int nLevel) const
{
	if(nLevel < 0 || nLevel >= (int)m_Levels.size()) return 0;
	if(m_Levels[nLevel].pArr == NULL) return 0;
	return (int)m_Levels[nLevel].pArr->GetSize();
}

CPolyLine* CPolyLineOffsetSeries::GetPieceAt(int nLevel, int nIndex) const
{
	if(nLevel < 0 || nLevel >= (int)m_Levels.size()) return NULL;

	CPtrArray* pArr = m_Levels[nLevel].pArr;
	if(pArr == NULL) return NULL;
	if(nIndex < 0 || nIndex >= pArr->GetSize()) return NULL;

	return (CPolyLine*)pArr->GetAt(nIndex);
}

// ===========================================================================
// 실행
// ===========================================================================
int CPolyLineOffsetSeries::Run(CPolyLine* pSrc, BOOL bInside)
{
	// CDraw::Offset() 의 부호 규약을 그대로 쓴다.
	// 안쪽/바깥쪽이 반대로 나오면 호출측에서 bInside 를 뒤집으면 된다.
	return RunInternal(pSrc, bInside ? 1.0 : -1.0);
}

int CPolyLineOffsetSeries::Run(CPolyLine* pSrc, CDPoint ptPick)
{
	m_strErr.Empty();
	DeleteAll();

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	// 픽 위치로 방향(부호)만 먼저 구한다
	double d = 0;
	if(!m_Off.GetSignedDistance(pSrc, 1.0, ptPick, d))
	{ m_strErr = _T("Cannot determine offset side from pick point."); return 0; }

	return RunInternal(pSrc, (d < 0) ? -1.0 : 1.0);
}

int CPolyLineOffsetSeries::RunInternal(CPolyLine* pSrc, double dSign)
{
	m_strErr.Empty();
	DeleteAll();

	if(pSrc == NULL || pSrc->GetHead() == NULL)
	{ m_strErr = _T("Source polyline is empty."); return 0; }

	double dStart = (m_dStart > 1e-9) ? m_dStart : m_dStep;
	double lngPrev = pSrc->GetLength();

	for(int nLevel = 0; nLevel < m_nMaxLevel; nLevel++)
	{
		double dDist = dStart + m_dStep * (double)nLevel;

		if(m_dMax > 1e-9 && dDist > m_dMax + 1e-9) break;

		m_Off.SetCornerType(m_CornerType);
		m_Off.SetRemoveInterference(m_bRemoveInter);
		m_Off.SetMinPieceWidth(m_dStep * m_dMinWidthRate);
		m_Off.SetMinSegRate(m_dMinSegRate);
		m_Off.SetDistanceMargin(m_dMarginRate);
		m_Off.SetMiterLimit(m_dMiterLimit);
		m_Off.SetUseDistanceCheck(m_bUseDistCheck);

		CPtrArray* pArr = new CPtrArray;
		int n = m_Off.ExecuteMulti(pSrc, dDist * dSign, *pArr);

		if(n <= 0)
		{
			// 형상이 소멸했다. 여기서 끝낸다.
			delete pArr;
			break;
		}

		// 소멸 경계에 걸린 패스는 버리고 여기서 끝낸다.
		// 띠 폭의 절반에 패스가 정확히 맞으면 형상이 선분으로 축약되어
		// 가느다란 찌꺼기만 남는다.
		double lngNow = GetTotalLength(*pArr);
		if(IsCollapsed(lngNow, lngPrev))
		{
			OFFTRACE(_T("OffsetSeries : level=%d dist=%.4f collapsed (%.2f -> %.2f), discarded\n"),
				  nLevel, dDist, lngPrev, lngNow);
			for(int k = 0; k < pArr->GetSize(); k++)
				delete (CPolyLine*)pArr->GetAt(k);
			delete pArr;
			break;
		}
		lngPrev = lngNow;

		CLevel lv;
		lv.dDist = dDist;
		lv.pArr  = pArr;
		m_Levels.push_back(lv);

		OFFTRACE(_T("OffsetSeries : level=%d dist=%.4f pieces=%d len=%.2f\n"),
			  nLevel, dDist, n, lngNow);
	}

	if(m_Levels.size() == 0)
		m_strErr = _T("Shape vanished at the first offset step.");

	return (int)m_Levels.size();
}
