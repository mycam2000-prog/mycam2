// PolyLineOffset.h : CPolyLine 오프셋 + 간섭제거 클래스
// VS2010 / C++03 / CP949 / MFC
//
//  - 원본 CPolyLine 은 건드리지 않고 새 CPolyLine 을 만들어 반환
//  - 요소(CLine / CArc) 단위 오프셋 -> 모서리 처리 -> (옵션) 간섭 제거
//  - 간섭 제거 ON/OFF : SetRemoveInterference()
//
//  각 오프셋 요소는 자기가 어느 원본 요소에서 나왔는지(pOrg)를 계속 들고 다닌다.
//  코너 원호의 중심(= 원본 꼭지점)을 역산하지 않고 pOrg 에서 바로 얻기 위함.
//
#pragma once

#include "draw.h"
#include <vector>

class CPolyLine;

class DRAW_EXPORT CPolyLineOffset
{
public:
	enum ECorner
	{
		CORNER_ARC   = 0,	// 바깥 모서리에 반지름 |d| 원호 삽입 (와이어컷 기본)
		CORNER_SHARP = 1	// 교점까지 연장 (기존 CPolyLine::Offset 동작)
	};

	CPolyLineOffset(void);
	virtual ~CPolyLineOffset(void);

	// ---- 옵션 ------------------------------------------------------------
	void	SetCornerType(ECorner type)		{ m_CornerType = type; }
	void	SetTolerance(double tol)		{ m_dTol = (tol > 1e-9) ? tol : 1e-9; }

	// *** 간섭(자기교차/파고듦) 제거 ON / OFF  ***  기본값 ON
	void	SetRemoveInterference(BOOL bOn)	{ m_bRemoveInter = bOn; }
	BOOL	IsRemoveInterference(void) const	{ return m_bRemoveInter; }

	// 거리검사 여유 비율 (기본 0.02 = |d| 의 2%). 형상이 과하게 지워지면 키운다.
	void	SetDistanceMargin(double rate)	{ m_dMarginRate = rate; }

	// 연장 교점이 |d| * rate 이내면 코너 원호 대신 연장으로 잇는다.
	// 변곡점(두 원호가 반대로 꺾이는 자리)에 홈이 생기는 것을 막는다.
	// 기본 1.0. 키우면 더 뾰족한 모서리까지 연장으로 처리한다.
	void	SetMiterLimit(double rate)		{ m_dMiterLimit = rate; }

	// 결과 조각의 실질 폭(2*면적/둘레)이 이 값보다 작으면 버린다.
	// 얇은 띠가 소멸할 때 끝에 남는 작은 고리를 걸러낸다.
	// 0 이면 사용하지 않는다(기본). 반복 오프셋에서는 간격의 절반 정도가 적당.
	void	SetMinPieceWidth(double w)		{ m_dMinPieceWidth = w; }

	// 거리검사로 요소를 자를 때, 남는 조각의 최소 길이 비율(|d| 기준).
	// 침범 경계에 걸쳐 남는 자투리 세그먼트를 걸러낸다. 기본 0.25.
	void	SetMinSegRate(double rate)		{ m_dMinSegRate = rate; }

	// 거리검사 단계 ON/OFF. 기본 ON.
	// 요소 위를 샘플링해 원본까지의 거리를 재므로,
	// 교차하지 않고 겹치기만 하는 찌꺼기도 제거된다.
	void	SetUseDistanceCheck(BOOL bOn)	{ m_bUseDistCheck = bOn; }

	// ---- 도피원 (가공 제외 영역) -----------------------------------------
	// 다각형 안에 이미 재료가 없는 원이 있을 때 쓴다.
	// 도피원 경계는 오프셋 거리를 따라 커지지 않는다.
	// 다각형 패스가 이 원에 닿으면 잘린 뒤 경계 원호로 이어지고,
	// 그때부터 SetExcludeBase() 로 경계를 키우면 island 가 자란다.
	void	SetExcludeCircle(CDPoint ptCen, double rad);
	void	ClearExcludeCircle(void)		{ m_bUseExcl = FALSE; }
	BOOL	HasExcludeCircle(void) const	{ return m_bUseExcl; }

	// 도피원 경계 반지름에 더할 값. 실제 경계는 (rad + base) 원이다.
	// 다각형과 만나기 전에는 0 으로 두고, 만난 뒤부터 단계마다 키우면
	// 도피원 쪽이 island 가 되어 바깥으로 자란다.
	void	SetExcludeBase(double base)		{ m_dExclBase = base; }

	// 도피원과 아직 만나지 않은 단계에서는 도피원 쪽 패스(island)를
	// 결과 배열 맨 뒤에 따로 낸다. 기본 ON.
	// 원본이 아닌 조각을 다시 오프셋할 때는 꺼야 한다.
	void	SetEmitIsland(BOOL bOn)			{ m_bEmitIsland = bOn; }
	// 직전 호출에서 결과 뒤쪽 몇 개가 island 인지
	int		GetIslandCount(void) const		{ return m_nIsland; }
	// 직전 호출에서 패스가 도피원에 닿았는지
	BOOL	IsExcludeHit(void) const		{ return m_bExclHit; }

	// ---- 실행 ------------------------------------------------------------
	// 오프셋 결과를 조각 단위로 받는다.
	// 자기교차로 형상이 갈라지면 2개 이상이 나온다.
	// arrOut 에 담긴 CPolyLine* 은 호출측에서 delete 해야 한다.
	// 반환값은 조각 수.
	int			ExecuteMulti(CPolyLine* pSrc, double OffDist, CPtrArray& arrOut);
	int			ExecuteMulti(CPolyLine* pSrc, double OffDist, CDPoint ptPick, CPtrArray& arrOut);

	// 간편 버전. 조각이 여러 개면 가장 긴 것만 돌려주고 나머지는 버린다.
	CPolyLine*	Execute(CPolyLine* pSrc, double OffDist);
	CPolyLine*	Execute(CPolyLine* pSrc, double OffDist, CDPoint ptPick);

	BOOL		ExecuteSelf(CPolyLine* pSrc, double OffDist);
	BOOL		ExecuteSelf(CPolyLine* pSrc, double OffDist, CDPoint ptPick);

	BOOL		GetSignedDistance(CPolyLine* pSrc, double OffDist, CDPoint ptPick, double& dOut);

	CString		GetLastError(void) const	{ return m_strErr; }
	int			GetRemovedCount(void) const	{ return m_nRemoved; }

	// 단계별 삭제 개수 (디버깅용)
	int			GetRemovedDegenerate(void) const	{ return m_nRmDegen; }
	int			GetRemovedByDistance(void) const	{ return m_nRmDist; }
	int			GetRemovedByLoop(void) const		{ return m_nRmLoop; }
	// 안전장치가 취소시킨 삭제 건수 (0 이 아니면 판정이 의심스럽다는 뜻)
	int			GetSkippedDistance(void) const		{ return m_nSkippedDist; }
	int			GetSkippedLoop(void) const			{ return m_nSkippedLoop; }
	int			GetDroppedPieces(void) const		{ return m_nDropped; }
	int			GetSplitFailCount(void) const		{ return m_nSplitFail; }

private:
	// 오프셋 요소 + 그 원본 요소 (pOrg == NULL 이면 코너에서 새로 삽입한 요소)
	struct COffEle
	{
		CDraw*	p;
		CDraw*	pOrg;
		// 도피원 경계 원호인가. 이 요소는 오프셋 결과가 아니라 경계선이므로
		// 원본까지의 거리검사 대상이 아니다.
		BOOL	bExcl;
		COffEle() : p(NULL), pOrg(NULL), bExcl(FALSE) {}
		COffEle(CDraw* pOff, CDraw* pSrcEle) : p(pOff), pOrg(pSrcEle), bExcl(FALSE) {}
		COffEle(CDraw* pOff, CDraw* pSrcEle, BOOL bEx)
			: p(pOff), pOrg(pSrcEle), bExcl(bEx) {}
	};
	typedef std::vector<COffEle> COffArray;

	enum EIntMode { INT_ON = 0, INT_ANY = 1 };

	BOOL	BuildOffsetElements(CPolyLine* pSrc, double d, COffArray& eles);
	// bAllowArc : 바깥 모서리에 코너 원호를 넣어도 되는지.
	//             요소 삭제 후 틈을 메울 때는 FALSE 로 부른다.
	void	JoinCorners(COffArray& eles, double d, BOOL bClosed, BOOL bAllowArc);

	void	RemoveDegenerate(COffArray& eles);
	BOOL	FindFirstCrossing(COffArray& eles, BOOL bClosed, int& iOut, int& jOut, CDPoint& ptOut);
	CDraw*	CloneElement(CDraw* p);
	BOOL	IsPieceValid(COffArray& eles, CPolyLine* pSrc, double d);
	double	GetPieceWidth(COffArray& eles);
	void	SplitLoops(COffArray& eles, BOOL bClosed, CPolyLine* pSrc, double d,
					   std::vector<COffArray>& out, std::vector<int>& outClosed, int nDepth);
	void	RemoveByDistance(COffArray& eles, CPolyLine* pSrc, double d);
	int		CountInvalidSamples(CDraw* p, CPolyLine* pSrc, double dLimit, int nSample);
	CDPoint	GetPointAt(CDraw* p, double t);
	BOOL	IsPointValid(CDraw* p, double t, CPolyLine* pSrc, double dLimit);
	double	FindBoundary(CDraw* p, double tValid, double tBad, CPolyLine* pSrc, double dLimit);
	BOOL	ApplyExcludeCircle(COffArray& eles, double d, BOOL bClosed,
						   std::vector<COffArray>& out, std::vector<int>& outClosed);
	double	FindExclBoundary(CDraw* p, double tOut, double tIn, double R);
	// 런들을 원호로 이어 고리를 만든다. dirArc 방향으로만 돈다.
	void	BuildExclLoops(COffArray& kept,
						   std::vector< std::vector<int> >& runs,
						   std::vector<double>& aS, std::vector<double>& aE,
						   double R, int dirArc, std::vector<COffArray>& out,
						   std::vector<CDraw*>& newArcs);
	// 고리를 샘플링해서 부호있는 넓이를 구한다. 감기는 방향 판정에 쓴다.
	double	GetLoopArea(COffArray& loop);
	CDPoint	GetTangentAt(CDraw* p, double t);
	CPolyLine* MakeIslandPass(CPolyLine* pSrc, double d);
	double	GetSignedAreaOf(CPolyLine* pPoly);
	// 요소가 도피원 안쪽을 지나는가 (결과에 넣기 전 최종 검사)
	BOOL	IsInsideExclude(CDraw* p);
	// 큰 틈에서 조각을 끊는다. 끊었으면 TRUE.
	BOOL	SplitAtGaps(COffArray& eles, BOOL bClosed, double dMaxGap,
						std::vector<COffArray>& out);

	// pExclude : 이 점 근처(dExclude 이내)의 교점은 후보에서 제외한다.
	//            인접 요소의 연결점을 걸러낼 때 쓴다.
	BOOL	GetElementIntersect(CDraw* pA, CDraw* pB, CDPoint ptPick, CDPoint& ptInt,
								EIntMode nMode, BOOL* pbExtended = NULL,
								CDPoint* pExclude = NULL, double dExclude = 0.0);
	BOOL	GetCornerVertex(COffArray& eles, int i, CDPoint& ptVertex);
	BOOL	SafeSetPoint(CDraw* p, CDPoint pt, BOOL bStart, BOOL bAllowExtend = FALSE);
	// SafeSetPoint 가 받아들일 점인지 미리 본다 (요소를 바꾸지 않는다)
	BOOL	CanSetPoint(CDraw* p, CDPoint pt, BOOL bStart);
	CDraw*	FindNearestElement(CPolyLine* pSrc, CDPoint ptPick, CDPoint& ptFoot);

	void	DeleteAt(COffArray& eles, int nIndex);
	void	ClearArray(COffArray& eles);
	CPolyLine* MakePolyLine(CPolyLine* pSrc, COffArray& eles, BOOL bClosed);

private:
	ECorner	m_CornerType;
	double	m_dTol;
	double	m_dMarginRate;
	double	m_dMiterLimit;
	double	m_dMinPieceWidth;
	double	m_dMinSegRate;
	// 틈메우기 뒤의 2차 거리검사. 끝부분이 조금 걸리는 정도는 봐준다.
	BOOL	m_bDistLenient;
	BOOL	m_bUseExcl;
	CDPoint	m_ptExclCen;
	double	m_dExclRad;
	double	m_dExclBase;
	BOOL	m_bEmitIsland;
	BOOL	m_bExclHit;
	int		m_nIsland;
	BOOL	m_bRemoveInter;
	int		m_nRemoved;
	BOOL	m_bUseDistCheck;
	int		m_nRmDegen;
	int		m_nRmDist;
	int		m_nRmLoop;
	int		m_nSkippedDist;
	int		m_nSkippedLoop;
	int		m_nDropped;
	int		m_nSplitFail;
	int		m_nColor;
	int		m_nLayer;
	CString	m_strErr;
};
