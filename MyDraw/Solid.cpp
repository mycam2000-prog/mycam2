#include "StdAfx.h"
#include "Solid.h"
#include "global_draw.h"


#include "Line.h"
IMPLEMENT_SERIAL(CSolid,CObject,1)

CSolid::CSolid(void)
{
	SetShapeType(ENT_SOLID);
	SetOriginPoint(0,0,0);
}


CSolid::~CSolid(void)
{
}

void CSolid::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{	// storing code
		ar << m_Point0.x << m_Point0.y << m_Point0.z;
		ar << m_Point1.x << m_Point1.y << m_Point1.z;
		ar << m_Point2.x << m_Point2.y << m_Point2.z;
		ar << m_Point3.x << m_Point3.y << m_Point3.z;
	}
	else
	{
		ar >> m_Point0.x >> m_Point0.y >> m_Point0.z;
		ar >> m_Point1.x >> m_Point1.y >> m_Point1.z;
		ar >> m_Point2.x >> m_Point2.y >> m_Point2.z;
		ar >> m_Point3.x >> m_Point3.y >> m_Point3.z;
		SetRect();
	}
}

void CSolid::Rotate(CDPoint ptCen,double ang)
{
	_Rotate_Z(m_Point0,ptCen.x,ptCen.y,ang);
	_Rotate_Z(m_Point1,ptCen.x,ptCen.y,ang);
	_Rotate_Z(m_Point2,ptCen.x,ptCen.y,ang);
	_Rotate_Z(m_Point3,ptCen.x,ptCen.y,ang);
}
void CSolid::Move(double x,double y,double z)
{
	m_Point0 = m_Point0.Move(x,y,z);
	m_Point1 = m_Point1.Move(x,y,z);
	m_Point2 = m_Point2.Move(x,y,z);
	m_Point3 = m_Point3.Move(x,y,z);
}
void CSolid::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	m_Point0 = ((CSolid*)pDraw)->m_Point0;
	m_Point1 = ((CSolid*)pDraw)->m_Point1;
	m_Point2 = ((CSolid*)pDraw)->m_Point2;
	m_Point3 = ((CSolid*)pDraw)->m_Point3;
}

void CSolid::Scale(CDPoint ptbase,double sx,double sy)
{
	m_Point0 = m_Point0.Scale(ptbase,sx,sy);
	m_Point1 = m_Point0.Scale(ptbase,sx,sy);
	m_Point2 = m_Point0.Scale(ptbase,sx,sy);
	m_Point3 = m_Point0.Scale(ptbase,sx,sy);
}

void CSolid::Mirror(CDPoint pt1,CDPoint pt2)
{
	m_Point0 = m_Point0.Mirror(pt1,pt2);
	m_Point1 = m_Point1.Mirror(pt1,pt2);
	m_Point2 = m_Point2.Mirror(pt1,pt2);
	m_Point3 = m_Point3.Mirror(pt1,pt2);
}

BOOL CSolid::Extrusion(double * pExt)
{
	BOOL rt = TRUE;
	double nex,ney;
	double ex,ey,ez;
	ex = pExt[0];
	ey = pExt[1];
	ez = pExt[2];
	nex = fabs(ex);
	ney = fabs(ey);
	if((nex < ZERO) && (ney < ZERO) && (ez >= 0))
	{
		rt =TRUE;
	}
	else if((nex == 0) && (ney ==0) && (ez < 0))
	{
		Mirror(CDPoint(0,0),CDPoint(0,10));
		rt =TRUE;
	}
	else
		rt =FALSE;
	return rt;
}

CDraw * CSolid::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CSolid();
	pDraw->Duplicate(this);
	return pDraw;
}

void CSolid::SetRect()
{
	m_pRect->top = __max(m_Point0.y, m_Point1.y);
	m_pRect->top = __max(m_pRect->top, m_Point2.y);
	m_pRect->top = __max(m_pRect->top, m_Point3.y);

	m_pRect->left = __min(m_Point0.x, m_Point1.x);
	m_pRect->left = __min(m_pRect->left, m_Point2.x);
	m_pRect->left = __min(m_pRect->left, m_Point3.x);

	m_pRect->bottom = __min(m_Point0.y, m_Point1.y);
	m_pRect->bottom = __min(m_pRect->bottom, m_Point2.y);
	m_pRect->bottom = __min(m_pRect->bottom, m_Point3.y);

	m_pRect->right = __max(m_Point0.x, m_Point1.x);
	m_pRect->right = __max(m_pRect->right, m_Point2.x);
	m_pRect->right = __max(m_pRect->right, m_Point3.x);
}


void CSolid::SetData(LPVOID pEntityData)
{
	m_Point0.x = ((PDXFENTSOLID)pEntityData)->Point0.x;
	m_Point0.y = ((PDXFENTSOLID)pEntityData)->Point0.y;
	m_Point0.z = ((PDXFENTSOLID)pEntityData)->Point0.z;

	m_Point1.x = ((PDXFENTSOLID)pEntityData)->Point1.x;
	m_Point1.y = ((PDXFENTSOLID)pEntityData)->Point1.y;
	m_Point1.z = ((PDXFENTSOLID)pEntityData)->Point1.z;

	m_Point2.x = ((PDXFENTSOLID)pEntityData)->Point2.x;
	m_Point2.y = ((PDXFENTSOLID)pEntityData)->Point2.y;
	m_Point2.z = ((PDXFENTSOLID)pEntityData)->Point2.z;

	m_Point3.x = ((PDXFENTSOLID)pEntityData)->Point3.x;
	m_Point3.y = ((PDXFENTSOLID)pEntityData)->Point3.y;
	m_Point3.z = ((PDXFENTSOLID)pEntityData)->Point3.z;
	SetRect();
}

BOOL CSolid::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("SOLID"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbTrace"));
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, GetPoint_1st().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, GetPoint_1st().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, GetPoint_2nd().z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 11, GetPoint_2nd().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 21, GetPoint_2nd().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 31, GetPoint_3rd().z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 12, GetPoint_3rd().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 22, GetPoint_3rd().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 32, GetPoint_3rd().z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 13, GetPoint_4th().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 23, GetPoint_4th().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 33, GetPoint_4th().z);
	return TRUE;
}
void CSolid::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);
  glDrawBuffer(GL_FRONT);

//  glPushAttrib(GL_ALL_ATTRIB_BITS);
//	glDisable(GL_DEPTH_TEST);
//	glEnable(GL_COLOR_LOGIC_OP);

/*  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
  glLoadIdentity();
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

//	 	ReGenerate();
	Display(pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);

//	glFlush();

	// restore all the drawing modes
//	glPopAttrib();
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CSolid::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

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
			glSetLineType(ltype,pView->ZoomLevel);

			CDPoint pt[4];
			pt[0] = m_Point0;
			pt[1] = m_Point1;
			pt[2] = m_Point2;
			pt[3] = m_Point3;

			if(pt[2].Length(pt[3]) == 0)
			{
				glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
					glVertex3d(m_Point0.x,m_Point0.y,m_Point0.z);
					glVertex3d(m_Point1.x,m_Point1.y,m_Point1.z);
					glVertex3d(m_Point2.x,m_Point2.y,m_Point2.z);
				glEnd();
			}
			else
			{
				glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
					glVertex3d(m_Point0.x,m_Point0.y,m_Point0.z);
					glVertex3d(m_Point1.x,m_Point1.y,m_Point1.z);
					glVertex3d(m_Point3.x,m_Point3.y,m_Point3.z);
					glVertex3d(m_Point2.x,m_Point2.y,m_Point2.z);
				glEnd();
			}
			EndList();

			rgbcolor = CadColor[g_Color_Select()];
			BeginList(GetNoGenList()+1,GL_COMPILE);
			glSetLineType(ltype,pView->ZoomLevel);
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
			if(pt[2].Length(pt[3]) == 0)
			{
				glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
					glVertex3d(m_Point0.x,m_Point0.y,m_Point0.z);
					glVertex3d(m_Point1.x,m_Point1.y,m_Point1.z);
					glVertex3d(m_Point2.x,m_Point2.y,m_Point2.z);
				glEnd();
			}
			else
			{
				glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
					glVertex3d(m_Point0.x,m_Point0.y,m_Point0.z);
					glVertex3d(m_Point1.x,m_Point1.y,m_Point1.z);
					glVertex3d(m_Point3.x,m_Point3.y,m_Point3.z);
					glVertex3d(m_Point2.x,m_Point2.y,m_Point2.z);
				glEnd();
			}
			EndList();
		}
		glCallList(GetNoGenList());
	glDisable(GL_LINE_STIPPLE);
}

void CSolid::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

		glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
		glSetLineType(ltype,pView->ZoomLevel);

		CDPoint pt[4];
		pt[0] = m_Point0;
		pt[1] = m_Point1;
		pt[2] = m_Point2;
		pt[3] = m_Point3;

		if(pt[2].Length(pt[3]) == 0)
		{
			glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(m_Point0.x,m_Point0.y,m_Point0.z);
				glVertex3d(m_Point1.x,m_Point1.y,m_Point1.z);
				glVertex3d(m_Point2.x,m_Point2.y,m_Point2.z);
			glEnd();
		}
		else
		{
			glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(m_Point0.x,m_Point0.y,m_Point0.z);
				glVertex3d(m_Point1.x,m_Point1.y,m_Point1.z);
				glVertex3d(m_Point3.x,m_Point3.y,m_Point3.z);
				glVertex3d(m_Point2.x,m_Point2.y,m_Point2.z);
			glEnd();
		}
}


void CSolid::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	COLORREF col;
	col = RGB(0,0,0);
//	if(color != COLOR_WHITE)
//		col = GetColor(color);
	CDPoint pt[5];
	if(Rotation==0)
	{
		pt[0] = m_Point0;
		pt[1] = m_Point1;
		pt[2] = m_Point2;
		pt[3] = m_Point3;
		pt[4] = pt[0];
	}
	else
	{
		pt[0] = m_Point0.Rotate(CDPoint(cx,cy),Rotation);
		pt[1] = m_Point1.Rotate(CDPoint(cx,cy),Rotation);
		pt[2] = m_Point2.Rotate(CDPoint(cx,cy),Rotation);
		pt[3] = m_Point3.Rotate(CDPoint(cx,cy),Rotation);
		pt[4] = pt[0];
	}

	pt[0].x *= xScale;
	pt[0].y *= yScale;
	pt[1].x *= xScale;
	pt[1].y *= yScale;
	pt[2].x *= xScale;
	pt[2].y *= yScale;
	pt[3].x *= xScale;
	pt[3].y *= yScale;
	pt[4] = pt[0];

	pt[0].x += x;
	pt[0].y += y;
	pt[1].x += x;
	pt[1].y += y;
	pt[2].x += x;
	pt[2].y += y;
	pt[3].x += x;
	pt[3].y += y;
	pt[4] = pt[0];

	for(int i =0; i < 4; i++)
		OnPrintLine(hdc,pDC,pInfo,pView,ptBase,pt[i],pt[i+1],rect,col,ltype,penwidth);
}

void CSolid::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
// Draw Text
	CPoint	p[4];
	CDPoint pt[4];
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	if(Rotation==0)
	{
		pt[0] = m_Point0;
		pt[1] = m_Point1;
		pt[2] = m_Point2;
		pt[3] = m_Point3;
	}
	else
	{
		pt[0] = m_Point0.Rotate(CDPoint(cx,cy),Rotation);
		pt[1] = m_Point1.Rotate(CDPoint(cx,cy),Rotation);
		pt[2] = m_Point2.Rotate(CDPoint(cx,cy),Rotation);
		pt[3] = m_Point3.Rotate(CDPoint(cx,cy),Rotation);
	}

	pt[0].x *= xScale;
	pt[0].y *= yScale;
	pt[1].x *= xScale;
	pt[1].y *= yScale;
	pt[2].x *= xScale;
	pt[2].y *= yScale;
	pt[3].x *= xScale;
	pt[3].y *= yScale;

	pt[0].x += x;
	pt[0].y += y;
	pt[1].x += x;
	pt[1].y += y;
	pt[2].x += x;
	pt[2].y += y;
	pt[3].x += x;
	pt[3].y += y;

	p[0] = pt[0].Real2Screen(pView);
	p[1] = pt[1].Real2Screen(pView);
	p[3] = pt[2].Real2Screen(pView);
	p[2] = pt[3].Real2Screen(pView);

	HBRUSH		brush, oldbrush;
	brush = CreateSolidBrush(rgbcolor);
	oldbrush = (HBRUSH)SelectObject(hdc, brush);
	Polygon(hdc, p, 4);
	SelectObject(hdc, oldbrush);
	DeleteObject(brush);
}
double CSolid::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double dist = 1e10;
	double temp;
	CLine line(m_Point0,m_Point1);
	temp = line.FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
	if((temp > 0) && temp < dist)
		dist = temp;

	line.Set(0,0,m_Point1,m_Point2);
	temp = line.FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
	if((temp > 0) && temp < dist)
		dist = temp;

	line.Set(0,0,m_Point2,m_Point3);
	temp = line.FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
	if((temp > 0) && temp < dist)
		dist = temp;

	line.Set(0,0,m_Point3,m_Point0);
	temp = line.FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
	if((temp > 0) && temp < dist)
		dist = temp;
	return dist;
}

CString CSolid::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_SOLID);
	strinfo.Format(str,GetColorNo(),GetLayer());
	return strinfo;
}


////////////////////////////////////////////////////////////////////////////
///////
////// CLeader
////////////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CLeader,CObject,1)
CLeader::CLeader(void)
{
	SetShapeType(ENT_LEADER);
}

CLeader::CLeader(UINT n)
{
	SetShapeType(ENT_LEADER);
	m_HeadData.nNode = n;
}

CLeader::CLeader(ENTLEADER * pHead)
{
/*	m_HeadData.nNode = pHead->nNode;
	m_HeadData.pNode = new ENTLEADERDATA[pHead->nNode];
	memcpy(m_HeadData.strDimStyleName,pHead->strDimStyleName,sizeof(m_HeadData.strDimStyleName));
	m_HeadData.FlagArrow = pHead->FlagArrow;
	m_HeadData.FlagLineStyle = pHead->FlagLineStyle;
	m_HeadData.FlagCreateStyle = pHead->FlagCreateStyle;
	m_HeadData.FlagHookDir = pHead->FlagHookDir;
	m_HeadData.FlagHook = pHead->FlagHook;
	m_HeadData.textHeight = pHead->textHeight;
	m_HeadData.textWidth = pHead->textWidth;
	m_pHead = NULL;
	SetShapeType(ENT_LEADER);
	for(int i=0; i < m_HeadData.nNode; i++)
		m_HeadData.pNode[i] = pHead->pNode[i];
*/
	memcpy(&m_HeadData,pHead,sizeof(ENTLEADER));
	SetRect();
}

CLeader::~CLeader(void)
{
	delete (PENTLEADERDATA)m_HeadData.pNode;
}

void CLeader::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
	CLine line;
	int orgcol = color;
	if(color == COLOR_INFO)
	{
		color = COLOR_REMOVE;
	}
	double x1,y1,x2,y2;	
	for(int i=0; i<m_HeadData.nNode-1; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		x2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.x;
		y2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.y;
		line.SetPoint(x1,y1,TRUE);
		line.SetPoint(x2,y2,FALSE);
		line.plotEntityScreen(pView,pDC,color);
	}
}
void CLeader::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	double x1,y1,z1;
	glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
	for(int i=0; i<m_HeadData.nNode; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		z1 = ((ENTLEADER)m_HeadData).pNode[i].Point.z;
		glVertex3d(x1,y1,z1);
	}
	glEnd();
}

void CLeader::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // ?????? ?? ?? ????? ???? ????
		SetNoGenList(glGenLists(2));
		m_bDirty = true;
	}
	if(m_bDirty == true)
	{
		BeginList(GetNoGenList(),GL_COMPILE);
			Set_glDrawColor(rgbcolor);
			glSetLineType(ltype,pView->ZoomLevel);
			DisplaySub(pView,rgbcolor);
		EndList();

		rgbcolor = CadColor[g_Color_Select()];
		BeginList(GetNoGenList()+1,GL_COMPILE);
			glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
			DisplaySub(pView,rgbcolor);
		EndList();
		m_bDirty = false;
	}

	glCallList(GetNoGenList());
}

void CLeader::SetRect()
{
	m_pRect->top =-DBL_MAX;
	m_pRect->right =-DBL_MAX;
	m_pRect->left =DBL_MAX;
	m_pRect->bottom =DBL_MAX;
	double x1,y1;
	for(int i=0; i<m_HeadData.nNode; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		m_pRect->top = __max(m_pRect->top, y1);
		m_pRect->left = __min(m_pRect->left, x1);
		m_pRect->bottom = __min(m_pRect->bottom, y1);
		m_pRect->right = __max(m_pRect->right, x1);
//		pVertex = new CLine(CDPoint(x1,y1),CDPoint(x2,y2));
//		AddVertex(pVertex);
	}
}

CDraw * CLeader::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CLeader();
	pDraw->Duplicate(this);
	return pDraw;
}

void CLeader::Duplicate(CDraw * pHead)
{
	PreDuplicate(pHead);
	m_HeadData.nNode = ((CLeader*)pHead)->m_HeadData.nNode;
	m_HeadData.pNode = new ENTLEADERDATA[((CLeader*)pHead)->m_HeadData.nNode];
	memcpy(m_HeadData.strDimStyleName,((CLeader*)pHead)->m_HeadData.strDimStyleName,sizeof(m_HeadData.strDimStyleName));
	m_HeadData.FlagArrow = ((CLeader*)pHead)->m_HeadData.FlagArrow;
	m_HeadData.FlagLineStyle = ((CLeader*)pHead)->m_HeadData.FlagLineStyle;
	m_HeadData.FlagCreateStyle = ((CLeader*)pHead)->m_HeadData.FlagCreateStyle;
	m_HeadData.FlagHookDir = ((CLeader*)pHead)->m_HeadData.FlagHookDir;
	m_HeadData.FlagHook = ((CLeader*)pHead)->m_HeadData.FlagHook;
	m_HeadData.textHeight = ((CLeader*)pHead)->m_HeadData.textHeight;
	m_HeadData.textWidth = ((CLeader*)pHead)->m_HeadData.textWidth;
	SetShapeType(ENT_LEADER);
	for(int i=0; i < m_HeadData.nNode; i++)
		m_HeadData.pNode[i] = ((CLeader*)pHead)->m_HeadData.pNode[i];
}

BOOL CLeader::Extrusion(double * pExt)
{
	BOOL rt = TRUE;
	double ex,ey,ez;
	ex = pExt[0];
	ey = pExt[1];
	ez = pExt[2];
	if((ex == 0) && (ey ==0) && (ez >= 0))
	{
		rt =TRUE;
	}
	else if((ex == 0) && (ey ==0) && (ez < 0))
	{
		Mirror(CDPoint(0,0),CDPoint(0,10));
		rt =TRUE;
	}
	else
		rt =FALSE;
	return rt;
}

void CLeader::Move(CDPoint pt)
{
	Move(pt.x,pt.y);
}

void CLeader::Move(double x,double y,double z)
{
	for(int i=0; i<m_HeadData.nNode; i++)
	{
		((ENTLEADER)m_HeadData).pNode[i].Point.x += (float)x;
		((ENTLEADER)m_HeadData).pNode[i].Point.y += (float)y;
		((ENTLEADER)m_HeadData).pNode[i].Point.z += (float)z;
	}
	m_pRect->top += y;
	m_pRect->bottom += y;
	m_pRect->left += x;
	m_pRect->right += x;
}
void CLeader::Rotate(CDPoint ptCen,double ang)
{
	CDPoint pt,pt1;
	for(int i=0; i<m_HeadData.nNode; i++)
	{
		pt.x = (double)((ENTLEADER)m_HeadData).pNode[i].Point.x;
		pt.y = (double)((ENTLEADER)m_HeadData).pNode[i].Point.y;
		pt1 = pt.Rotate(ptCen,ang);
		((ENTLEADER)m_HeadData).pNode[i].Point.x = (float)pt1.x;
		((ENTLEADER)m_HeadData).pNode[i].Point.y= (float)pt1.y;
	}
}

void CLeader::Mirror(CDPoint pt1,CDPoint pt2)
{
	CDPoint pt,ptr;
	for(int i=0; i<m_HeadData.nNode; i++)
	{
		pt.x = (double)((ENTLEADER)m_HeadData).pNode[i].Point.x;
		pt.y = (double)((ENTLEADER)m_HeadData).pNode[i].Point.y;
		ptr = pt.Mirror(pt1,pt2);
		((ENTLEADER)m_HeadData).pNode[i].Point.x = (float)ptr.x;
		((ENTLEADER)m_HeadData).pNode[i].Point.y= (float)ptr.y;
	}
	SetRect();
}
void CLeader::Scale(CDPoint ptbase,double sx,double sy)
{
	CDPoint pt,ptr;
	for(int i=0; i<m_HeadData.nNode; i++)
	{
		pt.x = (double)((ENTLEADER)m_HeadData).pNode[i].Point.x;
		pt.y = (double)((ENTLEADER)m_HeadData).pNode[i].Point.y;
		ptr = pt.Scale(ptbase,sx,sy);
		((ENTLEADER)m_HeadData).pNode[i].Point.x = (float)ptr.x;
		((ENTLEADER)m_HeadData).pNode[i].Point.y= (float)ptr.y;
	}
	SetRect();
}

int CLeader::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	CDPoint ptTemp;
	ELEMENT eleTemp;
	int k;
	double lng,lngmin;
	lngmin = 1e5;

	CLine line;
	double x1,y1,x2,y2;	
	for(int i=0; i<m_HeadData.nNode-1; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		x2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.x;
		y2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.y;
		line.SetPoint(x1,y1,TRUE);
		line.SetPoint(x2,y2,FALSE);
		k = pDraw->Intersection(&line,ptPick,ptTemp,eleTemp);
		if(k == 1)
		{
			lng = ptPick.Length(ptTemp);
			if(lng < lngmin)
			{
				ele = eleTemp;
				ptInt = ptTemp;
				lngmin = lng;
				rt = 1;
			}
		}
	}
/*
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		k = pDraw->Intersection(pEle,ptPick,ptTemp,eleTemp);
		if(k == 1)
		{
			lng = ptPick.Length(ptTemp);
			if(lng < lngmin)
			{
				ele = eleTemp;
				ptInt = ptTemp;
				lngmin = lng;
				rt = 1;
			}
		}
		pEle = pEle->m_pNext;
	}
*/
	return rt;
}

void CLeader::Serialize(CArchive& ar)
{
	PreSerialize(ar);

	if (ar.IsStoring())
	{
		ar << m_HeadData.nNode;
		ar.Write(m_HeadData.strDimStyleName,sizeof(m_HeadData.strDimStyleName));
		ar << m_HeadData.FlagArrow;
		ar << m_HeadData.FlagLineStyle;
		ar << m_HeadData.FlagCreateStyle;
		ar << m_HeadData.FlagHookDir;
		ar << m_HeadData.FlagHook;
		ar << m_HeadData.textHeight;
		ar << m_HeadData.textWidth;
		for(int i=0; i<m_HeadData.nNode; i++)
		{
			ar << ((ENTLEADER)m_HeadData).pNode[i].Point.x;
			ar << ((ENTLEADER)m_HeadData).pNode[i].Point.y;
			ar << ((ENTLEADER)m_HeadData).pNode[i].Point.z;
		}
	}
	else
	{
		memset(&m_HeadData,0,sizeof(ENTLEADER));
		ar >> m_HeadData.nNode;
		ar.Read(m_HeadData.strDimStyleName,sizeof(m_HeadData.strDimStyleName));
		ar >> m_HeadData.FlagArrow;
		ar >> m_HeadData.FlagLineStyle;
		ar >> m_HeadData.FlagCreateStyle;
		ar >> m_HeadData.FlagHookDir;
		ar >> m_HeadData.FlagHook;
		ar >> m_HeadData.textHeight;
		ar >> m_HeadData.textWidth;
		m_HeadData.pNode = new ENTLEADERDATA[m_HeadData.nNode];
		for(int i=0; i<m_HeadData.nNode; i++)
		{
			ar >> ((ENTLEADER)m_HeadData).pNode[i].Point.x;
			ar >> ((ENTLEADER)m_HeadData).pNode[i].Point.y;
			ar >> ((ENTLEADER)m_HeadData).pNode[i].Point.z;
		}
	}
}


BOOL CLeader::isEachElementyViewable(CDraw * pDraw,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint ptdTL, ptdBR;
	CPoint ptTL, ptBR;
	ptdTL = pDraw->GetPointRectTopLeft();
	ptdTL = ptdTL.Rotate(CDPoint(0,0),Rotation);
	ptdTL = ptdTL.Scale(CDPoint(0,0),xScale,yScale,1);
	ptdTL.x += x;
	ptdTL.y += y;
	ptdBR = pDraw->GetPointRectButtomRight();
	ptdBR = ptdBR.Rotate(CDPoint(0,0),Rotation);
	ptdBR = ptdBR.Scale(CDPoint(0,0),xScale,yScale,1);
	ptdBR.x += x;
	ptdBR.y += y;

	ptTL = ptdTL.Real2Screen(pView);
	ptBR = ptdBR.Real2Screen(pView);

	if((ptBR.y <= pView->WindowTop) || 
		(ptTL.y >= pView->WindowBottom) ||
		(ptBR.x <= pView->WindowLeft) ||
		(ptTL.x >= pView->WindowRight))
		return FALSE;

	return TRUE;
}

void CLeader::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CLine line;
	double x1,y1,x2,y2;	
	for(int i=0; i<m_HeadData.nNode-1; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		x2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.x;
		y2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.y;
		line.SetPoint(x1,y1,TRUE);
		line.SetPoint(x2,y2,FALSE);
		line.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth);
	}
}


void CLeader::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
// Draw Text
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();
	CLine line;
	double x1,y1,x2,y2;	
	for(int i=0; i<m_HeadData.nNode-1; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		x2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.x;
		y2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.y;
		line.SetPoint(x1,y1,TRUE);
		line.SetPoint(x2,y2,FALSE);
		line.PlotEntity(pView,hdc,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
	}
}


int CLeader::FindAt(CDraw * pDraw)
{
	return 0;
}


double CLeader::GetLength()
{
	double x1,y1,x2,y2;
	double lng=0.;
	for(int i=0; i<m_HeadData.nNode-1; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		x2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.x;
		y2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.y;
		lng += g_dist(x1,y1,x2,y2);
	}
	return lng;
}

CDraw * CLeader::GetAt(UINT no)
{
	return NULL;
}

CDraw * CLeader::FindItemPoint(int snap,VIEW * pView,int gap,CDPoint pt,CDPoint & ptPick,int nMaxGap)
{
	return NULL;
/*
	double dDist,lng;
	lng = -1;
	CDraw * pEle,* pSel;
	pSel = NULL;
	pEle = GetHead();
	dDist = 1e5;
	UINT cnt = 0;
	while(pEle)
	{
		dDist = pEle->FindItem(0,pView,gap,pt,ptPick,nMaxGap,NULL);
		if(dDist < 0)
			dDist = lng;
		if((dDist <= 1) && (dDist > 0))
			return pEle;
		else if((dDist <= nMaxGap) && (dDist > gap))
		{
			if((lng > 0) && (dDist < lng))
			{
				lng = dDist;
				pSel = pEle;
			}
			else if(lng < 0)
			{
				lng = dDist;
				pSel = pEle;
			}
		}
		pEle = pEle->m_pNext;
	}
	return pSel;
*/
}

BOOL CLeader::GetPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	double tol;
	BOOL rt = FALSE;
	CDPoint pt;
	CLine line;
	double x1,y1,x2,y2;	
	for(int i=0; i<m_HeadData.nNode-1; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		x2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.x;
		y2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.y;
		line.SetPoint(x1,y1,TRUE);
		line.SetPoint(x2,y2,FALSE);
		if(line.GetPerpendicular(v,pt,tol))
		{
			if(tol < lng)
			{
				ip = pt;
				rt = TRUE;
				lng = tol;
			}
		}
	}
	return rt;
}

double CLeader::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double dDist,lng;
	dDist = 1.e5;
	lng = -1.;
	UINT cnt = 0;

	CLine line;
	double x1,y1,x2,y2;	
	for(int i=0; i<m_HeadData.nNode-1; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		x2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.x;
		y2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.y;
		line.SetPoint(x1,y1,TRUE);
		line.SetPoint(x2,y2,FALSE);
		dDist = line.FindItem(0,pView,gap,pt,ptPick,nMaxGap,ptBase);
		if(dDist < 0)
			dDist = lng;
		if((dDist <= 1) && (dDist > 0))
			return 1;
		else if((dDist <= nMaxGap) && (dDist > gap))
		{
			if((lng > 0) && (dDist < lng))
				lng = dDist;
			else if(lng < 0)
				lng = dDist;
		}
	}
	return dDist;
}

CString CLeader::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadString(g_hInstance,IDS_MESSAGE_LEADER);
	strinfo.Format(str,GetColorNo(),GetLayer(),GetSize()-1,GetLength());
	return strinfo;
}
void CLeader::Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo)
{
	CLine * pLine;
	double x1,y1,x2,y2;	
	for(int i=0; i<m_HeadData.nNode-1; i++)
	{
		x1 = ((ENTLEADER)m_HeadData).pNode[i].Point.x;
		y1 = ((ENTLEADER)m_HeadData).pNode[i].Point.y;
		x2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.x;
		y2 = ((ENTLEADER)m_HeadData).pNode[i+1].Point.y;
		pLine = new CLine();
		pLine->SetPoint(x1,y1,TRUE);
		pLine->SetPoint(x2,y2,FALSE);
		pAdd->Add(pLine);
		pUndo->AddUndo(pLine);
	}
}


