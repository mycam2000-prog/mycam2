#pragma once

#define FILLET_OK			0
#define FILLET_ERR_RADIUS	1		// 필렛 반경 <= 0
#define FILLET_ERR_ELEMENT	2		// 지원하지 않는 요소 / 길이 0 / 반경 0
#define FILLET_ERR_PARALLEL	3		// 두 직선이 평행
#define FILLET_ERR_NOSOLUTION	4	// 접하는 해가 없음(반경 과대 / 원호 범위 밖)
#define FILLET_OK_NOARC		5	// 반경 0 - 원호 없이 두 요소를 교점에서 연결

class CCreateDraw;
class CSpline_NURBS;
class EMTIO_EXPORT CCreateFillet :	public CCreateDraw
{
public:
	CCreateFillet(void);
	CCreateFillet(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	~CCreateFillet(void);

protected:
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	double m_offlng,m_offlng2;
	CDPoint m_ptCen;
	BOOL m_bTrim;
	int m_modeOffset,m_mode;
	void ExecTrim(CDPoint ptTan1,CDPoint ptTan2);
	BOOL AddFillet();
	BOOL AddTrim();
	BOOL AddKindOf();
 	BOOL FilletSpline2L(CSpline_NURBS * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd);
	BOOL FilletL2L(CDraw * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd);
	BOOL FilletC2C(CDraw * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd);
	BOOL FilletL2C(CDraw * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd,BOOL rvs = FALSE);
	BOOL FilletPLINE2L(CDraw * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd);

	BOOL CalcuAngle(double & angStart,double &angEnd);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
public:
	//==============================================================
	//  필렛 원호 생성
	//    p1st, pt1st : 먼저 선택한 요소와 그 선택(클릭) 좌표
	//    p2nd, pt2nd : 나중 선택한 요소와 그 선택 좌표
	//    선택 좌표는 "남길 쪽" 을 가리킨다.
	//    실패시 NULL 반환, pErr 에 FILLET_ERR_xxx
	//==============================================================
	//    bLargeArc : TRUE 이면 180도를 넘는 큰 호를 만든다 (기본은 작은 호)
	//    dir            : [out] 필렛 원호의 회전방향 (DIR_CCW / DIR_CW)
	//    ptTan1, ptTan2 : [out] 각 요소의 접점
	//    트림은 하지 않는다. 뒤에서 TrimBoth() 또는 Trim() 으로 처리한다.
	static CArc * Create(CDraw * p1st, CDPoint pt1st,
						 CDraw * p2nd, CDPoint pt2nd, double rad, int & dir,
						 CDPoint & ptTan1, CDPoint & ptTan2,
						 int * pErr = NULL, BOOL bLargeArc = FALSE);

	//  생성 + 두 요소를 접점까지 트림
	//    완전 원(CCircle)은 트림되지 않는다.
	static CArc * CreateTrim(CDraw * p1st, CDPoint pt1st,
							 CDraw * p2nd, CDPoint pt2nd, double rad, int & dir,
							 CDPoint & ptTan1, CDPoint & ptTan2,
							 int * pErr = NULL, BOOL bLargeArc = FALSE);

	//  계산만 수행 (CArc 생성 없음)
	//    dir : DIR_CCW / DIR_CW
	//  반경 0 - 두 요소를 교점까지 연장/트림해서 잇는다 (AutoCAD FILLET R=0)
	//    ptCorner : [out] 교점
	//    bTrim    : FALSE 면 교점만 구하고 요소는 건드리지 않는다
	//    반환 FILLET_OK_NOARC / FILLET_ERR_xxx
	static int	Connect(CDraw * p1st, CDPoint pt1st,
						CDraw * p2nd, CDPoint pt2nd,
						CDPoint & ptCorner, BOOL bTrim = TRUE);

	static int	Solve(CDraw * p1st, CDPoint pt1st,
					  CDraw * p2nd, CDPoint pt2nd, double rad,
					  CDPoint & ptCen, CDPoint & ptTan1, CDPoint & ptTan2, int & dir,
					  BOOL bLargeArc = FALSE);

	//  요소를 접점까지 트림 (AutoCAD 방식)
	//    코너 쪽(필렛 원호가 대체하는 쪽) 토막을 버리고 바깥쪽을 남긴다.
	//    접점이 요소 범위 밖이면 요소를 연장한다.
	//    클릭 위치, 선택 순서, 회전방향에 의존하지 않는다.
	//      ptTan      : 이 요소의 접점
	//      ptTanOther : 상대 요소의 접점 (코너 방향 판정용)
	//    CLine  : 시작/끝점 교체
	//    CArc   : 시작/끝점(각도) 교체
	//    CCircle: FALSE 반환 (자를 기준이 없음)
	static BOOL	Trim(CDraw * pDraw, CDPoint ptTan, CDPoint ptTanOther);

	//  두 요소를 한 번에 트림
	//    접점이 서로 바뀌어 들어와도 요소에 맞게 자동 교정한다.
	//    두 요소 모두 성공해야 TRUE (완전 원이 섞이면 FALSE)
	static BOOL	TrimBoth(CDraw * p1st, CDraw * p2nd,
						 CDPoint ptTan1, CDPoint ptTan2);

	//  선택 좌표까지 받는 형태 (권장)
	//    반경 0 이라 두 접점이 같은 교점이면 선택 좌표로 남길 쪽을 정한다.
	//    접점이 서로 다르면 위 4인자 버전과 같게 동작한다.
	static BOOL	TrimBoth(CDraw * p1st, CDPoint pt1st,
						 CDraw * p2nd, CDPoint pt2nd,
						 CDPoint ptTan1, CDPoint ptTan2);

	//  요소를 지정점까지 트림/연장. 선택 좌표가 있는 쪽이 남는다.
	//    반경 0 연결에서 사용한다.
	static BOOL	TrimToPoint(CDraw * pDraw, CDPoint ptPick, CDPoint ptCut);

protected:
	//--------------------------------------------------------------
	//  내부 요소 정보
	//--------------------------------------------------------------
	struct FILELEM
	{
		UINT		type;		// MY_LINE / MY_CIRCLE / MY_ARC
		CDPoint		ptS, ptE;	// 직선 : 양 끝점 / 원호 : 시작점, 끝점
		CDPoint		ptC;		// 원, 원호 중심
		double		rad;		// 원, 원호 반경
		int			dir;		// 원호 진행방향(DIR_CCW / DIR_CW)
		CDPoint		ptPick;		// 선택 좌표
	};

	//  오프셋 곡선
	struct FILOFS
	{
		int			type;		// 0 = 직선, 1 = 원
		CDPoint		a, b;		// 직선
		CDPoint		c;			// 원 중심
		double		r;			// 원 반경
	};

	static BOOL	GetElem(CDraw * pDraw, CDPoint ptPick, FILELEM & ele);

	//  요소의 양 끝점을 한 번에 지정한다.
	//    CDraw::SetPoint(pt, bStart) 는 시작/끝 의미가 클래스마다 다를 수 있어
	//    CLine::SetStartPoint / SetEndPoint, CArc::SetAngle(pts,pte) 를 직접 쓴다.
	static BOOL	SetElemEnds(CDraw * pDraw, CDPoint ptStart, CDPoint ptEnd);

	//  pt 가 요소의 현재 구간 안에 있는가 (트림 결과 검증용)
	static BOOL	ElemContains(CDraw * pDraw, CDPoint pt);
	static int	BuildOffset(const FILELEM & ele, double rad, FILOFS * pOfs2);
	static BOOL	TangentPoint(const FILELEM & ele, CDPoint ptCen, CDPoint & ptTan);

	//  두 요소의 교점 (직선은 무한직선, 원호는 전체 원 기준) 최대 2개
	static int	IntersectElem(const FILELEM & e1, const FILELEM & e2, CDPoint * pOut2);

	//  중심과 두 접점으로 회전방향 결정 (기본 = 작은 호, 180도 이하)
	static int	ArcDirection(CDPoint ptCen, CDPoint ptTan1, CDPoint ptTan2, BOOL bLargeArc);

	//  pt 가 요소의 어느 쪽에 있는가
	//    직선   : +1 / -1 (외적 부호),  0 = 직선 위
	//    원,원호: +1 = 바깥, -1 = 안쪽, 0 = 원주 위
	static int		SideOf(const FILELEM & ele, CDPoint pt);

	//  pt 에서 요소(무한 직선 / 전체 원)까지의 거리
	static double	DistToElem(const FILELEM & ele, CDPoint pt);

	//  접점을 쓰려면 요소를 얼마나 연장해야 하는가 (범위 안이면 0)
	static double	ExtendAmount(const FILELEM & ele, CDPoint pt);

	static double	ArcSweep(const FILELEM & ele);
	static double	ArcParam(const FILELEM & ele, CDPoint pt);	// 0 ~ 1 (범위 밖이면 > 1)
	static BOOL		ArcInRange(const FILELEM & ele, CDPoint pt);
	static double	ClampParam(const FILELEM & ele, double u);

	//--------------------------------------------------------------
	//  저수준 기하 (self-contained)
	//--------------------------------------------------------------
	static CDPoint	MakePt(double x, double y, double z = 0.);
	static double	Dist(CDPoint a, CDPoint b);
	static double	NormAng(double a);
	static double	AngleAt(CDPoint ptCen, CDPoint pt);
	static BOOL		UnitVec(CDPoint a, CDPoint b, double & ux, double & uy);
	static CDPoint	FootOnLine(CDPoint a, CDPoint b, CDPoint p);
	static BOOL		IntLineLine(CDPoint p1, CDPoint p2, CDPoint p3, CDPoint p4, CDPoint & ptInt);
	static int		IntLineCircle(CDPoint a, CDPoint b, CDPoint ptC, double r, CDPoint * pInt2);
	static int		IntCircleCircle(CDPoint c1, double r1, CDPoint c2, double r2, CDPoint * pInt2);
};
class EMTIO_EXPORT CCreateFillet_Adjust :	public CCreateFillet
{
public:
	CCreateFillet_Adjust(void);
	CCreateFillet_Adjust(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	~CCreateFillet_Adjust(void);
	void Do(UINT nFlags,BOOL bAdd);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
};
///////////////////////////////////////////////////////////
//
// CCreateQuadrant
//  두 요소를 와이어 가공시 
//  에지를 보장하기 위한 원호 생성
//
//
//
///////////////////////////////////////////////////////////


class EMTIO_EXPORT CCreateQuadrant :	public CCreateDraw
{
public:
	CCreateQuadrant(void);
	CCreateQuadrant(CWnd * pMainWnd,CDrawLinkArray * pArr);
	~CCreateQuadrant(void);

protected:
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	double m_offlng,m_offlng2;
	CDPoint m_ptCen;
	BOOL m_bTrim;
	int m_modeOffset;
	void Add();
	void FilletL2L();
	void FilletC2C();
	void FilletL2C();

	void CalcuAngle(double & angStart,double &angEnd);
public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
};

