#include "StdAfx.h"
#include "global_draw.h"

#include "DrawPattern.h"
#include "mymtext.h"
#include "polyline.h"


CDrawPattern::CDrawPattern(void)
{
	m_ang = m_lngMax =  0;
	m_pEnt = new CPolyLine();
	m_pEnt->m_pNext = NULL;
}


CDrawPattern::~CDrawPattern(void)
{
	delete m_pEnt;
	m_pEnt = NULL;
}

void CDrawPattern::PrePatternSerialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << m_width;
		ar << m_height;
		ar << m_ang;
		ar << m_lngMax;
		m_pEnt->Serialize(ar);
	}
	else
	{
		// TODO: add loading code here
		ar >> m_width;
		ar >> m_height;
		ar >> m_ang;
		ar >> m_lngMax;
		m_pEnt->Serialize(ar);
	}
}

BOOL CDrawPattern::GetPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	return m_pEnt->GetPerpendicular(v,ip,lng);
}


double CDrawPattern::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double lng;
	lng = m_pEnt->FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
	if(snap == FIND_CEN)
		ptPick = GetOriginPoint();
	return lng;
}

void CDrawPattern::MoveRect(double x,double y,double z)
{
	m_pRect->top += y;
	m_pRect->bottom += y;
	m_pRect->left += x;
	m_pRect->right += x;
	m_pEnt->MoveRect(x,y,z);
}


CDraw * CDrawPattern::FindItemEnt(int snap,VIEW * pView,int gap,CDPoint pt,CDPoint & ptPick,int nMaxGap)
{
//	int cnt;
	CDraw * pDraw;
	double lng;
	pDraw = m_pEnt->FindItemPoint(snap,pView,gap,pt,ptPick,nMaxGap,lng);
//	cnt = m_pEnt->FindAt(pDraw);
//	return cnt;
	return pDraw;
}


void CDrawPattern::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);
  glPushMatrix();
  glLoadIdentity();

//  glPushAttrib(GL_ALL_ATTRIB_BITS);
//	glDisable(GL_DEPTH_TEST);
//	glDisable(GL_COLOR_LOGIC_OP);

/*  glMatrixMode(GL_PROJECTION);
	glOrtho(0, pView->WindowRight, 0, pView->WindowBottom, -1, 1);

  glViewport(-1, -1, pView->WindowRight + 2,  pView->WindowBottom + 2);

    
// save the current model view matrix
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();


// restore the old modelview and projection matrices
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
*/
	if(m_ngenList == 0)
	{
		m_ngenList = glGenLists(2);
		glNewList(m_ngenList,GL_COMPILE);
		Set_glDrawColor(rgbcolor);
		glSetLineType(GetLineType(),pView->ZoomLevel);
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
		glEndList();

		glNewList(m_ngenList+1,GL_COMPILE);
		rgbcolor = CadColor[g_Color_Select()];
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
		glEndList();

		glCallList(m_ngenList);
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetSelected() == FALSE)
		glCallList(m_ngenList);
	else
		glCallList(m_ngenList+1);

	glFlush();
	glPopMatrix();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CDrawPattern::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	if(m_ngenList == 0)				// �̹� ������ list �� ������ ���Ҵ�(����) ����
		m_ngenList = glGenLists(2);
	glNewList(m_ngenList,GL_COMPILE);
		Set_glDrawColor(rgbcolor);
		glSetLineType(ltype,pView->ZoomLevel);
		m_pEnt->Display(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
	glEndList();

	glCallList(m_ngenList);

	glNewList(m_ngenList+1,GL_COMPILE);
		rgbcolor = CadColor[g_Color_Select()];
		glSetLineType(ltype,pView->ZoomLevel);
		glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
		m_pEnt->Display(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
	glEndList();
}

void CDrawPattern::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	m_pEnt->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
}


void CDrawPattern::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	m_pEnt->PlotEntity(pView,hdc,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
}


void CDrawPattern::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
/*   CPen* pOldPen = pDC->GetCurrentPen();
	DWORD style[] = {15,5,5,5}; //����� ���� ��Ÿ�� �迭 3,3
	LOGBRUSH lb;
	lb.lbStyle = BS_SOLID;
	lb.lbColor = RGB(192,0,0);
	CPen NewPen;
	NewPen.CreatePen( PS_SOLID ,1,&lb); //PS_JOIN_MITER�� �߰��Ǿ���.[�߰��ڵ�]
//	NewPen.CreatePen(PS_GEOMETRIC | PS_USERSTYLE | PS_ENDCAP_FLAT |PS_JOIN_MITER, 1, &lb, 4, style);
	//�� �Ӽ� ����, ���� 3�� ���� ��������, ������Ÿ�� �Ǽ�, ���κ� ó���� ������.
*/
}

BOOL CDrawPattern::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	m_pEnt->SetColor(GetColorNo(),TRUE);
	m_pEnt->dxfSaveLine(pFile,pLType);
	return TRUE;
}

void CDrawPattern::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
		m_pEnt->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth);
}

void CDrawPattern::Move(double x,double y,double z)
{
	m_pEnt->Move(x,y,z);
}

void CDrawPattern::Mirror(CDPoint pt1,CDPoint pt2)
{
	SetOriginPoint(GetOriginPoint().Mirror(pt1,pt2));
	m_pEnt->Mirror(pt1,pt2);
}

void CDrawPattern::Rotate(CDPoint ptCen,double ang)
{
	if(ang != 0.)
	{
		m_ang += ang;
		m_pEnt->Rotate(ptCen,ang);
	}
}

void CDrawPattern::Scale(CDPoint ptbase,double sx,double sy)
{
	if((sx != 1) || (sy != 1.))
	{
		m_width *= sx;
		m_height *= sy;
		m_ptOrigin = m_ptOrigin.Scale(ptbase,sx,sy);
		m_pEnt->Scale(ptbase,sx,sy);
	}
}

void CDrawPattern::SetRect()
{
	m_pEnt->SetRect();
	memcpy(m_pRect,m_pEnt->GetRect(),sizeof(REALRECT));
}

BOOL CDrawPattern::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	return m_pEnt->IsIntersectRect(min,max,ele);
}


BOOL CDrawPattern::DetectRectIn(CDPoint min,CDPoint max)
{
	BOOL rt;
	rt= m_pEnt->DetectRectIn(min,max);
	return rt;
}

BOOL CDrawPattern::Chain(CCl_Group * pGrp,VIEW * pView,CDPoint ptStart,CDPoint ptSelect)
{
	BOOL rt = m_pEnt->Chain(pGrp,ptStart,ptSelect);
	return rt;
}

void CDrawPattern::Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo)
{
	memcpy(&m_pEnt->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	m_pEnt->Explode(pAdd,pUndo);
}

/*
void CDrawPattern::ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2)
{
	int cnt = m_arrData.GetSize();
	CDraw * pDraw;
	for(int i=0; i < cnt; i++)
	{
		pDraw = (CDraw*)m_arrData[i];
		pDraw->ZoomExtend(pView,pt1,pt2);
	}
}
*/

BOOL CDrawPattern::IsPtOn(CDPoint v)
{
	return m_pEnt->IsPtOn(v);
}
int CDrawPattern::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	rt = m_pEnt->Intersection(pDraw,ptPick,ptInt,ele);
	return rt;
}

CDraw * CDrawPattern::GetAt(int i)
{
	CDraw * pDraw = m_pEnt->GetAt(i);
	return pDraw;
}



double CDrawPattern::GetLength()
{
	return m_pEnt->GetLength();
}

UINT CDrawPattern::GetSize()
{
	return m_pEnt->GetSize();
}

//////////////////////////////////////////////////////////////////
//
//      MyRect
//
//////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CMyRect,CObject,1)
CMyRect::CMyRect(void)
{
	SetShapeType(ENT_RECT);
}

CMyRect::CMyRect(int col,int layer,int ltype,float wdt, CDPoint ptCen,double width,double height,double ang)
{
	SetShapeType(ENT_RECT);
	m_ptOrigin = ptCen;
	m_width = width;
	m_height = height;
	m_ang = ang;
	m_rad = 0;
	PreSetData(col,layer,ltype,wdt);
	SetData();
	m_pEnt->SetRect();
	SetRect();
}
CMyRect::CMyRect(VIEW * pView, CDPoint ptCen,double width,double height,double ang)
{
	SetShapeType(ENT_RECT);
	m_ptOrigin = ptCen;
	m_width = width;
	m_height = height;
	m_ang = ang;
	m_rad = 0;
	SetProperty(pView);
	SetData();
	m_pEnt->SetProperty(pView);
	m_pEnt->SetRect();
	SetRect();
}

CMyRect::~CMyRect(void)
{
}

void CMyRect::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	PrePatternSerialize(ar);
	if (ar.IsStoring())
	{
		ar << m_rad;
	}
	else
	{
		// TODO: add loading code here
		ar >> m_rad;
	}
}

CDraw * CMyRect::Offset(CDPoint ptBase,double OffDist)
{
	CMyRect * pEll;
	pEll = new CMyRect();
	delete pEll->GetData();
	memcpy(&pEll->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	CDraw * pDraw = GetData()->Offset(ptBase,OffDist);
	pEll->m_pEnt = (CPolyLine*)pDraw;
	return pEll;
}

void CMyRect::SetDataParam(CDraw * pDraw)
{
	m_width = ((CMyRect*)pDraw)->m_width;
	m_height = ((CMyRect*)pDraw)->m_height;
	m_ang = ((CMyRect*)pDraw)->m_ang;
	m_rad = ((CMyRect*)pDraw)->m_rad;
}

void CMyRect::SetData()
{
	CDraw * pDraw;
	CDPoint ptarr[5];
	ptarr[0].x = GetOriginPoint().x + (m_width / 2.);
	ptarr[0].y = GetOriginPoint().y - (m_height / 2.);
	ptarr[4] = ptarr[0];
	ptarr[1] = ptarr[0];
	ptarr[1].y += m_height;
	ptarr[2] = ptarr[1];
	ptarr[2].x -= m_width;
	ptarr[3] = ptarr[2];
	ptarr[3].y -= m_height;
	ptarr[0] = ptarr[0].Rotate(GetOriginPoint(),m_ang);
	m_lngMax = GetOriginPoint().Length(ptarr[0]);
	for(int i = 1; i < 5; i++)
	{
		ptarr[i] = ptarr[i].Rotate(GetOriginPoint(),m_ang);
		pDraw = new CLine(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,ptarr[i-1],ptarr[i]);
		m_pEnt->AddVertex(pDraw);
	}
	((CPolyLine*)m_pEnt)->SetClosed();
	m_pRect->top = GetOriginPoint().y + (m_height / 2.);
	m_pRect->bottom = GetOriginPoint().y - (m_height / 2.);
	m_pRect->left = GetOriginPoint().x - (m_width / 2.);
	m_pRect->right = GetOriginPoint().x + (m_width / 2.);
	memcpy(&m_pEnt->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
}

void CMyRect::plotEntityScreen(VIEW * pView, CDC * pDC,int color,CDPoint pt)
{
	COLORREF col;
	col = GetColor(color);
	CLine line;
	CDPoint ptarr[5];
	ptarr[0].x = GetOriginPoint().x + (m_width / 2.);
	ptarr[0].y = GetOriginPoint().y - (m_height / 2.);
	ptarr[4] = ptarr[0];
	ptarr[1] = ptarr[0];
	ptarr[1].y += m_height;
	ptarr[2] = ptarr[1];
	ptarr[2].x -= m_width;
	ptarr[3] = ptarr[2];
	ptarr[3].y -= m_height;
	ptarr[0] = ptarr[0].Rotate(GetOriginPoint(),m_ang);

	for(int i = 1; i < 5; i++)
	{
		ptarr[i] = ptarr[i].Rotate(GetOriginPoint(),m_ang);
		line.Set(GetColorNo(),GetLayer(),ptarr[i-1],ptarr[i]);
		line.plotEntityScreen(pView,pDC,COLOR_NORMAL);
	}
}

/*
void CMyRect::OnPrint(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,CDPoint ptLL,CDPoint ptUR,double scale,BOOL bcolorBlack,int penwidth)
{
	CDPoint ptarr[5];
	ptarr[0].x = GetOriginPoint().x + (m_width / 2.);
	ptarr[0].y = GetOriginPoint().y - (m_height / 2.);
	ptarr[4] = ptarr[0];
	ptarr[1] = ptarr[0];
	ptarr[1].y += m_height;
	ptarr[2] = ptarr[1];
	ptarr[2].x -= m_width;
	ptarr[3] = ptarr[2];
	ptarr[3].y -= m_height;
	ptarr[0] = ptarr[0].Rotate(GetOriginPoint(),m_ang);

	for(int i = 1; i < 5; i++)
	{
		ptarr[i] = ptarr[i].Rotate(GetOriginPoint(),m_ang);
		OnPrintLine(pDC,pInfo,pView,ptarr[i-1],ptarr[i],ptBase,ptLL,ptUR,scale,bcolorBlack,penwidth);
	}
}
*/

CDraw * CMyRect::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CMyRect();
	pDraw->Duplicate(this);
	return pDraw;
}

void CMyRect::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	SetDataParam(pDraw);
	((CPolyLine*)m_pEnt)->Duplicate(((CMyRect*)pDraw)->GetData());
//	SetData();
	memcpy(m_pRect,pDraw->m_pRect,sizeof(REALRECT));
}

void CMyRect::Move(double x,double y,double z)
{
	m_ptOrigin += CDPoint(x,y,z);
	m_pEnt->Move(x,y,z);
}
CString CMyRect::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	CDPoint ptCen;
	double area = m_pEnt->GetArea(ptCen);
	str.LoadStringW(g_hInstance,IDS_MESSAGE_RECT);
	strinfo.Format(str,GetColorNo(),GetLayer(),
		GetOriginPoint().x-ptOrg.x,GetOriginPoint().y-ptOrg.y,
		GetLengthLarge(),GetLengthShort(),GetAngleRotate()*180/PI,m_rad,area);
	return strinfo;
}


//////////////////////////////////////////////////////////////////
//      CMyJangTan
//////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CMyJangTan,CObject,1)
CMyJangTan::CMyJangTan(void)
{
	SetShapeType(ENT_PATTERN_JANG_TAN);
}

CMyJangTan::CMyJangTan(int col,int layer,int ltype, float wdt, CDPoint ptCen,double width,double height,double ang)
{
	SetShapeType(ENT_PATTERN_JANG_TAN);
	m_ptOrigin = ptCen;
	m_width = width;
	m_height = height;
	m_ang = ang;
	PreSetData(col,layer,ltype,wdt);
	SetData();
	SetRect();
}

CMyJangTan::CMyJangTan(VIEW * pView, CDPoint ptCen,double width,double height,double ang)
{
	SetShapeType(ENT_PATTERN_JANG_TAN);
	m_ptOrigin = ptCen;
	m_width = width;
	m_height = height;
	m_ang = ang;
	SetProperty(pView);
	SetData();
	SetRect();
}

CMyJangTan::~CMyJangTan(void)
{
}

void CMyJangTan::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	PrePatternSerialize(ar);
}

CDraw * CMyJangTan::Offset(CDPoint ptBase,double OffDist)
{
	CMyJangTan * pEll;
	pEll = new CMyJangTan();
	delete pEll->GetData();
	memcpy(&pEll->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	CDraw * pDraw = GetData()->Offset(ptBase,OffDist);
	pEll->m_pEnt = (CPolyLine*)pDraw;
	return pEll;
}


void CMyJangTan::SetDataParam(CDraw * pDraw)
{
	m_width = ((CMyJangTan*)pDraw)->m_width;
	m_height = ((CMyJangTan*)pDraw)->m_height;
	m_ang = ((CMyJangTan*)pDraw)->m_ang;
}

void CMyJangTan::SetData()
{
	CDraw * pDraw;
	CDPoint ptOrg = CDPoint(0,0,0);
	CDPoint pt1 = CDPoint((m_height  - m_width)/2, 0);
	CDPoint pt2 = CDPoint((m_width - m_height)/2 , 0);
	CDPoint pt11,pt12,pt21,pt22;
	pt11 = pt1 + CDPoint(0,m_height/2);
	pt11 = pt11.Rotate(ptOrg,m_ang);
	pt11 += GetOriginPoint();
	pt12 = pt2 + CDPoint(0,m_height/2);
	pt12 = pt12.Rotate(ptOrg,m_ang);
	pt12 += GetOriginPoint();
	pDraw = new CLine(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,pt12,pt11);
	m_pEnt->AddVertex(pDraw);

	pt21 = pt1 + CDPoint(0,-m_height/2);
	pt21 = pt21.Rotate(ptOrg,m_ang);
	pt21 += GetOriginPoint();
	pt22 = pt2 + CDPoint(0,-m_height/2);
	pt22 = pt22.Rotate(ptOrg,m_ang);
	pt22 += GetOriginPoint();
	pDraw = new CLine(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,pt21,pt22);
	m_pEnt->AddVertex(pDraw);

	double ang = pt11.Angle(pt21);
	double rad = m_height/2;
	CDPoint ptCen = pt11.Rotate(ang,rad);
	pDraw = new CArc(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,ptCen,rad,ang+PI,ang);
	m_pEnt->Insert(1,pDraw);

	ang = pt12.Angle(pt22);
	rad = m_height/2;
	ptCen = pt12.Rotate(ang,rad);
	pDraw = new CArc(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,ptCen,rad,ang,ang+PI);
	m_pEnt->AddVertex(pDraw);
	if(m_width > m_height)
		m_lngMax = m_width;
	else
		m_lngMax = m_height;
	((CPolyLine*)m_pEnt)->SetClosed();
}


CDraw * CMyJangTan::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CMyJangTan();
	pDraw->Duplicate(this);
	return pDraw;
}

void CMyJangTan::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	SetDataParam(pDraw);
	m_pEnt->Duplicate(((CMyJangInt*)pDraw)->m_pEnt);
}

CString CMyJangTan::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_JANGGONG);
	strinfo.Format(str,_T("Tan"),GetColorNo(),GetLayer(),
		GetOriginPoint().x-ptOrg.x,GetOriginPoint().y-ptOrg.y
		,GetLengthShort()/2,GetLengthLarge(),GetLengthShort(),GetAngleRotate()*180/PI);
	return strinfo;
}


//////////////////////////////////////////////////////////////////
//      CMyJangInt
//////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CMyJangInt,CObject,1)
CMyJangInt::CMyJangInt(void)
{
	SetShapeType(ENT_PATTERN_JANG_INT);
	m_rad = 0;
}

CMyJangInt::CMyJangInt(int col,int layer,int ltype, float wdt, CDPoint ptCen,double width,double height,double ang,double rad)
{
	SetShapeType(ENT_PATTERN_JANG_INT);
	m_ptOrigin = ptCen;
	m_width = width;
	m_height = height/2;
	m_ang = ang;
	PreSetData(col,layer,ltype,wdt);
	m_rad = 0;
	SetData();
	SetRect();
}

CMyJangInt::CMyJangInt(VIEW * pView, CDPoint ptCen,double width,double height,double ang,double rad)
{
	SetShapeType(ENT_PATTERN_JANG_INT);
	m_ptOrigin = ptCen;
	m_width = width;
	m_height = height/2;
	m_ang = ang;
	SetProperty(pView);
	m_pEnt->SetProperty(pView);
	m_rad = 0;
	SetData();
	SetRect();
}

CMyJangInt::~CMyJangInt(void)
{
}

void CMyJangInt::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	PrePatternSerialize(ar);
	if (ar.IsStoring())
	{
		ar << m_rad;
	}
	else
	{
		// TODO: add loading code here
		ar >> m_rad;
	}
}

CDraw * CMyJangInt::Offset(CDPoint ptBase,double OffDist)
{
	CMyJangInt * pEll;
	pEll = new CMyJangInt();
	delete pEll->GetData();
	memcpy(&pEll->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	CDraw * pDraw = GetData()->Offset(ptBase,OffDist);
	pEll->m_pEnt = (CPolyLine*)pDraw;
	return pEll;
}


void CMyJangInt::SetData()
{
	CDraw * pDraw;
	CDPoint ptOrg = CDPoint(0,0,0);
	double dwidth = sqrt((m_width*m_width)-(m_height*m_height));
	CDPoint pt1 = CDPoint(dwidth, 0);
	CDPoint pt2 = CDPoint(-dwidth , 0);

	CDPoint pt11,pt12,pt13,pt14;
	pt11 = pt1 + CDPoint(0,m_height);
	pt11 = pt11.Rotate(ptOrg,m_ang);
	pt11 += GetOriginPoint();

	pt12 = pt2 + CDPoint(0,m_height);
	pt12 = pt12.Rotate(ptOrg,m_ang);
	pt12 += GetOriginPoint();
	pDraw = new CLine(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,pt11,pt12);
	m_pEnt->AddVertex(pDraw);

	pt13 = pt1 + CDPoint(0,-m_height);
	pt13 = pt13.Rotate(ptOrg,m_ang);
	pt13 += GetOriginPoint();

	pt14 = pt2 + CDPoint(0,-m_height);
	pt14 = pt14.Rotate(ptOrg,m_ang);
	pt14 += GetOriginPoint();
	pDraw = new CLine(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,pt14,pt13);
	m_pEnt->AddVertex(pDraw);

	pDraw = new CArc(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,GetOriginPoint(),m_width,pt13,pt11);
	m_pEnt->AddVertex(pDraw);

	pDraw = new CArc(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,GetOriginPoint(),m_width,pt12,pt14);
	m_pEnt->Insert(1,pDraw);
	m_lngMax = m_width;
	((CPolyLine*)m_pEnt)->SetClosed();
}

void CMyJangInt::SetDataParam(CDraw * pDraw)
{
	m_width = ((CMyJangInt*)pDraw)->m_width;
	m_height = ((CMyJangInt*)pDraw)->m_height;
	m_ang = ((CMyJangInt*)pDraw)->m_ang;
	m_rad = ((CMyJangInt*)pDraw)->m_rad;
}


CDraw * CMyJangInt::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CMyJangInt();
	pDraw->Duplicate(this);
	return pDraw;
}

void CMyJangInt::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	SetDataParam(pDraw);
	m_pEnt->Duplicate(((CMyJangInt*)pDraw)->m_pEnt);
}

CString CMyJangInt::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_JANG_RAD);
	strinfo.Format(str,_T("Int"),GetColorNo(),GetLayer(),
		GetOriginPoint().x-ptOrg.x,GetOriginPoint().y-ptOrg.y
		,GetLengthLarge(),GetLengthLarge()*2,GetLengthShort(),GetAngleRotate()*180/PI,m_rad);
	return strinfo;
}


//////////////////////////////////////////////////////////////////
//      CMyJangInt
//////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CMyJangLift,CObject,1)
CMyJangLift::CMyJangLift(void)
{
	SetShapeType(ENT_PATTERN_JANG_LIFT);
	m_rad = 0;
}

CMyJangLift::CMyJangLift(int col,int layer,int ltype,float wdt,  CDPoint ptCen,double width,double height,double ang,double rad)
{
	SetShapeType(ENT_PATTERN_JANG_LIFT);
	m_ptOrigin = ptCen;
	m_width = width;
	m_height = height;
	m_ang = ang;
	m_rad = rad;
	PreSetData(col,layer,ltype,wdt);
	m_rad = 0;
	SetData();
	SetRect();
}

CMyJangLift::CMyJangLift(VIEW * pView,  CDPoint ptCen,double width,double height,double ang,double rad)
{
	SetShapeType(ENT_PATTERN_JANG_LIFT);
	m_ptOrigin = ptCen;
	m_width = width;
	m_height = height;
	m_ang = ang;
	m_rad = rad;
	SetProperty(pView);
	SetData();
	SetRect();
}

CMyJangLift::~CMyJangLift(void)
{
}

void CMyJangLift::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	PrePatternSerialize(ar);
	if (ar.IsStoring())
	{
		ar << m_rad;
	}
	else
	{
		// TODO: add loading code here
		ar >> m_rad;
	}
}


CDraw * CMyJangLift::Offset(CDPoint ptBase,double OffDist)
{
	CMyJangLift * pEll;
	pEll = new CMyJangLift();
	delete pEll->GetData();
	memcpy(&pEll->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
	CDraw * pDraw = GetData()->Offset(ptBase,OffDist);
	pEll->m_pEnt = (CPolyLine*)pDraw;
	return pEll;
}

void CMyJangLift::SetDataParam(CDraw * pDraw)
{
	m_width = ((CMyJangLift*)pDraw)->m_width;
	m_height = ((CMyJangLift*)pDraw)->m_height;
	m_ang = ((CMyJangLift*)pDraw)->m_ang;
	m_rad = ((CMyJangLift*)pDraw)->m_rad;
}

void CMyJangLift::SetData()
{
	CDraw * pDraw;
	CDPoint ptOrg = CDPoint(0,0,0);
	double dwidth = sqrt((m_width*m_width)-(m_height*m_height));
	CDPoint pt1 = CDPoint(dwidth, 0);
	CDPoint pt2 = CDPoint(-dwidth , 0);

	CDPoint pt11,pt12,pt13,pt14;
	pt11 = pt1 + CDPoint(0,-m_height);
	pt11 = pt11.Rotate(ptOrg,m_ang);
	pt11 += GetOriginPoint();

	pt12 = pt2 + CDPoint(0,-m_height);
	pt12 = pt12.Rotate(ptOrg,m_ang);
	pt12 += GetOriginPoint();
	pDraw = new CLine(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,pt12,pt11);
	m_pEnt->AddVertex(pDraw);

	pDraw = new CArc(GetColorNo(),GetLayer(),GetLineType(),m_Header.Thickness,GetOriginPoint(),m_width,pt11,pt12);
	m_pEnt->AddVertex(pDraw);
	m_lngMax = m_width;
	((CPolyLine*)m_pEnt)->SetClosed();
	memcpy(&m_pEnt->m_Header,&this->m_Header,sizeof(ENTITYHEADER));
}

CDraw * CMyJangLift::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CMyJangLift();
	pDraw->Duplicate(this);
	return pDraw;
}

void CMyJangLift::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	SetDataParam(pDraw);
	m_pEnt->Duplicate(((CMyJangInt*)pDraw)->m_pEnt);
}

CString CMyJangLift::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_JANG_RAD);
	strinfo.Format(str,_T("Lift"),GetColorNo(),GetLayer(),
		GetOriginPoint().x-ptOrg.x,GetOriginPoint().y-ptOrg.y
		,GetLengthLarge(),GetLengthLarge(),GetLengthShort(),GetAngleRotate()*180/PI);
	return strinfo;
}

