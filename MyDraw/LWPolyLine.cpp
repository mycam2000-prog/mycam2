#include "StdAfx.h"
#include "LWPolyLine.h"
#include "global_draw.h"
#include "cl_group.h"
#include "line.h"
#include "arc.h"

IMPLEMENT_SERIAL(CLWPolyLine,CObject,1)

CLWPolyLine::CLWPolyLine(void)
{
	m_plwPline = new ENTLWPOLYLINE;
	memset(m_plwPline,0,sizeof(ENTLWPOLYLINE));
	SetShapeType(ENT_LWPOLYLINE);
	m_pListVertex = new CPtrList();
}

CLWPolyLine::CLWPolyLine(CDraw * pHead)
{
	CDPoint pt = pHead->GetPoint();
	m_plwPline = new ENTLWPOLYLINE;
	memset(m_plwPline,0,sizeof(ENTLWPOLYLINE));
	SetShapeType(ENT_LWPOLYLINE);
	m_pListVertex = new CPtrList();
	ENT_LW_VERTEX * pVertex;
	pVertex = new ENT_LW_VERTEX;
	memset(pVertex,0,sizeof(ENT_LW_VERTEX));
	pVertex->Point.x = pt.x;
	pVertex->Point.y = pt.y;
	pVertex->Point.z = pt.z;

	if(pHead->GetShapeType() == ENT_ARC)
	{
		double theta = ((CArc*)pHead)->GetBetweenAng();
		double bulge = tan(theta/4.);
		if(((CArc*)pHead)->GetDir() == 0)
			bulge = 0 - bulge;
		pVertex->Bulge = bulge;
	}

	GetList()->AddTail(pVertex);
}

CLWPolyLine::CLWPolyLine(ENTLWPOLYLINE * plwPoly)
{
	m_plwPline = new ENTLWPOLYLINE;
	memcpy(m_plwPline,plwPoly,sizeof(ENTLWPOLYLINE));
	SetShapeType(ENT_LWPOLYLINE);
	m_pListVertex = new CPtrList();
	dxf2MyFormat(plwPoly);
}

CLWPolyLine::~CLWPolyLine(void)
{
	ENT_LW_VERTEX * pVertex = NULL;
	POSITION pos;//,posDel;
	pos = m_pListVertex->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		delete pVertex;
	//	pVertex = NULL;
	}
	m_pListVertex->RemoveAll();
	delete m_plwPline;
	delete m_pListVertex;
}

UINT CLWPolyLine::GetShapeTypeBits()
{
	return MY_LWPOLYLINE;
}

void CLWPolyLine::dxf2MyFormat(ENTLWPOLYLINE * plwPoly)
{
	ENT_LW_VERTEX * pVertex,*pAdd;
	int size = plwPoly->nVertex;
	if(size == 0)
		return;
	for(int i =0; i < size; i++)
	{
		pVertex = &plwPoly->pVertex[i];
		pAdd = new ENT_LW_VERTEX;
		memcpy(pAdd,pVertex,sizeof(ENT_LW_VERTEX));
		GetList()->AddTail(pAdd);
	}
 	if(IsClosedFlag() == TRUE)
	{
		pVertex = &plwPoly->pVertex[0];
		pAdd = new ENT_LW_VERTEX;
		memcpy(pAdd,pVertex,sizeof(ENT_LW_VERTEX));
		GetList()->AddTail(pAdd);
	}
	SetRect();
}

void CLWPolyLine::SetVertexSize(int no)
{
	if(no > 0)
		m_plwPline->nVertex = no;
	else
		m_plwPline->nVertex = GetList()->GetCount();
}
ENT_LW_VERTEX * CLWPolyLine::GetAt(int no)
{
	ENT_LW_VERTEX * pVertex = NULL;
	POSITION pos;//,posDel;
	pos = GetList()->FindIndex(no);
	ASSERT(pos);
	pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetAt(pos);
	return pVertex;
}

CDraw * CLWPolyLine::GetAtDraw(int no)
{
	CDraw draw;
	ENT_LW_VERTEX * pVertex = GetAt(no);
	return &draw;
}

void CLWPolyLine::AddVertex(ENT_LW_VERTEX * pVertex)
{
		GetList()->AddTail(pVertex);
}

void CLWPolyLine::AddVertexPoint(CDPoint * pPoint)
{
		ENT_LW_VERTEX * pVertex;
		pVertex = new ENT_LW_VERTEX;
		memset(pVertex,0,sizeof(ENT_LW_VERTEX));
		pVertex->Point.x = pPoint->x;
		pVertex->Point.y = pPoint->y;
		GetList()->AddTail(pVertex);
		pVertex = NULL;
}

void CLWPolyLine::SetVertex(LPVOID pEntityData)
{
	m_plwPline = (PENTLWPOLYLINE)pEntityData;
/*	int i;
	ENTVERTEX * pVertex;
	m_nVertex = ((PENTLWPOLYLINE)pEntityData)->nVertex;
	m_nFlag = ((PENTLWPOLYLINE)pEntityData)->Flag;
	for(i=0; i< m_nVertex; i++)
	{
		pVertex = new ENTVERTEX;
		memset(pVertex,0,sizeof(ENTVERTEX));
		memcpy(pVertex,&((PENTLWPOLYLINE)pEntityData)->pVertex[i],sizeof(ENTVERTEX));
		AddVertex(pVertex);
	}
*/
}

void CLWPolyLine::AddVertexDraw(CDraw * pDraw)
{
/*
if(GetList()->GetCount() == 0)
	{
		ENT_LW_VERTEX * pAdd;
		pAdd = new ENT_LW_VERTEX;
		memset(pAdd,0,sizeof(ENT_LW_VERTEX));
		if(pDraw->GetShapeType() == ENT_LINE)
		{
			pAdd->Point.x = pDraw->GetPoint().x;
			pAdd->Point.y = pDraw->GetPoint().y;
			GetList()->AddTail(pAdd);
		}
	}
*/

	ENT_LW_VERTEX * pAdd;
	pAdd = new ENT_LW_VERTEX;
	memset(pAdd,0,sizeof(ENT_LW_VERTEX));
	if(pDraw->GetShapeType() == ENT_LINE)
	{
		pAdd->Point.x = pDraw->GetPoint(FALSE).x;
		pAdd->Point.y = pDraw->GetPoint(FALSE).y;
	}
	else
	{
		((CArc*)pDraw)->Change2Vertex(pAdd);
	}
	GetList()->AddTail(pAdd);
}

CDPoint CLWPolyLine::AddVertexOld(CDraw * pDraw,CDPoint * ptPre)
{
	CDPoint ptOld;
	ENT_LW_VERTEX * pAdd;
	pAdd = new ENT_LW_VERTEX;
	memset(pAdd,0,sizeof(ENT_LW_VERTEX));

	if(pDraw->GetShapeType() == ENT_LINE)
	{
		if(ptPre->Length(pDraw->GetPoint()) < ptPre->Length(pDraw->GetPoint(FALSE)))
		{
			pAdd->Point.x = pDraw->GetPoint().x;
			pAdd->Point.y = pDraw->GetPoint().y;
			ptOld = pDraw->GetPoint(FALSE);
		}
		else
		{
			pAdd->Point.x = pDraw->GetPoint(FALSE).x;
			pAdd->Point.y = pDraw->GetPoint(FALSE).y;
			ptOld = pDraw->GetPoint();
		}
	}
	else
	{
		if(ptPre->Length(pDraw->GetPoint(FALSE)) < ptPre->Length(pDraw->GetPoint()))
			((CArc*)pDraw)->SwapData();
		((CArc*)pDraw)->Change2Vertex(pAdd);
		ptOld = pDraw->GetPoint(FALSE);
	}
	GetList()->AddTail(pAdd);
	return ptOld;
}

void CLWPolyLine::RepleaceBulge(CArc * pArc,CDPoint * pt,int mode)
{
	POSITION pos;
	ENT_LW_VERTEX * pVertex;
	if(mode == 0)
		pos = GetList()->GetHeadPosition();
	else
		pos = m_pListVertex->GetHeadPosition();

	pVertex = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
	if(pVertex->Bulge != 0)
	{
		pArc->Change2Vertex(pVertex);
	}
}

CDraw * CLWPolyLine::FindItemPoint(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,double & lng)
{
	CDraw draw;
	return &draw;
}

BOOL CLWPolyLine::CL_Add(int color,CCl_Group * pGrp,CDPoint & ptOld)
{
	return TRUE;
}

BOOL CLWPolyLine::Reverse()
{
	CPtrList listrvs;
	ENT_LW_VERTEX * pVertex,*pPre;
	POSITION pos;
	pos = GetList()->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		if(pVertex->Bulge != 0)
			pVertex->Bulge = -(pVertex->Bulge);
		listrvs.AddHead(pVertex);
	}
	GetList()->RemoveAll();

	double bulge;
	pos = listrvs.GetHeadPosition();
	pPre = (ENT_LW_VERTEX*)listrvs.GetNext(pos);
	GetList()->AddHead(pPre);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)listrvs.GetNext(pos);
		bulge = pVertex->Bulge;
		pPre->Bulge = bulge;
		pPre = pVertex;
		m_pListVertex->AddTail(pPre);
	}
	pVertex->Bulge = 0.;
#ifdef _DEBUG
	pos = GetList()->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	}
#endif
return TRUE;
}

void CLWPolyLine::SetSize()
{
	UINT size = GetSize();
	GetPolyLine()->nVertex = size;
}

UINT CLWPolyLine::GetSize()
{
	return GetList()->GetCount();
}

void CLWPolyLine::DrawCurvePoint()
{
	ENT_LW_VERTEX * pVertex;
	glColor3ub(0,128,0);
	glPointSize(4);
	pVertex = GetAt(0);
	glBegin(GL_POINTS);
		glVertex3d(pVertex->Point.x,pVertex->Point.y,0);
  glEnd();
	glColor3ub(128,128,128);
	POSITION pos;
	pos = GetList()->GetHeadPosition();
	GetList()->GetNext(pos);
	glBegin(GL_POINTS);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		glVertex3d(pVertex->Point.x,pVertex->Point.y,0);
	}
	glEnd();
}

void CLWPolyLine::SetColor(short col,bool bChild)
{
	m_Header.Color = col;
}

void CLWPolyLine::SetRect()
{
	m_pRect->bottom = m_pRect->left = DBL_MAX;
	m_pRect->right = m_pRect->top = -DBL_MAX;

	ENT_LW_VERTEX * pVertex;
	POSITION pos;
	pos = GetList()->GetHeadPosition();
	int size = GetList()->GetCount();
	if(GetList()->GetCount() == 3)
	{
		ENT_LW_VERTEX * pPre;
		pPre = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		while (pos != NULL)
		{
			pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
			if(pPre->Bulge == 0)
			{
				m_pRect->top = __max(m_pRect->top, pPre->Point.y);
				m_pRect->bottom = __min(m_pRect->bottom, pPre->Point.y);
				m_pRect->left = __min(m_pRect->left, pPre->Point.x);
				m_pRect->right = __max(m_pRect->right, pPre->Point.x);
			}
			else
			{
				CArc arc;
				Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
				arc.SetRect();
				m_pRect->top = __max(m_pRect->top, arc.GetRect()->top);
				m_pRect->bottom = __min(m_pRect->bottom, arc.GetRect()->bottom);
				m_pRect->left = __min(m_pRect->left, arc.GetRect()->left);
				m_pRect->right = __max(m_pRect->right, arc.GetRect()->right);
			}
			pPre = pVertex;
		}
		m_pRect->top = __max(m_pRect->top, pVertex->Point.y);
		m_pRect->bottom = __min(m_pRect->bottom, pVertex->Point.y);
		m_pRect->left = __min(m_pRect->left, pVertex->Point.x);
		m_pRect->right = __max(m_pRect->right, pVertex->Point.x);
	}
	else
	{
		while (pos != NULL)
		{
				pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
				m_pRect->top = __max(m_pRect->top, pVertex->Point.y);
				m_pRect->bottom = __min(m_pRect->bottom, pVertex->Point.y);
				m_pRect->left = __min(m_pRect->left, pVertex->Point.x);
				m_pRect->right = __max(m_pRect->right, pVertex->Point.x);
TRACE(_T("SetRect pVertex x %0.3f,y %0.3f\n"),pVertex->Point.x,pVertex->Point.y);
		}
	}
/*	int size = GetPolyLine()->nVertex;
	for(int i =0; i < size; i++)
	{
		pVertex = &GetPolyLine()->pVertex[i];
		m_pRect->top = __max(m_pRect->top, pVertex->Point.y);
		m_pRect->bottom = __min(m_pRect->bottom, pVertex->Point.y);
		m_pRect->left = __min(m_pRect->left, pVertex->Point.x);
		m_pRect->right = __max(m_pRect->right, pVertex->Point.x);
	}
*/
}

CDPoint CLWPolyLine::FarPoint(CDPoint * pt, int &mode)
{
	CDPoint ptFar,pts,pte;
	pts = GetPoint(TRUE);
	pte = GetPoint(FALSE);
	if(pt->Length(pts) <= pt->Length(pte))
	{
		ptFar = pte;
		mode = 1;
	}
	else
	{
		ptFar = pts;
		mode = 0;
	}
 return ptFar;
}


CDPoint CLWPolyLine::NearPoint(CDPoint * pt, int &mode)
{
	CDPoint ptNear,pts,pte;
	pts = GetPoint(TRUE);
	pte = GetPoint(FALSE);
	if(pt->Length(pts) <= pt->Length(pte))
	{
		ptNear = pts;
		mode = 0;
	}
	else
	{
		ptNear = pte;
		mode = 1;
	}
 return ptNear;
}

CDPoint CLWPolyLine::GetPoint(BOOL start)
{
	CDPoint pt;
	ENT_LW_VERTEX * pVertex;
	POSITION pos;//,posDel;
	if(start == TRUE)
		pos = GetList()->GetHeadPosition();
	else
		pos = GetList()->GetTailPosition();

	pVertex = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
	pt.x = pVertex->Point.x;
	pt.y = pVertex->Point.y;
	pt.z = GetElevation();
	return pt;
}

void CLWPolyLine::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{
		ar << GetPolyLine()->nVertex;
		ar << GetPolyLine()->Elevation;
		ar << GetPolyLine()->Flag;
		ENT_LW_VERTEX * pVertex;
		POSITION pos;//,posDel;
		pos = m_pListVertex->GetHeadPosition();
		int no=0;
//		while(pos != NULL)
		while(no <  GetPolyLine()->nVertex)
		{
			pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
			ar << pVertex->Point.x << pVertex->Point.y;
			ar << pVertex->Flag;
			ar << pVertex->Bulge;
			no++;
		}
	}
	else
	{
		// TODO: add loading code here
		ar >> GetPolyLine()->nVertex;
		ar >> GetPolyLine()->Elevation;
		ar >> GetPolyLine()->Flag;
	  GetPolyLine()->pVertex = NULL;
		ENT_LW_VERTEX * pVertex;
		for(int i=0; i < GetPolyLine()->nVertex; i++)
		{
			pVertex = new ENT_LW_VERTEX;
			memset(pVertex,0,sizeof(ENT_LW_VERTEX));
			ar >> pVertex->Point.x >> pVertex->Point.y;
			ar >> pVertex->Flag;
			ar >> pVertex->Bulge;
			pVertex->Point.z = GetPolyLine()->Elevation;
			GetList()->AddTail(pVertex);
		}
		if(IsClosedFlag() == TRUE)
		{
			ENT_LW_VERTEX * pHead;
			POSITION pos;
			pos = m_pListVertex->GetHeadPosition();
			pHead = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
			pVertex = new ENT_LW_VERTEX;
			memset(pVertex,0,sizeof(ENT_LW_VERTEX));
			memcpy(&pVertex->Point,&pHead->Point,sizeof(pVertex->Point));
			GetList()->AddTail(pVertex);
		}
	}
}

void CLWPolyLine::MakeVertexArray()
{
//	GetPolyLine()->pVertex = new ENT_LW_VERTEX[GetPolyLine()->nVertex];
//	memset(GetPolyLine()->pVertex,0,sizeof(ENT_LW_VERTEX)*GetPolyLine()->nVertex);
}


void CLWPolyLine::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // 컴파일 중 -> 리스트 생성 금지
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
//		glCallList(m_ngenList);
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetSelected() == FALSE)
		glCallList(GetNoGenList());
	else
		glCallList(GetNoGenList()+1);


	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}


BOOL CLWPolyLine::Vertex2Arc(ENT_LW_VERTEX * pVertex, CDPoint * pte,CDPoint * ptins,CArc * pArc)
{
	REALPOINT rpt,rptins;
	rpt = pte->ConvertRealPoint();
	rptins = ptins->ConvertRealPoint();
	return Vertex2Arc(pVertex,&rpt,&rptins,pArc);
}
BOOL CLWPolyLine::Vertex2Arc(ENT_LW_VERTEX * pVertex, REALPOINT * pte,REALPOINT * ptins,CArc * pArc)
{
	BOOL rt = TRUE;
	CDPoint cx;
	double bulge = pVertex->Bulge;
	double a1, d1, a2, sa,ea,mx,my,rad,x1,y1,x2,y2;
	x2 = pVertex->Point.x;
	y2 = pVertex->Point.y;
	x1 = pte->x;
	y1 = pte->y;
	g_MiddlePoint(x1,y1,x2,y2,mx,my);
	a1= g_vector(x2,y2,mx,my);
	d1 = g_dist(x2,y2,mx,my);
	a2 = (PI/2.) - (atan(bulge) * 2);
	rad= d1 / cos(a2);
	a2 += a1;
	g_polarRad(x2,y2,a2,rad,cx.x,cx.y);
	cx.z = GetPolyLine()->Elevation;
	sa = cx.Angle(CDPoint(x2,y2));
	ea = cx.Angle(CDPoint(x1,y1));
	pArc->SetOriginPoint(cx);
	pArc->SetRadius(fabs(rad));
	pArc->SetAngle(sa,ea);

	if(bulge > 0)
		pArc->SetDir(DIR_CCW);
	else 
		pArc->SetDir(DIR_CW);
	pArc->SetRect();
	if(ptins != NULL)
	{
		CDPoint ptEnd;
		ptEnd = ptins;
		pArc->SetPoint(ptEnd,FALSE);
		double theta = pArc->GetBetweenAng();
		theta =  fabs(tan(theta/4.));
		if(bulge > 0)
			pVertex->Bulge = theta;
		else
			pVertex->Bulge = -theta;
	}
	return rt;
}

void CLWPolyLine::ConvertVertex2Arc(ENT_LW_VERTEX * pVertex, REALPOINT pte,CArc * pArc)
{
	BOOL rt = TRUE;
	CDPoint cx,ptEnd;
	ptEnd = &pte;
	pArc->SetPoint(ptEnd,FALSE);
	double theta = pArc->GetBetweenAng();
	pVertex->Flag =  unsigned short(tan(theta/4.));
}

double CLWPolyLine::GetLength()
{
	double tlng = 0.;
	CArc arc;
	CDPoint new_pt,old_pt;;
	ENT_LW_VERTEX * pVertex,* pOld;

	POSITION pos;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			tlng += g_dist(pOld->Point.x,pOld->Point.y,pVertex->Point.x,pVertex->Point.y);
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			tlng += arc.GetLength();
		}
		pOld = pVertex;
	}
	return tlng;
}

double CLWPolyLine::Tolerance2Length(double dtol,CLWPolyLine * pDraw)
{
	double lng,slng;
	slng = 1.e10;
	CArc arc;
	CDPoint new_pt,old_pt;;
	ENT_LW_VERTEX * pVertex,* pOld;

	POSITION pos;
	pos = pDraw->GetList()->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)pDraw->GetList()->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)pDraw->GetList()->GetNext(pos);
		if(pOld->Bulge != 0)
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			lng = arc.GetTolerance2Length(dtol);
			if(lng < slng)
				slng = lng;
		}
		pOld = pVertex;
	}
	return slng;
}

void CLWPolyLine::ConvertVertex2Line(CLWPolyLine * pPline,CPtrList * pList)
{
	POSITION pos;
	ENT_LW_VERTEX * pVertex;
	REALPOINT * pPt;
	pos = pPline->GetList()->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)pPline->GetList()->GetNext(pos);
		pPt = new REALPOINT;
		memcpy(pPt,&pVertex->Point,sizeof(REALPOINT));
		pList->AddTail(pPt);
	}
}


void CLWPolyLine::GetTailDraw(CLine & line,CArc & arc,int & type)
{
	CDraw draw;
	POSITION pos;
	ENT_LW_VERTEX *pPre,* pVertex;
	pos = GetList()->GetTailPosition();
	pVertex = (ENT_LW_VERTEX *)GetList()->GetPrev(pos);
	pPre = (ENT_LW_VERTEX *)GetList()->GetAt(pos);
	if(pPre->Bulge == 0)
	{
		type = ENT_LINE;
		line.SetRealPoint(&pPre->Point,&pVertex->Point);
	}
	else
	{
		type = ENT_ARC;
		Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
	}
}

void CLWPolyLine::GetHeadDraw(CLine & line,CArc & arc,int & type)
{
	CDraw draw;
	POSITION pos;
	ENT_LW_VERTEX *pPre,* pVertex;
	pos = GetList()->GetHeadPosition();
	pPre = (ENT_LW_VERTEX *)GetList()->GetNext(pos);
	pVertex = (ENT_LW_VERTEX *)GetList()->GetAt(pos);
	if(pPre->Bulge == 0)
	{
		type = ENT_LINE;
		line.SetRealPoint(&pPre->Point,&pVertex->Point);
	}
	else
	{
		type = ENT_ARC;
		Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
	}
}

void CLWPolyLine::ConvertVertex2Point(double tlng,double div,CLWPolyLine * pPline,CPtrList * pList)
{
	int ltype;
	double slng,lngBoundary,rem,lngsum;
	lngBoundary = div + (div/2.);
	CArc arc;
	CLine line;
	CDPoint pt;
	ENT_LW_VERTEX * pVertex,* pOld;
	REALPOINT * pPt;
	POSITION pos;
	pos = pPline->GetList()->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)pPline->GetList()->GetNext(pos);
	slng = tlng;
	int no=0;
	rem = 0.;
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)pPline->GetList()->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			ltype = ENT_LINE;
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			if(no == 0)
			{
				pPt = new REALPOINT;
				pt = line.GetPoint(TRUE);
				pPt->x = pt.x;
				pPt->y = pt.y;
				pPt->z = pt.z;
				pList->AddHead(pPt);
				no++;
			}
			int inc = 1;
			do{
				lngsum = (div * inc) - rem;
				pt = line.GetPointSplit(lngsum,slng);
				pPt = new REALPOINT;
				pPt->x = pt.x;
				pPt->y = pt.y;
				pPt->z = pt.z;
				pList->AddTail(pPt);
				no++;
				inc++;
			}while(slng > lngBoundary);
			rem = slng;
		}
		else
		{
			ltype = ENT_ARC;
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			if(no == 0)
			{
				pPt = new REALPOINT;
				pt = arc.GetPoint(TRUE);
				pPt->x = pt.x;
				pPt->y = pt.y;
				pPt->z = pt.z;
				pList->AddHead(pPt);
				no++;
			}
			int inc = 1;
			do{
				lngsum = (div * inc) - rem;
				pt = arc.GetPointSplit(lngsum,slng);
				pPt = new REALPOINT;
				pPt->x = pt.x;
				pPt->y = pt.y;
				pPt->z = pt.z;
				pList->AddTail(pPt);
				no++;
				inc++;
			}while(slng > lngBoundary);
			rem = slng;
		}
		pOld = pVertex;
	}
	pPt = new REALPOINT;
	if(ltype == ENT_LINE)
		pt = line.GetPoint(FALSE);
	else
		pt = arc.GetPoint(FALSE);
	pPt->x = pt.x;
	pPt->y = pt.y;
	pPt->z = pt.z;
	pList->AddTail(pPt);
}

CDPoint CLWPolyLine::GetPointExtend(double lng,BOOL bstart)
{
	CDPoint ptbrk;
	double tlngxy,lngele,lngbrk;
	double tlng = GetLength(); 
	CLine line;
	CArc arc;
	ENT_LW_VERTEX * pVertex,* pPre;
	POSITION pos,pospre;
	if(bstart == TRUE)
	{
		pos = GetList()->GetHeadPosition();
		pPre = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		if(pPre->Bulge == 0)
		{
			line.SetRealPoint(&pPre->Point,&pVertex->Point);
			ptbrk = line.GetPointLength(lng,bstart);
		}
		else
		{
			Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
			ptbrk = arc.GetPointLength(lng,bstart);
		}
	}
	else
	{
		pos = GetList()->GetHeadPosition();
		pVertex = (ENT_LW_VERTEX*)GetList()->GetPrev(pos);
		pPre = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
		if(pPre->Bulge == 0)
		{
			line.SetRealPoint(&pPre->Point,&pVertex->Point);
			ptbrk = line.GetPointLength(lng,bstart);
		}
		else
		{
			Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
			ptbrk = arc.GetPointLength(lng,bstart);
		}
	}
	return ptbrk;
}

CDPoint CLWPolyLine::GetPointLengthBackward(double lng)
{
	CDPoint ptbrk;
	double tlngxy,lngele,lngbrk;
	double tlng = GetLength(); 
	CLine line;
	CArc arc;
	ENT_LW_VERTEX * pVertex,* pPre;
	POSITION pos,pospre;

	if(lng < 0)
	{
		pos = GetList()->GetTailPosition();
		pVertex = (ENT_LW_VERTEX*)GetList()->GetPrev(pos);
		pPre = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
		if(pPre->Bulge == 0)
		{
			line.SetRealPoint(&pPre->Point,&pVertex->Point);
			ptbrk = line.GetPointLength(lng,FALSE);
			return ptbrk;
		}
		else
		{
			Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
			ptbrk = arc.GetPointLength(lng,FALSE);
			return ptbrk;
		}
	}

	lngbrk = tlng - lng;
	pos = GetList()->GetHeadPosition();
	pPre = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
	tlngxy = 0.;
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		if(pPre->Bulge == 0)
		{
			line.SetRealPoint(&pPre->Point,&pVertex->Point);
			lngele = line.GetLength();
			tlngxy += lngele;
			if(tlngxy > lngbrk)
			{
				ptbrk = line.GetPointLength((tlngxy - lngbrk),FALSE);
				return ptbrk;
			}
		}
		else
		{
			Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
			lngele = arc.GetLength();
			tlngxy += lngele;
			if(tlngxy > lngbrk)
			{
				ptbrk = arc.GetPointLength((tlngxy - lngbrk),FALSE);
				return ptbrk;
			}
		}
		pPre = pVertex;
	}

	pos = GetList()->GetTailPosition();
	pVertex = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
	ptbrk = &pVertex->Point;
	return ptbrk;
}
CDPoint CLWPolyLine::GetPointLengthForward(double lng)
{
	CDPoint ptbrk;
	double tlngxy,lngele,lngbrk;
	CLine line;
	CArc arc;
	ENT_LW_VERTEX * pVertex,* pPre;
	POSITION pos,pospre;

	if(lng < 0)
	{
		pos = GetList()->GetHeadPosition();
		pPre = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		pVertex = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
		if(pPre->Bulge == 0)
		{
			line.SetRealPoint(&pPre->Point,&pVertex->Point);
			ptbrk = line.GetPointLength(lng,TRUE);
			return ptbrk;
		}
		else
		{
			Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
			ptbrk = arc.GetPointLength(lng,TRUE);
			return ptbrk;
		}
	}


	lngbrk = lng;
	pos = GetList()->GetHeadPosition();
	pPre = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
	tlngxy = 0.;
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		if(pPre->Bulge == 0)
		{
			line.SetRealPoint(&pPre->Point,&pVertex->Point);
			lngele = line.GetLength();
			tlngxy += lngele;
			if(tlngxy > lngbrk)
			{
				ptbrk = line.GetPointLength((tlngxy - lng),FALSE);
				return ptbrk;
			}
		}
		else
		{
			Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
			lngele = arc.GetLength();
			tlngxy += lngele;
			if(tlngxy > lngbrk)
			{
				ptbrk = arc.GetPointLength((tlngxy - lng),FALSE);
				return ptbrk;
			}
		}
		pPre = pVertex;
	}
	pos = GetList()->GetHeadPosition();

	pVertex = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
	ptbrk = &pVertex->Point;
	return ptbrk;
}
CDPoint CLWPolyLine::GetPointLength(double lng,BOOL bstart)
{
	CDPoint ptbrk;
	if(bstart == TRUE)
		ptbrk = GetPointLengthForward(lng);
	else
		ptbrk = GetPointLengthBackward(lng);
#ifdef _DEBUG
ptbrk.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
	return ptbrk;
}


void CLWPolyLine::Split2Point(double dtol,CDraw * pUV,CPtrList * plistxy,CPtrList * plistuv)
{
	if((this->GetList()->GetCount() == 2) && (((CLWPolyLine*)pUV)->GetList()->GetCount() == 2))
	{
		double bulge1,bulge2;
		ENT_LW_VERTEX * pVertex;
		POSITION pos;
		pos = this->GetList()->GetHeadPosition();
		pVertex = (ENT_LW_VERTEX *)this->GetList()->GetAt(pos);
		bulge1 = pVertex->Bulge;
		pVertex = (ENT_LW_VERTEX *)((CLWPolyLine*)pUV)->GetList()->GetAt(pos);
		bulge2 = pVertex->Bulge;
		if((bulge1 == 0) && (bulge2 == 0))
		{
			ConvertVertex2Line(this,plistxy);
			ConvertVertex2Line((CLWPolyLine*)pUV,plistuv);
			return;
		}
	}
	int cnt;
	double tlngxy,tlnguv,lngxy,lnguv,lngdiv;
	tlngxy = GetLength();
	tlnguv = ((CLWPolyLine*)pUV)->GetLength();
	if(tlngxy > tlnguv)
	{
		lngdiv = Tolerance2Length(dtol,this);
		if(lngdiv > 5.)
			lngdiv = Tolerance2Length(dtol,(CLWPolyLine*)pUV);
		cnt = int(tlngxy / lngdiv);
	}
	else
	{
		lngdiv = Tolerance2Length(dtol,(CLWPolyLine*)pUV);
		if(lngdiv > 5.)
			lngdiv = Tolerance2Length(dtol,this);
		cnt = int(tlnguv / lngdiv);
	}

	lngxy = tlngxy / cnt;
	lnguv = tlnguv  / cnt;
	ConvertVertex2Point(tlngxy,lngxy,this,plistxy);
	switch(pUV->GetShapeType())
	{
		case ENT_LWPOLYLINE:
		{
			ConvertVertex2Point(tlnguv,lnguv,(CLWPolyLine*)pUV,plistuv);
		}break;
	}
}

BOOL CLWPolyLine::IsPtOn(CDPoint v)
{
	CDPoint ip;
	double lng;
	return IsPtOnLine(v,ip,lng);
}

BOOL CLWPolyLine::IsPtOnLine(CDPoint v,CDPoint & ip,double & lng)
{
	POSITION pospre;
	REALPOINT ptreal = v.ConvertRealPoint();
	double lngpre,lngnext;
	pospre = NearPointPosition(&ptreal,ip,lngpre,lngnext);
	if(pospre == NULL)
		return FALSE;

	return TRUE;
}

double CLWPolyLine::GetAngle(BOOL bForward)
{
	CLine line;
	CArc arc;
	double ang;
	POSITION pos;
	ENT_LW_VERTEX * pVertex,* pPrev;
	if(bForward == TRUE)
	{
		pos = GetList()->GetHeadPosition();
		pPrev = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		if(pPrev->Bulge == 0)
		{
			line.SetRealPoint(&pPrev->Point,&pVertex->Point);
			ang = line.GetAngle(bForward);
		}
		else
		{
			Vertex2Arc(pPrev,&pVertex->Point,NULL,&arc);
			ang = arc.GetAngle(bForward);
			if(pPrev->Bulge < 0)
				ang -= PI_HARF;
			else
				ang += PI_HARF;
		}
	}
	else
	{
		pos = GetList()->GetTailPosition();
		pVertex = (ENT_LW_VERTEX*)GetList()->GetPrev(pos);
	  pPrev = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
		if(pPrev->Bulge == 0)
		{
			line.SetRealPoint(&pPrev->Point,&pVertex->Point);
			ang = line.GetAngle(bForward);
		}
		else
		{
			Vertex2Arc(pPrev,&pVertex->Point,NULL,&arc);
			ang = arc.GetAngle(bForward);
			if(pPrev->Bulge < 0)
				ang -= PI_HARF;
			else
				ang += PI_HARF;
		}
	}
	return ang;
}

void CLWPolyLine::DivideCount(int cnt,CLWPolyLine * pl1,CLWPolyLine * pl2)
{
}
void CLWPolyLine::DividePosition(POSITION posorg,CLWPolyLine * pl1,CLWPolyLine * pl2)
{
	ENT_LW_VERTEX * pVertex,* pNew;
	POSITION pos,pospre;
	pos = GetList()->GetHeadPosition();
	do
	{
		pospre = pos;
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		pNew = new ENT_LW_VERTEX;
		memcpy(pNew,pVertex,sizeof(ENT_LW_VERTEX));
		pl1->GetList()->AddTail(pNew);
	}while(pospre != posorg);
	pos = pospre;
	if(pos != posorg)
	{
		while(pos != NULL)
		{
			pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
			pNew = new ENT_LW_VERTEX;
			memcpy(pNew,pVertex,sizeof(ENT_LW_VERTEX));
			pl2->GetList()->AddTail(pNew);
		}
		pl1->SetClosed(FALSE);
		pl1->SetRect();
		pl2->SetClosed(FALSE);
		pl2->SetRect();
		pl1->SetVertexSize();
		pl2->SetVertexSize();
	}
}
BOOL CLWPolyLine::IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng)
{
	BOOL rt = FALSE;
	POSITION ipos;
	REALPOINT ptreal = ptStart.ConvertRealPoint();
	CDPoint ptint;
	double lngpre,lngnext;
	ipos = NearPointPosition(&ptreal,ptint,lngpre,lngnext);
	if(ipos != NULL)
	{
		rt = TRUE;
		if(lngpre < 0.2)
		{
#ifdef _DEBUG
		ptint.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
		}
	}
	return FALSE;
}

void CLWPolyLine::Divide(CDPoint * pt,CDPoint & ptint,CLWPolyLine * pl1,CLWPolyLine * pl2,double tol)
{
	ENT_LW_VERTEX * pVertex,* pNew;
	POSITION pos,ipos,pospre;

	REALPOINT ptreal = pt->ConvertRealPoint();
	double lngpre,lngnext;
	ipos = NearPointPosition(&ptreal,ptint,lngpre,lngnext);
	if(ipos == NULL)
		return;
	else
	{
		double l1,l2;
		l1 = l2 = 1.e10;
		ENT_LW_VERTEX * pNext;
		pospre = ipos;
		pVertex = (ENT_LW_VERTEX *)GetList()->GetNext(pospre);
		l1 = ptint.Length(pVertex->Point);
		if(pospre != NULL)
		{
			pNext = (ENT_LW_VERTEX *)GetList()->GetNext(pospre);
			l2 = ptint.Length(pNext->Point);
		}
////// first and last points coincide
		if((l1 < tol) && (l2 < tol))
		{
			if(l1 < l2)
			{
				ptint = &pVertex->Point;
				DividePosition(ipos,pl1,pl2);
				return;
			}
			else
			{
				ptint = &pNext->Point;
				POSITION posnext;
				posnext = ipos;
				GetList()->GetNext(posnext);
				DividePosition(posnext,pl1,pl2);
				return;
			}
			return;
		}
		else if(l1 < tol)
		{
			ptint = &pVertex->Point;
			DividePosition(ipos,pl1,pl2);
			return;
		}
		else if(l2 < tol)
		{
			ptint = &pNext->Point;
			POSITION posnext;
			posnext = ipos;
			GetList()->GetNext(posnext);
			DividePosition(posnext,pl1,pl2);
			return;
		}
	}
//////////
	pos = GetList()->GetHeadPosition();
	do
	{
		pospre = pos;
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		pNew = new ENT_LW_VERTEX;
		memcpy(pNew,pVertex,sizeof(ENT_LW_VERTEX));
		pl1->GetList()->AddTail(pNew);
	}while (ipos != pospre);
	ENT_LW_VERTEX * pTail;
	pTail = new ENT_LW_VERTEX;
	memset(pTail,0,sizeof(ENT_LW_VERTEX));
	REALPOINT ptRealInt  = ptint.ConvertRealPoint();;
#ifdef _DEBUG
	ptint.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
	memcpy(&pTail->Point,&ptRealInt,sizeof(REALPOINT));
	if(pNew->Bulge != 0)
	{
		CArc arc;
		pVertex = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
		Vertex2Arc(pNew,&pVertex->Point,&ptRealInt,&arc);
	}
	pl1->GetList()->AddTail(pTail);
	pl1->SetClosed(FALSE);
	pl1->SetRect();
	pl1->SetVertexSize();
//////  second
	ENT_LW_VERTEX * pHead;
	pos = ipos;
	pHead = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
	pNew = new ENT_LW_VERTEX;
	memcpy(pNew,pHead,sizeof(ENT_LW_VERTEX));
	pl2->GetList()->AddHead(pNew);
	if(pNew->Bulge == 0)
	{
		memcpy(&pNew->Point,&ptRealInt,sizeof(REALPOINT));
	}
	else
	{
		pTail = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		CArc arc;
		Vertex2Arc(pHead,&pTail->Point,NULL,&arc);
		double ang = arc.GetCenterPoint().Angle(*pt);
		arc.SetAngleStart(ang);
		arc.Change2Vertex(pNew);
		pNew = new ENT_LW_VERTEX;
		memcpy(pNew,pTail,sizeof(ENT_LW_VERTEX));
		pl2->GetList()->AddTail(pNew);
	}
	while(pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		pNew = new ENT_LW_VERTEX;
		memcpy(pNew,pVertex,sizeof(ENT_LW_VERTEX));
		pl2->GetList()->AddTail(pNew);
	}
	pl2->SetClosed(FALSE);
	pl2->SetRect();
	pl2->SetVertexSize();
}

void CLWPolyLine::SwapData()
{
	Reverse();
}
void CLWPolyLine::Extend(CDPoint *pt)
{
	CLine line;
	CArc arc;
	CDPoint ptext;
	int type;
	POSITION pos;
	ENT_LW_VERTEX * pVertex;
	if(pt->Length(GetPoint(TRUE)) < pt->Length(GetPoint(FALSE)))
	{
		GetHeadDraw(line,arc,type);
		if(type == ENT_LINE)
		{
			ptext = line.GetNearPoint(*pt);
			pos =  GetList()->GetHeadPosition();
			pVertex = (ENT_LW_VERTEX *)GetList()->GetAt(pos);
			pVertex->Point = ptext.ConvertRealPoint();
		}
		else
		{
			ptext = arc.GetNearPoint(*pt);
			arc.SetPoint(ptext);
			pos =  GetList()->GetHeadPosition();
			pVertex = (ENT_LW_VERTEX *)GetList()->GetAt(pos);
			arc.Change2Vertex(pVertex);
		}
	}
	else
	{
		GetTailDraw(line,arc,type);
		if(type == ENT_LINE)
		{
			ptext = line.GetNearPoint(*pt);
			pos =  GetList()->GetTailPosition();
			pVertex = (ENT_LW_VERTEX *)GetList()->GetAt(pos);
			pVertex->Point = ptext.ConvertRealPoint();
		}
		else
		{
			ptext = arc.GetNearPoint(*pt);
			arc.SetPoint(ptext,FALSE);
			pos =  GetList()->GetTailPosition();
			pVertex = (ENT_LW_VERTEX *)GetList()->GetPrev(pos);
			pVertex->Point = ptext.ConvertRealPoint();
			pVertex = (ENT_LW_VERTEX *)GetList()->GetAt(pos);
			arc.Change2Vertex(pVertex);
#ifdef _DEBUG
	arc.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
		}
	}
}

void CLWPolyLine::RemovePoint(CDPoint *ptDel,BOOL bStart)
{
	double l1,l2;
	CDPoint ptInt;
	POSITION posOrg,pos,posDel;
	posOrg = pos = NearPointPosition(ptDel,ptInt,l1,l2);
	if(pos == NULL) return;
	ENT_LW_VERTEX * pVertex,* pPrev,* pDel;
	if(bStart == TRUE)
	{
		pPrev = (ENT_LW_VERTEX *)GetList()->GetNext(pos);
		pVertex = (ENT_LW_VERTEX *)GetList()->GetNext(pos);
		if(pPrev->Bulge != 0)
		{
			CArc arc;
			Vertex2Arc(pPrev,&pVertex->Point,NULL,&arc);
			arc.SetPoint(ptInt,TRUE);
			arc.Change2Vertex(pPrev);
		}
		pPrev->Point = ptInt.ConvertRealPoint();

		pos =  GetList()->GetHeadPosition();
		while(pos != posOrg)
		{
			posDel = pos;
			pDel = (ENT_LW_VERTEX *)GetList()->GetNext(pos);
			delete pDel;
			GetList()->RemoveAt(posDel);
		}
	}
	else
	{
		pPrev = (ENT_LW_VERTEX *)GetList()->GetNext(pos);
		pVertex = (ENT_LW_VERTEX *)GetList()->GetNext(pos);
		if(pPrev->Bulge != 0)
		{
			CArc arc;
			REALPOINT rpt;
			rpt = ptInt.ConvertRealPoint();
			Vertex2Arc(pPrev,&pVertex->Point,&rpt,&arc);
			arc.Change2Vertex(pPrev);
		}
		pVertex->Point = ptInt.ConvertRealPoint();
		while(pos != NULL)
		{
			posDel = pos;
			pDel = (ENT_LW_VERTEX *)GetList()->GetNext(pos);
			delete pDel;
			GetList()->RemoveAt(posDel);
		}
	}
}

POSITION CLWPolyLine::NearPointPosition(CDPoint * pPoint,CDPoint & ip,double & lngpre,double & lngnext)
{
	REALPOINT rpt;
	rpt.x = pPoint->x;
	rpt.y = pPoint->y;
	rpt.z = pPoint->z;
	return NearPointPosition(&rpt,ip,lngpre,lngnext);
}

POSITION CLWPolyLine::NearPointPosition(REALPOINT * pPoint,CDPoint & ip,double & lngpre,double & lngnext)
{
	POSITION pos,ipos,pospre;
	ipos = NULL;
	ENT_LW_VERTEX * pVertex,* pOld;
	CLine line;
	CArc arc;
	CDPoint pt;
	pt.x = pPoint->x;
	pt.y = pPoint->y;
	pt.z = pPoint->z;
	pos = GetList()->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
	double lng,lngmin;
	lngmin = 1.e10;
	while (pos != NULL)
	{
		pospre = pos;
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			if(line.GetPerpendicular(pt,ip,lng) == TRUE)
			{
				if(lng < lngmin)
				{
					lngpre = ip.Length(pOld->Point);
					lngnext = ip.Length(pVertex->Point);
					lngmin = lng;
					m_pListVertex->GetPrev(pospre);
					ipos = pospre;
				}
			}
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			if(arc.GetPerpendicular(pt,ip,lng) == TRUE)
			{
				if(lng < lngmin)
				{
					lngpre = arc.GetLength(TRUE,ip);
					lngnext = arc.GetLength(FALSE,ip);
					lngmin = lng;
					m_pListVertex->GetPrev(pospre);
					ipos = pospre;
				}
			}
		}
		pOld = pVertex;
	}
	return ipos;
}

void CLWPolyLine::InsertVertex(CPtrList * plst)
{
	double lngpre,lngnext;
	CArc arc;
	CDPoint ipt;
	ENT_LW_VERTEX * pVertex,* pVerInt,* pNew,* pNext;
	POSITION pos,posIns,posorg;
	pos = plst->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)plst->GetNext(pos);
		posorg = NearPointPosition(&pVertex->Point,ipt,lngpre,lngnext);
		if(posorg != NULL)
		{
			pVerInt = (ENT_LW_VERTEX*)m_pListVertex->GetNext(posIns);
			if(pVerInt->Bulge == 0)
			{
				pNew = new ENT_LW_VERTEX;
				memcpy(pNew,pVerInt,sizeof(ENT_LW_VERTEX));
				pNew->Point.x = ipt.x;
				pNew->Point.y = ipt.y;
				pNew->Point.z = ipt.z;
				m_pListVertex->InsertAfter(posorg,pNew);
			}
			else
			{
				pNext = (ENT_LW_VERTEX*)m_pListVertex->GetNext(posIns);
				Vertex2Arc(pVertex,&pNext->Point,NULL,&arc);

				double sa,ea,ma;
				sa = arc.GetAngleStart();
				ea = arc.GetAngleEnd();
				ma = arc.GetCenterPoint().Angle(ipt);

				arc.SetAngleEnd(ma);
				arc.Change2Vertex(pVerInt);

				ENT_LW_VERTEX * pAdd;
				pAdd = new ENT_LW_VERTEX;
				memset(pAdd,0,sizeof(ENT_LW_VERTEX));
				arc.SetAngleStart(ea);
				arc.SetAngleEnd(ea);
				arc.Change2Vertex(pAdd);
				m_pListVertex->InsertAfter(posorg,pAdd);
			}
		}
	}
}

void CLWPolyLine::GetVertexPoint(CPtrList * plst)
{
	ENT_LW_VERTEX * pVertex;
	POSITION pos;
	pos = m_pListVertex->GetHeadPosition();
	m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pos != NULL)
			plst->AddTail(pVertex);
	}
}

void CLWPolyLine::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile){ if(rgbcolor < 0) rgbcolor = GetColorRGB(); Set_glDrawColor(rgbcolor); glSetLineType(ltype,pView->ZoomLevel); DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy); glDisable(GL_LINE_STIPPLE); return; }  // 컴파일 중 -> 리스트 생성 금지
		SetNoGenList(glGenLists(2));
		m_bDirty = true;
	}
	if(m_bDirty == true)
	{
		if(rgbcolor < 0)
			rgbcolor = GetColorRGB();
		BeginList(GetNoGenList(),GL_COMPILE);
			Set_glDrawColor(rgbcolor);
			glSetLineType(ltype,pView->ZoomLevel);
			DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		EndList();

		BeginList(GetNoGenList()+1,GL_COMPILE);
			rgbcolor = CadColor[g_Color_Select()];
			Set_glDrawColor(rgbcolor);
			glSetLineType(ltype,pView->ZoomLevel);
			DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		EndList();
		glDisable(GL_LINE_STIPPLE);
		m_bDirty = false;
	}
	glCallList(GetNoGenList());
}



void CLWPolyLine::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CArc arc;
	CDPoint new_pt,old_pt;;
	double Elevation = GetPolyLine()->Elevation;
	ENT_LW_VERTEX * pVertex,* pOld;

	glPushMatrix();
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);
	POSITION pos;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			ConvertMatrixReal(pOld->Point,old_pt.x,old_pt.y,old_pt.z);
			ConvertMatrixReal(pVertex->Point,new_pt.x,new_pt.y,new_pt.z);
//TRACE(_T("[CLWPolyLine::DisplaySub]Line %0.4f,%0.4f ==> %0.4f,%0.4f\n"),old_pt.x,old_pt.y,new_pt.x,new_pt.y);
			DisplayLine(old_pt,new_pt);
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
//TRACE(_T("[CLWPolyLine::DisplaySub]Arc %0.4f,%0.4f ==> %0.4f,%0.4f\n"),arc.GetCenterPoint().x,arc.GetCenterPoint().y,arc.GetAngleStart(),arc.GetAngleEnd());
			DisplayArc(pView,arc.GetDir(),arc.GetCenterPoint(),arc.GetRadius(),arc.GetAngleStart(),arc.GetAngleEnd());
		}
		pOld = pVertex;
	}
	if(IsClosedFlag() == TRUE)
	{
		pos = m_pListVertex->GetHeadPosition();
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetAt(pos);
		ConvertMatrixReal(pOld->Point,old_pt.x,old_pt.y,old_pt.z);
		ConvertMatrixReal(pVertex->Point,new_pt.x,new_pt.y,new_pt.z);
		DisplayLine(old_pt,new_pt);
	}
	glPopMatrix();
}

void CLWPolyLine::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	double Elevation = GetPolyLine()->Elevation;
	ENT_LW_VERTEX * pVertex,* pOld;
	POSITION pos;
	CLine line;
	CArc arc;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			line.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth,x,y,xScale,yScale,Rotation,cx,cy);
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			arc.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth,x,y,xScale,yScale,Rotation,cx,cy);
		}
		pOld = pVertex;
	}
}

void CLWPolyLine::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	double Elevation = GetPolyLine()->Elevation;
	ENT_LW_VERTEX * pVertex,* pOld;
	POSITION pos;
	CLine line;
	CArc arc;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			line.PlotEntity(pView,hdc,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			arc.PlotEntity(pView,hdc,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		}
		pOld = pVertex;
	}
}

void CLWPolyLine::SetPoint(CDPoint pt,BOOL start)
{
	ENT_LW_VERTEX * pNext,* pCur;
	POSITION pos;
	if(start)
	{
		pos = GetList()->GetHeadPosition();
		pCur = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		pNext = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pCur->Bulge != 0)
		{
			CArc arc;
			Vertex2Arc(pCur,&pNext->Point,NULL,&arc);
			arc.SetPoint(pt,start);
			arc.Change2Vertex(pCur);
		}
		else
		{
			pCur->Point.x = pt.x;
			pCur->Point.y = pt.y;
		}
	}
	else
	{
		pos = GetList()->GetTailPosition();
		pNext = (ENT_LW_VERTEX*)m_pListVertex->GetPrev(pos);
		pCur = (ENT_LW_VERTEX*)m_pListVertex->GetPrev(pos);
		if(pCur->Bulge != 0)
		{
			CArc arc;
			Vertex2Arc(pCur,&pNext->Point,NULL,&arc);
			arc.SetPoint(pt,start);
			arc.Change2Vertex(pCur);
		}
		pNext->Point.x = pt.x;
		pNext->Point.y = pt.y;
	}
}

BOOL CLWPolyLine::IntersectBoth(CDraw * pDraw,CDraw * pEle,ELEMENT * ele,CDPoint & ptInt)
{
	BOOL rt;
	rt = (pDraw->IsPtOn(ele->Strp) & pEle->IsPtOn(ele->Strp));
	if(rt == TRUE)
	{
		ptInt = ele->Strp;
	}
	else
	{
		rt = (pDraw->IsPtOn(ele->Endp) & pEle->IsPtOn(ele->Endp));
		if(rt == TRUE)
		{
			ptInt = ele->Endp;
		}
	}
	return rt;
}

CDPoint CLWPolyLine::Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
	CDPoint pti;
	ELEMENT ele;
	POSITION pos;
	pos = IntersectionPos(pDraw,ptPick,pti,ele);
	iNo = ele.no;
	lngInt = ptPick.Length(pti);
	return pti;
}

POSITION CLWPolyLine::IntersectionPos(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	CDPoint ptTemp,ptsel;
	int k,rt;
	rt = 0;
	double lng,lngmin;
	ELEMENT eletmp;
	memset(&ele,0,sizeof(ELEMENT));
	lngmin = 1e5;
	ENT_LW_VERTEX * pVertex,* pOld;
	POSITION pos,pospre,possel;
	possel = NULL;
	CLine line;
	CArc arc;
//	NearPointPosition(
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	int cnt,noint;
	cnt	= 0;
	noint = -1;
	while (pos != NULL)
	{
		pospre = pos;
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point); 
			k = pDraw->Intersection(&line,ptPick,ptsel,eletmp);
			if(k > 0)
			{
				rt = IntersectBoth(pDraw,&line,&eletmp,ptTemp);
			}
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			TRACE(_T("Vertex rad %0.5f\n"),arc.GetRadius());
			k = pDraw->Intersection(&arc,ptPick,ptsel,eletmp);
			if(k > 0)
				rt = IntersectBoth(pDraw,&arc,&eletmp,ptTemp);
		}

//		if((rt == TRUE) || (k > 0))
		if(rt == TRUE)
		{
			lng = ptPick.Length(ptInt);
			if(lng < lngmin)
			{
				ptInt = ptTemp;
				possel = pospre;
				memcpy(&ele,&eletmp,sizeof(ELEMENT));
				lngmin = lng;
				noint = cnt;
			}
		}
		pOld = pVertex;
		cnt++;
	}
#ifdef _DEBUG
ptInt.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,255));
ptTemp.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,255));
#endif
	TRACE(_T("Vertex No intersection = %d\n"),noint);
	return possel;
}
int CLWPolyLine::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	POSITION pos;
	pos = IntersectionPos(pDraw,ptPick,ptInt,ele);
	if(pos != NULL)
		rt = 1;
	return rt;
}

CDraw * CLWPolyLine::Offset(double OffDist)
{
	double lng;
	CDPoint pt1;
	CDraw * pCur,* pNext;
	CLWPolyLine *pOff;
	pOff = new CLWPolyLine();
	memcpy(&pOff->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	memcpy(pOff->m_plwPline,GetPolyLine(),sizeof(ENTLWPOLYLINE));
	ENT_LW_VERTEX * pVertex,* pOld;
	CPtrList list;
	POSITION pos;
	CLine line;
	CArc arc;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			pCur = new CLine();
			((CLine*)pCur)->SetRealPoint(&pOld->Point,&pVertex->Point);
		}
		else
		{
			pCur = new CArc();
			Vertex2Arc(pOld,&pVertex->Point,NULL,(CArc*)pCur);
		}
		list.AddTail(pCur);
		pOld = pVertex;
	}

	int rt;
	CDPoint ptint;
	ELEMENT ele;
	pos = list.GetHeadPosition();
	pCur = (CDraw*)list.GetNext(pos);
	pCur->OffsetSelf(OffDist);
	while(pos != NULL)
	{
		pNext = (CDraw*)list.GetNext(pos);
		pNext->OffsetSelf(OffDist);
		pt1 = pCur->GetPoint(FALSE);
		rt = pCur->Intersection(pNext,pt1,ptint,ele);
		if(rt == 1)
		{
			pCur->SetPoint(ptint,FALSE);
			pNext->SetPoint(ptint,TRUE);
		}
		else if(rt == 2)
		{
			pCur->SetPoint(ptint,FALSE);
			pNext->SetPoint(ptint,TRUE);
		}
		pCur = pNext;
		pt1 = pCur->GetPoint();
	}
	pos = list.GetHeadPosition();
	while(pos != NULL)
	{
		pCur = (CDraw*)list.GetNext(pos);
		pOff->AddVertexDraw(pCur);
		if(pos == NULL)
		{
			if(pCur->GetShapeType() == ENT_ARC)
				pOff->AddVertexPoint(&((CArc*)pCur)->GetPoint(FALSE));
			else
				pOff->AddVertexPoint(&((CLine*)pCur)->GetPoint(FALSE));
		}
		delete pCur;
	}
	return pOff;
}

void CLWPolyLine::Offset(CDPoint ptBase,double OffDist,CLWPolyLine & pline)
{
	pline.Duplicate(this);
	pline.Offset(ptBase,OffDist);
}

CDraw * CLWPolyLine::Offset(CDPoint ptBase,double OffDist)
{
	CDraw * pOff;
	double l1,l2,lng;
	CDPoint pts,pte,ptn;
	lng = OffDist;
	ENT_LW_VERTEX * pNext,* pPrev;
	POSITION pos;
	CLine line;
	CArc arc;
	pos = NearPointPosition(&ptBase,ptn,l1,l2);
	if(pos == NULL)
	{
		pts = GetPoint(TRUE);
		pte = GetPoint(FALSE);
		if(ptBase.Length(pts) < ptBase.Length(pte))
		{
			pos = GetList()->GetHeadPosition();
			pPrev = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
			pNext = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		}
		else
		{
			pos = GetList()->GetTailPosition();
			pNext = (ENT_LW_VERTEX*)GetList()->GetPrev(pos);
			pPrev = (ENT_LW_VERTEX*)GetList()->GetAt(pos);
		}
	}
	else
	{
		pos = GetList()->GetHeadPosition();
		pPrev = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		pNext = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
	}

	if(pPrev->Bulge == 0.)
	{
		line.SetRealPoint(&pPrev->Point,&pNext->Point);
		CDPoint offs,offe;
		line.Offset(OffDist,offs,offe);
		if(ptBase.Length(offs) > ptBase.Length(line.GetPoint(TRUE)))
			lng = -OffDist;
	}
	else
	{
		Vertex2Arc(pPrev,&pNext->Point,NULL,&arc);
		double lngtmp = arc.GetCenterPoint().Length(ptBase);
		if(lngtmp > arc.GetRadius())
		{
			if(arc.GetDir() == DIR_CCW)
				lng = -OffDist;
		}
		else
		{
			if(arc.GetDir() == DIR_CW)
				lng = -OffDist;
		}
	}
	pOff = Offset(lng);
	return pOff;
}


BOOL CLWPolyLine::FindItemLine(REALPOINT pt1,REALPOINT pt2,CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = FALSE;
	g_GetNearPoint(pt1.x,pt1.y,pt2.x,pt2.y,v.x,v.y,ip.x,ip.y);
	lng = ip.Length(v);
	rt = g_IsPtOn(pt1.x,pt1.y,pt2.x,pt2.y,ip.x,ip.y);
	return rt;
}

double GetBetweenAng(double ea, double ang2)
{
	double ang;
		ang = ea - ang2;
	if(ang < 0.)
		ang = ang + PI + PI;
	if(ang > (PI + PI))
		ang = ang - PI - PI;
	return ang;
}
int CLWPolyLine::FindElement(CDPoint pt,CDPoint & ptPick,double & lng,CLine & line,CArc & arc)
{
	int rt = 0;
	BOOL bint;
	CDPoint ptNear;
	ENT_LW_VERTEX * pVertex,*pOld;
	POSITION pos;
	pos = FindVertex(pt,ptPick,lng);
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			bint = line.IsPtOnLine(pt,ptNear,lng);
			rt = 1;
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			bint = arc.IsPtOnLine(pt,ptNear,lng);
			rt = 2;
		}
	return rt;
}

POSITION CLWPolyLine::FindVertex(CDPoint pt,CDPoint & ptPick,double & lng)
{
	if(GetList()->GetCount() == 0)
		return FALSE;
	double dDist;
	lng = 1e5;
	UINT cnt = 0;
	BOOL bint;
	ENT_LW_VERTEX * pVertex,* pOld;
	POSITION pos,pospre,posout;
	CDPoint ptNear;
	CLine line;
	CArc arc;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
	while (pos != NULL)
	{
		pospre = pos;
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			bint = line.IsPtOnLine(pt,ptNear,dDist);
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			bint = arc.IsPtOnLine(pt,ptNear,dDist);
		}
		if((dDist <= lng) && (bint == TRUE))
		{
			posout = pospre;
			GetList()->GetPrev(posout);
			ptPick = ptNear;
			lng = dDist;
		}
		pOld = pVertex;
	}
//	ptPick.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
	return posout;
}

BOOL CLWPolyLine::TrimElement(CDraw * pTrim,CDPoint pt,CDPoint & ptPick,double & lng,int & intMode)
{
	if(GetList()->GetCount() == 0)
		return FALSE;
	int inttype;
	double dDist;
	lng = 1e5;
	UINT cnt = 0;
	BOOL bint,rt;
	rt = FALSE;
	ENT_LW_VERTEX * pVertex,* pOld;
	POSITION pos;
	CDPoint ptNear;
	CLine line;
	CArc arc;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			bint = line.IsPtOnLine(pt,ptNear,dDist);
			ptNear = line.IntersectTrim(pTrim,pt,inttype,dDist);
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			ptNear = arc.IntersectTrim(pTrim,pt,inttype,dDist);
		}
		if((dDist <= lng) && (inttype != 0))
		{
			rt = TRUE;
			intMode = inttype;
			ptPick = ptNear;
			lng = dDist;
		}
		pOld = pVertex;
	}
	ptPick.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
	return rt;
}

BOOL CLWPolyLine::IntersectTrim(CDraw * pTrim,CDPoint pt,CDPoint & ptPick,double & lng,int & intMode)
{
	if(GetList()->GetCount() == 0)
		return FALSE;
	int inttype;
	double dDist;
	lng = 1e5;
	UINT cnt = 0;
	BOOL bint,rt;
	rt = FALSE;
	ENT_LW_VERTEX * pVertex,* pOld;
	POSITION pos;
	CDPoint ptNear;
	CLine line;
	CArc arc;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			bint = line.IsPtOnLine(pt,ptNear,dDist);
			ptNear = pTrim->IntersectTrim(&line,pt,inttype,dDist);
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			ptNear = pTrim->IntersectTrim(&arc,pt,inttype,dDist);
		}
		if((dDist <= lng) && (inttype != 0))
		{
			rt = TRUE;
			intMode = inttype;
			ptPick = ptNear;
			lng = dDist;
		}
		pOld = pVertex;
	}
	ptPick.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
	return rt;
}


BOOL CLWPolyLine::FindItemArc(CDPoint ptCen,double rad,double sa,double ea,CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = FALSE;
	return rt;
}

double CLWPolyLine::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	BOOL rt = FALSE;
	static double lng;
	double dDist = 1.e10;
	CDPoint ip,pttmp;
	static CArc arc;
	static CLine line;
	static ENT_LW_VERTEX * pVertex,* pOld;
	POSITION pos;//,posDel;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
 	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			lng = line.FindItem(snap,pView,gap,pt,pttmp,nMaxGap,ptBase);
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			lng = arc.FindItem(snap,pView,gap,pt,pttmp,nMaxGap,ptBase);
		}
		if(lng == 1.)
		{
			ptPick = pttmp;
			dDist = 1.;
			return dDist;
		}
		else if((lng <= nMaxGap) && (lng > gap))
		{
			if(lng < dDist )
			{
				dDist = lng;
				ptPick = pttmp;
			}
		}
		pOld = pVertex;
	}
/*	if(IsClosedFlag() == TRUE)
	{
		pos = m_pListVertex->GetHeadPosition();
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetAt(pos);
		line.SetRealPoint(&pOld->Point,&pVertex->Point);
		lng = line.FindItem(snap,pView,gap,pt,pttmp,nMaxGap,ptBase);
		if(lng == 1.)
		{
			ptPick = pttmp;
			dDist = 1.;
			return dDist;
		}
		else if((lng <= nMaxGap) && (lng > gap))
		{
			if(lng < dDist )
			{
				dDist = lng;
				ptPick = pttmp;
			}
		}
	}
*/	return dDist;
}

void CLWPolyLine::Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo)
{
	CDraw *pNew;
	CDPoint ip;
	ENT_LW_VERTEX * pVertex,* pOld,* pStart;
	POSITION pos;//,posDel;
	pos = m_pListVertex->GetHeadPosition();
	pStart = pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	unsigned short type;
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			pNew = new CLine(pOld->Point,pVertex->Point);
		}
		else
		{
			pNew = new CArc(); 
			Vertex2Arc(pOld,&pVertex->Point,NULL,(CArc*)pNew);
			if(((CArc*)pNew)->GetDir() == DIR_CW)
			{
				((CArc*)pNew)->SwapData();
			}
		}
		type = pNew->GetShapeType();
		pNew->SetEntityHeader(this->GetEntityHeader());
		pNew->SetShapeType(type);
		pNew->SetRect();

		pAdd->Add(pNew);
		pUndo->AddUndo(pNew);
		pOld = pVertex;
	}
/*	if(IsClosedFlag() == TRUE)
	{
		pNew = new CLine(pOld->Point,pStart->Point);
		type = pNew->GetShapeType();
		pNew->SetEntityHeader(this->GetHeader());
		pNew->SetShapeType(type);
		pNew->SetRect();

		pAdd->Add(pNew);
		pUndo->AddUndo(pNew);
	}
*/
}

BOOL CLWPolyLine::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
// Write data to output file
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("LWPOLYLINE"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbPolyline"));
	_ftprintf( pFile, _T("%d\n%d\n"), 90, GetPolyLine()->nVertex);
	_ftprintf( pFile, _T("%d\n%d\n"), 70, GetPolyLine()->Flag);
	
/*
// Vertices are about to follow
	_ftprintf( pFile, _T("%d\n%s\n"), 66, _T("1"));
	// "dummy" point; the X and Y values are always 0,
	// and the Z value is the polyline's elevation (in OCS when 2D, WCS when 3D)
	_ftprintf( pFile, _T("%d\n%s\n"), 10, _T("0.0"));
	_ftprintf( pFile, _T("%d\n%s\n"), 20, _T("0.0"));
//	result &= dxfWriteParamString(hDxf, 30, "0.0");
*/
	ENT_LW_VERTEX * pVertex;
	POSITION pos;//,posDel;
	pos = m_pListVertex->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
//		_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("VERTEX"));
		// Layer Name
//		_ftprintf( pFile, _T("%d\n%s\n"), 8, GetLayerName());

		_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, pVertex->Point.x);
		_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, pVertex->Point.y);
		if(pVertex->Bulge != 0.)
		{
			_ftprintf( pFile, _T("%d\n%0.16f\n"), 42, pVertex->Bulge);
		}
	}
	//End lwPolyline
/*
	CLine line;
	CArc arc;
	line.SetLayer(GetLayer());
	line.SetColor(GetColorNo());
	arc.SetLayer(GetLayer());
	arc.SetColor(GetColorNo());
	ENT_LW_VERTEX * pVertex,* pPre;
	POSITION pos;
	pos = GetList()->GetHeadPosition();
	pPre = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pPre->Bulge == 0)
		{
			line.SetRealPoint(&pPre->Point,&pVertex->Point);
			line.dxfSaveLine(pFile,pLType);
		}
		else
		{
			Vertex2Arc(pPre,pVertex->Point,&arc);
			arc.dxfSaveLine(pFile,pLType);
		}
		pPre = pVertex;
	}
*/
	return TRUE;
}

CDraw * CLWPolyLine::Create_ClEle()
{
	return CreateEle();
}
CDraw * CLWPolyLine::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CLWPolyLine();
	pDraw->Duplicate(this);
	return pDraw;
}

CDraw * CLWPolyLine::Create_ClEle(CDPoint pt,bool bstart)
{
	CDraw * pDraw;
	pDraw = CreateEle();
	if(bstart == false)
		((CLWPolyLine*)pDraw)->Reverse();
	return pDraw;
}

void CLWPolyLine::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	GetPolyLine()->nVertex = ((CLWPolyLine*)pDraw)->GetPolyLine()->nVertex;
	GetPolyLine()->Elevation = ((CLWPolyLine*)pDraw)->GetPolyLine()->Elevation;
	GetPolyLine()->Flag = ((CLWPolyLine*)pDraw)->GetPolyLine()->Flag;
	GetPolyLine()->pVertex = NULL;//new ENT_LW_VERTEX[((CLWPolyLine*)pDraw)->GetPolyLine()->nVertex];
	UINT size = ((CLWPolyLine*)pDraw)->GetSize();
	ENT_LW_VERTEX * pVertex,* pSrc;
	POSITION pos;//,posDel;
	pos = ((CLWPolyLine*)pDraw)->m_pListVertex->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)((CLWPolyLine*)pDraw)->m_pListVertex->GetNext(pos);
		pSrc = new ENT_LW_VERTEX;
		memcpy(pSrc, pVertex,sizeof(ENT_LW_VERTEX));
		m_pListVertex->AddTail(pSrc);
	}

}
void CLWPolyLine::MultiTrnasfer(CDPoint ptCen,double mx,double my,double sx,double sy,double rot)
{
	SGLMatrix44  pMat;
	pMat.identity();
	pMat.accumTranslate(ptCen.x,ptCen.y,0);
	pMat.accumTranslate(mx,my,0);
	pMat.accumScale(sx,sy,1);
	pMat.accumRotateZ(rot);
	pMat.accumTranslate(-ptCen.x,-ptCen.y,0);

	ENT_LW_VERTEX * pVertex;
	REALPOINT pt1;
	POSITION pos;//,posDel;
	pos = m_pListVertex->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		pt1 = pMat.Apply(&pVertex->Point);
		memcpy(&pVertex->Point,&pt1,sizeof(REALPOINT));
	}
}
void CLWPolyLine::Move(CDPoint ptMove)
{
	Move(ptMove.x,ptMove.y);
}

void CLWPolyLine::Move(double x,double y,double z)
{
	MultiTrnasfer(CDPoint(0,0),x,y,1,1,0);
	GetPolyLine()->Elevation += z;
}

void CLWPolyLine::Rotate(CDPoint ptCen,double ang)
{
	if(ang == 0) return;
	MultiTrnasfer(ptCen,0,0,1,1,ang);
}

void CLWPolyLine::Scale(CDPoint ptCen,double sx,double sy)
{
	if((sx == 1.) && (sy == 1.))
		return;
	MultiTrnasfer(ptCen,0,0,sx,sy,0);
}

void CLWPolyLine::Mirror(CDPoint pt1,CDPoint pt2)
{
	double ang = pt1.Angle(pt2);

	SGLMatrix44  pMat;
	pMat.identity();
	pMat.accumTranslate(pt1.x,pt1.y,0);
	pMat.accumRotateZ(ang);
	pMat.accumMirror_Y();
	pMat.accumRotateZ(-ang);
	pMat.accumTranslate(-pt1.x,-pt1.y,0);

	ENT_LW_VERTEX * pVertex;
	REALPOINT ptmat;
	POSITION pos;//,posDel;
	pos = GetList()->GetHeadPosition();
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
		ptmat = pMat.Apply(&pVertex->Point);
		if(pVertex->Bulge != 0)
			pVertex->Bulge = -pVertex->Bulge;
		memcpy(&pVertex->Point,&ptmat,sizeof(REALPOINT));
	}
}

BOOL CLWPolyLine::GetDirectionTool(POSITION pos,int dir,CDPoint ptStart,CDPoint ptOn,CDPoint & ptEnd)  // dir 0=dir 0=forward 1=reverse
{
	BOOL brvs;
	CDPoint ptFar;
	ENT_LW_VERTEX * pVertex,* pPre;
	pPre = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
	pVertex = (ENT_LW_VERTEX*)GetList()->GetNext(pos);
	if(pPre->Bulge == 0)
	{
		CLine line;
		line.SetRealPoint(&pPre->Point,&pVertex->Point);
		ptFar = line.GetDirectionTool(dir,ptStart,ptOn,ptEnd);
		if(ptFar.Length(line.GetPoint(TRUE)) < ptFar.Length(line.GetPoint(FALSE)))
			brvs = TRUE;
		else
			brvs = FALSE;
	}
	else
	{
		CArc arc;
		Vertex2Arc(pPre,&pVertex->Point,NULL,&arc);
		BOOL bstart = arc.GetDirectionTool(dir,ptStart,ptStart,ptFar,ptEnd);
		if(ptFar.Length(arc.GetPoint(TRUE)) < ptFar.Length(arc.GetPoint(FALSE)))
			brvs = TRUE;
		else
			brvs = FALSE;
	}
	return brvs;
}

void CLWPolyLine::SetSkipSplit(BOOL rt)
{
	GetPolyLine()->Flag &= 0xfeff;
	GetPolyLine()->Flag |= rt;
}

BOOL CLWPolyLine::IsSkipSplit()
{
	return ((GetPolyLine()->Flag & 0x100) > 0) ? TRUE : FALSE;
}

void CLWPolyLine::SetClosed(BOOL rt)
{
	GetPolyLine()->Flag &= 0xfffe;
	GetPolyLine()->Flag |= rt;
}

BOOL CLWPolyLine::IsClosedFlag()
{
	return ((GetPolyLine()->Flag & POLYLINE_CLOSED) > 0) ? TRUE : FALSE;
}
BOOL CLWPolyLine::IsClosed()
{
/*	BOOL rt = FALSE;
	ENT_LW_VERTEX * pHead,* pTail;
	pHead = GetAt(0);
	pTail = GetAt(GetSize()-1);
	double lng = g_dist(pHead->Point.x,pHead->Point.y,pTail->Point.x,pTail->Point.y);
	if(lng < ZERO)
		rt = TRUE;
	return rt;
*/
	return IsClosedFlag();
}

int CLWPolyLine::FindPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = FALSE;
	int no = -1;
	lng = 1.e10;
	double tol;
	CDPoint pt;
	CArc arc;
	CLine line;
	ENT_LW_VERTEX * pVertex,* pOld;
	POSITION pos;
	pos = m_pListVertex->GetHeadPosition();
	pOld = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
	int i = 0;
	while (pos != NULL)
	{
		pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
		if(pOld->Bulge == 0)
		{
			line.SetRealPoint(&pOld->Point,&pVertex->Point);
			if(line.GetPerpendicular(v,pt,tol) == TRUE)
			{
				if(tol < lng)
				{
					ip = pt;
					no = i;
					lng = tol;
				}
			}
		}
		else
		{
			Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
			if(arc.GetPerpendicular(v,pt,tol) == TRUE)
			{
				if(tol < lng)
				{
					ip = pt;
					no = i;
					lng = tol;
				}
			}
		}
		pOld = pVertex;
		i++;
	}
	return no;
}

BOOL CLWPolyLine::Chain(CCl_Group * pGrp,CDPoint ptStart,CDPoint ptSelect)
{
	BOOL rt = TRUE;
	BOOL bReverse;

	ENT_LW_VERTEX * pHeadVtx,* pNextVtx;
	CDraw *pDrawStart,*pDrawEnd;
	CCl_Ele * pAdd;
	CDPoint ptNear;
	double lng;
	int noStart;
	POSITION posStart,posSel;

	int ipath	= pGrp->GetCondition()->GetTurnType();
	CDPoint ptFar,ptEnd;

	noStart = FindPerpendicular(ptSelect,ptNear,lng);
	posSel = GetList()->FindIndex(noStart);
	pHeadVtx = (ENT_LW_VERTEX*)GetList()->GetNext(posSel);
	pNextVtx = (ENT_LW_VERTEX*)GetList()->GetAt(posSel);
	posStart = posSel;
	ASSERT(pHeadVtx);
	ASSERT(pNextVtx);
	if(pHeadVtx->Bulge == 0)
	{
		pDrawStart = new CLine();
		((CLine*)pDrawStart)->SetRealPoint(&pHeadVtx->Point,&pNextVtx->Point);
		if(pDrawStart->GetPerpendicular(ptStart,ptNear,lng) == FALSE)
			ptNear = pDrawStart->GetMiddlePoint();

//////// direction setup
		ptFar = ((CLine*)pDrawStart)->GetDirectionTool(ipath,ptStart,ptNear,ptEnd);
		if(ptFar.Length(pHeadVtx->Point) < ptFar.Length(pNextVtx->Point))
			bReverse = TRUE;
		else
			bReverse = FALSE;
///////////
		pDrawEnd = pDrawStart->CreateEle();
		((CLine*)pDrawStart)->SetPoint(ptNear);
		((CLine*)pDrawEnd)->SetPoint(ptNear,FALSE);

		pAdd = new CCl_Ele((CLine*)pDrawStart);
	}
	else
	{
		pDrawStart = new CArc();
		Vertex2Arc(pHeadVtx,&pNextVtx->Point,NULL,(CArc*)pDrawStart);
		if(pDrawStart->GetPerpendicular(ptStart,ptNear,lng) == FALSE)
			ptNear = pDrawStart->GetMiddlePoint();

//////// direction setup
		BOOL bstart = ((CArc*)pDrawStart)->GetDirectionTool(ipath,ptStart,ptNear,ptFar,ptEnd);
		if(pDrawStart->GetDir() == bstart)
			bReverse = FALSE;
		else
			bReverse = TRUE;
////////////////
		pDrawEnd = pDrawStart->CreateEle();
		CDPoint ptCen = ((CArc*)pDrawStart)->GetCenterPoint();
		double ang = ptCen.Angle(ptNear);
		((CArc*)pDrawStart)->SetAngleStart(ang);
		((CArc*)pDrawEnd)->SetAngleEnd(ang);
		pAdd = new CCl_Ele((CArc*)pDrawStart);
	}
	pDrawStart->SetColor(GetColorNo(),true);
	pDrawStart->SetRect();
	pDrawEnd->SetColor(GetColorNo(),true);
	pDrawEnd->SetRect();
	ptNear.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));

	int color = pGrp->GetColor();

	pAdd->SetColor(color);
	pAdd->SetMoveType();
	pGrp->Add(pAdd);

	pHeadVtx = (ENT_LW_VERTEX*)m_pListVertex->GetNext(posSel);
	while (posSel != NULL)
	{
		pNextVtx = (ENT_LW_VERTEX*)m_pListVertex->GetNext(posSel);
		if(pHeadVtx->Bulge == 0)
		{
			CLine * pLine;
			pLine = new CLine();
			pLine->SetRealPoint(&pHeadVtx->Point,&pNextVtx->Point);
			pLine->SetColor(GetColorNo(),true);
			pLine->SetRect();
			pAdd = new CCl_Ele(pLine);
		}
		else
		{
			CArc * pArc;
			pArc = new CArc();
			Vertex2Arc(pHeadVtx,&pNextVtx->Point,NULL,pArc);
			pArc->SetColor(GetColorNo(),true);
			pArc->SetRect();
			pAdd = new CCl_Ele(pArc);
		}
		pAdd->SetColor(color);
		pGrp->Add(pAdd);
		pHeadVtx = pNextVtx;
	}
///////reverse vertex order
	posSel = m_pListVertex->GetHeadPosition();
	pHeadVtx = (ENT_LW_VERTEX*)m_pListVertex->GetNext(posSel);
	while (posSel != posStart)
	{
		pNextVtx = (ENT_LW_VERTEX*)m_pListVertex->GetNext(posSel);
		if(pHeadVtx->Bulge == 0)
		{
			CLine * pLine;
			pLine = new CLine();
			pLine->SetRealPoint(&pHeadVtx->Point,&pNextVtx->Point);
			pLine->SetColor(GetColorNo(),true);
			pLine->SetRect();
			pAdd = new CCl_Ele(pLine);
		}
		else
		{
			CArc * pArc;
			pArc = new CArc();
			Vertex2Arc(pHeadVtx,&pNextVtx->Point,NULL,pArc);
			pArc->SetColor(GetColorNo(),true);
			pArc->SetRect();
			pAdd = new CCl_Ele(pArc);
		}
		pAdd->SetColor(color);
		pGrp->Add(pAdd);
		pHeadVtx = pNextVtx;
	}

	if(pDrawEnd->GetShapeType() == ENT_LINE)
		pAdd = new CCl_Ele((CLine*)pDrawEnd);
	else
		pAdd = new CCl_Ele((CArc*)pDrawEnd);
	pAdd->SetColor(color);
	pGrp->Add(pAdd);

	if(bReverse == TRUE)
	{
		pGrp->ReverseClEle();
	}
	return rt;
}

CString CLWPolyLine::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CDPoint ptCen,sx,ex;
//	double area = GetArea(ptCen);
	double lng = GetLength();
	sx = GetPoint();
	ex = GetPoint(FALSE);
	CString str,strinfo,sztype,szclose;
	sztype = _T("LWPOLYLINE");
	szclose = IsClosed() ? _T("Closed") : _T("Opened");
	str.LoadString(g_hInstance,IDS_MESSAGE_POLYLINE);
	strinfo.Format(str,GetColorNo(),GetLayer(),GetSize(),lng,sztype,szclose,sx.x,sx.y,ex.x,ex.y);
	return strinfo;
}


BOOL CLWPolyLine::ReorderStart(int no)
{
	if (!IsClosed())
		return FALSE;

	int count = (int)GetList()->GetCount();
	int N = count - 1;

	if (no <= 0 || no >= N)
		return FALSE;

	ENT_LW_VERTEX** arr = new ENT_LW_VERTEX*[N];
	POSITION pos = GetList()->GetHeadPosition();
	for (int i = 0; i < N; i++)
		arr[i] = (ENT_LW_VERTEX*)GetList()->GetNext(pos);

	ENT_LW_VERTEX* pTailCopy = (ENT_LW_VERTEX*)GetList()->GetTail();
	delete pTailCopy;
	GetList()->RemoveAll();

	for (int i = 0; i < N; i++)
		GetList()->AddTail(arr[(no + i) % N]);

	ENT_LW_VERTEX* pNewTail = new ENT_LW_VERTEX;
	memcpy(pNewTail, arr[no], sizeof(ENT_LW_VERTEX));
	GetList()->AddTail(pNewTail);

	delete[] arr;
	SetRect();
	return TRUE;
}

BOOL CLWPolyLine::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("LWPOLYLINE"));
    dxfSaveHeaderAC1014(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%d\n"), 90, GetPolyLine()->nVertex);
    _ftprintf(pFile, _T("%d\n%d\n"), 70, GetPolyLine()->Flag);
    ENT_LW_VERTEX* pVertex;
    POSITION pos = m_pListVertex->GetHeadPosition();
    while(pos != NULL) {
        pVertex = (ENT_LW_VERTEX*)m_pListVertex->GetNext(pos);
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, pVertex->Point.x);
        _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, pVertex->Point.y);
        if(pVertex->Bulge != 0.)
            _ftprintf(pFile, _T("%d\n%0.16f\n"), 42, pVertex->Bulge);
    }
    return TRUE;
}