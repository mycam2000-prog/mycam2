#include "StdAfx.h"
#include "global_draw.h"

#include "line.h"
#include "arc.h"
#include "drawlinkarray.h"
#include "lwpolyline.h"
#include "Spline.h"
#include "Spline_NURBS.h"
#include "dxfSpline.h"

//#include "..\emtio\global.h"

IMPLEMENT_SERIAL(CSpline_NURBS,CObject,1)

CSpline_NURBS::CSpline_NURBS() : CDraw()
{
	SetShapeType(ENT_SPLINE);
	m_pEnt = new CLWPolyLine();
	m_pArrPt = new CPtrArray();
	m_pEnt->m_pNext = NULL;
	m_pArrDouble = NULL;
	m_noweight = 0;
}


CSpline_NURBS::~CSpline_NURBS()
{
	delete m_pEnt;
	int size = m_pArrPt->GetSize();
	for(int i = 0; i < size; i++)
		delete (CDPoint *)m_pArrPt->GetAt(i);
	m_pArrPt->RemoveAll();
	delete m_pArrPt;
	if(m_pArrDouble)
		delete [] m_pArrDouble;
//		clock_t start_time, end_time; 
//		start_time = clock();

	size = m_ControlPoints.GetSize();
//	for(int i = 0; i < size; i++)
//		delete (CDPoint *)m_ControlPoints[i];
	m_ControlPoints.RemoveAll();
	m_CurvePoints.RemoveAll();
	m_KnotsVector.RemoveAll();

	size=0;

//	end_time = clock();
//	TRACE(_T("  Size CSpline_NURBS %d Delete Text Time : %f\n"),size,((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
}

#define MAGIC_VER       0x4D43   // 'MC'
#define SPLINE_SERIAL_VERSION  2
//ver 2 setcontroSetContorlPoint 변경,Weight 배열 추가 (Rational spline 지원)
void CSpline_NURBS::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{
	// TODO: add saveing code here
		int i;
		ar << (WORD)MAGIC_VER;
		ar << (WORD)SPLINE_SERIAL_VERSION;

		ar << m_Flag;
		ar << m_noDeg;
		ar << m_noKnots;
		for(i=0; i < m_noKnots; i++)
		{
			ar << m_KnotsVector.GetAt(i);
		}
/*  ver = 1
		ar << m_noFits;
		for(i=0; i < m_noFits; i++)
		{
			ar << m_CurvePoints.GetAt(i).x << m_CurvePoints.GetAt(i).y << m_CurvePoints.GetAt(i).z;
		}
*/
		ar << m_noCtrls;
		for(i=0; i < m_noCtrls; i++)
		{
			ar << m_ControlPoints.GetAt(i).x << m_ControlPoints.GetAt(i).y << m_ControlPoints.GetAt(i).z;
		}

		int cnt =  m_Weight.size();
		ar << cnt;
		for(i=0; i < cnt; i++)
			ar << m_Weight[i];

	}
	else
	{
		// TODO: add loading code here
		int i;
		double x;
		CDPoint pt;
    WORD first;
    ar >> first;

    WORD ver = 1;
	   if (first == MAGIC_VER)          // 매직넘버 -> 새 포맷
    {
			ar >> ver;
       ar >> m_Flag;   // 새 버전: 버전 다음에 m_Flag
    }
    else                           // 구버전 -> first 가 m_Flag 값
    {
				WORD hi;
				ar >> hi;
				m_Flag = (int)(((DWORD)hi << 16) | first);
				ver = 1;
    }


//		ar >> m_Flag;
		ar >> m_noDeg;
		ar >> m_noKnots;
		for(i=0; i < m_noKnots; i++)
		{
			ar >> x;
			m_KnotsVector.Add(x);
		}
////////////////////////////////////
// version 1일때
		if(ver == 1)
		{
			ar >> m_noFits;
			for(i=0; i < m_noFits; i++)
			{
				ar >> pt.x >> pt.y >> pt.z;
				m_CurvePoints.Add(pt);
			}
			m_CurvePoints.RemoveAll();
		}
////////////////////////////////
		ar >> m_noCtrls;
		for(i=0; i < m_noCtrls; i++)
		{
			ar >> pt.x >> pt.y >> pt.z;
			m_ControlPoints.Add(pt);
		}

		if (ver >= 2)          // ← 반드시 버전 체크
		{
			double ww;
			ar >> m_noweight;
			if(m_noweight > 0)
			{
				m_Weight.clear();
        m_Weight.resize(m_noweight);
				for(i=0; i < m_noweight; i++)
				{
					ar >> m_Weight[i];
//					ar >> ww;
//					m_Weight.push_back(ww);
				}
			}
		}

    DXFENTSPLINE ent;
    DxfSplineClearEntity(ent);
    ent.Degree     = m_noDeg;
    ent.Flag       = (unsigned short)m_Flag;
    ent.nKnot      = m_noKnots;
    ent.nControlPt = m_noCtrls;

 // KnotsVector -> 배열
    std::vector<double> knots(m_noKnots);
    for (int i = 0; i < m_noKnots; i++)
        knots[i] = m_KnotsVector.GetAt(i);
    ent.pKnotValue = m_noKnots > 0 ? &knots[0] : NULL;

    // ControlPoints -> 배열
    std::vector<REALPOINT> ctrPts(m_noCtrls);
    for (int i = 0; i < m_noCtrls; i++)
    {
        ctrPts[i].x = m_ControlPoints.GetAt(i).x;
        ctrPts[i].y = m_ControlPoints.GetAt(i).y;
        ctrPts[i].z = m_ControlPoints.GetAt(i).z;
    }
    ent.pCtrPt = m_noCtrls > 0 ? &ctrPts[0] : NULL;

    // weight
    const double* pW = m_Weight.empty() ? NULL : &m_Weight[0];

    // 재계산
    std::vector<REALPOINT> pts;
    if (DxfSplineToPolyline(&ent, 0.001, pts, pW) && pts.size() >= 2)
    {
        m_CurvePoints.RemoveAll();
        for (size_t i = 0; i < pts.size(); i++)
        {
            CDPoint cp;
            cp.x = pts[i].x;
            cp.y = pts[i].y;
            cp.z = pts[i].z;
            m_CurvePoints.Add(cp);
        }
//				i = 538;
//	TRACE(_T("[Line ] %0.3f,%0.3f => %0.3f,%0.3f\n"),pts[5-1].x,pts[i-1].y,pts[i].x,pts[i].y);
    }

//		GenerateNurb(NULL,255);
//		if(IsReverse() == TRUE)
//		{
//			GetPolyLine()->Reverse();
//		}
//		ConvertToLineArc();
		Convert_Spline_LineArc();
		SetRect();
	}
}



void CSpline_NURBS::GetData(CDPoint pt[], int Count)
{
	for(int i = 0; i < Count; i++)
	{
		m_ControlPoints.Add(pt[i]);
	}
}

BOOL CSpline_NURBS::Reverse()
{
	BOOL rt = IsReverse();
	rt ^= 1;
	SetReverse(rt);
	return GetPolyLine()->Reverse();
}

CDPoint CSpline_NURBS::GetMiddlePoint()
{
	return m_pEnt->GetMiddlePoint();
}

double CSpline_NURBS::GetLength()
{
	return m_pEnt->GetLength();
}

double CSpline_NURBS::GetLengthCtrl()
{
	double lng = 0.;
	double lng1;
	CDPoint pt1,pt2;
	pt1 = m_ControlPoints.GetAt(0);
	int size = m_ControlPoints.GetSize();
	for(int i = 1; i < size; i++)
	{
		pt2 = m_ControlPoints.GetAt(i);
		lng1 = pt1.Length(pt2);
		lng += lng1;
		pt1 = pt2;
	}

	return lng;
}

UINT CSpline_NURBS::GetShapeTypeBits()
{
	return MY_SPLINE;
}
BOOL CSpline_NURBS::GetPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	return m_pEnt->GetPerpendicular(v,ip,lng);
}
CDPoint CSpline_NURBS::GetCtrlPoint(int i){return m_ControlPoints.GetAt(i);}
int CSpline_NURBS::GetNoCtrlPoint(){return m_noCtrls;}
int CSpline_NURBS::GetNoDegree(){return m_noDeg;}
int CSpline_NURBS::GetNURBSFlag()
{
	return m_Flag & 0xffff;
}

BOOL CSpline_NURBS::IsClosed()
{
	return m_Flag & 1;
}
BOOL CSpline_NURBS::IsReverse()
{
	return  ((m_Flag & 0x00010000) > 0) ? TRUE : FALSE;
}
void CSpline_NURBS::SetReverse(BOOL brvs)
{
	m_Flag &= 0xfffeffff;
	brvs <<= 16;
	m_Flag |= brvs;
}

double CSpline_NURBS::GetKnotVector(int i){return m_KnotsVector.GetAt(i);}
int CSpline_NURBS::GetNoKnots(){return m_noKnots;}
CDPoint * CSpline_NURBS::GetAtPoint(int no){return (CDPoint *)m_pArrPt->GetAt(no);}
int CSpline_NURBS::GetPointSize(){return m_pArrPt->GetSize();}

void CSpline_NURBS::AddPoint(CDPoint * pt)
{
	m_pArrPt->Add(pt);
}

BOOL CSpline_NURBS::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	int i;
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("SPLINE"));
	dxfSaveHeader(pFile, pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbSpline"));
	_ftprintf( pFile, _T("%d\n%d\n"),  70, GetNURBSFlag());
	_ftprintf( pFile, _T("%d\n%d\n"),  71, m_noDeg);
	_ftprintf( pFile, _T("%d\n%d\n"),  72, m_noKnots);
	_ftprintf( pFile, _T("%d\n%d\n"),  73, m_noCtrls);
	_ftprintf( pFile, _T("%d\n%d\n"),  74, 0);
	_ftprintf( pFile, _T("%d\n%0.7f\n"), 42, 1.0e-7);
	_ftprintf( pFile, _T("%d\n%0.7f\n"), 43, 1.0e-7);
	for (i = 0; i < m_noKnots; i++)
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 40, m_KnotsVector.GetAt(i));
	if ((GetNURBSFlag() & DXF_SPL_RATIONAL) && (int)m_Weight.size() == m_noCtrls)
	{
		for (i = 0; i < m_noCtrls; i++)
			_ftprintf( pFile, _T("%d\n%0.16f\n"), 41, m_Weight[i]);
	}
	for (i = 0; i < m_noCtrls; i++)
	{
		CDPoint pt = m_ControlPoints.GetAt(i);
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, pt.x);
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, pt.y);
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, pt.z);
	}
	return TRUE;
}

void CSpline_NURBS::DisplayControlPoint(VIEW * pView)
{
	int size = m_ControlPoints.GetSize();
	CDPoint pt;
	glColor3ub(128,0,0);
	glPointSize(4);
	glBegin(GL_POINTS);
	for(int i=0; i < size; i++)
	{
		pt = m_ControlPoints.GetAt(i);
		glVertex3d(pt.x,pt.y,0);
	}
	glEnd();
}


void CSpline_NURBS::DrawControlPoint(CDrawLinkArray * pArr)
{
	int Count = m_ControlPoints.GetSize();
	CLine * pPoint;
	for(int i = 0; i < Count; i++)
	{
		pPoint = new CLine(GetColorNo(),GetLayer(),m_ControlPoints.GetAt(i),m_ControlPoints.GetAt(i),TRUE);
		pArr->GetAt(GetLayer())->GetHead()->Add(pPoint);
	}
}

void CSpline_NURBS::Remake_Arc(CDPoint * pt1,CDPoint * pt2,CDPoint * pt3,CArc * pArc)
{
	CDPoint ptCen;
	double ang1,ang2,ba1,ba2,rad;
	int dir;
	g_GetCircle3Point(pt1->x,pt1->y,pt2->x,pt2->y,pt3->x,pt3->y,ptCen.x,ptCen.y,rad);
	ang1 = ptCen.Angle(*pt1);
	ang2 = ptCen.Angle(*pt2);
	ba1 = g_angbt(ang1,ang2);
	ba2 = g_angbt(ang2,ang1);
	if(ba1 < ba2)
		dir = DIR_CCW;
	else
		dir = DIR_CW;
	ang2 = ptCen.Angle(*pt3);

	pArc->SetOriginPoint(ptCen);
	pArc->SetRadius(rad);
	pArc->SetAngle(ang1,ang2);
	pArc->SetDir(dir);
/////////////////////////////////////////////////
// 2020 06 10
	if(pArc->GetLength() > (pt1->Length(*pt3)*2))
		pArc->ReverseDir();
////////////////////////////////////////
#ifdef _DEBUG
//pArc->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
}

void CSpline_NURBS::Draw_Spline(CDrawLinkArray * pArr,COLORREF col)
{
	CDraw * pDraw;
	CDPoint * pt, * pt1;
//	double rad,radold,ang,oldang,lng,lng2;
//	double ang1,ang2,ba1,ba2;
	BOOL bLine = FALSE;

	pt1 = GetAtPoint(0);
	int size = GetPointSize();
	for(int i = 1; i < size; i++)
	{
		pt = GetAtPoint(i);
		pDraw = new CLine(0,0,*pt1,*pt,TRUE);
		AddVertex(pDraw);
		pt1 = pt;
	}
}


void CSpline_NURBS::MoveRect(double x,double y,double z)
{
	m_pRect->top += y;
	m_pRect->bottom += y;
	m_pRect->left += x;
	m_pRect->right += x;
	m_pEnt->MoveRect(x,y,z);
}


void CSpline_NURBS::SetKnotVector(double dou[],int Count)
{
	for(int i = 0; i < Count; i++)
	{
		m_KnotsVector.Add(dou[i]);
	}
}

CDraw * CSpline_NURBS::Create_ClEle()
{
	return CreateEle();
}
CDraw * CSpline_NURBS::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CSpline_NURBS();
	pDraw->Duplicate(this);
	return pDraw;
}
void CSpline_NURBS::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	m_Flag = ((CSpline_NURBS*)pDraw)->m_Flag;
	m_noKnots = ((CSpline_NURBS*)pDraw)->m_noKnots;
	m_noFits = ((CSpline_NURBS*)pDraw)->m_noFits;
	m_noDeg = ((CSpline_NURBS*)pDraw)->m_noDeg;
	m_noCtrls = ((CSpline_NURBS*)pDraw)->m_noCtrls;
	int i;
	for(i=0; i < m_noKnots; i++)
		m_KnotsVector.Add(((CSpline_NURBS*)pDraw)->m_KnotsVector[i]);
	for(i=0; i < m_noCtrls; i++)
		m_ControlPoints.Add(((CSpline_NURBS*)pDraw)->m_ControlPoints[i]);
	for(i=0; i < m_noFits; i++)
		m_CurvePoints.Add(((CSpline_NURBS*)pDraw)->m_CurvePoints[i]);
//	GenerateNurb(NULL,255);
	m_pEnt->Duplicate(((CSpline_NURBS*)pDraw)->m_pEnt);
}

BOOL CSpline_NURBS::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	return m_pEnt->IsIntersectRect(min,max,ele);
}

int CSpline_NURBS::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	rt = m_pEnt->Intersection(pDraw,ptPick,ptInt,ele);
	return rt;
}

CDraw * CSpline_NURBS::Offset(CDPoint ptBase,double OffDist)
{
	return Offset(ptBase,OffDist,0.01);
//	return GetPolyLine()->Offset(ptBase,OffDist);
}
CDraw * CSpline_NURBS::Offset(double OffDist)
{
	return GetPolyLine()->Offset(OffDist);
}

BOOL CSpline_NURBS::IsPtOn(CDPoint v)
{
	return m_pEnt->IsPtOn(v);
}

void CSpline_NURBS::Move(double x,double y,double z)
{
	int i;
	for(i=0; i < m_noCtrls; i++)
	{
		m_ControlPoints[i].x += x;
		m_ControlPoints[i].y += y;
		m_ControlPoints[i].z += z;
	}
	for(i=0; i < m_noFits; i++)
	{
		m_CurvePoints[i].x = x;
		m_CurvePoints[i].y = y;
		m_CurvePoints[i].z = z;
	}

	m_pEnt->Move(x,y,z);
	m_pEnt->MoveRect(x,y,z);
	DWORD jj = m_pArrPt->GetSize();
	CDPoint * ptTemp;
	CDPoint ptMove(x,y,z);
	for(DWORD i=0; i < jj; i++)
	{
		ptTemp = (CDPoint*)m_pArrPt->GetAt(i);
		*ptTemp += ptMove;
	}
}
void CSpline_NURBS::Rotate(CDPoint ptCen,double ang)
{
	int i;
	for(i=0; i < m_noCtrls; i++)
	{
		m_ControlPoints[i] = m_ControlPoints[i].Rotate(ptCen,ang);
	}
	for(i=0; i < m_noFits; i++)
	{
		m_CurvePoints[i] = m_CurvePoints[i].Rotate(ptCen,ang);
	}
	DWORD jj = m_pArrPt->GetSize();
	CDPoint * ptTemp;
	for(DWORD i=0; i < jj; i++)
	{
		ptTemp = (CDPoint*)m_pArrPt->GetAt(i);
		*ptTemp = ptTemp->Rotate(ptCen,ang);
	}
	m_pEnt->Rotate(ptCen,ang);
	m_pEnt->SetRect();
}
void CSpline_NURBS::Mirror(CDPoint pt1,CDPoint pt2)
{
	int i;
	for(i=0; i < m_noCtrls; i++)
	{
		m_ControlPoints[i] = m_ControlPoints[i].Mirror(pt1,pt2);
	}
	for(i=0; i < m_noFits; i++)
	{
		m_CurvePoints[i] = m_CurvePoints[i].Mirror(pt1,pt2);
	}
	DWORD jj = m_pArrPt->GetSize();
	CDPoint * ptTemp;
	for(DWORD i=0; i < jj; i++)
	{
		ptTemp = (CDPoint*)m_pArrPt->GetAt(i);
		*ptTemp = ptTemp->Mirror(pt1,pt2);
	}
	m_pEnt->Mirror(pt1,pt2);
}

void CSpline_NURBS::Scale(CDPoint ptbase,double sx,double sy)
{
	int i;
	for(i=0; i < m_noCtrls; i++)
	{
		m_ControlPoints[i] = m_ControlPoints[i].Scale(ptbase,sx,sy);
	}
	for(i=0; i < m_noFits; i++)
	{
		m_CurvePoints[i] = m_CurvePoints[i].Scale(ptbase,sx,sy);
	}
	DWORD jj = m_pArrPt->GetSize();
	CDPoint * ptTemp;
	for(DWORD i=0; i < jj; i++)
	{
		ptTemp = (CDPoint*)m_pArrPt->GetAt(i);
		*ptTemp = ptTemp->Scale(ptbase,sx,sy);
	}
	m_pEnt->Scale(ptbase,sx,sy);
}





// ===========================================================================
// SetContorlPoint — weight 를 받아 DxfSplineToPolyline 에 함께 전달
// ===========================================================================
void CSpline_NURBS::SetContorlPoint(LPVOID pEntityData)
{
    PDXFENTSPLINE pSpline = (PDXFENTSPLINE)pEntityData;
    if (pSpline == NULL) return;
 
    // ---- 기존: 제어점 / fit point / knot 복사 (그대로 유지) ----
    m_Flag    = pSpline->Flag;
    m_noDeg   = pSpline->Degree;
    m_noCtrls = pSpline->nControlPt;
    m_noKnots = pSpline->nKnot;
    m_noFits  = pSpline->nFitPt;
 
    m_ControlPoints.RemoveAll();
    for (int i = 0; i < pSpline->nControlPt; i++)
    {
        CDPoint pt;
        pt.x = pSpline->pCtrPt[i].x;
        pt.y = pSpline->pCtrPt[i].y;
        pt.z = pSpline->pCtrPt[i].z;
        m_ControlPoints.Add(pt);
    }
 
    m_KnotsVector.RemoveAll();
    for (int i = 0; i < pSpline->nKnot; i++)
        m_KnotsVector.Add(pSpline->pKnotValue[i]);

		m_Weight.clear();
    for (int i = 0; i < pSpline->nWeight; i++)
        m_Weight.push_back(pSpline->pWeight[i]);
		
    // ★ weight 는 pSpline 에 멤버가 없으므로
    //   ReadSplineData 호출부에서 벡터를 별도로 전달받아야 함.
    //   임시 해결: weight 없이 NULL 로 넘기면 non-rational 로 처리됨.
    //   Rational 스플라인이 왜곡되면 호출부 수정 필요.
 
    // ---- DxfSpline.cpp 평가기로 폴리라인 생성 ----
    std::vector<REALPOINT> pts;
    const double* pW = NULL;    // ← weight 벡터가 있으면 &weights[0] 로 교체
    if (pSpline->pWeight != NULL &&
       pSpline->nWeight == pSpline->nControlPt)
		{
				m_noweight = pSpline->nControlPt;
       pW = pSpline->pWeight;
		}

    if (DxfSplineToPolyline(pSpline, 0.001, pts, pW) && pts.size() >= 2)
    {
        // 결과를 m_CurvePoints 에 저장
        m_CurvePoints.RemoveAll();
        for (size_t i = 0; i < pts.size(); i++)
        {
            CDPoint cp;
            cp.x = pts[i].x;
            cp.y = pts[i].y;
            cp.z = pts[i].z;
            m_CurvePoints.Add(cp);
        }
    }
//		int zz = m_CurvePoints.GetSize();
//		ConvertToLineArc();
		Convert_Spline_LineArc();
//		zz = m_pEnt->GetSize();
//		m_CurvePoints.RemoveAll();
    SetRect();
}
 

void CSpline_NURBS::SetRect()
{
	m_pEnt->SetRect();
	memcpy(m_pRect,m_pEnt->GetRect(),sizeof(REALRECT));
}

void CSpline_NURBS::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	m_pEnt->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth);
}

void CSpline_NURBS::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);
	glPushMatrix();
  glDrawBuffer(GL_FRONT);
  glEnable(GL_COLOR_LOGIC_OP);

	Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);

	glFlush();

	// restore all the drawing modes
//	glPopAttrib();
  glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}
CDPoint CSpline_NURBS::NearPoint(CDPoint * pt, int &mode)
{
	return GetPolyLine()->NearPoint(pt,mode);
}

void CSpline_NURBS::DrawSquare(VIEW * pView)
{
	GetPolyLine()->DrawCurvePoint();
}

void CSpline_NURBS::DefineDisplay(double scale,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	glPushMatrix();
//		glTranslated(cx+x,cy+y,0);
//		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
//		glScaled(xScale,yScale,1.0f);
//		glTranslated(-cx,-cy,0);
		if(GetSelected() == FALSE)
			glCallList(GetNoGenList());
		else
			glCallList(GetNoGenList()+1);
	glPopMatrix();
}


void CSpline_NURBS::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		SetNoGenList(glGenLists(2));
		m_bDirty = true;
	}

	if(m_bDirty == true)
	{
		CDPoint pt;
		if(rgbcolor < 0)
			rgbcolor = GetColorRGB();
		BeginList(GetNoGenList(),GL_COMPILE);
			glSetLineType(ltype,pView->ZoomLevel);
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));

			m_pEnt->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
#ifdef _DEBUG
			if(m_CurvePoints.GetCount() > 0)
			{
				rgbcolor = RGB(128,128,0);
				glBegin(GL_LINE_STRIP);
				glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
				pt = m_CurvePoints[0];
				glVertex3d(pt.x, pt.y, pt.z);
				for(int i=1; i < m_CurvePoints.GetCount(); i++)
				{
					pt = m_CurvePoints[i];
					glVertex3d(pt.x, pt.y, pt.z);
				}
				glEnd();
			}

#endif

//			DrawSquare(pView);
#ifdef _DEBUG
//			DisplayControlPoint(pView);
#endif
		EndList();

		BeginList(GetNoGenList()+1,GL_COMPILE);
			rgbcolor = CadColor[g_Color_Select()];
			glSetLineType(ltype,pView->ZoomLevel);
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
/*      glBegin(GL_LINE_STRIP);
			for(int i=0; i < m_CurvePoints.GetCount(); i++)
			{
				pt = m_CurvePoints[i];
        glVertex3d(pt.x, pt.y, pt.z);
			}
      glEnd();
*/
			m_pEnt->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		EndList();
		m_bDirty = false;
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else
		DefineDisplay();
/*
	if(GetSelected() == FALSE)
		glCallList(GetNoGenList());
	else
		glCallList(GetNoGenList()+1);
*/
}

void CSpline_NURBS::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
#ifdef _DEBUG
	int co = GetColorNo();
	if(co == 1)
	{
		TRACE(_T("Control no = %d\n"),GetNoCtrlPoint());
	}
#endif
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	glSetLineType(ltype,pView->ZoomLevel);
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	m_pEnt->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
}


void CSpline_NURBS::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	m_pEnt->PlotEntity(pView,hdc,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
}
CDPoint CSpline_NURBS::FarPoint(CDPoint * pt, int &mode)
{
	return GetPolyLine()->FarPoint(pt,mode);
}

CDPoint CSpline_NURBS::GetPoint(BOOL start)
{
	return GetPolyLine()->GetPoint(start);
}

CDPoint CSpline_NURBS::GetDirectionTool(int dir,CDPoint ptStart,CDPoint ptOn,CDPoint & ptEnd)  // dir 0=왼쪽 1=오른쪽으로 진행함
{
	CDPoint ptFar;
	return ptFar;
}

BOOL CSpline_NURBS::IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng)
{
	BOOL rt;
	rt = GetPolyLine()->IsColseFind(ptStart,ptNear,lng);
	return rt;
}

double CSpline_NURBS::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double lng;
	lng = m_pEnt->FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
	return lng;
}

CDraw * CSpline_NURBS::FindItemEnt(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap)
{
//	int cnt;
	CDraw * pDraw;
	double lng;
	pDraw = m_pEnt->FindItemPoint(snap,pView,gap,pt,ptPick,nMaxGap,lng);
//	cnt = m_pEnt->FindAt(pDraw);
//	return cnt;
	return pDraw;
}


void CSpline_NURBS::AddVertexPoint(CDPoint  * ppt)
{
	GetPolyLine()->AddVertexPoint(ppt);
}
void CSpline_NURBS::AddVertex(CDraw * pDraw)
{
	GetPolyLine()->AddVertexDraw(pDraw);
}


CString CSpline_NURBS::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_SPLINE);
	CString sztype;
	strinfo.Format(str,GetColorNo(),GetLayer(),m_pEnt->GetSize()-1,
		GetNURBSFlag(),GetNoDegree(),GetNoKnots(),GetNoCtrlPoint(),GetNoWeight());
	return strinfo;
}

void CSpline_NURBS::Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo)
{
//	int lay = GetLayer();
//	m_pEnt->SetLayer(lay,true);
	CDraw *pNew;
	pNew = m_pEnt->CreateEle();
	pAdd->Add(pNew);
	pUndo->AddUndo(pNew);
//	m_pEnt->Explode(pAdd,pUndo);
}

void CSpline_NURBS::SetLayer(short lay,bool bChild)
{
	m_Header.Layer = lay;
	m_pEnt->SetLayer(lay,bChild);
}

void CSpline_NURBS::SetColor(short col,bool bChild)
{
	m_Header.Color = col;
	m_pEnt->SetColor(col,bChild);
}
void CSpline_NURBS::SetEntityHeader(ENTITYHEADER * pHeader)
{
	memcpy(&m_Header,pHeader,sizeof(ENTITYHEADER));
	memcpy(&m_pEnt->m_Header,pHeader,sizeof(ENTITYHEADER));
	m_pEnt->SetColor(GetColorNo(),true);
	m_pEnt->SetShapeType(ENT_LWPOLYLINE);
	return;
}

void CSpline_NURBS::SetLineType(int type,bool bChild)
{
	m_Header.LTypeObjhandle = type;
	m_pEnt->SetLineType(type,bChild);
}
