// PolyLineOffsetChain.h : 반복 오프셋 패스를 와이어를 끊지 않는 하나의 경로로 잇는다
// VS2010 / C++03 / CP949 / MFC
//
//  CPolyLineOffsetSeries::OffsetsSegmentTree() 가 만든 패스 트리를 받아
//  coreless 가공용 연속 경로를 생성한다.
//
//  가공 순서
//    1. 시작점에서 가장 깊은(안쪽) 패스로 이동
//    2. 그 패스를 한 바퀴 돌고, 바로 바깥 패스의 가장 가까운 점으로 건너뛴다
//    3. 2를 반복해서 바깥으로 나온다
//    4. 영역이 갈라진 지점에 오면, 아직 안 깎은 영역으로 이동해서 1부터 반복
//
//  두 가지 이음이 있다.
//    LINK_CUT   : 이웃한 두 패스 사이. 미가공 재료를 가로지르므로 실제 절삭이다.
//    LINK_TRACE : 영역 사이 이동. 이미 깎인 패스 위를 되짚어 간다.
//                 직선으로 질러가면 미가공 재료를 지날 수 있어 패스를 따라간다.
//
#pragma once

#include "draw.h"
#include "PolyLineOffsetSeries.h"
#include <vector>

class CPolyLine;

class DRAW_EXPORT CPolyLineOffsetChain
{
public:
	enum ELinkType
	{
		LINK_NONE  = 0,		// 패스 본체
		LINK_CUT   = 1,		// 패스 사이 연결 절삭
		LINK_TRACE = 2,		// 이미 가공된 경로 되짚기
		LINK_BREAK = 3		// 이을 수 없어 와이어를 끊는 지점 (길이 0)
	};

	CPolyLineOffsetChain(void);
	virtual ~CPolyLineOffsetChain(void);

	// 시작홀 위치. 가장 깊은 패스를 고를 때 이 점에 가까운 영역부터 시작한다.
	void	SetStartPoint(CDPoint pt)	{ m_ptStart = pt; m_bHasStart = TRUE; }
	void	SetTolerance(double tol)	{ m_dTol = (tol > 1e-9) ? tol : 1e-9; }

	// 연결 절삭으로 바로 건너뛸 수 있는 최대 거리.
	// 이보다 멀면 이미 가공된 경로를 되짚어 간다.
	// 0 이면 오프셋 간격의 2.5배로 자동 설정한다.
	void	SetMaxLinkLength(double d)	{ m_dMaxLink = d; }

	// 이을 길이 없을 때 형상을 가로지르는 직선을 넣을지.
	// 기본 TRUE = 넣지 않고 구간을 비워 둔다.
	void	SetDropLongLink(BOOL bOn)	{ m_bDropLongLink = bOn; }
	int		GetSkippedLinkCount(void) const	{ return m_nSkippedLink; }

	// --- 와이어 끊김 지점 ---------------------------------------------------
	// 영역이 분리되어 경로를 이을 수 없는 자리다.
	// 실제 가공에서는 여기서 와이어를 끊고 다음 지점에 다시 걸어야 한다.
	//
	// 구간 배열에도 LINK_BREAK 짜리 길이 0 요소가 같은 자리에 들어가므로,
	// GetSegType() 으로 순회하면서 처리해도 된다.
	int		GetBreakCount(void) const	{ return (int)m_Breaks.size(); }
	// i 번째 끊김. ptFrom 에서 와이어를 끊고 ptTo 에 다시 건다.
	// nSegIndex 는 그 끊김이 일어나는 구간 번호.
	BOOL	GetBreakAt(int i, CDPoint& ptFrom, CDPoint& ptTo, int& nSegIndex) const;

	// 경로를 만든다. 반환값은 생성된 구간 수. 0 이면 실패.
	int		Build(CPolyLineOffsetSeries& ser);

	// --- 결과 ---
	// 전체를 하나의 열린 CPolyLine 으로 받는다. 호출측이 delete 해야 한다.
	CPolyLine*	MakePath(void);

	// 구간 단위로 보고 싶을 때
	int			GetSegCount(void) const		{ return (int)m_Segs.size(); }
	CDraw*		GetSegAt(int i) const;
	ELinkType	GetSegType(int i) const;

	CString	GetLastError(void) const		{ return m_strErr; }

private:
	struct CSeg
	{
		CDraw*		p;		// 이 객체가 소유
		ELinkType	type;
		CSeg() : p(NULL), type(LINK_NONE) {}
		CSeg(CDraw* pp, ELinkType t) : p(pp), type(t) {}
	};

	void	Clear(void);

	// 트리를 깊은 곳부터 훑는다
	void	WalkNode(CPolyLineOffsetSeries& ser, int iNode, CDPoint& ptCur, BOOL& bFirst);

	// 한 패스를 ptEnter 에서 시작해 한 바퀴 돈다. 끝점을 ptOut 으로 돌려준다.
	BOOL	EmitLoop(CPolyLine* pPoly, CDPoint ptEnter, CDPoint& ptOut);

	// pPoly 위에서 pt 에 가장 가까운 점과 그 요소
	CDraw*	FindNearestOn(CPolyLine* pPoly, CDPoint pt, CDPoint& ptNear);
	CDPoint	GetPointOn(CDraw* p, double t);

	// pPoly 를 따라 ptFrom 에서 ptTo 까지 되짚어 간다
	BOOL	EmitTrace(CPolyLine* pPoly, CDPoint ptFrom, CDPoint ptTo);

	void	AddLine(CDPoint p1, CDPoint p2, ELinkType type);
	void	AddClone(CDraw* p, ELinkType type);
	CDraw*	CloneEle(CDraw* p);

	// 이 노드와 그 아래에서 가장 깊은 노드
	int		FindDeepest(CPolyLineOffsetSeries& ser, int iNode);
	double	GetNearDist(CPolyLine* pPoly, CDPoint pt);
	double	GetSubtreeNearDist(CPolyLineOffsetSeries& ser, int iNode, CDPoint pt);
	BOOL	FindSubtreeNearPoint(CPolyLineOffsetSeries& ser, int iNode,
							 CDPoint pt, CDPoint& ptOut);
	void	SortChildren(CPolyLineOffsetSeries& ser, const std::vector<int>& src,
					 CDPoint pt, std::vector<int>& out);
	// pVia : 멀 때 따라갈 경로 패스. NULL 이면 가장 최근 패스를 쓴다.
	void	GotoPoint(CDPoint& ptCur, CDPoint ptTo, CPolyLine* pVia);
	// 두 지점 모두에 가까운 패스를 트리 전체에서 찾는다
	CPolyLine* FindViaPass(CDPoint ptA, CDPoint ptB);

	struct CBreak
	{
		CDPoint	ptFrom;		// 와이어를 끊는 자리
		CDPoint	ptTo;		// 다시 거는 자리
		int		nSeg;		// 구간 배열에서의 위치
		CBreak() : nSeg(0) {}
	};

private:
	std::vector<CSeg>	m_Segs;
	std::vector<CBreak>	m_Breaks;
	CDPoint				m_ptStart;
	BOOL				m_bHasStart;
	double				m_dTol;
	double				m_dMaxLink;
	BOOL				m_bDropLongLink;
	int					m_nSkippedLink;
	CString				m_strErr;

	CPolyLineOffsetSeries*	m_pSer;		// Build() 동안만 유효
	CPolyLine*			m_pOuter;	// 영역 간 이동에 쓸 가장 바깥 패스
};
