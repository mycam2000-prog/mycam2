#include "StdAfx.h"
#include <limits.h>
#include <math.h>

#include "arc.h"
#include "line.h"
#include "circle.h"
#include "solid.h"
#include "mymtext.h"
#include "Spline_NURBS.h"
#include "polyline.h"
#include "ellipse.h"
#include "insert.h"
#include "global_draw.h"

////////////////////////////////////////////////////////////////////////////
///////
////// Cinsert
////////////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CInsert,CObject,1)

////////////////////////////////////////////////////////////////////////////
// INSERT 좌표 변환 (Display() 의 행렬과 동일)
//   World = T(move) * R(rot) * S(sx,sy) * T(-base) * Local
//   => w = R( S(p - base) ) + move
// sx/sy 는 부호 유지 (DXF 41/42 가 음수면 미러)
////////////////////////////////////////////////////////////////////////////
static CDPoint InsLocalToWorld(const CDPoint & p,const CDPoint & base,const CDPoint & move,
							   double sx,double sy,double cosR,double sinR)
{
	double lx = (p.x - base.x) * sx;
	double ly = (p.y - base.y) * sy;
	return CDPoint(lx*cosR - ly*sinR + move.x,
				   lx*sinR + ly*cosR + move.y,
				   p.z);
}

static CDPoint InsWorldToLocal(const CDPoint & w,const CDPoint & base,const CDPoint & move,
							   double sx,double sy,double cosR,double sinR)
{
	double dx = w.x - move.x;
	double dy = w.y - move.y;
	// R(-rot)
	double rx =  dx*cosR + dy*sinR;
	double ry = -dx*sinR + dy*cosR;
	if(fabs(sx) < 1e-12) sx = (sx < 0) ? -1e-12 : 1e-12;
	if(fabs(sy) < 1e-12) sy = (sy < 0) ? -1e-12 : 1e-12;
	return CDPoint(rx/sx + base.x,
				   ry/sy + base.y,
				   w.z);
}

////////////////////////////////////////////////////////////////////////////
// 블록 내부 엔티티(INSERT 제외)를 월드 좌표로 변환 (Explode / SplitPoly 용)
//   순서 : Scale(base) -> Mirror(base) -> Rotate(base) -> Move(move - base)
//   음수 스케일은 엔티티 Scale() 에 넘기지 않고 Mirror() 로 처리
//   (Line/Arc/Poly 의 Scale() 이 음수 스케일을 미러로 처리한다는 보장이 없음)
////////////////////////////////////////////////////////////////////////////
static void InsTransformEntity(CDraw * p,const CDPoint & base,const CDPoint & move,
							   double sx,double sy,double rot)
{
	double ax = fabs(sx);
	double ay = fabs(sy);
	if(fabs(ax - 1.) > 1e-12 || fabs(ay - 1.) > 1e-12)
		p->Scale(base, ax, ay);
	if(sx < 0)	// X 미러 : base 를 지나는 수직축
		p->Mirror(base, CDPoint(base.x, base.y + 10.));
	if(sy < 0)	// Y 미러 : base 를 지나는 수평축
		p->Mirror(base, CDPoint(base.x + 10., base.y));
	if(rot != 0)
		p->Rotate(base, rot);
	p->Move(move.x - base.x, move.y - base.y, move.z);
}

////////////////////////////////////////////////////////////////////////////
// 중첩 INSERT 를 부모 INSERT 변환에 합성
//   부모 = R(a)*S(sx,sy),  자식 = R(b)*S(cx,cy)
//   sx,sy 모두 음수 -> R(a+PI)*S(|sx|,|sy|) 로 바꿔서 처리
//   한쪽만 음수(미러)  -> R(a-b)*S(sx*cx, sy*cy)
//   미러 없음         -> R(a+b)*S(sx*cx, sy*cy)
//   (부모 비균등 스케일 + 자식 회전 조합은 INSERT 하나로 정확히 표현 불가 -> 근사)
////////////////////////////////////////////////////////////////////////////
static void InsTransformChildInsert(CInsert * pChild,const CDPoint & base,const CDPoint & move,
									double sx,double sy,double rot)
{
	double cosR = cos(rot);
	double sinR = sin(rot);

	CDPoint p0 = pChild->GetMovePoint();
	CDPoint w  = InsLocalToWorld(p0, base, move, sx, sy, cosR, sinR);

	double a = rot;
	if(sx < 0 && sy < 0)
	{
		a += PI;
		sx = -sx;
		sy = -sy;
	}
	double  b  = pChild->GetRotateAngle();
	CDPoint cs = pChild->GetScaleXYZ();
	double  nr = (sx * sy < 0) ? (a - b) : (a + b);

	// SetMovePoint(..., bRad=true) : 라디안 입력 -> 내부 degree 저장
	pChild->SetMovePoint(w.x, w.y, p0.z + move.z,
						 sx * cs.x, sy * cs.y, cs.z,
						 nr, true);
}
CInsert::CInsert(void)
{
	SetShapeType(ENT_INSERT);
	m_pBlock = NULL;
	ZeroMemory(&m_blockData,sizeof(ENTINSERT));
	m_blockData.XScale = m_blockData.YScale = m_blockData.ZScale = 1.;
	ZeroMemory(&m_blockHeader,sizeof(BLOCKHEADER));
}

CInsert::~CInsert(void)
{
}

CString CInsert::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	CString strBlock = GetStrBlockName();
	str.LoadString(g_hInstance,IDS_MESSAGE_INSERT);
	strinfo.Format(str,GetColorNo(),GetLayer(),strBlock,
		GetMovePoint().x-ptOrg.x,GetMovePoint().y-ptOrg.y,GetRotateAngle()*180/PI,GetScaleXYZ().x,GetScaleXYZ().y,GetScaleXYZ().z);
	return strinfo;
}

LPCTSTR CInsert::GetStrBlockName()
{
	return m_blockHeader.Name;
}

void CInsert::SetStrBlockName(LPCTSTR szname)
{
	_tcscpy(m_blockHeader.Name,szname);
	_tcscpy(m_blockData.BlockName,szname);
}

void CInsert::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
	CDraw * pDraw;
	pDraw = m_pBlock->GetHead()->GetAt(0);
	while(pDraw)
	{
		if(!pDraw->IsVisible())	// DXF 60=1 (Invisible) 제외
		{
			pDraw = pDraw->m_pNext;
			continue;
		}
		pDraw->plotEntityScreen(pView,pDC,color);
		pDraw = pDraw->m_pNext;
	}
}
double CInsert::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	CDraw * pEle,* pDraw;
	int count;
	double mintol;
	pEle = NULL;
	count = 0;
	mintol = 1e5;
	if(m_pBlock == NULL)
		return -1;
	pDraw = m_pBlock->GetHead()->GetAt(0);
	CDPoint ptOrg,ptMove;
	ptOrg = GetBasePoint();
	ptMove = GetMovePoint();
	double sx   = GetScaleX();
	double sy   = GetScaleY();
	double rot  = GetRotateAngle();
	double cosR = cos(rot);
	double sinR = sin(rot);
	// 거리(허용오차) 환산용 스케일 : 비균등 스케일이면 작은 쪽 기준
	double sAbs = __min(fabs(sx), fabs(sy));
	if(sAbs < 1e-12) sAbs = 1.;

	// 월드 -> 블록 로컬 (부호 있는 스케일 역변환 : 미러 INSERT 픽킹 수정)
	pt = InsWorldToLocal(pt,ptOrg,ptMove,sx,sy,cosR,sinR);
	gap = gap / sAbs;
	nMaxGap = (int)(nMaxGap / sAbs);
	if(nMaxGap == 0)
		nMaxGap = 1;
//	pt = pt.Rotate(GetMovePoint(),-GetRotateAngle());
//	pt = pt.Scale(GetMovePoint(),1/GetScaleXYZ().x,1/GetScaleXYZ().y,1/GetScaleXYZ().z);
//	pt -= GetMovePoint();
//	pt += GetBasePoint();
	CDPoint ptTemp;
	ptPick = pt;
	double tol=-1;
	while(pDraw)
	{
		if(!pDraw->IsVisible())	// DXF 60=1 (Invisible) 제외
		{
			pDraw = pDraw->m_pNext;
			continue;
		}
//		if(isBlockViewable(pDraw,pView)) /*insert??? insert?? ??? cdrawlinkgroup???? ???
//		{
			tol = pDraw->FindItem(snap,pView,gap,pt,ptTemp,nMaxGap,ptBase);
			if(tol == 1)
			{
				ptPick = InsLocalToWorld(ptTemp,ptOrg,ptMove,sx,sy,cosR,sinR);
				return 1;
			}
			else if((tol > 1) && (tol < mintol))
			{
				pEle = pDraw;
				mintol = tol * sAbs;
				ptPick = ptTemp;
			}
//		}
		pDraw = pDraw->m_pNext;
		count++;
	}  // while
	if(pEle)
		tol = mintol;

	ptPick = InsLocalToWorld(ptPick,ptOrg,ptMove,sx,sy,cosR,sinR);
	return tol;
}

void CInsert::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{
		ar << m_ptOrigin.x << m_ptOrigin.y << m_ptOrigin.z;
		ar.Write(&m_blockData,sizeof(ENTINSERT));
		ar.Write(&m_blockHeader,sizeof(BLOCKHEADER));
	}
	else
	{
		// TODO: add loading code here
		ar >> m_ptOrigin.x >> m_ptOrigin.y >> m_ptOrigin.z;
		ar.Read(&m_blockData,sizeof(ENTINSERT));
		ar.Read(&m_blockHeader,sizeof(BLOCKHEADER));
	}
}

void CInsert::Rotate(CDPoint ptCen,double ang)
{
	CDPoint pt;
	pt.x = m_blockData.Point0.x;
	pt.y = m_blockData.Point0.y;
	pt.z = m_blockData.Point0.z;
	pt = pt.Rotate(ptCen,ang);
	m_blockData.Point0.x = pt.x;
	m_blockData.Point0.y = pt.y;
	m_blockData.Point0.z = pt.z;
	m_blockData.RotationAngle += (ang * PI_DEG);
}

void CInsert::Mirror(CDPoint pt1,CDPoint pt2)
{
	CDPoint pt;
	pt = &m_blockData.Point0;
	pt = pt.Mirror(pt1,pt2);
	m_blockData.Point0.x = pt.x;
	m_blockData.Point0.y = pt.y;
	m_blockData.Point0.z = pt.z;
}

void CInsert::SetOriginPoint(CDPoint pt)
{
	m_blockData.Point0.x = pt.x;
	m_blockData.Point0.y = pt.y;
	m_blockData.Point0.z = pt.z;
}
void CInsert::Move(double x,double y,double z)
{
	m_blockData.Point0.x += x;
	m_blockData.Point0.y += y;
	m_blockData.Point0.z += z;
}

void CInsert::Move(CDPoint pt)
{
	m_blockData.Point0.x += pt.x;
	m_blockData.Point0.y += pt.y;
	m_blockData.Point0.z += pt.z;
}
void CInsert::SetMovePoint(double x,double y,double z,double xScale,double yScale,double zScale,double Rotate,bool bRad)
{
	m_blockData.Point0.x = x;
	m_blockData.Point0.y = y;
	m_blockData.Point0.z = z;
	m_blockData.XScale =xScale;
	m_blockData.YScale = yScale;
	m_blockData.ZScale = zScale;
	if(bRad == true)
		m_blockData.RotationAngle = Rotate * PI_DEG;
	else
		m_blockData.RotationAngle = Rotate;
}
BOOL CInsert::Extrusion(double * pExt)
{
	BOOL rt = TRUE;
	double ex,ey,ez;
	ex = pExt[0];
	ey = pExt[1];
	ez = pExt[2];
	if((fabs(ex - 0) < ZERO) && (fabs(ey - 0) < ZERO) && (ez >= 0))
	{
		rt =TRUE;
	}
	else if((fabs(ex - 0) < ZERO) && (fabs(ey - 0) < ZERO) && (ez < 0))
	{
		Mirror(CDPoint(0,0),CDPoint(0,10));
		rt =TRUE;
	}
	else
		rt =FALSE;
	return rt;
}
CDPoint CInsert::GetMovePoint()
{
	return CDPoint(m_blockData.Point0.x,m_blockData.Point0.y,m_blockData.Point0.z);
}
CDPoint CInsert::GetBasePoint()
{
//	return GetOriginPoint();
	return CDPoint(m_blockHeader.BasePoint.x,m_blockHeader.BasePoint.y,m_blockHeader.BasePoint.z);
}

void CInsert::SetBasePoint(double x,double y,double z)
{
	m_blockHeader.BasePoint.x = x;
	m_blockHeader.BasePoint.y = y;
	m_blockHeader.BasePoint.z = z;
//	return GetOriginPoint();
}
double CInsert::GetRotateAngle()
{
	double ang = m_blockData.RotationAngle * PI_RAD;
	return ang;
}
void CInsert::SetRotateAngle(double ang)
{
	m_blockData.RotationAngle = ang;
}
double CInsert::glGetRotateAngle()
{
	return m_blockData.RotationAngle;
}

CDPoint CInsert::GetScaleXYZ()
{
	return CDPoint(m_blockData.XScale,m_blockData.YScale,m_blockData.ZScale);
}

void CInsert::SetBlock(CDrawLinkProperty * pBlock)
{
	m_pBlock = pBlock;
	memcpy(&m_blockHeader,&pBlock->m_Blocks,sizeof(BLOCKHEADER));

	m_ptOrigin.x = pBlock->m_Blocks.BasePoint.x;
	m_ptOrigin.y = pBlock->m_Blocks.BasePoint.y;
	m_ptOrigin.z = pBlock->m_Blocks.BasePoint.z;
//	m_ptOrigin.x = 0;
//	m_ptOrigin.y = 0;
//	m_ptOrigin.z = 0;
//	m_pBlockEntity = pBlock->GetHead()->GetAt(0);
}

//#if 0
void CInsert::SetBlockScale(REALRECT * pRect,double mx,double my,double xs,double ys,double zs,double rot)
{
	CDPoint ptMove,ptScale;
	ptMove = GetMovePoint();
	ptScale = GetScaleXYZ();
//	double rot = GetRotateAngle();

	CDPoint ptlb,ptrt;
	REALRECT rect;
	memcpy(&rect,pRect,sizeof(REALRECT));
	rect.bottom *= fabs(ys);
	rect.top *= fabs(ys);
	rect.left *= fabs(xs);
	rect.right *= fabs(xs);


	if(rot != 0)
	{
		CDPoint pt[4];
		pt[0].x = rect.left;
		pt[0].y = rect.bottom;
		pt[1].x = rect.right;
		pt[1].y = rect.top;
		pt[2].x = rect.left;
		pt[2].y = rect.top;
		pt[3].x = rect.right;
		pt[3].y = rect.bottom;
		for(int i=0; i<4; i++)
			pt[i] = pt[i].Rotate(CDPoint(0,0),rot);
		rect.left = rect.right = pt[0].x;
		rect.bottom = rect.top = pt[0].y;
		for(int i=1; i<4; i++)
		{
			rect.left = __min(rect.left, pt[i].x);
			rect.bottom = __min(rect.bottom, pt[i].y);

			rect.right = __max(rect.right, pt[i].x);
			rect.top = __max(rect.top, pt[i].y);
		}
	}
	rect.bottom += my;
	rect.top += my;
	rect.left += mx;
	rect.right += mx;
	memcpy(m_pRect,&rect,sizeof(REALRECT));
//	m_pRect->top    = __max(m_pRect->top, rect.top);
//	m_pRect->left   = __min(m_pRect->left, rect.left);
//	m_pRect->bottom = __min(m_pRect->bottom, rect.bottom);
//	m_pRect->right  = __max(m_pRect->right, rect.right);
}
//#endif
#if 0 
void CInsert::SetBlockScale(REALRECT * pRect,double mx,double my,double xs,double ys,double zs,double rot)
{
	CDPoint ptlb,ptrt;
	m_pRect->bottom *= fabs(ys);
	m_pRect->top *= fabs(ys);
	m_pRect->left *= fabs(xs);
	m_pRect->right *= fabs(xs);


	if(rot != 0)
	{
		CDPoint pt1,pt2;
		pt1.x = m_pRect->left;
		pt1.y = m_pRect->bottom;
		pt2.x = m_pRect->right;
		pt2.y = m_pRect->top;
		pt1 = pt1.Rotate(CDPoint(0,0),rot);
		pt2 = pt2.Rotate(CDPoint(0,0),rot);
		m_pRect->top = __max(pt1.y, pt2.y);
		m_pRect->left = __min(pt1.x, pt2.x);
		m_pRect->bottom = __min(pt1.y, pt2.y);
		m_pRect->right = __max(pt2.x, pt2.x);

	}
	m_pRect->bottom += my;
	m_pRect->top += my;
	m_pRect->left += mx;
	m_pRect->right += mx;
}
#endif

void CInsert::SetRect()
{
	if(!m_pBlock)
	{
		memset(m_pRect, 0, sizeof(REALRECT));
		return;
	}

	CDPoint ptBase  = GetBasePoint();
	CDPoint ptMove  = GetMovePoint();
	// 부호 유지 : XScale=-1(미러) 인 INSERT 가 반대편으로 계산되던 문제 수정
	double  sx      = GetScaleX();
	double  sy      = GetScaleY();
	double  rot     = GetRotateAngle();
	double  cosR    = cos(rot);
	double  sinR    = sin(rot);

	// Display() 와 동일한 변환 :
	//   T(move) * R * S * T(-base)  ->  p' = R(S(p - base)) + move   (cx 상쇄)
	// (기존: R(S(p)) + move - base  => base 가 0 이 아닐 때 스케일/회전 누락)
//   -> InsLocalToWorld() 와 동일식
#define XFORM_X(lx,ly) (((lx)-ptBase.x)*sx*cosR-((ly)-ptBase.y)*sy*sinR+ptMove.x)
#define XFORM_Y(lx,ly) (((lx)-ptBase.x)*sx*sinR+((ly)-ptBase.y)*sy*cosR+ptMove.y)

	CDraw* pEle = m_pBlock->GetHead()->GetAt(0);
	if(!pEle)
	{
		m_pRect->left = m_pRect->right  = XFORM_X(0,0);
		m_pRect->bottom = m_pRect->top  = XFORM_Y(0,0);
		goto setrect_done;
	}

	{
		double xMin= DBL_MAX, xMax=-DBL_MAX, yMin= DBL_MAX, yMax=-DBL_MAX;
		while(pEle)
		{
			if(!pEle->IsVisible())	// DXF 60=1 (Invisible) : 범위 계산 제외
			{
				pEle = pEle->m_pNext;
				continue;
			}
			REALRECT* pR = pEle->GetRect();
			if(pR && !(pR->left==pR->right && pR->bottom==pR->top))
			{
				double lx[4]={pR->left,pR->right,pR->left, pR->right };
				double ly[4]={pR->bottom,pR->bottom,pR->top,pR->top};
				for(int k=0;k<4;k++)
				{
					double wx=XFORM_X(lx[k],ly[k]), wy=XFORM_Y(lx[k],ly[k]);
					if(wx<xMin)xMin=wx; if(wx>xMax)xMax=wx;
					if(wy<yMin)yMin=wy; if(wy>yMax)yMax=wy;
				}
			}
			pEle=pEle->m_pNext;
		}
		if(xMin==DBL_MAX)
		{
			m_pRect->left=m_pRect->right  =ptMove.x;
			m_pRect->bottom=m_pRect->top  =ptMove.y;
		}
		else
		{
			m_pRect->left=xMin; m_pRect->right=xMax;
			m_pRect->bottom=yMin; m_pRect->top=yMax;
		}
	}
setrect_done:
#undef XFORM_X
#undef XFORM_Y
	;
}

#if 0
void CInsert::SetRect()
{
	if(m_pBlock)
	{
		CDPoint ptMove,ptScale,ptBase;
		ptBase = GetBasePoint();
		ptMove = GetMovePoint();
		ptScale = GetScaleXYZ();
		double rot = GetRotateAngle();
		REALRECT * pRect;
		pRect = m_pBlock->GetHead()->GetRect();
		if(m_pBlock->GetHead()->GetSize() > 0)
			SetBlockScale(&m_pBlock->GetHead()->m_Rect,ptMove.x,ptMove.y,ptScale.x,ptScale.y,ptScale.z,rot);
		else
		{
			m_pRect->left = m_pRect->right = ptMove.x;
			m_pRect->bottom = m_pRect-> top = ptMove.y;
		}
		MoveRect(-ptBase.x,-ptBase.y,ptBase.z);
	}
	else
	{
		memset(m_pRect,0,sizeof(REALRECT));
	}
}
#endif



BOOL CInsert::isBlockViewable(CDraw * pDraw,VIEW * pView)
{
	// 블록 로컬 rect 의 4 모서리를 Display() 와 동일하게 변환 후
	// 화면좌표 min/max 로 판정 (회전/미러 시 TL/BR 이 뒤바뀌는 문제 수정)
	CDPoint ptBase = GetBasePoint();
	CDPoint ptMove = GetMovePoint();
	double sx   = GetScaleX();
	double sy   = GetScaleY();
	double rot  = GetRotateAngle();
	double cosR = cos(rot);
	double sinR = sin(rot);

	CDPoint ptdTL = pDraw->GetPointRectTopLeft();
	CDPoint ptdBR = pDraw->GetPointRectButtomRight();
	CDPoint c[4];
	c[0] = CDPoint(ptdTL.x, ptdTL.y, 0);
	c[1] = CDPoint(ptdBR.x, ptdTL.y, 0);
	c[2] = CDPoint(ptdBR.x, ptdBR.y, 0);
	c[3] = CDPoint(ptdTL.x, ptdBR.y, 0);

	long sxMin = LONG_MAX, sxMax = LONG_MIN, syMin = LONG_MAX, syMax = LONG_MIN;
	for(int k=0; k<4; k++)
	{
		CDPoint w = InsLocalToWorld(c[k],ptBase,ptMove,sx,sy,cosR,sinR);
		CPoint  s = w.Real2Screen(pView);
		if(s.x < sxMin) sxMin = s.x;
		if(s.x > sxMax) sxMax = s.x;
		if(s.y < syMin) syMin = s.y;
		if(s.y > syMax) syMax = s.y;
	}

	if((syMax <= pView->WindowTop) ||
		(syMin >= pView->WindowBottom) ||
		(sxMax <= pView->WindowLeft) ||
		(sxMin >= pView->WindowRight))
		return FALSE;

	return TRUE;
}

void CInsert::SplitPoly(VIEW * pView,CDPoint pt,CPolyLine * pPoly,CPtrList * pList)
{
	CDraw * pDraw,* pSqc,* pNew;
	CDPoint ptStart;
	BOOL bChain;
	pSqc = m_pBlock->GetHead()->GetAt(0);
	CPtrList listtemp;
	// DXF 60=1 (Invisible) 엔티티는 미리 선택 표시해서 체인/분할 대상에서 제외
	// (함수 끝의 m_pBlock->GetHead()->Reset() 에서 해제됨)
	for(pDraw = pSqc; pDraw; pDraw = pDraw->m_pNext)
	{
		if(!pDraw->IsVisible())
			pDraw->SetSelected(TRUE);
	}
	while(pSqc)
	{
		if(pSqc->GetSelected() == FALSE)
		{
			pPoly = new CPolyLine();
			pDraw = m_pBlock->GetHead()->GetAt(0);
			while(pDraw)
			{
				if(pDraw->GetSelected() == FALSE)
				{
					pDraw->SetSelected(TRUE);
					switch(pDraw->GetShapeType())
					{
						case ENT_ELLIPSE:
						{
							ptStart = ((CEllipse*)pDraw)->GetPolyLine()->GetAt(0)->GetPoint();
							((CEllipse*)pDraw)->GetPolyLine()->SplitTextPoly(pView,ptStart,&listtemp);
						}break;
						case ENT_LWPOLYLINE:
						case ENT_POLYLINE:
						{
							delete pPoly;
							pPoly = NULL;
							ptStart = pDraw->GetMiddlePoint();
							((CPolyLine*)pDraw)->SplitTextPoly(pView,ptStart,&listtemp);
						}break;
						case ENT_TEXT:
						{
							pNew = pDraw->CreateEle();
							pNew->SetRect();
							pPoly->AddVertex(pNew);
						}break;
						case ENT_CIRCLE:
						{
							pNew = pDraw->CreateEle();
							pNew->SetRect();
							pPoly->AddVertex(pNew);
						}break;
						case ENT_LINE:
						case ENT_ARC:
						{
							CPtrList list;
							CDPoint pt = pDraw->GetPoint();
							m_pBlock->GetHead()->ChainSelectAll(2,MY_LINE|MY_ARC,0.001,FALSE,&pt,&pt,pDraw,NULL,&list,bChain);
							list.AddHead(pDraw);
							pt = pDraw->GetPoint(FALSE);
							m_pBlock->GetHead()->ChainSelectAll(1,MY_LINE|MY_ARC,0.001,TRUE,&pt,&pt,pDraw,NULL,&list,bChain);
							POSITION pos;
							pos = list.GetHeadPosition();
							while (pos != NULL)
							{
								pDraw = (CDraw*)list.GetNext(pos);
								pNew = pDraw->CreateEle();
								pNew->SetRect();
								pPoly->AddVertex(pNew);
							}
						}break;
						default:
						{
							delete pPoly;
							pPoly = NULL;
						}break;
					}
					break;
				}
				else
				{
					pDraw = pDraw->m_pNext;
				}
			}
			if(pPoly != NULL)
			{
				pPoly->SetRect();
				listtemp.AddTail(pPoly);
			}
		}
		pSqc = pSqc->m_pNext;
	}
	m_pBlock->GetHead()->Reset();

	double ang = GetRotateAngle();
	CDPoint ptMove = GetMovePoint();
	CDPoint ptBase = GetBasePoint();
	POSITION pos;
	pos = listtemp.GetHeadPosition();
	while (pos != NULL)
	{
		pPoly = (CPolyLine*)listtemp.GetNext(pos);
		// Explode 와 동일 변환 (기존: Rotate->Scale 순서, && 조건, 미러 미처리)
		InsTransformEntity(pPoly, ptBase, ptMove, GetScaleX(), GetScaleY(), ang);
		pPoly->SetRect();
		pList->AddTail(pPoly);
	}
}


void CInsert::Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo)
{
	CDraw * pEle,*pNew;
	if(m_pBlock == NULL)
		SetBlockPost();
	if(m_pBlock == NULL)
		return;

	pEle = m_pBlock->GetHead()->GetAt(0);
	CDPoint ptMove = GetMovePoint();
	CDPoint ptBase = GetBasePoint();
	double  sx     = GetScaleX();		// 부호 유지 (미러)
	double  sy     = GetScaleY();
	double  rot    = GetRotateAngle();
	while(pEle)
	{
		// CreateEle() -> PreDuplicate() 가 m_Header 를 통째로 복사하므로
		// DXF 60=1 (Invisible) 플래그도 유지된다 (분해 후에도 안 보임)
		pNew = pEle->CreateEle();
		pNew->SetColor(pEle->GetColorNo());
		pNew->SetLayer(GetLayer());
//		pNew->SetLineType(GetLineType());
		// Display() 와 동일 변환 : w = R(S(p - base)) + move
		// (기존 : Rotate -> Scale 순서, 음수 스케일 미처리, base 미차감 -> 엉뚱한 위치)
		if(pNew->GetShapeType() == ENT_INSERT)
			InsTransformChildInsert((CInsert*)pNew, ptBase, ptMove, sx, sy, rot);
		else
			InsTransformEntity(pNew, ptBase, ptMove, sx, sy, rot);
			pNew->SetRect();
			pAdd->Add(pNew);
			pUndo->AddUndo(pNew);

		pEle = pEle->m_pNext;
	}
}

void CInsert::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	pEle = m_pBlock->GetHead()->GetAt(0);
	CDPoint ptMove = GetMovePoint();
	CDPoint ptScale = GetScaleXYZ();
	CDPoint ptb =  GetBasePoint();
	double ang = GetRotateAngle();
	int cnt = g_Matrix_arr->GetSize();
	SGLMatrix44 * pMat = NULL;

	pMat = new SGLMatrix44();
	pMat->identity();
	pMat->accumTranslate(ptMove.x,ptMove.y,0);
	pMat->accumRotateZ(ang);
	pMat->accumScale(ptScale.x,ptScale.y,1.0f);
	pMat->accumTranslate(-ptb.x,-ptb.y,0);
	g_Matrix_arr->Add(pMat);
 	while(pEle)
	{
		if(!pEle->IsVisible())	// DXF 60=1 (Invisible) 제외
		{
			pEle = pEle->m_pNext;
			continue;
		}
		if(pEle->GetShapeType() == ENT_INSERT)
		{
// 2025/04/7
			if(((CInsert*)pEle)->GetBlock() != NULL)
				pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(GetRotateAngle()+Rotation),(GetBasePoint().x+cx),(GetBasePoint().y+cy));
		}
		else
			pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(GetRotateAngle()+Rotation),(GetBasePoint().x+cx),(GetBasePoint().y+cy));
		pEle = pEle->m_pNext;
	}
	delete pMat;
	g_Matrix_arr->RemoveAt(cnt);
}

void CInsert::SetBlockHeader(BLOCKHEADER * pBlock)
{
	memcpy(&m_blockHeader,pBlock,sizeof(BLOCKHEADER));
}

BOOL CInsert::ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2)
{
	CDrawLinkGroup * pGrp;
	pGrp = GetBlock()->GetHead();
	ASSERT(pGrp);
	if(pGrp->GetSize() == 0)
		return FALSE;
	else
	{
		double x1,y1,x2,y2;
		x1 = __min(m_pRect->left, pt1.x);
		y1 = __min(m_pRect->bottom, pt1.y);
		x2 = __max(m_pRect->right, pt2.x);
		y2 = __max(m_pRect->top, pt2.y);
		pt1.x = x1;
		pt1.y = y1;
		pt2.x = x2;
		pt2.y = y2;
	}
	return TRUE;
}

void CInsert::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	if(m_pBlock == NULL)
	{
		SetBlockPost();
	}

	if(m_pBlock == NULL)
		return;
//	ASSERT(m_pBlock);

	pEle = m_pBlock->GetHead()->GetAt(0);
	COLORREF rgbcolorIndi;
	int col;

		if(GetNoGenList() == 0)
		{
			if(s_bInListCompile)
			{
				// Inside parent list compile: draw immediately (no nested glNewList)
				CDPoint ptz2    = GetMovePoint();
				CDPoint ptBase2 = GetBasePoint();
				CDraw* pE2 = m_pBlock->GetHead()->GetAt(0);
				glPushMatrix();
				glTranslated(cx+ptz2.x, cy+ptz2.y, ptz2.z);
				glRotated(glGetRotateAngle(), 0.0, 0.0, 1.0);
				glScaled(GetScaleX(), GetScaleY(), 1.0);
				glTranslated(-cx, -cy, 0.0);
				glTranslated(-ptBase2.x, -ptBase2.y, ptBase2.z);
				while(pE2)
				{
					if(!pE2->IsVisible())	// DXF 60=1 (Invisible) 제외
					{
						pE2 = pE2->m_pNext;
						continue;
					}
					// BYBLOCK : 부모 INSERT 의 색, 그 외(BYLAYER 포함)는 엔티티 자신의 색
					int col2 = pE2->GetColorNo();
					COLORREF rgb2 = (col2==COLOR_BYBLOCK) ? GetColorRGB() : pE2->GetColorRGB();
					pE2->DisplaySub(pView, rgb2, pE2->GetLineType(), x,y,xScale,yScale,Rotation,cx,cy);
					pE2 = pE2->m_pNext;
				}
				glPopMatrix();
				return;
			}
			SetNoGenList(glGenLists(2));
			m_bDirty = true;
		}
		if(m_bDirty == true)
		{
			BeginList(GetNoGenList(),GL_COMPILE);
			pEle = m_pBlock->GetHead()->GetAt(0);
			CDPoint ptz = GetMovePoint();
			CDPoint ptBase = GetBasePoint();
			SGLMatrix44 * pMat;
			pMat = new SGLMatrix44();
			pMat->identity();
			pMat->accumTranslate(cx+ptz.x,cy+ptz.y,ptz.z);
			pMat->accumRotateZ(GetRotateAngle());
			pMat->accumScale(GetScaleX(),GetScaleY(),1.0f);
			pMat->accumTranslate(-cx,-cy,0);
			pMat->accumTranslate(-ptBase.x,-ptBase.y,ptBase.z);
			g_Matrix_arr->Add(pMat);

			while(pEle)
			{
				if(!pEle->IsVisible())	// DXF 60=1 (Invisible) 제외
				{
					pEle = pEle->m_pNext;
					continue;
				}
				// BYBLOCK : 부모 INSERT 의 색, 그 외(BYLAYER 포함)는 엔티티 자신의 색
				col = pEle->GetColorNo();
				if(col == COLOR_BYBLOCK)
					rgbcolorIndi = GetColorRGB();
				else
					rgbcolorIndi = pEle->GetColorRGB();

				ltype = pEle->GetLineType();
				pEle->DisplaySub(pView,rgbcolorIndi,ltype,x,y,xScale,yScale,Rotation,cx,cy);

				pEle = pEle->m_pNext;
			}
			EndList();

			BeginList(GetNoGenList()+1,GL_COMPILE);

				rgbcolorIndi = CadColor[g_Color_Select()];
				pEle = m_pBlock->GetHead()->GetAt(0);
				while(pEle)
				{
					if(!pEle->IsVisible())	// DXF 60=1 (Invisible) 제외
					{
						pEle = pEle->m_pNext;
						continue;
					}
					if(pEle->GetShapeType() == ENT_INSERT)
						((CInsert*)pEle)->DisplaySelectedColor(pView,rgbcolorIndi,ltype,x,y,xScale,yScale,Rotation,cx,cy);
					else
						pEle->DisplaySub(pView,rgbcolorIndi,ltype,x,y,xScale,yScale,Rotation,cx,cy);
					pEle = pEle->m_pNext;
				}
			EndList();
			int size = g_Matrix_arr->GetSize();
			delete pMat;
			g_Matrix_arr->RemoveAt(size-1);
			m_bDirty = false;
		}
		glCallList(GetNoGenList());
}

// -----------------------------------------------------------------------
// CInsert::Display  -  fixed for nested Insert
//
// Problems in the original code:
//   1. g_Matrix_arr accumulated parent AND child transforms -> double move
//   2. glNewList inside BeginList (parent compile) -> GL_INVALID_OPERATION
//   3. pMat deleted while child Display may still reference stack
//
// Fix: replace g_Matrix_arr / SGLMatrix44 with glPushMatrix/glPopMatrix.
//   OpenGL's own matrix stack handles nesting correctly at any depth.
//   The VS2010 (C++03) lambda workaround: the child-draw block is written
//   inline twice (once for each list), which avoids the need for a local
//   function or lambda.
// -----------------------------------------------------------------------
#if 0
void CInsert::Display(VIEW * pView, COLORREF rgbcolor, int ltype,
                      double x, double y,
                      double xScale, double yScale, double Rotation,
                      double cx, double cy)
{
	CDraw*   pEle;
	COLORREF rgbcolorIndi;
	int      col;

	if(m_pBlock == NULL)
		SetBlockPost();
	if(m_pBlock == NULL)
		return;

	CDPoint ptz    = GetMovePoint();
	CDPoint ptBase = GetBasePoint();

	// GetRotateAngle() returns radians; glRotated wants degrees
	double ang_deg = glGetRotateAngle();  //

	// Build the display lists only once and only when not already inside
	// a parent glNewList compile (OpenGL forbids nested glNewList calls).
	if(GetNoGenList() == 0 && !s_bInListCompile)
	{
		SetNoGenList(glGenLists(2));
		if(GetNoGenList() == 0)
		{
			// glGenLists failed (list name space exhausted) -> fall through
			// to immediate-mode path at the bottom.
		}
		else
		{
			m_bDirty = true;
		}
	}

	if(m_bDirty && GetNoGenList() != 0)
	{
		// ---- normal-colour list ----------------------------------------
		BeginList(GetNoGenList(), GL_COMPILE);
			glPushMatrix();
				glTranslated(cx + ptz.x, cy + ptz.y, ptz.z);
				glRotated(ang_deg, 0.0, 0.0, 1.0);
				glScaled(GetScaleX(), GetScaleY(), 1.0);
				glTranslated(-cx, -cy, 0.0);
				glTranslated(-ptBase.x, -ptBase.y, ptBase.z);

				pEle = m_pBlock->GetHead()->GetAt(0);
				while(pEle)
				{
/*					col          = pEle->GetColorNo();
					rgbcolorIndi = (col == COLOR_BYLAYER) ? GetColorRGB()
					                                       : pEle->GetColorRGB();
*/
					ltype = pEle->GetLineType();
					pEle->DisplaySub(pView, rgbcolor, ltype,
					                 x, y, xScale, yScale, Rotation, cx, cy);
					pEle = pEle->m_pNext;
				}
			glPopMatrix();
		EndList();

		// ---- selection-colour list -------------------------------------
		BeginList(GetNoGenList() + 1, GL_COMPILE);
			COLORREF selColor = CadColor[g_Color_Select()];
			glPushMatrix();
				glTranslated(cx + ptz.x, cy + ptz.y, ptz.z);
				glRotated(ang_deg, 0.0, 0.0, 1.0);
				glScaled(GetScaleX(), GetScaleY(), 1.0);
				glTranslated(-cx, -cy, 0.0);
				glTranslated(-ptBase.x, -ptBase.y, ptBase.z);

				pEle = m_pBlock->GetHead()->GetAt(0);
				while(pEle)
				{
					if(pEle->GetShapeType() == ENT_INSERT)
						((CInsert*)pEle)->DisplaySelectedColor(
							pView, selColor, ltype,
							x, y, xScale, yScale, Rotation, cx, cy);
					else
						pEle->DisplaySub(pView, selColor, ltype,
						                 x, y, xScale, yScale, Rotation, cx, cy);
					pEle = pEle->m_pNext;
				}
			glPopMatrix();
		EndList();

		m_bDirty = false;
	}

	if(GetNoGenList() != 0)
	{
		// Normal path: call the compiled list.
		glSetLineType(ltype, pView->ZoomLevel);
		glCallList(GetNoGenList());
	}
	else
	{
		// Immediate-mode fallback: either inside a parent compile or
		// glGenLists failed.  Render directly using the GL matrix stack
		// so the transform is still applied correctly.
		glPushMatrix();
			glTranslated(cx + ptz.x, cy + ptz.y, ptz.z);
			glRotated(ang_deg, 0.0, 0.0, 1.0);
			glScaled(GetScaleX(), GetScaleY(), 1.0);
			glTranslated(-cx, -cy, 0.0);
			glTranslated(-ptBase.x, -ptBase.y, ptBase.z);

			pEle = m_pBlock->GetHead()->GetAt(0);
			while(pEle)
			{
				col          = pEle->GetColorNo();
				rgbcolorIndi = (col == COLOR_BYLAYER) ? GetColorRGB()
				                                       : pEle->GetColorRGB();
				ltype = pEle->GetLineType();
				pEle->DisplaySub(pView, rgbcolorIndi, ltype,
				                 x, y, xScale, yScale, Rotation, cx, cy);
				pEle = pEle->m_pNext;
			}
		glPopMatrix();
	}
}
#endif


void CInsert::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);

	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // ?????? ?? ?? ????? ???? ????
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else
		DefineDisplay();

	glFlush();

	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CInsert::SetBlockPost()
{
	m_pBlock = g_pDArray->FindBlockName(m_blockData.BlockName);
	if(m_pBlock)
	{
		SetBlock(m_pBlock);
		SetRect();
	}
	else
	{
//		AfxMessageBox(_T("CCAD_IO::dxfReadEntitiesDataFromFile type =  %s"),DxfEntityHeader.EntityType);
//    AfxMessageBox(_T(" %d = Block not found\n"),GetBlockHandle());//,m_blockData.BlockName);
	}
}

void CInsert::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	if(m_pBlock == NULL)
	{
		SetBlockPost();
	}

	if(m_pBlock == NULL)
		return;

	COLORREF rgbcolorIndi;
	int col;

	if(GetExtrusionZ() < 0)
	{
//		pMat->accumMirror_X();
	}
/*	if(GetExtrusionZ() < 0)
	{
		GLdouble m[16]=
				{-1,0,0,0,
				 0,1,0,0,
				 0,0,1,0,
				 0,0,0,1};
 			glMultMatrixd(m);
	}
	glTranslated(cx+x,cy+y,0);  // ?????
	glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
	glScaled(xScale,yScale,1.0f);
	glTranslated(-cx,-cy,0);
*/
	pEle = m_pBlock->GetHead()->GetAt(0);
	CDPoint ptz = GetMovePoint();
	SGLMatrix44 * pMat;
	pMat = new SGLMatrix44();
	pMat->identity();
	pMat->accumTranslate(cx+ptz.x,cy+ptz.y,ptz.z);
	pMat->accumRotateZ(GetRotateAngle());
	pMat->accumScale(GetScaleX(),GetScaleY(),1.0f);
	pMat->accumTranslate(-cx,-cy,0);
	g_Matrix_arr->Add(pMat);

	while(pEle)
	{
		if(!pEle->IsVisible())	// DXF 60=1 (Invisible) 제외
		{
			pEle = pEle->m_pNext;
			continue;
		}
		// BYBLOCK : 부모 INSERT 의 색, 그 외(BYLAYER 포함)는 엔티티 자신의 색
		col = pEle->GetColorNo();
		if(col == COLOR_BYBLOCK)
		{
			rgbcolorIndi = GetColorRGB();
		}
		else
			rgbcolorIndi = pEle->GetColorRGB();
		ltype = pEle->GetLineType();
		pEle->DisplaySub(pView,rgbcolorIndi,ltype,x,y,xScale,yScale,Rotation,cx,cy);

		pEle = pEle->m_pNext;
	}
	int size = g_Matrix_arr->GetSize();
	delete pMat;
	g_Matrix_arr->RemoveAt(size-1);
}

void CInsert::DisplaySelectedColor(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle;
	if(m_pBlock == NULL)
	{
		SetBlockPost();
	}

	if(m_pBlock == NULL)
		return;

	if(GetExtrusionZ() < 0)
	{
//		pMat->accumMirror_X();
	}

	pEle = m_pBlock->GetHead()->GetAt(0);
	CDPoint ptz = GetMovePoint();
	SGLMatrix44 * pMat;
	pMat = new SGLMatrix44();
	pMat->identity();
	pMat->accumTranslate(cx+ptz.x,cy+ptz.y,ptz.z);
	pMat->accumRotateZ(GetRotateAngle());
	pMat->accumScale(GetScaleX(),GetScaleY(),1.0f);
	pMat->accumTranslate(-cx,-cy,0);
	g_Matrix_arr->Add(pMat);

	while(pEle)
	{
		if(!pEle->IsVisible())	// DXF 60=1 (Invisible) 제외
		{
			pEle = pEle->m_pNext;
			continue;
		}
		ltype = pEle->GetLineType();
		if(pEle->GetShapeType() == ENT_INSERT)
			((CInsert*)pEle)->DisplaySelectedColor(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		else
			pEle->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		pEle = pEle->m_pNext;
	}
	int size = g_Matrix_arr->GetSize();
	delete pMat;
	g_Matrix_arr->RemoveAt(size-1);
}


void CInsert::DefineDisplay(double scale,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
/*		CDPoint ptMove =  GetMovePoint();
		CDPoint ptScale = GetScaleXYZ();
		CDPoint ptBase =  GetBasePoint();

	glPushMatrix();
		double ang = glGetRotateAngle();
		glTranslated(cx+ptMove.x,cy+ptMove.y,0);
		glRotated(Rotation+ang,0,0,1);		//haven,t yet found out any other method
		glScaled(xScale,yScale,1.0f);
		glTranslated(-ptBase.x,-ptBase.y,0);
		if(GetSelected() == FALSE)
			glCallList(m_ngenList);
		else
			glCallList(m_ngenList+1);
	glPopMatrix();
*/

	if(GetSelected() == FALSE)
			glCallList(GetNoGenList());
		else
			glCallList(GetNoGenList()+1);

}

void CInsert::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
// Draw Text
	CDraw * pEle;
	pEle = m_pBlock->GetHead()->GetAt(0);
	CDPoint ptMove = GetMovePoint();
	CDPoint ptScale = GetScaleXYZ();
	COLORREF col;
	int ltype2;
	while(pEle)
	{
		if(!pEle->IsVisible())	// DXF 60=1 (Invisible) 제외
		{
			pEle = pEle->m_pNext;
			continue;
		}
		if(rgbcolor == 0)
			col = 0;
		else
			col = pEle->GetColorRGB();
		ltype2 = pEle->GetLineType();
		pEle->PlotEntity(pView,hdc,col,ltype2,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(GetRotateAngle()+Rotation),(GetBasePoint().x+cx),(GetBasePoint().y+cy));
		pEle = pEle->m_pNext;
	}
/*
	while(pEle)
	{
		if(isBlockViewable(pEle,pView))
		{
			if(rgbcolor == 0)
				col = 0;
			else
				col = pEle->GetColorRGB();
			pEle->PlotEntity(pView,hdc,col,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(GetRotateAngle()+Rotation),(GetBasePoint().x+cx),(GetBasePoint().y+cy));
		}
		pEle = pEle->m_pNext;
	}
*/
}

BOOL CInsert::Chain(CCl_Group * pClGrp,VIEW * pView,CDraw * pDraw,CDPoint ptStart,CDPoint ptSelect,CPtrArray * pArrSel)
{
	BOOL rt = TRUE;
	CDPoint ptMoveStart,ptMoveSel,ptMove,ptScale,ptReal;
	CDraw * pEntFirst;
	double RotateAng,tol;
	ptMove = GetMovePoint();
	RotateAng = GetRotateAngle();
	ptScale = GetScaleXYZ();

	ptMoveStart = ptStart;
	ptMoveStart = ptMoveStart.Rotate(ptMove,-RotateAng);
	ptMoveStart -= ptMove;

	ptMoveSel = ptSelect;
	ptMoveSel = ptMoveSel.Rotate(ptMove,-RotateAng);
	ptMoveSel -= ptMove;

	pEntFirst = m_pBlock->GetHead()->FindItemAll(FIND_NEAR,SEL_ENT_CL_COLOSE_SECOND,pView,ptMoveSel,ptReal,tol);
	if((pEntFirst->GetShapeTypeBits() & SEL_ENT_CL_POLYGON) > 0)
	{
		if(pEntFirst->GetShapeTypeBits() == MY_POLYLINE)
			rt = ((CPolyLine*)pEntFirst)->Chain(pClGrp,ptMoveStart,ptMoveSel);
	}
	else
	{
//		rt = m_pBlock->GetHead()->ChainElement(GetColorNo(),pClGrp,ptStart,ptMoveSel,pEntFirst,NULL,pArrSel);
//		ptNear = GetFirstAndEndCloseCut(pCl->GetCondition()->GetTurnType(),ptStart,pDraw2nd);
//		rt = m_pBlock->GetHead()->ChainElement(color,pCl,ptNear,m_ptFar,m_ptEnd,m_pHeadStart,m_pHeadEnd,pDraw2nd,&m_ArrSel);
		pEntFirst->SetSelected(0);
	}

	pClGrp->Rotate(GetBasePoint().x,GetBasePoint().y,RotateAng,TRUE);
	pClGrp->Move(ptMove.x,ptMove.y,TRUE);
	return rt;
}

void CInsert::SetDataParam(CInsert * pIns)
{
	SetBlock(pIns->m_pBlock);
	m_blockData.Point0.x = pIns->m_blockData.Point0.x;
	m_blockData.Point0.y = pIns->m_blockData.Point0.y;
	m_blockData.XScale = pIns->m_blockData.XScale;
	m_blockData.YScale = pIns->m_blockData.YScale;
	m_blockData.ZScale = pIns->m_blockData.ZScale;
	m_blockData.RotationAngle = pIns->m_blockData.RotationAngle;
	m_blockData.BlockHeaderObjhandle = pIns->m_pBlock->GetBlockHandle();
}

BOOL CInsert::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("INSERT"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbBlockReference"));
	_ftprintf( pFile, _T("%d\n%s\n"), 2, m_blockHeader.Name);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, GetMovePoint().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, GetMovePoint().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, GetMovePoint().z);
	if(m_blockData.XScale != 1)
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 41, m_blockData.XScale);
	if(m_blockData.YScale != 1)
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 42, m_blockData.YScale);
	if(m_blockData.ZScale != 1)
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 43, m_blockData.ZScale);
	if(m_blockData.RotationAngle != 0)
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 50, m_blockData.RotationAngle);
	return TRUE;
}

CDraw * CInsert::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CInsert();
	pDraw->Duplicate(this);
	return pDraw;
}

void CInsert::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	SetDataParam((CInsert*)pDraw);
//	SetData();
}


/*	if(pEntFirst->GetShapeType() == ENT_INSERT)
	{
		do{
		double tol;
		CDPoint ptReal;
		CDrawLinkProperty * pBlock;
		ptMove = ((CInsert*)pEntFirst)->GetMovePoint();
		RotateAng = ((CInsert*)pEntFirst)->GetRotateAngle();
		ptScale = ((CInsert*)pEntFirst)->GetScaleXYZ();
		pBlock = m_pDArray->FindBlockHandle(((CInsert*)pEntFirst)->GetBlockHandle());
		pt = ptPick;
		pt = pt.Rotate(((CInsert*)pEntFirst)->GetMovePoint(),-((CInsert*)pEntFirst)->GetRotateAngle());
		pt -= ((CInsert*)pEntFirst)->GetMovePoint();

		pEntFirst = pBlock->GetHead()->FindItemAll(FIND_NEAR,SEL_ENT_CL_COLOSE_SECOND,m_pView,pt,ptReal,tol);
		}while(pEntFirst->GetShapeType() == ENT_INSERT);
	}
	*/

BOOL CInsert::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	BOOL rt = FALSE;
	CDPoint ip;
	if(DetectRectIn(min,max) == TRUE)
		return TRUE;
	CPtrList pArr;
	CDPoint pt1,pt2,ptint;
	pt1 = min - GetMovePoint();
	pt2 = max - GetMovePoint();
	GetBlock()->GetHead()->FindItemRect(MY_MASK_ALL,NULL,pt1,pt2,1,MK_CONTROL,&pArr);
	if(pArr.GetSize() > 0)
		rt = TRUE;

	return rt;
}

BOOL CInsert::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("INSERT"));
    dxfSaveHeaderAC1014(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%s\n"), 2, m_blockHeader.Name);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, GetMovePoint().x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, GetMovePoint().y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 30, GetMovePoint().z);
    if(m_blockData.XScale != 1)
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 41, m_blockData.XScale);
    if(m_blockData.YScale != 1)
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 42, m_blockData.YScale);
    if(m_blockData.ZScale != 1)
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 43, m_blockData.ZScale);
    if(m_blockData.RotationAngle != 0)
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 50, m_blockData.RotationAngle);
    return TRUE;
}