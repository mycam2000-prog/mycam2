// PolyLineOffsetSeries.h : CPolyLine 을 일정 간격으로 반복 오프셋
// VS2010 / C++03 / CP949 / MFC
//
//  오프셋 거리를 조금씩 키우면서, 형상이 완전히 소멸할 때까지 반복한다.
//  각 단계(level)마다 조각이 여러 개 나올 수 있다.
//
//  내부적으로 CPolyLineOffset 을 쓰며, 매 단계 "원본으로부터" 오프셋한다.
//  직전 결과를 다시 오프셋하는 누적 방식이 아니다.
//  누적 방식은 단계마다 오차와 미세 세그먼트가 쌓여 금방 형상이 무너진다.
//
#pragma once

#include "draw.h"
#include "PolyLineOffset.h"
#include <vector>

class CPolyLine;

class DRAW_EXPORT CPolyLineOffsetSeries
{
public:
	CPolyLineOffsetSeries(void);
	virtual ~CPolyLineOffsetSeries(void);

	// ---- 설정 ------------------------------------------------------------
	// 첫 오프셋 거리 (기본 = 증분과 동일)
	void	SetStart(double d)			{ m_dStart = fabs(d); }
	// 단계별 증분 (기본 0.5)
	void	SetStep(double d)			{ m_dStep = (fabs(d) > 1e-9) ? fabs(d) : 1e-9; }
	// 최대 거리. 0 이면 제한 없음 (기본 0)
	void	SetMaxDistance(double d)	{ m_dMax = fabs(d); }
	// 최대 단계 수. 폭주 방지 (기본 200)
	void	SetMaxLevel(int n)			{ m_nMaxLevel = (n > 0) ? n : 1; }
	double	GetStep(void) const			{ return m_dStep; }

	// 아래 두 가지는 CPolyLineOffset 에 그대로 전달된다
	void	SetCornerType(CPolyLineOffset::ECorner type)	{ m_CornerType = type; }
	void	SetRemoveInterference(BOOL bOn)					{ m_bRemoveInter = bOn; }

	// 조각의 실질 폭이 (증분 * rate) 보다 작으면 버린다.
	// 얇은 띠 끝에 남는 찌꺼기 고리를 걸러낸다. 기본 0.5.
	// 0 이면 걸러내지 않는다.
	void	SetMinWidthRate(double rate)					{ m_dMinWidthRate = rate; }

	// ---- 아래는 내부 CPolyLineOffset 으로 그대로 전달된다 ----------------
	// 요소를 자를 때 남는 조각의 최소 길이 비율. 기본 0.25.
	void	SetMinSegRate(double rate)						{ m_dMinSegRate = rate; }
	// 거리검사 여유 비율. 기본 0.02.
	void	SetDistanceMargin(double rate)					{ m_dMarginRate = rate; }
	// 변곡점 연장 기준. 기본 1.0.
	void	SetMiterLimit(double rate)						{ m_dMiterLimit = rate; }
	// 거리검사 단계 ON/OFF. 기본 ON.
	void	SetUseDistanceCheck(BOOL bOn)					{ m_bUseDistCheck = bOn; }

	// 소멸 경계 판정 비율. 기본 0.35.
	// 직전 패스 대비 둘레가 이 비율 아래로 떨어지면 소멸 경계로 보고
	// 그 패스를 버린 뒤 멈춘다.
	// 띠 폭의 절반에 패스가 정확히 걸려 찌꺼기가 남는 것을 막는다.
	// 0 이면 사용하지 않는다. 정상 패스까지 잘리면 값을 낮춘다.
	void	SetCollapseRatio(double rate)					{ m_dCollapseRatio = rate; }

	// ---- 실행 ------------------------------------------------------------
	// 부호는 OffDist 규약을 그대로 따른다. bInside 로 방향을 준다.
	int		Run(CPolyLine* pSrc, BOOL bInside);
	// 픽 위치가 놓인 쪽으로 파고든다
	int		Run(CPolyLine* pSrc, CDPoint ptPick);

	// ---- 결과 ------------------------------------------------------------
	int			GetLevelCount(void) const;
	double		GetDistanceAt(int nLevel) const;
	int			GetPieceCount(int nLevel) const;
	CPolyLine*	GetPieceAt(int nLevel, int nIndex) const;

	// 결과를 통째로 넘겨받고 싶을 때. 호출 후 이 객체는 결과를 비운다.
	// 넘겨받은 CPolyLine* 은 호출측이 delete 해야 한다.
	void	DetachAll(CPtrArray& arrOut);
	void	DetachAll(CPtrList& lstOut);

	// 보관 중인 결과를 모두 지운다. 소멸자에서도 호출된다.
	void	DeleteAll(void);

	CString	GetLastError(void) const	{ return m_strErr; }

	// ---- 한 방에 쓰는 함수 -----------------------------------------------
	// pSrc 를 dStep 간격으로 반복 오프셋해서 결과 CPolyLine* 들을
	// arrOut 에 담아 돌려준다. 가까운 것부터 먼 순서로 들어간다.
	// nMaxCount 가 0 이면 형상이 소멸할 때까지 반복한다.
	// arrOut 의 CPolyLine* 은 호출측이 delete 해야 한다.
	// 반환값은 담긴 개수.
	int		Offsets(CPolyLine* pSrc, double dStep, CDPoint ptPick,
					CPtrArray& arrOut, int nMaxCount = 0);
	int		Offsets(CPolyLine* pSrc, double dStep, BOOL bInside,
					CPtrArray& arrOut, int nMaxCount = 0);

	// ---- 가지치기 방식 ---------------------------------------------------
	// Offsets() 는 매번 "원본" 에서 오프셋하므로, 형상이 갈라지면 단계마다
	// 모든 조각이 한꺼번에 나온다(너비 우선).
	//
	// OffsetsBranch() 는 갈라진 조각 하나를 끝까지 파고들어 소멸시킨 뒤
	// 다음 조각으로 넘어간다(깊이 우선). 조각별로 직전 결과를 다시
	// 오프셋하는 누적 방식이라, 가지마다 결과가 순서대로 모인다.
	//
	// 주의 : 누적이므로 단계가 깊어지면 오차와 미세 세그먼트가 쌓인다.
	//        단계 수가 많으면 Offsets() 쪽이 형상 품질이 좋다.
	int		OffsetsBranch(CPolyLine* pSrc, double dStep, CDPoint ptPick,
						  CPtrArray& arrOut, int nMaxDepth = 200);
	int		OffsetsBranch(CPolyLine* pSrc, double dStep, BOOL bInside,
						  CPtrArray& arrOut, int nMaxDepth = 200);

	// ---- 패스 트리 -------------------------------------------------------
	// OffsetsSegmentTree() 는 조각이 갈라지는 구조를 그대로 보존한다.
	// 한 노드는 패스 하나(CPolyLine)를 뜻하며,
	//   같은 영역에서 안쪽으로 이어지는 패스는 자식 1개로 연결되고,
	//   형상이 갈라지면 자식이 여러 개가 된다.
	// 연결 경로(와이어를 끊지 않는 가공 순서)를 만들려면 이 구조가 필요하다.
	struct CPassNode
	{
		CPolyLine*	pPoly;		// 이 패스의 형상. 트리가 소유한다.
		double		dDist;		// 그 영역의 시작점에서의 오프셋 거리
		int			nDepth;		// 분기 깊이
		int			nParent;	// 부모 노드 인덱스. 루트는 -1
		std::vector<int> child;	// 자식 노드 인덱스

		CPassNode() : pPoly(NULL), dDist(0), nDepth(0), nParent(-1) {}
	};

	// 트리를 만든다. 반환값은 노드 수.
	// 노드의 CPolyLine 은 이 객체가 소유하며 DeleteAll() 로 정리된다.
	int		OffsetsSegmentTree(CPolyLine* pSrc, double dStep, CDPoint ptPick, int nMaxDepth = 32);
	int		OffsetsSegmentTree(CPolyLine* pSrc, double dStep, BOOL bInside, int nMaxDepth = 32);

	int					GetNodeCount(void) const	{ return (int)m_Nodes.size(); }
	const CPassNode*	GetNode(int i) const;
	int					GetRootNode(void) const		{ return m_Nodes.size() ? 0 : -1; }

	// ---- 혼합 방식 (권장) ------------------------------------------------
	// 갈라지기 전까지는 "원본" 에서 오프셋하므로 누적 오차가 없다.
	// 형상이 갈라지면 각 조각을 새 원본으로 삼아 거리를 처음부터 다시
	// 시작하고, 그 조각을 끝까지 파고든 뒤 다음 조각으로 넘어간다.
	// 누적은 갈라지는 횟수만큼만 일어나므로 OffsetsBranch() 보다 품질이 좋고,
	// 결과는 영역별로 묶여 나오므로 가공 순서에 맞다.
	int		OffsetsSegment(CPolyLine* pSrc, double dStep, CDPoint ptPick,
						   CPtrArray& arrOut, int nMaxDepth = 32);
	int		OffsetsSegment(CPolyLine* pSrc, double dStep, BOOL bInside,
						   CPtrArray& arrOut, int nMaxDepth = 32);

private:
	struct CLevel
	{
		double		dDist;
		CPtrArray*	pArr;	// CPolyLine* 목록
		CLevel() : dDist(0), pArr(NULL) {}
	};

	int		RunInternal(CPolyLine* pSrc, double dSign);
	void	BranchStep(CPolyLine* pCur, double dStep, double dSign,
					   CPtrArray& arrOut, int nDepth, int nMaxDepth);
	double	GetTotalLength(CPtrArray& arr);
	double	GetSignedArea(CPolyLine* pPoly);
	void	ApplyOffsetOptions(double dStep);
	void	SegmentStep(CPolyLine* pBase, double dSign,
					CPtrArray& arrOut, int nDepth, int nMaxDepth);
	void	SegmentStepTree(CPolyLine* pBase, double dSign,
						int nParent, int nDepth, int nMaxDepth);
	int		AddNode(CPolyLine* p, double dDist, int nDepth, int nParent);
	BOOL	IsCollapsed(double lngNow, double lngPrev);

private:
	double		m_dStart;
	double		m_dStep;
	double		m_dMax;
	int			m_nMaxLevel;

	CPolyLineOffset::ECorner	m_CornerType;
	BOOL		m_bRemoveInter;
	double		m_dMinWidthRate;
	double		m_dCollapseRatio;
	double		m_dMinSegRate;
	double		m_dMarginRate;
	double		m_dMiterLimit;
	BOOL		m_bUseDistCheck;

	CPolyLineOffset		m_Off;		// 매 단계 재사용
	std::vector<CLevel>		m_Levels;
	std::vector<CPassNode>	m_Nodes;
	CString		m_strErr;
};
