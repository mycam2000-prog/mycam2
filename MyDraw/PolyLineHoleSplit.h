// PolyLineHoleSplit.h : 도피원을 기준으로 닫힌 형상을 두 영역으로 쪼갠다
// VS2010 / C++03 / CP949 / MFC
//
//  구멍(도피원)이 있는 영역은 다중연결이라 오프셋이 까다롭다.
//  오프셋할 때마다 구멍 경계를 잘라내고 이어붙이는 처리가 필요하고,
//  그 과정에서 방향 판정, 자기교차, 조각 유효성 같은 분기가 얽힌다.
//
//  도피원에서 바깥 경계까지 두 번 자르면 구멍 없는 두 영역이 된다.
//  각각은 평범한 닫힌 폴리라인이므로 기존 오프셋이 그대로 처리한다.
//
//  한 번만 자르면 폭 0 인 슬릿이 생겨 수치적으로 불안정하다.
//  반드시 두 번 자른다.
//
//  원래 : 바깥 경계 하나 + 가운데 구멍 하나 (다중연결)
//  결과 : 각각 반원을 품은 닫힌 영역 둘 (단순연결)
//
#pragma once

#include "draw.h"
#include <vector>

class CPolyLine;

class DRAW_EXPORT CPolyLineHoleSplit
{
public:
	CPolyLineHoleSplit(void);
	virtual ~CPolyLineHoleSplit(void);

	void	SetTolerance(double tol)	{ m_dTol = (tol > 1e-9) ? tol : 1e-9; }

	// 절단 방향(도). 원 중심에서 이 각도와 그 반대 방향으로 자른다.
	// 음수면 자동 - 바깥 경계까지 가장 가까운 방향을 쓴다.
	// 자동 결과가 마음에 들지 않으면(얇은 조각이 생기면) 직접 지정한다.
	void	SetCutAngle(double deg)		{ m_dCutAngle = deg; }
	double	GetCutAngle(void) const		{ return m_dUsedAngle; }	// 실제 쓴 각도(도)

	// pSrc 를 도피원 기준으로 쪼갠다.
	// 반환값은 만들어진 영역 수. 성공하면 2, 실패하면 0.
	// arrOut 의 CPolyLine* 은 호출측이 delete 해야 한다.
	// pSrc 는 건드리지 않는다.
	int		Execute(CPolyLine* pSrc, CDPoint ptCen, double rad, CPtrArray& arrOut);

	// Execute() 가 만든 영역 안쪽의 점. 오프셋 픽 포인트로 그대로 쓴다.
	//
	// 도피원 중심은 구멍 안이라 두 영역 어디에도 속하지 않는다.
	// 그 점을 픽으로 쓰면 재료가 없는 쪽으로 오프셋된다.
	// 여기서는 도피원 경계 원호의 중점에서 바깥으로 조금 나간 점을 준다.
	// 그 자리는 반드시 영역 안이고, 가장 가까운 요소가 그 원호이므로
	// 안/밖 판정도 안정적이다.
	BOOL	GetInsidePoint(int nRegion, CDPoint& ptOut) const;

	CString	GetLastError(void) const	{ return m_strErr; }

private:
	// 경계 위의 한 점. 어느 요소의 어느 위치인지.
	struct CHit
	{
		int		nEle;	// 요소 번호
		double	t;		// 그 요소 위의 위치 0~1
		CDPoint	pt;
		CHit() : nEle(-1), t(0) {}
	};

	CDraw*	CloneEle(CDraw* p);
	CDPoint	PointOn(CDraw* p, double t);
	// 요소를 t 구간 [t0, t1] 로 자른 복제본. 실패하면 NULL.
	CDraw*	CutEle(CDraw* p, double t0, double t1);
	double	GetSignedArea(const std::vector<CDraw*>& ele);

	// 중심에서 ang 방향 반직선이 경계와 처음 만나는 곳 (반지름 밖에서)
	BOOL	ShootRay(const std::vector<CDraw*>& ele, CDPoint ptCen, double rad,
					 double ang, CHit& hit);
	// 경계까지 가장 가까운 방향(라디안)
	double	FindNearestAngle(const std::vector<CDraw*>& ele, CDPoint ptCen);

	// hFrom 에서 hTo 까지 경계를 따라 전진하며 요소를 모은다
	void	WalkBoundary(const std::vector<CDraw*>& ele, const CHit& hFrom,
						 const CHit& hTo, std::vector<CDraw*>& out);

	CPolyLine* BuildRegion(CPolyLine* pSrc, std::vector<CDraw*>& chain,
						   CDPoint ptCen, double rad,
						   double angFrom, double angTo, int nDir);

private:
	CDPoint	m_ptIn[2];		// 영역별 안쪽 점
	int		m_nRegion;		// 만들어진 영역 수
	double	m_dTol;
	double	m_dCutAngle;	// 사용자가 준 각도(도). 음수면 자동
	double	m_dUsedAngle;	// 실제로 쓴 각도(도)
	int		m_nColor;
	int		m_nLayer;
	CString	m_strErr;
};
