
#include "stdafx.h"
#include "global_draw.h"
#include "draw.h"

#include "line.h"

#include "circle.h"
#include "arc.h"
#include "polyline.h"
#include "drawpattern.h"
#include "WireSetInfor.h"

#include "resource.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
/////////////////////////////////////////////////////////////////////////////
// CLine 
/////////////////////////////////////////////////////////////////////////////


IMPLEMENT_SERIAL(CLine,CObject,1)
CLine::CLine() : CDraw()
{
	m_pt = CDPoint(0,0);			
	SetShapeType(ENT_LINE);
}

CLine::CLine(CDPoint pt1,CDPoint pt2,BOOL bdraw)
{
	SetShapeType(ENT_LINE);
	SetOriginPoint(pt1);
	m_pt = pt2;
	SetRect();
}

CLine::CLine(REALPOINT * pt1,REALPOINT * pt2)
{
	SetShapeType(ENT_LINE);
	SetRealPoint(pt1,pt2);
}

CLine::CLine(PENTLINE pLine)
{
//	glDrawBuffer(GL_BACK);
//	m_ngenList = glGenLists(2);
	SetShapeType(ENT_LINE);
	m_ptOrigin = &pLine->Point0;
	m_pt = &pLine->Point1;
	SetRect();
}

CLine::CLine(int color,int layer, CDPoint pt1,CDPoint pt2,BOOL bDraw)
{
	SetShapeType(ENT_LINE);
	SetOriginPoint(pt1);
	m_pt = pt2;
	SetLayer(layer);
	SetColor(color);
	SetRect();
}

CLine::CLine(int color,int layer, CDPoint pt1,double ang,double rad,BOOL bDraw)
{
	SetShapeType(ENT_LINE);
	SetOriginPoint(pt1);
	m_pt = GetOriginPoint().Rotate(ang,rad);
	SetLayer(layer);
	SetColor(color);
	SetRect();
}


CLine::CLine(VIEW * pView,CDPoint pt1,CDPoint pt2,BOOL bDraw)
{
	SetShapeType(ENT_LINE);
	SetOriginPoint(pt1);
	m_pt = pt2;
	SetProperty(pView);
	SetRect();
}

CLine::CLine(int color,int layer, int ltype,double wdt,CDPoint pt1,CDPoint pt2,BOOL bDraw)
{
	SetShapeType(ENT_LINE);
	SetOriginPoint(pt1);
	m_pt = pt2;
	SetLayer(layer);
	SetColor(color);
	SetLineType(ltype);
	m_Header.Thickness = wdt;
	SetRect();
}

void CLine::Set(int col,int layer, CDPoint pt1,CDPoint pt2)
{
	SetShapeType(ENT_LINE);
	SetOriginPoint(pt1);
	m_pt = pt2;
	SetColor(col);
	SetLayer(layer);
	SetRect();
}


CLine::~CLine()
{
}
/////////////////////////////////////////////////////////////////////////////
// CLine serialization

void CLine::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{
		ar << GetEndPoint().x << GetEndPoint().y << GetEndPoint().z;
	}
	else
	{
		// TODO: add loading code here
		ar >> m_pt.x >> m_pt.y >> m_pt.z;
	}
}

BOOL CLine::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("LINE"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbLine"));
	// Line Type
//	if(GetLineType()>0)
//		result &= dxfWriteParamString(hDxf, 6, pDxf->Write.CurrentLine);
	// x1
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, GetPoint().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, GetPoint().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, GetPoint().z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 11, GetPoint(FALSE).x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 21, GetPoint(FALSE).y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 31, GetPoint(FALSE).z);
	return TRUE;
}

void CLine::SetRect()
{
	m_pRect->top = __max(GetOriginPoint().y, m_pt.y);
	m_pRect->left = __min(GetOriginPoint().x, m_pt.x);
	m_pRect->bottom = __min(GetOriginPoint().y, m_pt.y);
	m_pRect->right = __max(GetOriginPoint().x, m_pt.x);
}

void CLine::Set_Z_Position(double zval)
{
	m_ptOrigin.z = zval;
	m_pt.z = zval;
}

CDPoint CLine::GetStartPoint()
{
	return GetOriginPoint();
}

CDPoint CLine::GetEndPoint()
{
	return m_pt;
}

CDPoint CLine::GetEndPoint(CDPoint pt)
{
	return m_pt + pt;
}

UINT CLine::GetShapeTypeBits()
{
	return MY_LINE;
}


void CLine::EyeCoordi(double ex, double ey, double ez)
{
	CDPoint pt,ptVec;
	double fTheta,fPhi;

//	ptVec = CDPoint(ex,ey,ez);
//	fTheta = atan(ey/ex);
//	fPhi = acos(ez/GetLength3DBase(ptVec));
	if((ex == 0.) && (ey == 0.))
		fTheta = -PI / 2.;
	else
		fTheta = atan(ey/ex);
	fPhi = acos(ez/sqrt((ex*ex)+(ey*ey)+(ez*ez)));
	pt = _EyeCoordi(-fTheta,-fPhi,GetOriginPoint());
	pt.z = 0.;
	SetOriginPoint(pt);

	pt = _EyeCoordi(-fTheta,-fPhi,GetEndPoint());
	pt.z = 0.;
	SetEndPoint(pt);
}

void CLine::SetEndPoint(CDPoint pt)
{
	m_pt = pt;
}

void CLine::SetDataPoint(CDPoint * pt1,CDPoint * pt2)
{
	SetOriginPoint(*pt1);
	SetEndPoint(*pt2);
}

CDraw * CLine::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CLine();
	pDraw->Duplicate(this);
	return pDraw;
}

void CLine::SwapData()
{
	SwapPoint();
}
void CLine::SwapPoint()
{
	CDPoint pt;
	pt = GetOriginPoint();
	SetOriginPoint(m_pt);
	m_pt = pt;
}
double CLine::Magnetic_FollowLine_Arc(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove)
{
	BOOL bint;
	int no;
	CDPoint ptInt;
	double lng = 1.e10;
	ELEMENT ele;
	bint = pFollowMove->Intersection(pArray,ptbase,ptInt,ele);
	lng = ptbase.Length(ptInt);
	ptMove = ptInt - ptbase;
	return lng;
}
double CLine::Magnetic_FollowLine_Line(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove)
{
	BOOL bint;
	int no;
	CDPoint ptm,ptb,ptold_b,ptInt;
	double lng = 1.e10;
	ELEMENT ele;
	if((pArray->GetShapeType() == ENT_ARC) || (pArray->GetShapeType() == ENT_CIRCLE))
	{
		this->IsPerpendicular(pArray,ptb,lng,no);
		if(no == NEARPOINT_CENTER)
		{//직선의 중간이 원호와 가까울때 
#ifdef _DEBUG
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//				ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
				ptold_b = ptbase;
				ptInt = ptbase;;
				ptbase = ptb;
				double l;
				CDraw * pTar;
				l = pArray->GetOriginPoint().Length(ptbase);
				l -= ((CArc*)pArray)->GetRadius();
				pTar = this->Offset(pArray->GetOriginPoint(),l);
				ptm = ptbase - ptInt;
				pFollowMove->Move(ptm);
				bint = pFollowMove->Intersection(pTar,ptInt,ptInt,ele);
#ifdef _DEBUG
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				pTar->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
			lng = ptbase.Length(ptInt);
			ptMove = ptInt - ptbase;
			pFollowMove->Move(-ptm.x,-ptm.y);
			ptbase = ptold_b;
			delete pTar;
#ifdef _DEBUG
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,0,255));
//				ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
			}
		else
		{
			bint = pFollowMove->Intersection(pArray,ptbase,ptInt,ele);
			lng = ptbase.Length(ptInt);
			ptMove = ptInt - ptbase;
		}
	}
	else
	{ // 배열이 직선 끝점으로 검색
		pFollowMove->Intersection(pArray,ptbase,ptInt,ele);
		lng = ptbase.Length(ptInt);
		ptMove = ptInt - ptbase;
#ifdef _DEBUG
	pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
	pArray->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
	ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
	ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
	}

	return lng;
}
double CLine::Magnetic_FollowLine_Line_to_Array(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove)
{
	BOOL bint;
	int no;
	CDPoint ptm,ptb,ptold_b,ptInt;
	double lng = 1.e10;
	ELEMENT ele;
	if((pArray->GetShapeType() == ENT_ARC) || (pArray->GetShapeType() == ENT_CIRCLE))
	{
		this->IsPerpendicular(pArray,ptb,lng,no);
		if(no == NEARPOINT_CENTER)
		{//직선의 중간이 원호와 가까울때 
#ifdef _DEBUG
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//				ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
				ptold_b = ptbase;
				ptInt = ptbase;;
				ptbase = ptb;
				double l;
				CDraw * pTar;
				l = pArray->GetOriginPoint().Length(ptbase);
				l -= ((CArc*)pArray)->GetRadius();
				pTar = this->Offset(pArray->GetOriginPoint(),l);
				ptm = ptbase - ptInt;
				pFollowMove->Move(ptm);
				bint = pFollowMove->Intersection(pTar,ptInt,ptInt,ele);
#ifdef _DEBUG
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				pTar->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//				ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
			lng = ptbase.Length(ptInt);
			ptMove = ptInt - ptbase;
			pFollowMove->Move(-ptm.x,-ptm.y);
			ptbase = ptold_b;
			delete pTar;
#ifdef _DEBUG
//				pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,0,255));
//				ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
			}
		else
		{
			bint = pFollowMove->Intersection(pArray,ptbase,ptInt,ele);
			lng = ptbase.Length(ptInt);
			ptMove = ptInt - ptbase;
		}
	}
	else
	{ // 배열이 직선 끝점으로 검색
		pFollowMove->Intersection(pArray,ptbase,ptInt,ele);
		lng = ptbase.Length(ptInt);
		ptMove = ptInt - ptbase;
#ifdef _DEBUG
	pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
	pArray->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
	ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
	ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
	}

	return lng;
}
/// 이동 다각형의 시,끝점에서 배열 요소를 검색 한다.
BOOL CLine::MagneticMovePolyLine(CDraw * pFollowMove,CDraw * pArray,CDPoint ptv,CDPoint & ptbase,CDPoint & ptInt)
{
	BOOL rt;
	ELEMENT ele;
	pFollowMove->Move(ptv);
#ifdef _DEBUG
//	pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//	pArray->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
#endif
	rt = pFollowMove->Intersection(pArray,ptbase,ptInt,ele);
	return rt;
}
/// 배열요소 다각형의 시,끝점에서  폴리곤을 검색 한다.
BOOL CLine::MagneticMoveArrayLine(CDraw * pFollowMove,CDraw * pArray,CDPoint ptv,CDPoint & ptbase,CDPoint & ptInt)
{
	BOOL rt;
	ELEMENT ele;
	CDPoint p1,p2;
	int i1,i2;
	double l1,l2;
	pFollowMove->Move(ptv);
	i1 = pFollowMove->Intersection(this,ptbase,p1,ele);
	if(i1 != 0)
		l1 = ptbase.Length(p1);
#ifdef _MYDEBUG
	pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
	pArray->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
	p1.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(128,0,0));
#endif

	ptv = pArray->GetPoint(FALSE) - ptbase;
	ptbase += ptv;
	pFollowMove->Move(ptv);
	i2 = pFollowMove->Intersection(this,ptbase,p2,ele);
	if(i2 != 0)
		l2 = ptbase.Length(p2);
#ifdef _MYDEBUG
	pFollowMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
	ptbase.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
	p1.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
	p2.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
	rt = TRUE;
	if((i1 != 0) && (i2 != 0))
	{
		if(l1 < l2)
		{
			ptbase -= ptv;
			pFollowMove->Move(-ptv.x,-ptv.y);
			ptInt = p1;
		}
		else
		{
			ptInt = p2;
		}
	} else if(i1 != 0)
	{
		ptbase -= ptv;
		pFollowMove->Move(-ptv.x,-ptv.y);
		ptInt = p1;
	}
	else if(i2 != 0)
	{
		ptInt = p2;
	}
	else
	{
		rt = FALSE;
	}
	if(rt == TRUE)
	{
#ifdef _MYDEBUG
//		ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif

		rt = this->IsPtOn(ptInt);
	}
	return rt;
}
CDraw * CLine::Create_ClEle(CDPoint pt,bool bstart)
{
	CDraw * pDraw;
	pDraw = CreateEle();
	if(bstart == true)
		pDraw->SetPoint(pt);
	else
		pDraw->SetPoint(pt,false);
	return pDraw;
}

CDraw * CLine::Create_ClEle()
{
	CDraw * pDraw;
	pDraw = CreateEle();
	pDraw->Duplicate(this);
	return pDraw;
}

CDraw * CLine::CopyAndRepleace(CDPoint pt1,CDPoint pt2)
{
	CLine * pDraw;
	pDraw = new CLine();
	pDraw->Duplicate(this);
	pDraw->SetDataPoint(&pt1,&pt2);
	if(pDraw->GetLength() < ZERO)
	{
		delete pDraw;
		pDraw = NULL;
	}
	return pDraw;
}

void CLine::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	m_pt = ((CLine*)pDraw)->m_pt;
}

void CLine::operator=(CDraw & pDraw)
{
	Duplicate(&pDraw);
	return;
}					

BOOL CLine::ApplyExtrusionLine()
{
	double ext[3];
	memcpy(ext,m_Header.ExtrusionDirection,sizeof(ext));
  if (Vec3IsDefault(ext)) return true;
  double Ax[3], Ay[3];
  ArbitraryAxis(m_Header.ExtrusionDirection, Ax, Ay);

  double wx, wy, wz;
  // Transform Point0
  wx = m_ptOrigin.x*Ax[0] + m_ptOrigin.y*Ay[0] + m_ptOrigin.z*ext[0];
  wy = m_ptOrigin.x*Ax[1] + m_ptOrigin.y*Ay[1] + m_ptOrigin.z*ext[1];
  wz = m_ptOrigin.x*Ax[2] + m_ptOrigin.y*Ay[2] + m_ptOrigin.z*ext[2];
  m_ptOrigin.x = wx; m_ptOrigin.y = wy; m_ptOrigin.z = wz;

  // Transform Point1
  wx = m_pt.x*Ax[0] + m_pt.y*Ay[0] + m_pt.z*ext[0];
  wy = m_pt.x*Ax[1] + m_pt.y*Ay[1] + m_pt.z*ext[1];
  wz = m_pt.x*Ax[2] + m_pt.y*Ay[2] + m_pt.z*ext[2];
  m_pt.x = wx; m_pt.y = wy; m_pt.z = wz;
	return TRUE;
}

BOOL CLine::Extrusion(double * pExt)
{
	return ApplyExtrusionLine();
}

double CLine::GetWeightCenter(double & cx,double & cy)
{
	double x1,x2,y1,y2,factor;
	x1 = GetPoint().x;
	y1 = GetPoint().y;
	x2 = GetPoint(FALSE).x;
	y2 = GetPoint(FALSE).y;

		factor = ((x1 * y2) - (x2 * y1));
//		area += x1 * y2;
//		area -= y1 * x2;
//		cx += (x1 + x2) * factor;
//		cy += (y1 + y2) * factor;
		cx = (x1 + x2) * factor;
		cy = (y1 + y2) * factor;
		return factor;
}

void CLine::Mirror(CDPoint pt1,CDPoint pt2)
{
	SetOriginPoint(GetOriginPoint().Mirror(pt1,pt2));
	m_pt = GetEndPoint().Mirror(pt1,pt2);
}

void CLine::Duplicate(ELEMENT & ele)
{
	ele.style = ENT_LINE;
	ele.Strp = GetOriginPoint();
	ele.Endp = GetEndPoint();
}

void CLine::SetBlockScale(double mx,double my,double xs,double ys,double zs,double rot)
{
//	SetOriginPoint(GetOriginPoint().Scale(mx,my,0,xs,ys,zs));
//	m_pt = m_pt.Scale(mx,my,0,xs,ys,zs);
	_Scale(GetOriginPoint(),mx,my,0,xs,ys,zs);
	_Scale(m_pt,mx,my,0,xs,ys,zs);
	SetOriginPoint(GetOriginPoint().Rotate(CDPoint(mx,my,0),rot*PI/180.));
	m_pt = m_pt.Rotate(CDPoint(mx,my,0),rot*PI/180.);
}


void CLine::Scale(double mx,double my,double mz,double sx,double sy,double sz)
{
	if(sx == 0.)
	  sx = 1.;
	if(sy == 0.)
	  sy = 1.;
	if(sz == 0.)
	  sz = 1.;
	_Scale(GetOriginPoint(),mx,my,mz,sx,sy,sz);
	_Scale(m_pt,mx,my,mz,sx,sy,sz);
}
void CLine::Translation(double tx,double ty,double tz)
{
	_Translation(GetOriginPoint(),tx,ty,tz);
	_Translation(m_pt,tx,ty,tz);
}
void CLine::Rotate_Z(double mx,double my,double ang,BOOL bDEC)
{
	if(ang == 0.)
	  return;
	double a = ang;
	if(bDEC)
		a = ang * PI_RAD;

	_Rotate_Z(GetOriginPoint(),mx,my,a);
	_Rotate_Z(m_pt,mx,my,a);
}

void CLine::Move(double x,double y,double z)
{
	SetOriginPoint(GetOriginPoint().Move(x,y,z));
	m_pt = m_pt.Move(x,y,z);
}

void CLine::Move(CDPoint pt)
{
	SetOriginPoint(GetOriginPoint().Move(pt.x,pt.y));
	m_pt = m_pt.Move(pt.x,pt.y);
}

void CLine::Translate(double x, double y, double xScale, double yScale, double Rotation,double cx,double cy,int Xmirror,int Ymirror)
{
	ConvertMatrix(m_ptOrigin,m_ptOrigin.x,m_ptOrigin.y,m_ptOrigin.z);
	ConvertMatrix(m_pt,m_pt.x,m_pt.y,m_pt.z);
}

void CLine::TrimByTangent(double ang,CDPoint ptint,BOOL rvs,BOOL bFirst)
{
	double sa,ea;
	sa = GetAngle(TRUE);
	ea = GetAngle(FALSE);
	sa -= ang;
	ea -= ang;
	if(rvs == FALSE)
	{
		if(bFirst == TRUE)
		{
			if(fabs(sa) < fabs(ea))
				SetEndPoint(ptint);
			else
				SetOriginPoint(ptint);
		}
		else
		{
			if(fabs(sa) < fabs(ea))
				SetOriginPoint(ptint);
			else
				SetEndPoint(ptint);
		}
	}
	else
	{
		if(bFirst == FALSE)
		{
			if(fabs(sa) < fabs(ea))
				SetEndPoint(ptint);
			else
				SetOriginPoint(ptint);
		}
		else
		{
			if(fabs(sa) < fabs(ea))
				SetOriginPoint(ptint);
			else
				SetEndPoint(ptint);
		}
	}
}

void CLine::DuplicateTrim(CDraw * pDraw,CDPoint ptClick,CDPoint ptInt,CDPoint ptCen)
{
	Duplicate(pDraw);
	double lng;
#ifdef _DEBUG
//ptClick.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif

	IsPtOnLine(ptClick,ptClick,lng);
#ifdef _DEBUG
//ptClick.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
//ptCen.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
#endif
	double ang = GetAngle();
	double angi = ptClick.Angle(ptInt);
//	double angi = ptClick.Angle(ptCen);
	if(fabs(ang - (PI + PI)) < 1e-3)
		ang = 0;
	if(fabs(angi - (PI + PI)) < 1e-3)
		angi = 0;
	if((fabs(ang-angi) < 0.1))
		m_pt = ptInt;
	else
		SetOriginPoint(ptInt);
	SetRect();
}
BOOL CLine::IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt)
{
	BOOL rt = FALSE;;
	ELEMENT ele;
	int ii;
	ii = Intersection(pDraw,ptPick,ptInt,ele);
	if(ii != 0)
	{
		rt = (pDraw->IsPtOn(ptInt) & IsPtOn(ptInt));
		if(rt == FALSE)
		{
			rt = (pDraw->IsPtOn(ele.Strp) & IsPtOn(ele.Strp));
			if(rt == TRUE)
			{
				ptInt = ele.Strp;
			}
			else
			{
				rt = (pDraw->IsPtOn(ele.Endp) & IsPtOn(ele.Endp));
				if(rt == TRUE)
				{
					ptInt = ele.Strp;
				}
			}
		}
	}
	return rt;
}


int CLine::Intersection(ELEMENT * pTar,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	CDPoint ptint2;
	switch(pTar->style)
	{
	  case ENT_LINE:
		{
			rt = ele.no = L2LInt(GetOriginPoint(),m_pt,pTar->Strp,pTar->Endp,	ele.Strp);
			if(ele.no == 0)
			{
				if(ptPick.Length(this->GetPoint()) < (ptPick.Length(this->GetPoint(FALSE))))
				{
					ptInt = this->GetPoint();
					ele.Strp = this->GetPoint();
					ele.Endp = this->GetPoint();
				}
				else
				{
					ptInt = this->GetPoint(FALSE);
					ele.Strp = this->GetPoint(FALSE);
					ele.Endp = this->GetPoint(FALSE);
				}
			}
			else
			{
				ptInt = ele.Strp;
				ele.Endp = ele.Strp;
			}
		}break;
		case ENT_ARC:
		{
 			rt = ele.no = IntSL2C(GetOriginPoint(), GetEndPoint(), pTar->Strp, pTar->r,ele.Strp,ele.Endp);
			if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))
				ptInt = ele.Strp;
			else
				ptInt = ele.Endp;
		}break;
	  case ENT_CIRCLE:
		{
 			rt = ele.no = IntSL2C(GetOriginPoint(), GetEndPoint(), pTar->Strp, fabs(pTar->r),ele.Strp,ele.Endp);
			if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))
				ptInt = ele.Strp;
			else
				ptInt = ele.Endp;
		}break;
		default : rt=0; break;
	}
	return rt;
}

// Functor: compare two points by squared distance to a stored reference point.
// Holds pt internally -> no global state, thread-safe.
struct DistToRefLess {
    CDPoint ref;
    DistToRefLess(const CDPoint& r) : ref(r) {}
    bool operator()(const CDPoint& a, const CDPoint& b) const {
        double dax = a.x - ref.x, day = a.y - ref.y;
        double dbx = b.x - ref.x, dby = b.y - ref.y;
        return (dax * dax + day * day) < (dbx * dbx + dby * dby);
    }
};

bool CLine::GetImplicit(double& a, double& b, double& c)
{
    double dx = m_pt.x - m_ptOrigin.x;
    double dy = m_pt.y - m_ptOrigin.y;
    double len = sqrt(dx * dx + dy * dy);
    if (len < 1e-12) return false;   // degenerate: two points coincide
    // normal = (-dy, dx) normalized
    a = -dy / len;
    b =  dx / len;
    c = -(a * m_ptOrigin.x + b * m_ptOrigin.y);
    return true;
}
/*	const {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double len = sqrt(dx * dx + dy * dy);
    if (len < 1e-12) return false;   // degenerate: two points coincide
    // normal = (-dy, dx) normalized
    a = -dy / len;
    b =  dx / len;
    c = -(a * p1.x + b * p1.y);
    return true;
*/
int CLine::SolveCircleCenterPointLineRadius(const CDPoint & ptPick,const CDPoint & pt,double r,std::vector<CDPoint>& centers)
{
  if (r <= 1e-12) return 0;

  double a, b, c;
	if(!GetImplicit(a,b,c)) return 0;

  double D = a * pt.x + b * pt.y + c;      // signed dist pt -> line

  for (int is = 0; is < 2; ++is) 
	{
      double s = (is == 0) ? 1.0 : -1.0;
      double d = D - s * r;                // signed dist pt -> offset line
      if (fabs(d) > r + 1e-9) continue;

      // Foot of perpendicular from pt onto offset line
      double fx = pt.x - d * a;
      double fy = pt.y - d * b;

      // Slide along line direction by h = sqrt(r^2 - d^2)
      double h2 = r * r - d * d;
      double h = (h2 > 0.0) ? sqrt(h2) : 0.0;
      double tx = -b, ty = a;              // direction along the line

      int cnt = (h > 1e-9) ? 2 : 1;
      for (int k = 0; k < cnt; ++k) 
			{
          double sign = (k == 0) ? 1.0 : -1.0;
          CDPoint pc;
          pc.x = fx + sign * h * tx;
          pc.y = fy + sign * h * ty;
          centers.push_back(pc);
      }
	  }

	  if (centers.size() > 1) 
		{
      std::sort(centers.begin(), centers.end(), DistToRefLess(ptPick));
    }

  return (int)centers.size();
}

int CLine::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	CDPoint ptint2;
	switch(pDraw->GetShapeType())
	{
	  case ENT_LINE:
		{
			rt = ele.no = L2LInt(GetOriginPoint(),m_pt,pDraw->GetOriginPoint(),((CLine*)pDraw)->GetEndPoint(),	ele.Strp);
			if(ele.no == 0)
			{
				if(ptPick.Length(this->GetPoint()) < (ptPick.Length(this->GetPoint(FALSE))))
				{
					ptInt = this->GetPoint();
					ele.Strp = this->GetPoint();
					ele.Endp = this->GetPoint();
				}
				else
				{
					ptInt = this->GetPoint(FALSE);
					ele.Strp = this->GetPoint(FALSE);
					ele.Endp = this->GetPoint(FALSE);
				}
			}
			else
			{
				ptInt = ele.Strp;
				ele.Endp = ele.Strp;
			}
		}break;
		case ENT_ARC:
		{
 			ele.no = IntSL2C(GetOriginPoint(), GetEndPoint(), ((CArc*)pDraw)->GetCenterPoint(), 
				fabs(((CArc*)pDraw)->GetRadius()),ele.Strp,ele.Endp);
			BOOL b1 = pDraw->IsPtOn(ele.Strp);
			BOOL b2 = pDraw->IsPtOn(ele.Endp);
			if(b1 && b2)
			{
				rt = TRUE;
				if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))
					ptInt = ele.Strp;
				else
					ptInt = ele.Endp;
			}
			else if(b1 == TRUE)
			{
				rt = TRUE;
				ptInt = ele.Strp;
			}
			else if(b2 == TRUE)
			{
				rt = TRUE;
				ptInt = ele.Endp;
			}
			else
			{
				rt = FALSE;
				if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))
					ptInt = ele.Strp;
				else
					ptInt = ele.Endp;
			}
		}break;
	  case ENT_CIRCLE:
		{
 			ele.no = IntSL2C(GetOriginPoint(), GetEndPoint(), ((CCircle*)pDraw)->GetCenterPoint(), fabs(((CCircle*)pDraw)->GetRadius()),ele.Strp,ele.Endp);
			if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))
				ptInt = ele.Strp;
			else
				ptInt = ele.Endp;
			if(ele.no != 0)
				rt = TRUE;
		}break;
		case ENT_POLYLINE:
		case ENT_LWPOLYLINE:
	  case ENT_SPLINE:
		case ENT_ELLIPSE:
	  case ENT_RECT:
		{
			rt = pDraw->Intersection(this,ptPick,ptInt,ele);
		}break;
		default : rt=0; break;
	}
	return rt;
}


CDPoint CLine::IntersectTrim(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
// iNo = 0 맡나지 않는다.
//       1  시작점 
//	     2  끝점
	double angInt,ang1st;
	CDPoint ptInt = CDPoint(0.,0.);
	CDPoint ptInt1,ptInt2;
	ELEMENT ele;
	int intMode;
	iNo = 0;
	lngInt = 1e7;
	int intNo = Intersection(pDraw,ptPick,ptInt,ele);
	if(intNo == 0)
	{
		if(bNear)
		{
			if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))
				ptInt = ele.Strp;
			else
				ptInt = ele.Endp;
		}
		else
		{
			if(ptPick.Length(ele.Strp) > ptPick.Length(ele.Endp))
				ptInt = ele.Strp;
			else
				ptInt = ele.Endp;
		}
		return ptInt;
	}
#ifdef _DEBUG
		ptInt.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
	BOOL bint1,bint2;
	bint1 = bint2 = FALSE;
	bint1 = (IsPtCrossOn(ele.Strp) & pDraw->IsPtOnTrim(ele.Strp,TRIM_TOL));
	bint2 = (IsPtCrossOn(ele.Endp) & pDraw->IsPtOnTrim(ele.Endp,TRIM_TOL));
// 두 요소의 위에 있을때 
	if(bint1 && bint2)
	{
		switch(pDraw->GetShapeType())
		{
			case ENT_LINE:
			{
				angInt = ptPick.Angle_Zero(ptInt);

				ang1st = m_pt.Angle_Zero(m_ptOrigin);
				if(fabs(angInt-ang1st) < 0.1)
					iNo = DIR_TO_START;
				else
						iNo = DIR_TO_END;
			}break;
			case ENT_CIRCLE:
			case ENT_ARC:
			{
				if(ptPick.Length(pDraw->GetOriginPoint()) < pDraw->GetRadius())
				{
					iNo = DIR_TO_BOTH;   // 마우스 위치가 교점 사이에 있을때
/*					if(bNear)
					{
						if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))  // 마우스와 가까운점을 교점으로 한다.
							ptInt = ele.Strp;
						else
							ptInt = ele.Endp;
					}
					else
					{
						if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))  // 마우스와 가까운점을 교점으로 한다.
							ptInt = ele.Endp;
						else
							ptInt = ele.Strp;
					}
*/
					double a1 = m_ptOrigin.Angle_Zero(m_pt);
					double a2 = ptPick.Angle_Zero(ele.Strp);
					if(bNear)
					{
						if(fabs(a1-a2) < 0.1)
							ptInt = ele.Strp;
						else
							ptInt = ele.Endp;
					}
					else
					{
						if(fabs(a1-a2) < 0.1)
							ptInt = ele.Endp;
						else
							ptInt = ele.Strp;
					}
				}
				else
				{  // 마우스 위치가 밖에 있을때
						if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))  // 마우스와 가까운점을 교점으로 한다.
							ptInt = ele.Strp;
						else
							ptInt = ele.Endp;

						double angPick = ptPick.Angle_Zero(ele.Strp);
						double ang = m_pt.Angle_Zero(m_ptOrigin);
						if(fabs(angPick - ang) < 0.1)
							iNo = DIR_TO_START;
						else 
							iNo = DIR_TO_END;
				}
			}break;
		}
		lngInt = ptPick.Length(ptInt);
	}
	else if(bint1)
	{
		ptInt = ele.Strp;
		angInt = ptPick.Angle_Zero(ptInt);
		ang1st = m_pt.Angle_Zero(m_ptOrigin);
		if(fabs(angInt-ang1st) < 0.1)
			iNo = DIR_TO_START;
		else 
			iNo = DIR_TO_END;
	}
	else if(bint2)
	{
		ptInt = ele.Endp;
		angInt = ptPick.Angle_Zero(ptInt);
		ang1st = m_pt.Angle_Zero(m_ptOrigin);
		if(fabs(angInt-ang1st) < 0.1)
			iNo = DIR_TO_START;
		else 
			iNo = DIR_TO_END;
	}

	lngInt = ptPick.Length(ptInt);
	return ptInt;
}

BOOL CLine::IntersectExtend(BOOL st,double ang, CDraw * pDraw ,CDPoint ptPick,CDPoint & ptint, double & lngInt)
{
	BOOL rt,rt1,rt2;
	ELEMENT ele;
	CDPoint ptNear;
	double angint;
	int no;
	rt = FALSE;
	lngInt = 1.e7;
	no = this->Intersection(pDraw,ptPick,ptNear,ele);
	if(no == 0) return FALSE;
	switch(pDraw->GetShapeType())
	{
		case ENT_LINE:
		{
			rt1 = pDraw->IsPtOn(ele.Strp);
			if(rt1 == FALSE) return FALSE;
			rt2 = IsPtOn(ele.Strp);
			ptint = ele.Strp;
			rt = rt2 ^ 1;
			if(rt == TRUE)
			{
				lngInt = ptPick.Length(ptint);
				angint = ptPick.Angle_Zero(ptint);
				if(fabs(angint - ang) > 0.1)
					rt = FALSE;
			}
		}break;
		case ENT_CIRCLE:
		case ENT_ARC:
		{
			rt1 = pDraw->IsPtOn(ele.Strp);
			rt2 = pDraw->IsPtOn(ele.Endp);
			if(rt1 && rt2)
			{
				double a1,a2;
				a1 = ptPick.Angle_Zero(ele.Strp);
				a2 = ptPick.Angle_Zero(ele.Endp);
				if(fabs(a1-a2) < 0.1)
				{
					if(fabs(a1 - ang) > 0.1)
						return FALSE;
					else
					{
						rt = TRUE;
						if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))
						{
							ptint = ele.Strp;
						}
						else
							ptint = ele.Endp;
					}
					lngInt = ptPick.Length(ptint);
				}
				else if(fabs(a1 - ang) < 0.1)
				{
					ptint = ele.Strp;
					rt2 = this->IsPtOn(ptint);
					rt = rt2 ^ 1;
					if(rt == TRUE)
					{
						lngInt = ptPick.Length(ptint);
						angint = ptPick.Angle_Zero(ptint);
						if(fabs(angint - ang) > 0.1)
							rt = FALSE;
					}
				}
				else
				{
					ptint = ele.Endp;
					rt2 = this->IsPtOn(ptint);
					rt = rt2 ^ 1;
					if(rt == TRUE)
					{
						lngInt = ptPick.Length(ptint);
						angint = ptPick.Angle_Zero(ptint);
						if(fabs(angint - ang) > 0.1)
							rt = FALSE;
					}
				}
			}
			else if(rt1)
			{
				ptint = ele.Strp;
				rt2 = this->IsPtOn(ptint);
				rt = rt2 ^ 1;
				if(rt == TRUE)
				{
					lngInt = ptPick.Length(ptint);
					angint = ptPick.Angle_Zero(ptint);
					if(fabs(angint - ang) > 0.1)
						rt = FALSE;
				}
			}
			else if(rt2)
			{
				ptint = ele.Endp;
				rt2 = this->IsPtOn(ptint);
				rt = rt2 ^ 1;
				if(rt == TRUE)
				{
					lngInt = ptPick.Length(ptint);
					angint = ptPick.Angle_Zero(ptint);
					if(fabs(angint - ang) > 0.1)
						rt = FALSE;
				}
			}
			else
				rt = FALSE;
		}break;
	}
	return rt;
}


CDPoint CLine::Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
// iNo = 0 맡나지 않는다.
//       1  시작점 
//	     2  끝점
	double angInt,ang1st;
	CDPoint ptInt = CDPoint(0.,0.);
	CDPoint ptInt1,ptInt2;
	ELEMENT ele;
	iNo = 0;
	lngInt = 1e7;
	int intNo = Intersection(pDraw,ptPick,ptInt,ele);
	if(intNo == 0)
	{
		if(bNear)
		{
			if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))
				ptInt = ele.Strp;
			else
				ptInt = ele.Endp;
		}
		else
		{
			if(ptPick.Length(ele.Strp) > ptPick.Length(ele.Endp))
				ptInt = ele.Strp;
			else
				ptInt = ele.Endp;
		}
		return ptInt;
	}
	BOOL bint1,bint2;
	bint1 = bint2 = FALSE;
	bint1 = (pDraw->IsPtOn(ele.Strp) & IsPtOn(ele.Strp));
	bint2 = (pDraw->IsPtOn(ele.Endp) & IsPtOn(ele.Endp));
// 두 요소의 위에 있을때 
//	bint1 = pDraw->IsPtOnLine(ptInt,ptInt1,lngInt);
//	bint2 = IsPtOnLine(ptInt,ptInt2,lngInt);
	if(bint1 && bint2)
	{
		switch(pDraw->GetShapeType())
		{
			case ENT_LINE:
			{
				angInt = ptPick.Angle_Zero(ptInt);
				ang1st = GetAngle(FALSE);
				if(fabs(angInt-ang1st) < 0.1)
				{
					if(ptInt.Length(GetOriginPoint()) > 0.001)
						iNo = 1;
				}
				else
				{
					if(ptInt.Length(m_pt) > 0.001)
						iNo = 2;
				}
			}break;
			case ENT_CIRCLE:
			case ENT_ARC:
			{
				if(ptPick.Length(pDraw->GetOriginPoint()) < pDraw->GetRadius())
				{
					iNo = 3;   // 마우스 위치가 교점 사이에 있을때
					double a1 = GetAngle();
					double a2 = ptPick.Angle(ele.Strp);
					if(bNear)
					{
						if(fabs(a1-a2) < 0.1)
							ptInt = ele.Strp;
						else
							ptInt = ele.Endp;
					}
					else
					{
						if(fabs(a1-a2) < 0.1)
							ptInt = ele.Endp;
						else
							ptInt = ele.Strp;
					}
				}
				else
				{  // 마우스 위치가 밖에 있을때
						if(ptPick.Length(ele.Strp) < ptPick.Length(ele.Endp))  // 마우스와 가까운점을 교점으로 한다.
							ptInt = ele.Strp;
						else
							ptInt = ele.Endp;

						double angPick = ptPick.Angle(ele.Strp);
						double ang = GetAngle(TRUE);
						if(fabs(angPick - ang) < 0.1)
							iNo = 2;
						else 
							iNo = 1;
				}
			}break;
		}
		lngInt = ptPick.Length(ptInt);
	}
	else if(bint1 || bint2)
	{
		angInt = ptPick.Angle(ptInt);
		ang1st = GetAngle(FALSE);
		if(fabs(angInt-ang1st) < 0.1)
		{
			if(ptInt.Length(m_ptOrigin) > 0.001)
				iNo = 1;
		}
		else
		{
			if(ptInt.Length(m_pt) > 0.001)
				iNo = 2;
		}
	}
	lngInt = ptPick.Length(ptInt);
	return ptInt;
}


void CLine::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
/*   CPen* pOldPen = pDC->GetCurrentPen();
	DWORD style[] = {15,5,5,5}; //사용자 정의 스타일 배열 3,3
	LOGBRUSH lb;
	lb.lbStyle = BS_SOLID;
	lb.lbColor = RGB(192,0,0);
	CPen NewPen;
	NewPen.CreatePen( PS_SOLID ,1,&lb); //PS_JOIN_MITER가 추가되었다.[추가코드]
//	NewPen.CreatePen(PS_GEOMETRIC | PS_USERSTYLE | PS_ENDCAP_FLAT |PS_JOIN_MITER, 1, &lb, 4, style);
	//선 속성 설정, 굵기 3의 색은 빨간색인, 유저스타일 실선, 끝부분 처리는 뾰족함.
*/
	COLORREF col;
	col = GetColor(color);

	CPoint pt1,pt2;
	pt1 = GetOriginPoint().Real2Screen(pView);
	pt2 = m_pt.Real2Screen(pView);
//	pDC->SetROP2(R2_COPYPEN);
	CPen pen(PS_SOLID, 1, col), *pOldPen;
	pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(pt1.x,pt1.y);
	pDC->LineTo(pt2.x,pt2.y);
	pDC->SelectObject(pOldPen);
}

CString CLine::PrintMessage(HWND hwnd,CDPoint * ptOrg)
{
	CString str;
	str.Format(_T("<CLine>Sel %d<Ele Sp(X%0.3f Y%0.3f)->Ep(X%0.3f Y%0.3f) Length = %0.3f(dx=%0.3f,dy=%0.3f)>")
		,GetSelected(),GetPoint(TRUE).x-ptOrg->x,GetPoint(TRUE).y-ptOrg->y,
		GetPoint(FALSE).x-ptOrg->x,GetPoint(FALSE).y-ptOrg->y,GetLength(),GetPoint(FALSE).x-GetPoint(TRUE).x
		,GetPoint(FALSE).y-GetPoint(TRUE).y);
	::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
	str.ReleaseBuffer();
	return str;
}

void CLine::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint pt1,pt2;
	pt1 = GetStartPoint();
	pt2 = GetEndPoint();

	ConvertMatrix(pt1,pt1.x,pt1.y,pt1.z);
	ConvertMatrix(pt2,pt2.x,pt2.y,pt2.z);

	OnPrintLine(hdc,pDC,pInfo,pView,ptBase,pt1,pt2,rect,color,ltype,penwidth);
}

void CLine::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);

	if((GetNoGenList() == 0) || (m_bDirty == true))
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		Display(pView,GetColorRGB(),GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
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

void CLine::glPlotTrace(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);
	Set_glDrawColor(rgbcolor);
	glSetLineType(GetLineType(),pView->ZoomLevel);
	DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	glFlush();

	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CLine::Display_Matrix(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint pt1,pt2;
	pt1 = m_ptOrigin;
	pt2 = m_pt;
	ConvertMatrix(pt1,pt1.x,pt1.y,pt1.z);
	ConvertMatrix(pt2,pt2.x,pt2.y,pt2.z);
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);
	glBegin(GL_LINES);
  	glVertex3d(pt1.x,pt1.y,pt1.z);
		glVertex3d(pt2.x,pt2.y,pt2.z);
	glEnd();
}

void moveoff(double dist,CDPoint pt1,CDPoint pt2,CDPoint& pts,CDPoint& pte)
{
	double l = pt1.Length(pt2);
	CDPoint p1,p2,v,v1,v2;
	v = pt2 - pt1;
	p1 = CDPoint(-dist*v.y/l,dist*v.x/l);
	p2 = CDPoint(dist*v.y/l,-dist*v.x/l);
	pts = pt1 + p1;
	pte = pt2 + p1;
}

void CLine::DrawOffsetArrowOn(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor)
{
	double lng = 5. / pView->ZoomLevel;
	double ang;
	CDPoint sp,ep;
	sp = GetNearPoint(pt);
	if(IsPtOn(sp) == FALSE)
	{
		sp = GetMiddlePoint();
		CDPoint pttmp = sp.Rotate(GetAngle(),0.01);
		if(dir == TURN_LEFT)
		{
			if(m_pt.Length(pttmp) < (m_pt.Length(sp)))
				ang = GetAngle(); else ang = GetAngle() + PI;
		}
		else
		{
			if(m_pt.Length(pttmp) < (m_pt.Length(sp)))
				ang = GetAngle() + PI; else ang = GetAngle();
		}
	}
	else
	{
		ang = pt.Angle(sp);
		ang = (dir == TURN_LEFT) ? ang + (PI/2.) : ang - (PI/2.);
	}
//	sp = sp.Rotate(ang,lng);

	lng = (GetLength() / 3.);
	ep = sp.Rotate(ang,lng);

	lng = (dir == TURN_LEFT) ? 5. / pView->ZoomLevel : -5. / pView->ZoomLevel;
	moveoff(lng,sp,ep,sp,ep);

	Set_glDrawColor(rgbcolor);
	glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(pt.x,pt.y,pt.z);
		glVertex3d(sp.x,sp.y,sp.z);
		glVertex3d(ep.x,ep.y,ep.z);
	glEnd();
	DrawFilledTriangle_Dir(ang,ep,pView,rgbcolor,TRUE);
}

void CLine::DrawOffsetArrow(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor)
{
	double lng = 5. / pView->ZoomLevel;
	double ang;
	CDPoint sp,ep;
	if(IsNear_Point_StorEnd(pt) == NEAR_START)
	{
		ang = GetAngle(TRUE);
		sp = GetStartPoint();
	}
	else
	{
		ang = GetAngle(FALSE);
		sp = GetEndPoint();
	}

	if(dir == OFFSET_LEFT)
		sp = sp.Rotate(ang + PI /2,lng);
	else if(dir == OFFSET_RIGHT)
		sp = sp.Rotate(ang - PI /2,lng);

	lng += (GetLength() / 3.);
	ep = sp.Rotate(ang,lng);

	Set_glDrawColor(rgbcolor);
	glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(sp.x,sp.y,sp.z);
		glVertex3d(ep.x,ep.y,ep.z);
	glEnd();
	DrawFilledTriangle(ep,pView,rgbcolor,TRUE);
}


void CLine::DrawFilledTriangle(CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs)
{
//	DisplaySub(pView,rgbcolor,GetLineType());
	double ang;
	if(IsNear_Point_StorEnd(pt) == NEAR_START)
		ang = GetAngle(TRUE);
	else
		ang = GetAngle(FALSE);

	glPushMatrix();
		glTranslated(pt.x,pt.y,pt.z);
		glRotated(ang*PI_DEG,0,0,1);		
//		glScaled(20.f,20.f,1.0f);
		glScaled(SIZE_ARROW/pView->ZoomLevel,SIZE_ARROW/pView->ZoomLevel,1.0f);

		Set_glDrawColor(rgbcolor);
    glBegin(GL_TRIANGLES);
			glVertex3d(-0.5,0.12,0);
			glVertex3d(0,0,0);
			glVertex3d(-0.5,-0.12,0);
    glEnd();

	glPopMatrix();
}

void CLine::DrawFilledTriangle_Dir(double ang,CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs)
{
//	DisplaySub(pView,rgbcolor,GetLineType());

	glPushMatrix();
		glTranslated(pt.x,pt.y,pt.z);
		glRotated(ang*PI_DEG,0,0,1);		
//		glScaled(20.f,20.f,1.0f);
		glScaled(SIZE_ARROW/pView->ZoomLevel,SIZE_ARROW/pView->ZoomLevel,1.0f);

		Set_glDrawColor(rgbcolor);
    glBegin(GL_TRIANGLES);
			glVertex3d(-0.5,0.12,0);
			glVertex3d(0,0,0);
			glVertex3d(-0.5,-0.12,0);
    glEnd();

	glPopMatrix();
}


void CLine::DisplayArrow(VIEW * pView, COLORREF rgbcolor,BOOL rvs)
{
	CDPoint pt;
	double ang;
	if(rvs == FALSE)
	{
		pt = GetPoint(FALSE);
		ang = GetAngle(TRUE);
	}
	else
	{
		pt = GetPoint(TRUE);
		ang = GetAngle(FALSE);
	}

	glPushMatrix();
		glTranslated(pt.x,pt.y,pt.z);
		glRotated(ang*PI_DEG,0,0,1);		//haven,t yet found out any other method
		glScaled(SIZE_ARROW/pView->ZoomLevel,SIZE_ARROW/pView->ZoomLevel,1.0f);

	glBegin(GL_TRIANGLES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(-0.5,0.12,0);
		glVertex3d(0,0,0);
		glVertex3d(-0.5,-0.12,0);
	glEnd();
	glPopMatrix();
}

void CLine::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(GetNoGenList() == 0)
	{
		if(s_bInListCompile) return;
		SetNoGenList(glGenLists(2));
		m_bDirty = true;
	}
	if(m_bDirty == true)
	{
		BeginList(GetNoGenList(),GL_COMPILE);
		glSetLineType(ltype,pView->ZoomLevel);

		glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
	//		glNormal3f(0.0f, 0.0f, 1.0f);
			Set_glDrawColor(rgbcolor);
			glVertex3d(m_ptOrigin.x,m_ptOrigin.y,m_ptOrigin.z);
			glVertex3d(m_pt.x,m_pt.y,m_pt.z);
		glEnd();
		EndList();
			
		rgbcolor = CadColor[g_Color_Select()];
		glSetLineType(ltype,pView->ZoomLevel);
		BeginList(GetNoGenList()+1,GL_COMPILE);
		glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
			glVertex3d(m_ptOrigin.x,m_ptOrigin.y,m_ptOrigin.z);
			glVertex3d(m_pt.x,m_pt.y,m_pt.z);
		glEnd();
		EndList();
		m_bDirty = false;
	}
	if(GetSelected() == FALSE)
		glCallList(GetNoGenList());
	else
		glCallList(GetNoGenList()+1);
}
void CLine::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint pt1,pt2;
	pt1 = m_ptOrigin;
	pt2 = m_pt;
	ConvertMatrix(pt1,pt1.x,pt1.y,pt1.z);
	ConvertMatrix(pt2,pt2.x,pt2.y,pt2.z);
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);
	glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
  	glVertex3d(pt1.x,pt1.y,pt1.z);
		glVertex3d(pt2.x,pt2.y,pt2.z);
	glEnd();
}

void CLine::glPlotEntity_Direct(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);
	DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CLine::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	CPoint ptStart,ptEnd;
	CDPoint pt1,pt2;
	pt1 = GetStartPoint();
	pt2 = GetEndPoint();
	pt1 = pt1.Scale(CDPoint(cx,cy),xScale,yScale);
	pt2 = pt2.Scale(CDPoint(cx,cy),xScale,yScale);
	if(Rotation != 0)
	{
		pt1 = pt1.Rotate(CDPoint(cx,cy),Rotation);
		pt2 = pt2.Rotate(CDPoint(cx,cy),Rotation);
	}
	pt1.x += x;
	pt1.y += y;
	pt2.x += x;
	pt2.y += y;
	PlotEntityLine(pView,hdc,rgbcolor,ltype,pt1,pt2);

//	DrawRect(pView,hdc,rgbcolor);
//	CDC::DeleteTempMap(); 

#if 0
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	double x1,y1,x2,y2;
	x1 = GetOriginPoint().x;
	x2 = m_pt.x;
	y1 = GetOriginPoint().y;
	y2 = m_pt.y;
	if((m_pLtype == NULL) || (m_pLtype->PatternLength==0))/* || (!isLTypeAvailable)*/
	{ // Solid Line
		DrawLine(pView, hdc, rgbcolor, GetOriginPoint(),m_pt);
	}
	else
	{ // Line has Pattern
		double scale = GetLineTypeScale();

		double linelen = sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
		double PatternStartPoint = fabs(m_pLtype->Elements[0]*scale)/2;
		double LinePatternStartPoint = fmod(linelen,m_pLtype->PatternLength*scale)/2;

		if((linelen<m_pLtype->PatternLength*scale) || (m_pLtype->PatternLength*scale * pView->PPU*pView->ZoomLevel<5))
		{
			DrawLine(pView, hdc, rgbcolor, GetOriginPoint(),m_pt);
		}
		else
		{
			double m, cosalpha;
			double x11, y11;
			double x21, y21;

			if(fabs(x2-x1)>fabs(y2-y1))
			{
				if(x1>x2)
				{
					double dummy;
					dummy = x1; x1 = x2; x2 = dummy;
					dummy = y1; y1 = y2; y2 = dummy;
				}
				m = (y2-y1)/(x2-x1);
				cosalpha = 1 / sqrt(1+m*m);
				x11 = x1 + LinePatternStartPoint*cosalpha;
				y11 = y1 + (x11-x1)*m;
				x21 = x2 - LinePatternStartPoint*cosalpha;
				y21 = y2 + (x21-x2)*m;
			}
			else
			{
				if(y1>y2)
				{
					double dummy;
					dummy = x1; x1 = x2; x2 = dummy;
					dummy = y1; y1 = y2; y2 = dummy;
				}
				m = (x2-x1)/(y2-y1);
				cosalpha = 1 / sqrt(1+m*m);
				y11 = y1 + LinePatternStartPoint*cosalpha;
				x11 = x1 + (y11-y1)*m;
				y21 = y2 - LinePatternStartPoint*cosalpha;
				x21 = x2 + (y21-y2)*m;
			}

			DrawLine(pView, hdc, rgbcolor, CDPoint(x1,y1),CDPoint(x11,y11));
			DrawDashLine(pView, hdc, *m_pLtype, x11, y11, x21, y21, rgbcolor, scale, PatternStartPoint, 0, 0, 1, 1, 0);
			DrawLine( pView, hdc, rgbcolor, CDPoint(x21,y21) , CDPoint(x2,y2));
		}
	}
#endif
}

void CLine::PlotEntityPixel(VIEW * pView, HDC hdc, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation)
{
/*	ix1 = U2PXROT(GetOriginPoint().x,GetOriginPoint().y);
	iy1 = U2PYROT(GetOriginPoint().x,GetOriginPoint().y);
	ix2 = U2PXROT(m_pt.x,m_pt.y);
	iy2 = U2PYROT(m_pt.x,m_pt.y);
*/
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	double x1,y1,x2,y2;
	x1 = GetOriginPoint().x;
	x2 = m_pt.x;
	y1 = GetOriginPoint().y;
	y2 = m_pt.y;
	if(GetLineType() == LINETYPE_CONTINUOS)// || (m_pLtype->PatternLength==0))/* || (!isLTypeAvailable)*/
	{ // Solid Line
		DrawLine(pView, hdc, rgbcolor,1, GetOriginPoint(),m_pt);
	}
	else
	{ // Line has Pattern
		double scale = GetLineTypeScale();

		double linelen = sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
		double PatternStartPoint = fabs(/*m_pLtype->Elements[0]*/1*scale)/2;
		double LinePatternStartPoint = fmod(linelen,/*m_pLtype->PatternLength*/1*scale)/2;

		if((linelen</*m_pLtype->PatternLength*/1*scale) || (/*m_pLtype->PatternLength*/1*scale * pView->PPU*pView->ZoomLevel<5))
		{
			DrawLine(pView, hdc, rgbcolor,1, GetOriginPoint(),m_pt);
		}
		else
		{
			double m, cosalpha;
			double x11, y11;
			double x21, y21;

			if(fabs(x2-x1)>fabs(y2-y1))
			{
				if(x1>x2)
				{
					double dummy;
					dummy = x1; x1 = x2; x2 = dummy;
					dummy = y1; y1 = y2; y2 = dummy;
				}
				m = (y2-y1)/(x2-x1);
				cosalpha = 1 / sqrt(1+m*m);
				x11 = x1 + LinePatternStartPoint*cosalpha;
				y11 = y1 + (x11-x1)*m;
				x21 = x2 - LinePatternStartPoint*cosalpha;
				y21 = y2 + (x21-x2)*m;
			}
			else
			{
				if(y1>y2)
				{
					double dummy;
					dummy = x1; x1 = x2; x2 = dummy;
					dummy = y1; y1 = y2; y2 = dummy;
				}
				m = (x2-x1)/(y2-y1);
				cosalpha = 1 / sqrt(1+m*m);
				y11 = y1 + LinePatternStartPoint*cosalpha;
				x11 = x1 + (y11-y1)*m;
				y21 = y2 - LinePatternStartPoint*cosalpha;
				x21 = x2 + (y21-y2)*m;
			}

			DrawLine(pView, hdc, rgbcolor, 1,CDPoint(x1,y1),CDPoint(x11,y11));
//			DrawDashLine(pView, hdc, /**m_pLtype*/, x11, y11, x21, y21, rgbcolor, scale, PatternStartPoint, 0, 0, 1, 1, 0);
			DrawLine( pView, hdc, rgbcolor,1, CDPoint(x21,y21) , CDPoint(x2,y2));
		}
	}
}


void CLine::LineEquation(double& a, double& b, double& c)
{

	// v1 과 v2로 이루어진 직선의 방정식 : ax+by+c=0
/*
	double d;
	c = 1;
	d = 1/(l1.start.x*l1.end.y - l1.start.y*l1.end.x);
	a = d*l1.end.y*(-c) - d*l1.start.y*(-c);
	b = -d*l1.end.x*(-c) + d*l1.start.x*(-c);
*/

 double ax,ay,rr;

  ax = GetOriginPoint().x - m_pt.x;
  ay = GetOriginPoint().y - m_pt.y;
  rr = ax*ax+ay*ay;
  if (rr > 1e-7)
	{
    rr = 1. /sqrt(rr);
	  a = -ay * rr;
	  b = ax * rr;
	  c = (m_pt.x * GetOriginPoint().y - GetOriginPoint().x * m_pt.y)*rr;
	}
}

double CLine::GetLength()
{
	return g_dist(m_ptOrigin.x,m_ptOrigin.y,m_pt.x,m_pt.y);
//	return GetOriginPoint().Length(m_pt);
}

double CLine::GetLength(BOOL bStart,CDPoint pt)
{
	double lng;
	if(bStart == TRUE)
		lng = g_dist(m_ptOrigin.x,m_ptOrigin.y,pt.x,pt.y);
	else
		lng = g_dist(m_pt.x,m_pt.y,pt.x,pt.y);
	return lng;
}

double CLine::GetLength(CDPoint pt)
{
	return g_dist(m_ptOrigin.x,m_ptOrigin.y,pt.x,pt.y)+
		g_dist(pt.x,pt.y,m_pt.x,m_pt.y);
//	return GetOriginPoint().Length(pt) + m_pt.Length(pt);
}

double CLine::GetAngle(BOOL bForward)
{
	double ang;
	if(bForward)
	{
//		ang = GetEndPoint().Angle(GetOriginPoint());
		ang = g_vector(m_ptOrigin.x,m_ptOrigin.y,m_pt.x,m_pt.y);
	}
	else
	{
//		ang = GetOriginPoint().Angle(GetEndPoint());
		ang = g_vector(m_pt.x,m_pt.y,m_ptOrigin.x,m_ptOrigin.y);
	}
	return ang;
}

void CLine::SetRealPoint(REALPOINT * pt1,REALPOINT * pt2)
{
	m_ptOrigin.x = pt1->x;
	m_ptOrigin.y = pt1->y;
	m_ptOrigin.z = pt1->z;

	m_pt.x = pt2->x;
	m_pt.y = pt2->y;
	m_pt.z = pt2->z;
}

void CLine::SetData(CDPoint pts,CDPoint pte)
{
	m_ptOrigin = pts;
	m_pt = pte;
}

void CLine::SetPoint(double x,double y,BOOL start)
{
	if(start)
	{
		m_ptOrigin.x = x;
		m_ptOrigin.y = y;
	}
	else
	{
		m_pt.x = x;
		m_pt.y = y;
	}
}

void CLine::SetPoint(CDPoint pt,BOOL start)
{
	if(start)
		SetOriginPoint(pt);
	else
		m_pt = pt;
//	SetRect();
}

CDPoint CLine::GetPointSplit(double lng,double & remain,BOOL bstart)
{
	CDPoint pt = GetPointLength(lng,bstart);
	remain = GetLength() - lng;
	return pt;
}

CDPoint CLine::GetPointLength(double lng,BOOL bstart)
{
	CDPoint pt;
	double ang;
	if(bstart)
	{
		ang = GetOriginPoint().Angle(m_pt);
		pt = GetOriginPoint().Rotate(ang,lng);
	}
	else
	{
		ang = m_pt.Angle(GetOriginPoint());
		pt = m_pt.Rotate(ang,lng);
	}
	return pt;
}

CDPoint CLine::GetPoint(BOOL start)
{
	CDPoint pt;
	if(start)
		pt = GetOriginPoint();
	else
		pt = m_pt;
	return pt;
}

void CLine::Rotate(CDPoint ptCen,double ang)
{
	if(ang != 0.)
	{
		SGLMatrix44  pMat;
		pMat.identity();
		pMat.accumTranslate(ptCen.x,ptCen.y,0);
		pMat.accumRotateZ(ang);
		pMat.accumTranslate(-ptCen.x,-ptCen.y,0);

		m_ptOrigin = pMat.Apply(&m_ptOrigin);
		m_pt = pMat.Apply(&m_pt);

//		SetOriginPoint(GetOriginPoint().Rotate(ptCen,ang));
//		m_pt = m_pt.Rotate(ptCen,ang);
	}
}

void CLine::Scale(CDPoint ptbase,double sx,double sy)
{
	SetOriginPoint(GetOriginPoint().Scale(ptbase,sx,sy));
	m_pt = m_pt.Scale(ptbase,sx,sy);
}

BOOL CLine::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	BOOL rt = FALSE;
	MyELEMENT myele;
	CDPoint ip;
	rt = g_DetectLine2In(min.x,min.y,max.x,max.y,m_ptOrigin.x,m_ptOrigin.y,m_pt.x,m_pt.y,myele);
/*
	CDPoint pt1,pt2,ptint;
	CLine line;
	pt1 = CDPoint(min.x,max.y);
	pt2 = min;
	line.SetOriginPoint(pt2);
	line.SetEndPoint(pt1);
	int ii;
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if(IsPtOnLine(ptint,ip,lng) && line.IsPtOnLine(ptint,ip,lng))
			return TRUE;
	}
	pt1 = CDPoint(min.x,max.y);
	pt2 = max;
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if(IsPtOnLine(ptint,ip,lng) && line.IsPtOnLine(ptint,ip,lng))
			return TRUE;
	}

	pt1 = max;
	pt2 = CDPoint(max.x,min.y);
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if(IsPtOnLine(ptint,ip,lng) && line.IsPtOnLine(ptint,ip,lng))
			return TRUE;
	}
	pt1 = CDPoint(max.x,min.y);
	pt2 = min;
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if(IsPtOnLine(ptint,ip,lng) && line.IsPtOnLine(ptint,ip,lng))
			return TRUE;
	}
*/
	return rt;
}


CDPoint CLine::FarPoint(CDPoint * pt, int &mode)
{
	CDPoint ptFar;
	if(pt->Length(GetOriginPoint()) <= pt->Length(m_pt))
	{
		ptFar = m_pt;
		mode = 1;
	}
	else
	{
		ptFar = GetOriginPoint();
		mode = 0;
	}
 return ptFar;
}

CDPoint CLine::NearPoint(CDPoint * pt, int &mode)
{
	CDPoint ptNear;
	if(pt->Length(GetOriginPoint()) <= pt->Length(m_pt))
	{
		ptNear = GetOriginPoint();
		mode = NEAR_START;
	}
	else
	{
		ptNear = m_pt;
		mode = NEAR_END;
	}
 return ptNear;
}

CDPoint CLine::BreakPoint(double lng,BOOL bst)
{
	double ang;
	CDPoint pt;
	if(bst)
	{
		ang = GetEndPoint().Angle(GetOriginPoint());
		pt = GetEndPoint().Rotate(ang,lng);
	}
	else
	{
		ang = GetOriginPoint().Angle(GetEndPoint());
		pt = GetOriginPoint().Rotate(ang,lng);
	}
	return pt;
}

BOOL CLine::Add(CDraw * pDraw,CDPoint pt)
{
	BOOL bTail;
	bTail = Append(pDraw);
	this->SetEndPoint(pt);
	pDraw->SetOriginPoint(pt);
	return bTail;
}

UINT CLine::AddRenderVertex(CPtrList * pList)
{
		double * dt = new double[3];
		dt[0] = m_ptOrigin.x;
		dt[1] = m_ptOrigin.y;
		dt[2] = m_ptOrigin.z;
		pList->AddTail(dt);
		dt = new double[3];
		dt[0] = m_pt.x;
		dt[1] = m_pt.y;
		dt[2] = m_pt.z;
		pList->AddTail(dt);
	return 2;
}

UINT CLine::AddVertex(UINT size,CPtrArray * parr)
{
	UINT cnt=size;
	if(size <= 1)
	{
		double * dt = new double[3];
		dt[0] = m_ptOrigin.x;
		dt[1] = m_ptOrigin.y;
		dt[2] = m_ptOrigin.z;
		parr->Add(dt);
		cnt = 1;
	}
	else
	{
		double lng,step,inclg;
		lng = GetLength();
		step = lng / size;
		inclg = step;
		for(UINT i =0; i < size; i++)
		{
			double * dt = new double[3];
			CDPoint pt;
			pt = GetPointLength(inclg);
			dt[0] = pt.x;
			dt[1] = pt.y;
			dt[2] = pt.z;
			parr->Add(dt);
			inclg += step;
		}
	}
	return cnt;
}
/*
BOOL CLine::IsSamePositionJoin(CDraw * pDraw)
{
	if(GetOriginPoint().Length(pDraw->GetOriginPoint()) < ZERO_SAME)
	{
		if(m_pt.Length(((CLine*)pDraw)->m_pt) < ZERO_SAME)
			return TRUE;
	}
	else if(GetOriginPoint().Length(((CLine*)pDraw)->m_pt) < ZERO_SAME)
	{
		if(m_pt.Length(pDraw->GetOriginPoint()) < ZERO_SAME)
			return TRUE;
	}
	switch(pDraw->GetShapeType())
	{
		case ENT_LINE:
		{
			if(pDraw->GetLength() < ZERO_SAME)
				return TRUE;
		}break;
		case ENT_ARC:
		case ENT_CIRCLE:
		{
			if(pDraw->GetRadius() == 0)
				return TRUE;
		}break;
	}
	if(pDraw->GetShapeType() == ENT_LINE)
	{
		if(pDraw->GetLength() < ZERO_SAME)
			return TRUE;
	}
	return FALSE;
}
*/
BOOL CLine::IsSamePosition(CDraw * pDraw)
{
	double a1,a2;
	if(pDraw->GetShapeType() == ENT_LINE)
	{
//		if(pDraw->GetLength() < g_GetIngore_EntLength())
//			return TRUE;
		if(GetOriginPoint().Length(pDraw->GetOriginPoint()) < g_GetIngore_EntLength())
		{
			if(m_pt.Length(((CLine*)pDraw)->m_pt) < g_GetIngore_EntLength())
				return TRUE;
			else
			{
				a1 = GetAngle();
				a2 = ((CLine*)pDraw)->GetAngle();
				if(fabs(a1-a2) < ZERO_SAME)
				{
					if(GetLength() > ((CLine*)pDraw)->GetLength())
						return TRUE;
				}
			}
		}
		else if(GetOriginPoint().Length(pDraw->GetPoint(FALSE)) < g_GetIngore_EntLength())
		{
			if(m_pt.Length(pDraw->GetPoint()) < g_GetIngore_EntLength())
				return TRUE;
			else
			{
				a1 = GetAngle();
				a2 = ((CLine*)pDraw)->GetAngle(FALSE);
				if(fabs(a1-a2) < ZERO_SAME)
				{
					if(GetLength() > ((CLine*)pDraw)->GetLength())
						return TRUE;
				}
			}
		}
		else 
		{
			BOOL rt,rt1;
			rt = IsPtOn(pDraw->GetPoint());
			rt1 = IsPtOn(pDraw->GetPoint(FALSE));
			if(rt && rt1)
				return TRUE;
		}
	}
	return FALSE;
}

int CLine::IsNear_Point_StorEnd(CDPoint v)
{
	int rt;
	if(GetOriginPoint().Length(v) <= GetEndPoint().Length(v))
		rt = NEAR_START;
	else
		rt  = NEAR_END;
	return rt;
}

CDPoint CLine::GetNear_Point_StorEnd(CDPoint v,BOOL brvs)
{
	CDPoint pt;
	if(brvs == TRUE)
	{
		if(GetOriginPoint().Length(v) <= GetEndPoint().Length(v))
			pt = GetEndPoint();
		else
			pt = GetOriginPoint();
	}
	else
	{
		if(GetOriginPoint().Length(v) <= GetEndPoint().Length(v))
			pt = GetOriginPoint();
		else
			pt = GetEndPoint();
	}
	return pt;
}

CDPoint CLine::GetNearPoint(CDPoint pt1,CDPoint pt2,CDPoint v)
{
	CDPoint ptInt;
	g_GetNearPoint(pt1.x,pt1.y,pt2.x,pt2.y,v.x,v.y,ptInt.x,ptInt.y);
	return ptInt;
}

CDPoint CLine::GetNearPoint(CDPoint v)
{
	CDPoint ptInt;
	g_GetNearPoint(GetOriginPoint().x,GetOriginPoint().y,m_pt.x,m_pt.y,v.x,v.y,ptInt.x,ptInt.y);
	return ptInt;
}
BOOL CLine::IsPtOn(CDPoint v)
{
	return g_IsPtOn(GetOriginPoint().x,GetOriginPoint().y,m_pt.x,m_pt.y,v.x,v.y);
}

BOOL CLine::IsPtCrossOn(CDPoint v)
{
	BOOL rt = FALSE;
	double t,d1,d2,s;
	t = GetLength();
	d1 = v.Length(GetOriginPoint());
	d2 = v.Length(m_pt);
	if((d1 < ZERO) || (d2 < ZERO))
		return FALSE;
	s = t - (d1+d2);
	if(fabs(s) < ZERO)
		rt = TRUE;
	return rt;
}

BOOL CLine::IsPtOnTrim(CDPoint v,double tol)
{
	BOOL rt = FALSE;
	double t,d1,d2,s;
	t = GetOriginPoint().Length(m_pt);
	d1 = v.Length(GetOriginPoint());
	d2 = v.Length(m_pt);
	s = t - (d1+d2);

	if(fabs(s) < tol)
			rt = TRUE;
	return rt;
//	return g_IsPtOn(GetOriginPoint().x,GetOriginPoint().y,m_pt.x,m_pt.y,v.x,v.y);
}

BOOL CLine::IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type)
{
	BOOL rt = FALSE;
	BOOL rts,rte;
	CDPoint ptl,pts,pte;
	ELEMENT ele;
	int no;
	switch(pTar->GetShapeType())
	{
		case ENT_LINE:
		{
			pts = this->GetNearPoint(pTar->GetPoint());
			pte = this->GetNearPoint(pTar->GetPoint(FALSE));
			rts = this->IsPtOn(pts);
			rte = this->IsPtOn(pte);
			if(rts && rte)
			{
				rt = TRUE;
				double l1,l2;
				l1 = pTar->GetPoint().Length(pts);
				l2 = pTar->GetPoint(FALSE).Length(pte);
				if(l1 < l2)
				{
					ip = pts;
					lng = l1; 
					type = NEARPOINT_START;
				}
				else 
				{
					ip = pte;
					lng = l2;
					type = NEARPOINT_END;
				}
			}
			else if(rts == TRUE)
			{
				rt = TRUE;
				type = NEARPOINT_START;
				lng = pTar->GetPoint().Length(pts);
				ip = pts;
			}
			else if(rte == TRUE)
			{
				rt = TRUE;
				type = NEARPOINT_END;
				lng = pTar->GetPoint(FALSE).Length(pte);
				ip = pte;
			}
		}break;
		case ENT_CIRCLE:
		{
			ip = this->GetNearPoint(pTar->GetCenterPoint());
			double lint = pTar->GetCenterPoint().Length(ip);
			lng = fabs(lint - pTar->GetRadius());
			if(lng < ZERO)
			{
				type = NEARPOINT_CENTER;
				return TRUE;
			}
			else
			{
				double l1,l2;
				l1 = this->GetPoint().Length(ip);
				l2 = this->GetPoint(FALSE).Length(ip);
				if(l1 < l2)
					type = NEARPOINT_START;
				else
					type = NEARPOINT_END;
			}
		}break;
		case ENT_ARC:
		{
			ptl = this->GetNearPoint(pTar->GetCenterPoint());
			rt = this->IsPtOn(ptl);
			if(rt == TRUE)
			{
				double ang = pTar->GetCenterPoint().Angle(ptl);
				ip = pTar->GetCenterPoint().Rotate(ang,pTar->GetRadius());
				lng = ip.Length(ptl);
				rt = pTar->IsPtOn(ip);
				ip = ptl;
				if(rt == TRUE)
				{
					type = NEARPOINT_CENTER;
					return rt;
				}
			}
			pts = this->GetNearPoint(pTar->GetPoint());
			pte = this->GetNearPoint(pTar->GetPoint(FALSE));
			rts = this->IsPtOn(pts);
			rte = this->IsPtOn(pte);
			if(rts && rte)
			{
				rt = TRUE;
				double l1,l2;
				l1 = pTar->GetPoint().Length(pts);
				l2 = pTar->GetPoint(FALSE).Length(pte);
				if(l1 < l2)
				{
					type = NEARPOINT_START;
					ip = pts;
					lng = l1; 
				}
				else 
				{
					type = NEARPOINT_END;
					ip = pte;
					lng = l2;
				}
			}
			else if(rts == TRUE)
			{
				rt = TRUE;
				type = NEARPOINT_START;
				lng = pTar->GetPoint().Length(pts);
				ip = pts;
			}
			else if(rte == TRUE)
			{
				rt = TRUE;
				type = NEARPOINT_END;
				lng = pTar->GetPoint(FALSE).Length(pte);
				ip = pte;
			}
		}break;
		case ENT_POLYLINE:
		{
			rt = pTar->IsPerpendicular(this,ptl,lng,type);
			if(rt == TRUE)
			{
				rt = GetPerpendicular(ptl,ip,lng);
			}
		}break;
	}
	return rt;
}
BOOL CLine::GetPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt;
	g_GetNearPoint(GetOriginPoint().x,GetOriginPoint().y,m_pt.x,m_pt.y,v.x,v.y,ip.x,ip.y);
	rt = g_IsPtOn(GetOriginPoint().x,GetOriginPoint().y,m_pt.x,m_pt.y,ip.x,ip.y);
	lng = ip.Length(v);
	return rt;
}

BOOL CLine::IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng)
{
	BOOL rt;
	rt = GetPerpendicular(ptStart,ptNear,lng);
	if(rt == TRUE)
	{
		double a1,a2,d1;
		d1 = GetLength();
		a1 = GetLength(TRUE,ptNear);
		a2 = GetLength(FALSE,ptNear);
		if((fabs(d1-a1) < 1e-10) || (fabs(d1-a2) < 1e-10))
		{
			ptNear = GetMiddlePoint();
			rt = FALSE;
		}
	}
	else
		ptNear = GetMiddlePoint();
	return rt;
}


BOOL CLine::IsPtOnLine(CDPoint pt1,CDPoint pt2,CDPoint v,CDPoint & ip,double & lng)
{
	g_GetNearPoint(pt1.x,pt1.y,pt2.x,pt2.y,v.x,v.y,ip.x,ip.y);
	lng = ip.Length(v);
//	return g_IsPtOn(pt1.x,pt1.y,pt2.x,pt2.y,v.x,v.y);
	return g_IsPtOn(pt1.x,pt1.y,pt2.x,pt2.y,ip.x,ip.y);
}

CDPoint CLine::GetDirectionTool(int dir,CDPoint ptStart,CDPoint ptOn,CDPoint & ptEnd)  // dir 0=왼쪽 1=오른쪽으로 진행함
{
	CDPoint ptFar;
	double angEle,angSt;
	angEle =  GetOriginPoint().Angle(m_pt); // 시작 요소 벡터
	angSt = ptStart.Angle(ptOn);
	if(dir == TURN_LEFT)
	{  // 왼쪽 방향으로 가공
		angSt = angSt + ( PI / 2.);

		if(angSt >= ( PI + PI))
			angSt = angSt - (PI + PI);
	}
	else
	{  // 오른쪽 방향으로 가공
		angSt = angSt - ( PI / 2.);
		if(angSt < 0.)
			angSt = (PI + PI) + angSt;
	}

	if((fabs(angSt - angEle) <= (PI / 2.)) || (fabs(angSt - angEle) >= (PI + (PI / 2.))))
	{
		ptFar = m_pt;
		ptEnd = GetOriginPoint();
	}
	else 
	{
		ptFar = GetOriginPoint();
		ptEnd = m_pt;
	}
	return ptFar;
}

BOOL CLine::IsPtOnLineLaser(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt;
	rt = IsPtOnLine(GetOriginPoint(),m_pt,v,ip,lng);
	if(rt == TRUE)
	{
		if(lng > LASER_JOIN)
			rt = FALSE;
	}
	return rt;
}


BOOL CLine::IsPtOnLine(CDPoint v,CDPoint & ip,double & lng)
{
	return IsPtOnLine(GetOriginPoint(),m_pt,v,ip,lng);
}

CDPoint CLine::GetMiddlePoint()
{
	CDPoint pt;
	g_MiddlePoint(GetOriginPoint().x,GetOriginPoint().y,m_pt.x,m_pt.y,pt.x,pt.y);
	return pt;
}

CDPoint CLine::FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt,CDPoint * ptBase)
{
	CDPoint ptPick,ptOld;
	double lng,lngold;
	lng = lngold = DBL_MAX;
	ptPick = pt;
	ELEMENT ele;
	int bit = 0;
	int nfind;
	for(int i=0; i < NO_FIND_SNAP; i++)
	{
		bit = 1 << i;
		nfind = snap & bit;
		switch(nfind)
		{
			case FIND_END:
			{
				if(pt.Length(GetOriginPoint()) < pt.Length(GetEndPoint()))
					ptOld = GetOriginPoint();
				else
					ptOld = GetEndPoint();
				lng = pt.Length(ptOld);
				if(lng < lngold)
				{
					lngold = lng;
					ptPick = ptOld;
				}
			}break;
			case FIND_MID:
			{
				ptOld = GetMiddlePoint();
				lng = pt.Length(ptOld);
				if(lng < lngold)
				{
					lngold = lng;
					ptPick = ptOld;
				}
			}break;
			case FIND_NEAREST:
			case FIND_NEAR:
				IsPtOnLine(pt,ptPick,lng);break;
			case FIND_PER:
			{
				if(ptBase)
				{
					GetPerpendicular(*ptBase,ptOld,lng);
					lng = pt.Length(ptOld);
					if(lng < lngold)
					{
						lngold = lng;
						ptPick = ptOld;
//						ptPick.SetFindType(FIND_PER);
					}
				}
			}break;
			case FIND_INT:
			{
				if(pFirst)
					Intersection(pFirst,pt,ptOld,ele);
			}break;
		}
	}
	return ptPick;
}

BOOL CLine::FindItem(CDPoint pt,double ZoomLevel,double gap,double & min)
{
	BOOL rt = FALSE;
	double lng;
	min = 1.e10;
	CDPoint Ipt;
	if(IsPtOnLine(GetOriginPoint(),GetEndPoint(),pt,Ipt,lng))
	{
		lng *=ZoomLevel;
		if((int)lng <= gap)
		{
			min = lng;
			rt = TRUE;
		}
	}
	return rt;
}

double CLine::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double lng;
	CDPoint Ipt;
	double dDist = -1.;

	ptPick = pt;
	if(IsPtOnLine(GetOriginPoint(),GetEndPoint(),ptPick,Ipt,lng))
	{
		lng *= pView->ZoomLevel;
		if((int)lng <= gap)
		{
			 dDist = 1.;
		}
		else if((lng <= nMaxGap) && (lng > gap))
			dDist = lng;

		if(dDist > 0)
		{
			ptPick = FindSnapPoint(snap,NULL,pt,ptBase);
		}
	}
	return dDist;
}

CDraw * CLine::Fillet(CDraw * pNext,CDPoint pt1st,CDPoint pt2nd,double rad)
{
	BOOL b;
	ELEMENT ele;
	CDraw * off1,* off2, * pFil;
	pFil = NULL;
	CDPoint ptCen,ptInt1,ptInt2;
	double lng,ang;
	b = Intersection(pNext,pt1st,ptCen,ele);
	if(b == 1)
	{
		if((GetShapeType() + pNext->GetShapeType()) != 2)
			return NULL;
	}
	off1 = Offset(pt2nd,rad);
	off2 = pNext->Offset(pt1st,rad);
	b = off1->Intersection(off2,pt1st,ptCen,ele);
	if(b > 0)
	{
		IsPtOnLine(ptCen,ptInt1,lng);
		pNext->IsPtOnLine(ptCen,ptInt2,lng);
		pFil = new CArc(0,0,ptCen,rad,ptInt1,ptInt2,0);
		ang = ((CArc*)pFil)->GetBetweenAng();
		if(ang > PI)
			((CArc*)pFil)->SetDir(!((CArc*)pFil)->GetDir());
		SetPoint(ptInt1,FALSE);
		pNext->SetPoint(ptInt2,TRUE);
	}
	delete off1;
	delete off2;
	return pFil;
}


CDraw * CLine::Offset(CDPoint ptBase,double OffDist)
{
	CDraw * pL;
	CDPoint pts,pte;
	pL = CreateEle();
	Offset(ptBase,OffDist,pts,pte);
	pL->SetOriginPoint(pts);
	((CLine*)pL)->SetEndPoint(pte);
	return pL;
}

int CLine::Offset(CDPoint ptBase,double OffDist,ELEMENT & ele)
{
	Offset(ptBase,OffDist,ele.Strp,ele.Endp);
	return 0;
}


void CLine::Offset(CDPoint ptBase,double OffDist,CDPoint & pts,CDPoint & pte)
{
	double l = GetOriginPoint().Length(GetEndPoint());
	CDPoint p1,p2,v,v1,v2;
	v = GetEndPoint() - GetOriginPoint();
	p1 = CDPoint(-OffDist*v.y/l,OffDist*v.x/l);
	p2 = CDPoint(OffDist*v.y/l,-OffDist*v.x/l);
	pts = GetOriginPoint() + p1;
	pte = GetEndPoint() + p1;
	v1 = GetOriginPoint() + p2;
	v2 = GetEndPoint() + p2;

	if(OffDist > 0)
	{
		if(ptBase.Length(v1) < ptBase.Length(pts))
		{
			pts = v1;
			pte = v2;
		}
	}
	else
	{
		if(ptBase.Length(v1) > ptBase.Length(pts))
		{
			pts = v1;
			pte = v2;
		}
	}
	return;
}
void CLine::Offset(double OffDist,CDPoint & pts,CDPoint & pte)
{
	if(OffDist != 0)
	{
		double l = GetOriginPoint().Length(GetEndPoint());
		CDPoint p1,p2,v,v1,v2;
		v = GetEndPoint() - GetOriginPoint();
		p1 = CDPoint(-OffDist*v.y/l,OffDist*v.x/l);
		p2 = CDPoint(OffDist*v.y/l,-OffDist*v.x/l);
		pts = GetOriginPoint() + p1;
		pte = GetEndPoint() + p1;
	}
	else
	{
		pts = GetOriginPoint();
		pte = GetEndPoint();
	}
	return;
}

int CLine::OffsetSide(CDPoint ptRef)
{
    double dx = m_pt.x - m_ptOrigin.x;
    double dy = m_pt.y - m_ptOrigin.y;
    double len = sqrt(dx*dx + dy*dy);
    if (len < 1.0e-12) return OFF_LEFT;

    // 좌측 법선 (진행방향 90도 반시계)
    double nx = -dy / len;
    double ny =  dx / len;

    // ptRef 를 법선에 투영 (부호 있는 수직거리)
    double sd = (ptRef.x - m_ptOrigin.x) * nx + (ptRef.y - m_ptOrigin.y) * ny;

    return (sd >= 0.0) ? OFF_LEFT : OFF_RIGHT;
}

CDraw * CLine::Offset(double OffDist)
{
	CDraw * pL;
	CDPoint pts,pte;
	pL = CreateEle();
	Offset(OffDist,pts,pte);
	pL->SetOriginPoint(pts);
	((CLine*)pL)->SetEndPoint(pte);
	return pL;
}
void CLine::OffsetSelf(double OffDist)
{
	CDPoint pts,pte;
	Offset(OffDist,pts,pte);
	SetOriginPoint(pts);
	SetEndPoint(pte);
}
void CLine::OffsetSelf(CDPoint ptBase,double OffDist)
{
	CDPoint pts,pte;
	Offset(ptBase,OffDist,pts,pte);
	this->SetOriginPoint(pts);
	this->SetEndPoint(pte);
}
void CLine::Offset(CDPoint ptBase,double OffDist,CLine & line)
{
	CDPoint pts,pte;
	Offset(ptBase,OffDist,pts,pte);
	line.SetOriginPoint(pts);
	line.SetEndPoint(pte);
}
CString CLine::GetMessageInfo(CDPoint ptOrg,int mode)
{
	double ang = GetAngle()*180/PI;
	ang = ROUNDING(ang,3);
	double lng = GetLength();
	lng = ROUNDING(lng,3);
	CString str,strinfo,strPosi,strFormat,strHead;
	strFormat.LoadStringW(g_hInstance,IDS_MESSAGE_LINE_POSI);
	double dBB = (ang	- int(ang)) * 60;
	strPosi.Format(strFormat,
		GetOriginPoint().x-ptOrg.x,GetOriginPoint().y-ptOrg.y,GetOriginPoint().z,
		GetEndPoint().x-ptOrg.x,GetEndPoint().y-ptOrg.y,GetEndPoint().z,
		GetEndPoint().x-GetOriginPoint().x,GetEndPoint().y-GetOriginPoint().y,
		ang,(int)ang,int(dBB),(dBB-int(dBB)) * 60,lng);
	if(mode == MODE_MSG_FULL)
	{
		str.LoadStringW(g_hInstance,IDS_MESSAGE_HEAD);
		strHead.Format(str,_T("<Line>"),GetColorNo(),GetLayer(),GetLayerName());
		strinfo = strHead + strPosi;
	}
	else if(mode == MODE_MSG_POSI)
	{
		str.LoadStringW(g_hInstance,IDS_MESSAGE_LINE_POSI);
		strinfo.Format(_T("%s\n%s"),_T("<Line>"),strPosi);
	}
	return strinfo;
}

BOOL CLine::DetectRectIn(CDPoint min,CDPoint max)
{
	BOOL rt = FALSE;
	rt = g_DetectRectIn(min.x,min.y,max.x,max.y,GetOriginPoint().x,GetOriginPoint().y);
	if(rt == TRUE)
		rt = g_DetectRectIn(min.x,min.y,max.x,max.y,GetPoint(FALSE).x,GetPoint(FALSE).y);
	return rt;
}


///////////////////////////////////////////////////////////////////
///////  CLinePoint
////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CLinePoint,CObject,1)
CLinePoint::CLinePoint() : CDraw()
{
	SetShapeType(ENT_POINT);
	SetRad(5);
	SetDrawStyle(POINT_USUAL);
}

CLinePoint::CLinePoint(PENTPOINT pt)
{
	SetShapeType(ENT_POINT);
	m_ptOrigin = &pt->Point0;
	SetDrawStyle(POINT_USUAL);
	SetRad(5);
}

CLinePoint::CLinePoint(CDPoint pt1)
{
	SetShapeType(ENT_POINT);
	SetLayer(1);
	SetColor(7);
	SetOriginPoint(pt1);
	SetRect();
	SetRad(5);
	SetDrawStyle(POINT_USUAL);
}

CLinePoint::CLinePoint(int color,int layer, CDPoint pt1)
{
	SetShapeType(ENT_POINT);
	SetLayer(layer);
	SetColor(color);
	SetOriginPoint(pt1);
	SetRect();
	SetRad(5);
	SetDrawStyle(POINT_USUAL);
}

CLinePoint::CLinePoint(VIEW * pView,CDPoint pt1)
{
	SetShapeType(ENT_POINT);
	SetOriginPoint(pt1);
	SetProperty(pView);
	SetRect();
	SetRad(5);
	SetDrawStyle(POINT_USUAL);
}

CLinePoint::CLinePoint(VIEW * pView,double x,double y,double z)
{
	SetShapeType(ENT_POINT);
	SetOriginPoint(x,y,z);
	SetProperty(pView);
	SetRect();
	SetRad(5);
	SetDrawStyle(POINT_USUAL);
}

CLinePoint ::~CLinePoint()
{
//	TRACE("LinePoint\n");
};

UINT CLinePoint::GetShapeTypeBits()
{
	return MY_POINT;
}

BOOL CLinePoint::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("POINT"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbPoint"));
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, GetPoint().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, GetPoint().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, GetPoint().z);
	return TRUE;
}

void CLinePoint::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	SetDrawStyle(((CLinePoint*)pDraw)->GetDrawStyle());
	SetRad(((CLinePoint*)pDraw)->GetRad());
	SetRect();
}
CDraw * CLinePoint::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CLinePoint();
	pDraw->Duplicate(this);
	return pDraw;
}

CDraw * CLinePoint::Create_ClEle(CDPoint pt)
{
	CDraw * pDraw;
	pDraw = Create_ClEle();
	return pDraw;
}

CDraw * CLinePoint::Create_ClEle()
{
	CDraw * pDraw;
	pDraw = new CLinePoint();
	pDraw->Duplicate(this);
	return pDraw;
}

void CLinePoint::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{
		ar << GetDrawStyle();
		ar << GetRad();
	}
	else
	{
		// TODO: add loading code here
		ar >> m_drawstyle;
		ar >> m_rad;
	}
}

BOOL CLinePoint::Extrusion(double * pExt)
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
		SetRect();
		rt =TRUE;
	}
	else
		rt =FALSE;
	return rt;
}


BOOL CLinePoint::IsIntersectRect(CDPoint min,CDPoint max)
{
	BOOL rt = FALSE;
	int n1st;
	n1st = g_DetectRectIn(min.x,min.y,max.x,max.y,GetOriginPoint().x,GetOriginPoint().y);
	if(n1st == 0)
	  rt = TRUE;
	return TRUE;
}
BOOL CLinePoint::DetectRectIn(CDPoint min,CDPoint max)
{
	BOOL rt = FALSE;
	rt = g_DetectRectIn(min.x,min.y,max.x,max.y,GetOriginPoint().x,GetOriginPoint().y);
//	if(n1st == 0)
//	  rt = TRUE;
	return rt;
}

void CLinePoint::Scale(CDPoint ptbase,double sx,double sy)
{
	SetOriginPoint((GetOriginPoint().x - ptbase.x) * fabs(sx) + ptbase.x,
					(GetOriginPoint().y - ptbase.y) * fabs(sy) + ptbase.y,0);
	return;
}

CString CLinePoint::PrintMessage(HWND hwnd)
{
	CString str;
	str.Format(_T("<CLinePoint>Sel %d<Ele Sp(X%0.3f Y%0.3f)->Ep(X%0.3f Y%0.3f)>")
		,GetSelected(),GetPoint(TRUE).x,GetPoint(TRUE).y,
		GetPoint(FALSE).x,GetPoint(FALSE).y);
	return str;
}


void CLinePoint::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
	CDPoint pt11,pt12;
	pt11.x = pView->WindowRight-MARGIN_CLIPPER;
	pt11.y = MARGIN_CLIPPER;
	pt12.x = MARGIN_CLIPPER;
	pt12.y = pView->WindowBottom-MARGIN_CLIPPER;

	CPoint pt1;
	pt1 = GetOriginPoint().Real2Screen(pView);
	switch(GetDrawStyle())
	{
		case POINT_USUAL:
		{
			pDC->MoveTo(pt1.x-LENGTH_POINT,pt1.y);
			pDC->LineTo(pt1.x+LENGTH_POINT,pt1.y);
			pDC->MoveTo(pt1.x,pt1.y-LENGTH_POINT);
			pDC->LineTo(pt1.x,pt1.y+LENGTH_POINT);
		}break;
	}
}

void CLinePoint::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint pt1 = GetOriginPoint();
	if(IsInRect(pt1,&rect))
	{
		pt1.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,penwidth,x,y,xScale,yScale,Rotation,cx,cy);
	}
/*	MyELEMENT ele;
	double scale;
	scale = ptBase.z;
	if(g_DetectLine2In(rect.left,rect.bottom,rect.right,rect.top,pt1.x,pt1.y,pt1.x,pt1.y,ele))
	{
		pt1.x = ele.ptStart.x;
		pt1.y = ele.ptStart.y;
		pt1.z = ele.ptStart.z;
		CPen pen(PS_SOLID, 1, col);
		CPen *old = pDC->SelectObject(&pen);
		pt1 = pt1.Scale(ptBase,scale,scale);
		pt1 *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		CDPoint ptPrintPageCenter = CDPoint(pInfo->m_rectDraw.right/2.,fabs(pInfo->m_rectDraw.bottom/2.));
		ptBase *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		pt1 += (ptPrintPageCenter - ptBase);
		CDPoint pt2=pt1;
		switch(GetDrawStyle())
		{
			case POINT_USUAL:
			{
				pDC->MoveTo(pt2.x-LENGTH_PRINT,pt2.y);
				pDC->LineTo(pt2.x+LENGTH_PRINT,pt2.y);
				pDC->MoveTo(pt2.x,pt2.y-LENGTH_PRINT);
				pDC->LineTo(pt2.x,pt2.y+LENGTH_PRINT);
	//		Ellipse( hdc,pt2.x-6,pt2.y-6,pt2.x+6,pt2.y+6);
			}break;
			case POINT_DOT:
			{
				SetPixel(hdc,pt2.x,pt2.y,col);
			}break;
		}
		pDC->SelectObject(old);
	}
*/
}

void CLinePoint::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
	static CDPoint pt;
	pt = GetOriginPoint();
	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		Display(pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else
		DefineDisplay(pView->ZoomLevel);

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CLinePoint::DisplayCircle()
{
	double dAngle,dCAng;
	CDPoint ptS;
	dAngle = (PI+PI) / 36;
	ptS = m_ptOrigin.Rotate((dAngle/2)-(PI/2),GetRad());
	dCAng = m_ptOrigin.Angle(ptS);
	glBegin(GL_LINE_STRIP);		
	for(int i = 0;i<37;i++)
	{
		glVertex3d(ptS.x, ptS.y, ptS.z);
		ptS = m_ptOrigin.Rotate(dAngle+dCAng,GetRad());
		dCAng += dAngle;
	}
	glEnd();
}

void CLinePoint::DisplayTryangle(int noEdge)
{
	double dAngle,dCAng;
	CDPoint ptS;
	dAngle = (PI+PI) / noEdge;
	ptS = m_ptOrigin.Rotate((dAngle/2)-(PI/2),GetRad());
	dCAng = m_ptOrigin.Angle(ptS);
	glBegin(GL_LINE_STRIP);		
	for(int i = 0;i<noEdge+1;i++)
	{
		glVertex3d(ptS.x, ptS.y, ptS.z);
		ptS = m_ptOrigin.Rotate(dAngle+dCAng,GetRad());
		dCAng += dAngle;
	}
	glEnd();
}

void CLinePoint::DisplayCross()
{
	glBegin(GL_LINES);		
		glVertex3d(m_ptOrigin.x-GetRad(),m_ptOrigin.y,m_ptOrigin.z);
		glVertex3d(m_ptOrigin.x+GetRad(),m_ptOrigin.y,m_ptOrigin.z);
		glVertex3d(m_ptOrigin.x,m_ptOrigin.y-GetRad(),m_ptOrigin.z);
		glVertex3d(m_ptOrigin.x,m_ptOrigin.y+GetRad(),m_ptOrigin.z);
	glEnd();
}

void CLinePoint::Display_Circle_Cross()
{
	CDPoint ptS;
	DisplayCircle();
	double ang = PI/4;
	glBegin(GL_LINES);		
		ptS = m_ptOrigin.Rotate(ang,GetRad());
		glVertex3d(ptS.x, ptS.y, ptS.z);
		ptS = m_ptOrigin.Rotate(ang+PI,GetRad());
		glVertex3d(ptS.x, ptS.y, ptS.z);
	glEnd();
	glBegin(GL_LINES);		
		ptS = m_ptOrigin.Rotate(ang*3,GetRad());
		glVertex3d(ptS.x, ptS.y, ptS.z);
		ptS = m_ptOrigin.Rotate((ang*3)+PI,GetRad());
		glVertex3d(ptS.x, ptS.y, ptS.z);
	glEnd();
}
void CLinePoint::DisplayStyle(unsigned short style)
{
	switch(style)
	{
		case POINT_CROSS:
		case POINT_USUAL:
		{
			DisplayCross();
		}break;
		case POINT_DOT:
		{
			glBegin(GL_POINTS);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(m_ptOrigin.x,m_ptOrigin.y,m_ptOrigin.z);
			glEnd();
		}break;
		case POINT_TRYANGLE:
			DisplayTryangle(3);
			break;
		case POINT_CIR_TRYANGLE:
		{
			DisplayCircle();
			DisplayTryangle(3);
		}break;
		case POINT_CIR_RECT:
		{
			DisplayCircle();
			DisplayTryangle(4);
		}break;
		case POINT_CIR_CROSS:
		{
			Display_Circle_Cross();
		}break;
		case POINT_CIRCLE:
		{
			DisplayCircle();
		}break;
		case POINT_RECT:
		{
			DisplayTryangle(4);
		}break;
	}
}
void CLinePoint::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	glDisable(GL_LIGHTING);
//	glDisable(GL_COLOR_MATERIAL);
//	glDisable(GL_DEPTH_TEST);
//	g_GetSizePoint
	CDPoint pt1;
	pt1 = GetOriginPoint();
	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		SetNoGenList(glGenLists(2));
		m_bDirty = true;
	}
	if(m_bDirty == true)
	{
		BeginList(GetNoGenList(),GL_COMPILE);
		glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
		glSetLineType(0,pView->ZoomLevel);
//		pt1.SetDrawStyle(m_drawstyle);
//		pt1.Display(pView,rgbcolor);
		DisplayStyle(m_drawstyle);
		EndList();

		rgbcolor = CadColor[g_Color_Select()];
		BeginList(GetNoGenList()+1,GL_COMPILE);
		glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
//		pt1.Display(pView,rgbcolor);
		DisplayStyle(m_drawstyle);
		EndList();
		glDisable(GL_LINE_STIPPLE);
		m_bDirty = false;
	}
	DefineDisplay(pView->ZoomLevel);
/*	if(GetSelected() == FALSE)
		glCallList(m_ngenList);
	else
		glCallList(m_ngenList+1);
*/
}

void CLinePoint::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	glDisable(GL_LIGHTING);
//	glDisable(GL_COLOR_MATERIAL);
//	glDisable(GL_DEPTH_TEST);
//	g_GetSizePoint
	CDPoint pt1;
	pt1 = GetOriginPoint();
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
//	glSetLineType(LINETYPE_CONTINUOS,pView->ZoomLevel);
//	pt1.Display(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
//	glPushMatrix();
/*	if(GetDrawStyle() == POINT_USUAL)
	{
		CDPoint pt1;
		pt1 = GetOriginPoint();
		glTranslated(pt1.x,pt1.y,0);
		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		glScaled(1/pView->ZoomLevel,1/pView->ZoomLevel,1.0f);
		glTranslated(-pt1.x,-pt1.y,0);
	}
*/
	pt1.Display(pView,rgbcolor);
	glDisable(GL_LINE_STIPPLE);
//	glPopMatrix();

}

void CLinePoint::DefineDisplay(double scale,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	glPushMatrix();
/*	if(GetDrawStyle() == POINT_USUAL)
	{
		CDPoint pt1;
		pt1 = GetOriginPoint();
		glTranslated(pt1.x,pt1.y,0);
		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		glScaled(1/scale,1/scale,1.0f);
		glTranslated(-pt1.x,-pt1.y,0);
	}
	else
	{
		glTranslated(cx+x,cy+y,0);
		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		glScaled(xScale,yScale,1.0f);
		glTranslated(-cx,-cy,0);
	}
*/
		CDPoint pt1;
		pt1 = GetOriginPoint();
		glTranslated(pt1.x,pt1.y,0);
		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		glScaled(1/scale,1/scale,1.0f);
		glTranslated(-pt1.x,-pt1.y,0);

	if(GetSelected() == FALSE)
		glCallList(GetNoGenList());
	else
		glCallList(GetNoGenList()+1);
	glPopMatrix();
}

void CLinePoint::glDefineDisplay(HDC hdc, HGLRC hRC,VIEW * pView,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
		glTranslated(cx+x,cy+y,0);
		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		glScaled(xScale,yScale,1.0f);
		glTranslated(-cx,-cy,0);

/*
		if(GetSelected() == FALSE)
			glCallList(m_ngenList);
		else
			glCallList(m_ngenList+1);
*/
		COLORREF rgbcolor;
		if(GetSelected() == FALSE)
			rgbcolor = GetColorRGB();
		else
			rgbcolor = CadColor[g_Color_Select()];
		GetPoint().Display(pView,rgbcolor);

	glFlush();
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CLinePoint::DrawRect(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	glPushMatrix();

	CDPoint ptlt,ptrb;
	ptlt = GetPointRectTopLeft();
	ptrb = GetPointRectButtomRight();

		glTranslated(GetOriginPoint().x,GetOriginPoint().y,0);
		glScaled(1/pView->ZoomLevel,1/pView->ZoomLevel,1.0f);
		glTranslated(-GetOriginPoint().x,-GetOriginPoint().y,0);

	 glLineWidth(1);  
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	glBegin(GL_LINE_STRIP);
		glVertex2d(ptlt.x, ptlt.y);
		glVertex2d(ptrb.x, ptlt.y);
		glVertex2d(ptrb.x, ptrb.y);
		glVertex2d(ptlt.x, ptrb.y);
		glVertex2d(ptlt.x, ptlt.y);
   glEnd();

	glPopMatrix();
}

void CLinePoint::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	return;
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	CPoint pt1;
	pt1 = GetOriginPoint().Real2Screen(pView);
	if(g_DetectRectIn(-LENGTH_POINT,-LENGTH_POINT,pView->WindowRight,pView->WindowBottom,pt1.x,pt1.y))
	{
		HPEN		pen, oldpen;
		pen = CreatePen(PS_SOLID, 0, rgbcolor);
		oldpen = (HPEN)SelectObject(hdc, pen);

		switch(GetDrawStyle())
		{
			case POINT_USUAL:
			{
				MoveToEx(hdc,pt1.x-LENGTH_POINT,pt1.y,NULL);
				LineTo(hdc,pt1.x+LENGTH_POINT,pt1.y);
				MoveToEx(hdc,pt1.x,pt1.y-LENGTH_POINT,NULL);
				LineTo(hdc,pt1.x,pt1.y+LENGTH_POINT);
	//		Ellipse( hdc,pt1.x-6,pt1.y-6,pt1.x+6,pt1.y+6);
			}break;
			case POINT_DOT:
			{
				SetPixel(hdc,pt1.x,pt1.y,rgbcolor);
			}break;
		}
		SelectObject(hdc, oldpen);
		DeleteObject(pen);
	}
}

void CLinePoint::SetRect()
{
	switch(GetDrawStyle())
	{
		case POINT_USUAL:
		{
/*
			m_pRect->left = GetOriginPoint().x - GetRad();
			m_pRect->right = GetOriginPoint().x + GetRad();
			m_pRect->bottom = GetOriginPoint().y - GetRad();
			m_pRect->top = GetOriginPoint().y + GetRad();
*/
			m_pRect->bottom = m_pRect->top = GetOriginPoint().y;
			m_pRect->right = m_pRect->left = GetOriginPoint().x;
		}break;
		case POINT_DOT:
		default:
		m_pRect->bottom = m_pRect->top = GetOriginPoint().y;
		m_pRect->right = m_pRect->left = GetOriginPoint().x;
			break;
	}
}

CString CLinePoint::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_POINT);
	strinfo.Format(str,GetColorNo(),GetLayer(),
		GetOriginPoint().x-ptOrg.x,GetOriginPoint().y-ptOrg.y);
	return strinfo;
}


CDPoint CLinePoint::GetPoint(BOOL start)
{
	return GetOriginPoint();
}


BOOL CLinePoint::IsPtOnLine(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = TRUE;
	switch(GetDrawStyle())
	{
		case POINT_USUAL:
			break;
	}
	return rt;
//	return IsPtOnLine(GetOriginPoint(),GetOriginPoint(),v,ip,lng);
}

BOOL CLinePoint::IsPtOnLine(VIEW * pView,CDPoint pt1,CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = FALSE;
	CDPoint pt0,pt11,pt12,pt13,pt14;
	pt0 = GetOriginPoint();
	pt11=pt0;
	pt12=pt0;
	pt13=pt0;
	pt14=pt0;
	pt11.x -= GetRad();
	pt12.x += GetRad();
	pt13.y -= GetRad();
	pt14.y += GetRad();

	switch(GetDrawStyle())
	{
		case POINT_USUAL:
		{
			g_GetNearPoint(pt11.x,pt11.y,pt12.x,pt12.y,v.x,v.y,ip.x,ip.y);
			lng = ip.Length(v);
			double lng1;
			CDPoint ptint;
			g_GetNearPoint(pt13.x,pt13.y,pt14.x,pt14.y,v.x,v.y,ptint.x,ptint.y);
			lng1 = ptint.Length(v);
			if(lng1 < lng)
			{
				lng = lng1;
				rt = g_IsPtOn(pt13.x,pt13.y,pt14.x,pt14.y,ptint.x,ptint.y);
			}
			else
				rt = g_IsPtOn(pt11.x,pt11.y,pt12.x,pt12.y,ip.x,ip.y);
		}break;
	}
	return rt;
}

CDPoint CLinePoint::FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt)
{
	CDPoint ptPick;
	switch(snap)
	{
		case FIND_NEAREST:
		case FIND_NEAR:
		case FIND_CEN:
		case FIND_MID:
		case FIND_END:
		{
				ptPick = GetOriginPoint();
		}break;
	}
	return ptPick;
}

BOOL CLinePoint::IsSamePosition(CDraw * pDraw)
{
	BOOL rt = FALSE;
	double lng = g_GetIngore_EntLength();
	if(pDraw->GetShapeType() != ENT_POINT)
		return FALSE;
	rt = GetOriginPoint() == pDraw->GetOriginPoint();
	return rt;
}

int CLine::IsSamePosition_onlyOne(CDraw * pTar,CDPoint & pt1st)
{
	int rt=SAME_NONE_POINT;
	if(GetPoint().Length(pTar->GetPoint()) < ZERO)
	{
		pt1st = pTar->GetPoint(FALSE);
		rt = SAME_START_POINT;
	}
	else if(GetPoint().Length(pTar->GetPoint(FALSE)) < ZERO)
	{
		pt1st = pTar->GetPoint();
		rt = SAME_START_POINT;
	}
	else if(GetPoint(FALSE).Length(pTar->GetPoint()) < ZERO)
	{
		pt1st = pTar->GetPoint(FALSE);
		rt = SAME_END_POINT;
	}
	else if(GetPoint(FALSE).Length(pTar->GetPoint(FALSE)) < ZERO)
	{
		pt1st = pTar->GetPoint();
		rt = SAME_END_POINT;
	}
	return rt;
}

BOOL CLine::IsSamePositionLaser(CDraw * pTar,CDPoint & pt1st,CDPoint & pt2nd,int & mode,double tol)
{
	BOOL rt = FALSE;
	mode = 0;
	CDPoint ptNear,t1,t2,o1,o2;
	BOOL b1,b2;
	double lng;
	switch(pTar->GetShapeType())
	{
		case ENT_LINE:
		{
			b1 = IsPtOnLineLaser(pTar->GetOriginPoint(),t1,lng);
			b2 = IsPtOnLineLaser(pTar->GetEndPoint(),t2,lng);
			if(b1 && b2)
			{ // 다음 요소가 가공 요소에 모두 있을때
				if(fabs(GetLength()-pTar->GetLength()) < ZERO)
					mode = LASER_TAR_HIDDEN;
				else
				{
					mode = IsSamePosition_onlyOne(pTar,pt1st);
				}
				rt = TRUE;
			}
			else if(b1 == TRUE)
			{// 다음 요소의 시작점이 가공 요소 있을때
				BOOL bb1,bb2;
				bb1 = pTar->IsPtOnLineLaser(GetOriginPoint(),o1,lng);
				bb2 = pTar->IsPtOnLineLaser(GetEndPoint(),o2,lng);
				if(bb1 && bb2)
				{
					if((bb1 == TRUE) && (t1.Length(o1) > LASER_JOIN))
					{
						pt1st = o1;
						mode = LASER_CHANGE_NEXT;
						rt = TRUE;
					}
					else if((bb2 == TRUE) && (t1.Length(o2) > LASER_JOIN))
					{
						pt1st = o2;
						mode = LASER_CHANGE_NEXT;
						rt = TRUE;
					}
				}
				else if(bb1 || bb2)
				{
					if((bb1 == TRUE) && (t1.Length(o1) > LASER_JOIN))
					{
						pt1st = o1;
						mode = LASER_CHANGE_NEXT_BOTH;
						rt = TRUE;
					}
					else if((bb2 == TRUE) && (t1.Length(o2) > LASER_JOIN))
					{
						pt1st = o2;
						mode = LASER_CHANGE_NEXT_BOTH;
						rt = TRUE;
					}
				}
				else
				{
					mode = LASER_NON_CHANGE;
					rt = FALSE;
				}
			}
			else if(b2 == TRUE)
			{ // 다음 요소의 끝점이 가공 요소 있을때
				BOOL bb1,bb2;
				bb1 = pTar->IsPtOnLineLaser(GetOriginPoint(),o1,lng);
				bb2 = pTar->IsPtOnLineLaser(GetEndPoint(),o2,lng);
				if(bb1 && bb2)
				{
					if((bb1 == TRUE) && (t2.Length(o1) > LASER_JOIN))
					{
						pt1st = o1;
						mode = LASER_CHANGE_PRE_END;
						rt = TRUE;
					}
					else if((bb2 == TRUE) && (t2.Length(o2) > LASER_JOIN))
					{
						pt1st = o2;
						mode = LASER_CHANGE_PRE_END;
						rt = TRUE;
					}
				}
				else  if(bb1 || bb2)
				{
					if((bb1 == TRUE) && (t2.Length(o1) > LASER_JOIN))
					{
						pt1st = o1;
						mode = LASER_CHANGE_PRE_BOTH;
						rt = TRUE;
					}
					else if((bb2 == TRUE) && (t2.Length(o2) > LASER_JOIN))
					{
						pt1st = o2;
						mode = LASER_CHANGE_PRE_BOTH;
						rt = TRUE;
					}
				}
				else
				{
					mode = LASER_NON_CHANGE;
					rt = FALSE;
				}
			}
			else
			{
				b1 = pTar->IsPtOnLineLaser(GetOriginPoint(),t1,lng);
				b2 = pTar->IsPtOnLineLaser(GetEndPoint(),t2,lng);
				if(b1 && b2)
				{ // 다음 요소가 가공 요소에 모두 있을때
					pt1st = t1;
					pt2nd = t2;
					mode = LASER_ENT_SPLIT;
					rt = TRUE;
				}
			}
		}break;
	}
	return rt;
}


#if 0
double CLinePoint::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double lng;
	CDPoint Ipt;
	double dDist = -1.;

	ptPick = pt;
	if(IsPtOnLine(pView,GetOriginPoint(),ptPick,Ipt,lng))
	{
		lng *= pView->ZoomLevel;
		if((int)lng <= gap)
		{
			 dDist = 1.;
		}
		else if((lng <= nMaxGap) && (lng > gap))
			dDist = lng;

		if(dDist > 0)
		{
			switch(snap)
			{
				case FIND_NEAR:
				case FIND_CEN:
				case FIND_MID:
				case FIND_END:
					if(pt.Length(GetOriginPoint()) < pt.Length(GetEndPoint()))
						ptPick = GetOriginPoint();
					else
						ptPick = GetEndPoint();
				break;
				case FIND_NEAREST:
				{
				if((int)lng > gap)
					 dDist = -1.;
				}break;
			}
		}
	}
	else
	{
		CDPoint Spt,Ept;
		Ept = pt.Real2Screen(pView);
		Spt = GetOriginPoint().Real2Screen(pView);
		lng = Spt.Length(Ept);

		if(lng <= gap)
				dDist = 1.;
		else if((lng <= nMaxGap) && (lng > gap))
			dDist = lng;

		if(dDist > 0)
		{
			switch(snap)
			{
				case FIND_QRT:
				case FIND_MID:
				case FIND_CEN:
				case FIND_NEAR:
				case FIND_END:
				{
					ptPick = GetOriginPoint();
				}break;
				case FIND_NEAREST:
				{
					if((int)lng > gap)
							dDist = -1.;
				}break;
			}
		}
	}
	return dDist;
}
#endif
double CLinePoint::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double lng;
	CDPoint Spt,Ept;
	double dDist = -1.;

	Ept = pt.Real2Screen(pView);
	Spt = GetOriginPoint().Real2Screen(pView);
	lng = Spt.Length(Ept);

	if(lng <= gap)
			dDist = 1.;
	else if((lng <= nMaxGap) && (lng > gap))
		dDist = lng;

	if(dDist > 0)
	{
		switch(snap)
		{
			case FIND_QRT:
			case FIND_MID:
			case FIND_CEN:
			case FIND_NEAR:
			case FIND_END:
			{
				ptPick = GetOriginPoint();
			}break;
			case FIND_NEAREST:
			{
				if((int)lng > gap)
						dDist = -1.;
			}break;
		}
	}
	return dDist;
}

BOOL CLine::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("LINE"));
    dxfSaveHeaderAC1014(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, GetPoint().x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, GetPoint().y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 30, GetPoint().z);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 11, GetPoint(FALSE).x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 21, GetPoint(FALSE).y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 31, GetPoint(FALSE).z);
    return TRUE;
}
BOOL CLinePoint::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("POINT"));
    dxfSaveHeaderAC1014(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, GetPoint().x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, GetPoint().y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 30, GetPoint().z);
    return TRUE;
}