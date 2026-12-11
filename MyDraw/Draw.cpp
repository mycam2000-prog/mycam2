#include "stdafx.h"
#include "global_draw.h"
#include "draw.h"
#include "PrintColor.h"
/*
__forceinline HMODULE get_my_module_handle( void )
{
 static int s_module_marker = 0;
 MEMORY_BASIC_INFORMATION memory_basic_information;
 if( !VirtualQuery( &s_module_marker, &memory_basic_information, sizeof( memory_basic_information ) ) )
 {
  return NULL;
 }
 return (HMODULE)memory_basic_information.AllocationBase;
}
*/
	bool CDraw::s_bInListCompile = false;

static std::vector<GLuint> g_deadLists;
void g_QueueDeadList(unsigned int base, int count)
{
	for(int i = 0; i < count; i++)
		g_deadLists.push_back((GLuint)base + i);
}
void g_FlushDeadLists()
{
	for(size_t i = 0; i < g_deadLists.size(); i++)
		glDeleteLists(g_deadLists[i], 1);
	g_deadLists.clear();
}  


IMPLEMENT_SERIAL(CDraw,CObject,1)
CDraw::CDraw()
{
	m_pRect = new REALRECT;
	m_pRect->bottom = m_pRect->left = DBL_MAX;
	m_pRect->right = m_pRect->top = -DBL_MAX;
	memset(&m_Header,0,sizeof(ENTITYHEADER));
	m_Selected = 0;
	m_ptOrigin = CDPoint(0,0,0);
	m_Header.ExtrusionDirection[2] = 1.;

//	m_stMisc = _T("");
	m_Header.LineTypeScale = m_Header.LineWeight = 1;
	m_pNext = NULL;
	m_pPre = NULL;
	m_bDirty = false;
	m_ngenList = 0;
	m_ngenGeom = 0;
}

CDraw::~CDraw()
{
	Remove_CallList();
	delete m_pRect;
	if(m_pNext)
		delete m_pNext;
}

int CDraw::GetShapeType(){return m_Header.EntityType;}
unsigned short CDraw::GetLayer()
{
	return m_Header.Layer;
}
LPCTSTR CDraw::GetLayerName()
{
	LPCTSTR pstr=NULL;
	LAYER * player;
	player = g_pDArray->GetAt(m_Header.Layer)->GetLayerType();
	ASSERT(player);
	pstr = player->Name;
	return pstr;
}

int CDraw::GetColorNo(){return m_Header.Color;}
void CDraw::SetColor(short col,bool bChild)
{
	m_Header.Color = col;
}
void CDraw::SetColorOrigin(unsigned int col)
{
	col <<= 16;
	m_Header.ColorOrigin &= 0x0000ffff;
	m_Header.ColorOrigin |= col;
}

unsigned int CDraw::GetColorOrigin()
{
	unsigned int col;
	col = m_Header.ColorOrigin >> 16;
	return col;
}

BOOL CDraw::dxfSaveHeader(FILE* pFile,LPTSTR pLType)
{
	static int s_entityHandle = 0x1000;
	_ftprintf( pFile, _T("%d\n%X\n"), 5, ++s_entityHandle);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbEntity"));
	_ftprintf( pFile, _T("%d\n%s\n"), 8, GetLayerName());
	if((GetColorNo()>0) && (GetColorNo()<256))
	{
		int col = GetColorNo();
		_ftprintf( pFile, _T("%d\n%d\n"), 62, col);
	}
	// DXF 60 : Visibility (0=visible, 1=Invisible) - ?????? ???? ???? ????
	if(m_Header.Visible != 0)
		_ftprintf( pFile, _T("%d\n%d\n"), 60, 1);
	if(pLType != NULL)
	{
		TCHAR * pch;
		pch = _tcsstr(pLType,_T("."));
		if(pch != NULL)
		{
			 _tcsncpy( pch, _T("_"), 1 );
		}
		_ftprintf( pFile, _T("%d\n%s\n"), 6, pLType);
	}
	return TRUE;
}

void CDraw::Set_glDrawColor(COLORREF rgbcolor)
{
	int nocol = g_RGB2ColorNo(rgbcolor);
	int r,g,b;
	r = GetRValue(rgbcolor);
	g = GetGValue(rgbcolor);
	b = GetBValue(rgbcolor);
	glColor3ub(r,g,b);
	
	if((nocol >= COLOR_RED) && (nocol <= COLOR_WHITE))
	{
			glColor3d(r,g,b);
	}
	else
	{
		double  dr,dg,db;
		dr = r/255.;
		dg = g/255.;
		db = b/255.;
		glColor3d(dr,dg,db);
	}
	
}
void CDraw::SetLayer(short lay,bool bChild)
{
	m_Header.Layer = lay;
}
void CDraw::SetLineType(int type,bool bChild)
{
	m_Header.LTypeObjhandle = type;
}

void CDraw::SetOriginPoint(CDPoint pt)
{
	m_ptOrigin = pt;
	m_ptOrigin.SetDrawStyle(POINT_USUAL);
}
CDPoint CDraw::GetCenterPoint(){return m_ptOrigin;}

BOOL CDraw::DetectRectIn(CDPoint min,CDPoint max)
{
	int rt;
	rt = g_DetectRectIn(min.x,min.y,max.x,max.y,m_pRect->left,m_pRect->bottom);
	if(rt == 0)
		return rt;
	rt = g_DetectRectIn(min.x,min.y,max.x,max.y,m_pRect->right,m_pRect->top);
	return (BOOL)rt;
}

CDPoint CDraw::GetPointRectTopLeft()
{
	return CDPoint(m_pRect->left,m_pRect->top);
}

CDPoint CDraw::GetPointRectButtomRight()
{
	return CDPoint(m_pRect->right,m_pRect->bottom);
}

double CDraw::GetLngRect_X()
{
	return m_pRect->right - m_pRect->left;
}

double CDraw::GetLngRect_Y()
{
	return m_pRect->top-m_pRect->bottom;
}

CDPoint CDraw::GetPointRectMiddle()
{
	return CDPoint((m_pRect->right+m_pRect->left)/2,(m_pRect->bottom+m_pRect->top)/2);
}


BOOL CDraw::isInViewableArea(VIEW * pView,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	BOOL rt = TRUE;
	CPoint ptTL, ptBR;
	CDPoint ptdTL, ptdBR;
	ptdTL = GetPointRectTopLeft();
//	ptTL = ptdTL.Real2Screen(pView);

	ptdBR = GetPointRectButtomRight();
//	ptBR = ptdBR.Real2Screen(pView);
	ptdTL = ptdTL.Scale(CDPoint(cx,cy),xScale,yScale);
	ptdBR = ptdBR.Scale(CDPoint(cx,cy),xScale,yScale);
	if(Rotation != 0)
	{
		ptdTL = ptdTL.Rotate(CDPoint(cx,cy),Rotation);
		ptdBR = ptdBR.Rotate(CDPoint(cx,cy),Rotation);
	}
	ptdTL.x += x;
	ptdTL.y += y;
	ptdBR.x += x;
	ptdBR.y += y;

/*
int wx1,wy1,wx2,wy2;
	wx1 = MARGIN_CLIPPER;
	wy1 = MARGIN_CLIPPER;
	wx2 = pView->WindowRight-MARGIN_CLIPPER;
	wy2 = pView->WindowBottom-MARGIN_CLIPPER;
	CDPoint cpt1,cpt2;

	if((GetShapeType() == ENT_INSERT) 
		||(GetShapeType() == ENT_TEXT) 
		||	(GetShapeType() == ENT_POLYLINE))
		rt = RectInWindow(wx1,wy1,wx2,wy2,ptTL.x,ptTL.y,ptBR.x,ptBR.y);
	else 
		rt = DetectLine2In(wx1,wy1,wx2,wy2,ptTL.x,ptTL.y,ptBR.x,ptBR.y,cpt1,cpt2);
*/
/*	
	if((ptTL.y >= pView->WindowTop) && (ptTL.y <= pView->WindowBottom) &&
	   (ptTL.x >= pView->WindowLeft) && (ptTL.x <= pView->WindowRight))
	   return TRUE;
	if((ptBR.y >= pView->WindowTop) && (ptBR.y <= pView->WindowBottom) &&
	   (ptBR.x >= pView->WindowLeft) && (ptBR.x <= pView->WindowRight))
	   return TRUE;
*/
	if((ptdBR.y >= pView->ViewTop) || 
		(ptdTL.y <= pView->ViewBottom) ||
		(ptdBR.x <= pView->ViewLeft) ||
		(ptdTL.x >= pView->ViewRight))
		return FALSE;


	return rt;
}
void CDraw::PreSerialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar.Write(&m_Header,sizeof(ENTITYHEADER));
		ar << m_ptOrigin.x << m_ptOrigin.y << m_ptOrigin.z;
		ar << m_pRect->top << m_pRect->left << m_pRect->bottom << m_pRect->right;
	}
	else
	{
		// TODO: add loading code here
		ar.Read(&m_Header,sizeof(ENTITYHEADER));
		ar >> m_ptOrigin.x >> m_ptOrigin.y >> m_ptOrigin.z;
		ar >> m_pRect->top >> m_pRect->left >> m_pRect->bottom >> m_pRect->right;
	}
}

void CDraw::PreSetData(int col,int layer,int ltype,float wdt)
{
	SetColor(col);
	SetLayer(layer);
	SetLineType(ltype);
	m_Header.Thickness = wdt;
}


void CDraw::SetEntityHeader(ENTITYHEADER * pHeader)
{
	memcpy(&m_Header,pHeader,sizeof(ENTITYHEADER));
	return;
}
double CDraw::BetweenAng(double a1,double a2)
{
	return g_BetweenAng(a1,a2);
}

void CDraw::operator=(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	return;
}					

BOOL CDraw::Reverse()
{
	//???? ???? ?????? 
	if(m_pNext != NULL)
	{
		m_pNext->m_pPre = this;	
	
		return TRUE;
	}
	else//???? ???? ??????
		return FALSE;
}

void CDraw::SetColorText(unsigned int col)
{
	m_Header.ColorOrigin &= 0xffff0000;
	m_Header.ColorOrigin |= col;
}
unsigned int  CDraw::GetColorText()
{
	return m_Header.ColorOrigin & 0xffff;
}

BOOL CDraw::Append(CDraw * pDraw)
{
	BOOL btail;
	if(this->m_pNext)
		btail = TRUE;
	else
		btail = FALSE;
	pDraw->m_pNext = this->m_pNext;
	this->m_pNext = pDraw;
	pDraw->m_pPre = this;
	return btail;
}

CDPoint CDraw::_EyeCoordi(double fTheta, double fPhi, CDPoint pt)
{
	double sn1,sn2,cn1,cn2;
	CDPoint ept;
   sn1 = sin (fTheta);
   sn2 = sin(fPhi);
//   cn1 = 1. - (sn1*sn1);
//   cn2 = 1. - (sn2*sn2);
   cn1 = cos(fTheta);
   cn2 = cos(fPhi);
   ept.x = -pt.x * sn1 +  pt.y * cn1;
   ept.y = (-pt.x * cn1 * cn2) - (pt.y * sn1 * cn2) + (pt.z * sn2);
	 ept.z = 0;
	 return ept;
}

void  CDraw::_Scale(CDPoint & pt, double mx,double my, double mz,double sx,double sy,double sz)
{
//	_Translation(pt,-mx,-my,-mz);
	pt.x *= sx;
	pt.y *= sy;
	pt.z *= sz;
//	_Translation(pt,mx,my,mz);
}
void CDraw::_Translation(CDPoint & pt, double tx,double ty,double tz)
{
	pt.x += tx;
	pt.y += ty;
	pt.z += tz;
}

void CDraw::_Rotate_Z(CDPoint & pt, double mx,double my,double ang)
{
	double x,y;

  x = mx + ((pt.x - mx) * cos(ang)) - ((pt.y - my) * sin(ang));
  y = my + ((pt.x - mx) * sin(ang)) + ((pt.y - my)* cos(ang));
	pt.x = x;
	pt.y = y;
}

BOOL CDraw::IsInRect(CDPoint pt,RECT * pRect)
{
	BOOL rt;
	if(pRect)
		rt = g_DetectRectIn(pRect->left,pRect->bottom,pRect->right,pRect->top,pt.x,pt.y);
	else
		rt = g_DetectRectIn(m_pRect->left,m_pRect->bottom,m_pRect->right,m_pRect->top,pt.x,pt.y);
	return rt;
}

unsigned short CDraw::GetNoTextIndex()
{
	return m_Header.Visible;
}

void CDraw::SetVisible(unsigned short no)
{
	m_Header.Visible = no;
}
/*
BOOL CDraw::IsVisible()
{
//	UINT id = GetShapeTypeBits();
//	id = id << 16;
//	return ((id & itemmask) && (m_Header.Visible == 0));
//	return (m_Header.Visible == 0) ? TRUE : FALSE;
	return !m_Header.Visible;
}
*/
BOOL CDraw::IsInRect(CDPoint pt,REALRECT * pRect)
{
	BOOL rt;
	if(pRect)
		rt = g_DetectRectIn(pRect->left,pRect->bottom,pRect->right,pRect->top,pt.x,pt.y);
	else
		rt = g_DetectRectIn(m_pRect->left,m_pRect->bottom,m_pRect->right,m_pRect->top,pt.x,pt.y);
	return rt;
}

BOOL CDraw::IsInRect(double lx,double ly,double rx,double ry)
{

	if((m_pRect->bottom >= ry) || 
		(m_pRect->top <= ly) ||
		(m_pRect->right <= lx) ||
		(m_pRect->left >= rx))
		return FALSE;
	return TRUE;
/*
	return TRUE;
	BOOL rt;
	rt = g_DetectRectIn(lx,ly,rx,ry,m_pRect->left,m_pRect->bottom);
	if(rt == TRUE)
		return rt;
	else
	{
		rt = g_DetectRectIn(lx,ly,rx,ry,m_pRect->right,m_pRect->top);
	}
	return rt;
*/
}

void CDraw::glDefineDisplay(HDC hdc, HGLRC hRC,VIEW * pView,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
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

		if(GetSelected() == FALSE)
			glCallList(m_ngenList);
		else
			glCallList(m_ngenList+1);

	glFlush();
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CDraw::glDefineBlinked(HDC hdc, HGLRC hRC,double scale,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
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

		switch(GetShapeType())
		{
			case ENT_POINT:	GetOriginPoint().Display(g_pDrawView,0);break;
			default:glCallList(m_ngenList+1);break;
		}
		glFlush();
		Sleep(100);
		switch(GetShapeType())
		{
			case ENT_POINT:	GetOriginPoint().Display(g_pDrawView,GetColorRGB());break;
			default:glCallList(m_ngenList);break;
		}
		glFlush();
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CDraw::glPlotHidden(HDC hdc, HGLRC hRC,double scale,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
		glTranslated(cx+x,cy+y,0);
		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
		glScaled(xScale,yScale,1.0f);
		glTranslated(-cx,-cy,0);

		switch(GetShapeType())
		{
			case ENT_POINT:	
			{
				GetOriginPoint().Display(g_pDrawView,0);
			}break;
			default:
			{
				if(GetSelected() == TRUE)
					glCallList(m_ngenList+1);
				else
					glCallList(m_ngenList);
			}break;
		}
		glFlush();
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CDraw::DefineDisplay(double scale,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	glPushMatrix();
//		glTranslated(cx+x,cy+y,0);
//		glRotated(Rotation,0,0,1);		//haven,t yet found out any other method
//		glScaled(xScale,yScale,1.0f);
//		glTranslated(-cx,-cy,0);
		if(GetSelected() == FALSE)
			glCallList(m_ngenList);
		else
		{
			glCallList(m_ngenList+1);
		}
	glPopMatrix();
}


void CDraw::CreateSelectList()
{
	COLORREF	rgbcolor = CadColor[g_Color_Select()];
	BeginList(m_ngenList+1,GL_COMPILE);
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	glCallList(m_ngenList);
	EndList();
}


int CDraw::RectIn(CDPoint ptMin, CDPoint ptMax,CDPoint pt)
{
	int rt;
/*
//	ptMin.x -= MAX_TOL / g_pDrawView->ZoomLevel;
//	ptMin.y -= MAX_TOL / g_pDrawView->ZoomLevel;
//	ptMax.x += MAX_TOL / g_pDrawView->ZoomLevel;
//	ptMax.y += MAX_TOL / g_pDrawView->ZoomLevel;
*/
	rt = g_DetectRectIn(ptMin.x,ptMin.y,ptMax.x,ptMax.y,pt.x,pt.y);
	return rt;
}

CDPoint CDraw::GetOriginPoint(CDPoint pt)
{
	return m_ptOrigin + pt;
}
CDPoint CDraw::GetOriginPoint()
{
	return m_ptOrigin;
}

void CDraw::GetPenStyle(COLORREF col,int ltype,int wd,CPen & pen,BOOL bPrint)
{
	PLTYPE ptype = g_pDArray->GetLineTypeHandle(ltype);
	if(wd < 1)
		wd = 1;

	if(bPrint)
		col = GetPrintColor(col);      // <-- ?? ?? ??

	if(ptype->ElementsNumber > 1)
	{
		DWORD style[30];
		for(int i = 0; i < ptype->ElementsNumber; i++)
		{
			style[i] = (DWORD)(fabs(ptype->Elements[i])*(40/ptype->PatternLength));
			if(style[i] == 0)
				style[i] = 2;
		}
		LOGBRUSH lb;
		lb.lbStyle = BS_SOLID;
		lb.lbColor = col;
		pen.CreatePen(PS_GEOMETRIC | PS_USERSTYLE | PS_ENDCAP_FLAT |PS_JOIN_MITER, wd, &lb, ptype->ElementsNumber, style);
	}
	else
	{
		pen.CreatePen(PS_SOLID,wd, col);
	}
}

void CDraw::GetPenStyle(COLORREF col,int ltype,CPen & pen,BOOL bPrint)
{
	int wd;
	if(bPrint)
	{
		wd = (int)m_Header.Thickness * METRIC_SCALE / 5;
	}
	else
		wd = (int)m_Header.Thickness;
	if(wd < 1)
		wd = 1;

	GetPenStyle(col,ltype,wd,pen,bPrint);
	return;
}


bool CDraw::Extract()
{
	CDraw * pPre,*pCur;
	pPre = m_pPre;
	pCur = this;
	if(!pPre)
	{  // ?? ?????
		return false;
	}
	else if(!pCur->m_pNext)
	{ // ?? ?????
		return false;
	}
	else
	{  // ??????
		pPre->m_pNext = pCur->m_pNext;
		pPre->m_pNext->m_pPre = pPre;
	}
	m_pNext = NULL;
	m_pPre = NULL;
	return true;
}

COLORREF CDraw::GetColorRGB()
{
	COLORREF col;
	
	if(GetColorNo() == COLOR_BYLAYER)
	{
		int n,nCol;
		nCol = GetLayer();
		n = ::g_GetLayerColor(nCol);
		col = GetColor(n);
	}
	else if(GetColorNo() == COLOR_BYBLOCK)
	{
		// BYBLOCK : the parent INSERT / DIMENSION supplies the color.
		// With no parent (model space), AutoCAD draws BYBLOCK as white,
		// NOT as the layer color. GetColor(0) would be black.
		col = GetColor(COLOR_WHITE);
	}
	else
		col = GetColor(GetColorNo());
	return col;
}
COLORREF CDraw::GetColor(int color)
{
	COLORREF col;
	if(GetSelected())
		col = CadColor[g_Color_Select()];
	else if(GetDeleted())
		col = 0;
	else	if(color == 	COLOR_NORMAL)
	{
		if(GetColorNo() == COLOR_BYLAYER)
		{
			int n,nCol;
			nCol = GetLayer();
			n = ::g_GetLayerColor(nCol);
			col = GetColor(n);
		}
		else
			col = CadColor[GetColorNo()];
	}
	else	if(color == 	COLOR_INFO)
		col = CadColor[g_Color_Select()];
	else	if(color == 	COLOR_SEL)
		col = CadColor[g_Color_Select()];
	else	if(color == 	COLOR_SEL_CL)
		col = CadColor[g_Color_Select()];
	else
		col = CadColor[color];

	return col;
}

void CDraw::PreDuplicate(CDraw * pDraw)
{
	memcpy(&m_Header,&pDraw->m_Header,sizeof(ENTITYHEADER));
	memcpy(m_pRect,pDraw->m_pRect,sizeof(REALRECT));
}

BOOL CDraw::IsTrimEntity()
{
	BOOL b;
	b = (m_Selected & FLAG_LAST);
	return b;
}

BOOL CDraw::GetSecond()
{
	BOOL b;
	b = (m_Selected & FLAG_LAST);
	return b;
}

void CDraw::SetTrimEntity(BOOL bSelected)
{
	if(bSelected)
		m_Selected = m_Selected | FLAG_LAST;
	else
		m_Selected = m_Selected & 0xfff7;
}

void CDraw::SetSecond(BOOL bSelected)
{
	if(bSelected)
		m_Selected = m_Selected | FLAG_LAST;
	else
		m_Selected = m_Selected & 0xfff7;
}

void CDraw::SetCl_StartPoint(BOOL rt)
{
	if(rt == TRUE)
		m_Selected |= FLAG_CL_CEN;
	else
		m_Selected &= ~FLAG_CL_CEN;
}

void CDraw::SetFirst(BOOL bSelected)
{
	if(bSelected)
		m_Selected = m_Selected | FLAG_FIRST;
	else
		m_Selected = m_Selected & 0xfffb;
}

BOOL CDraw::GetFirst()
{
	BOOL b;
	b = (m_Selected & FLAG_FIRST);
	return b;
}

void CDraw::SetProperty(VIEW * pView)
{
	SetColor(pView->color);
	SetLayer(pView->layer);
	SetLineType(pView->linetype);
	m_Header.Thickness = pView->linewidth+1;
	SetLineTypeScale(pView->LineTypeScale);
}

void CDraw::SetSelected(BOOL bSelected)
{
	if(bSelected)
		m_Selected = m_Selected | FLAG_SELECT;
	else
		m_Selected = m_Selected & (FLAG_SELECT ^ 0xffff);
}

BOOL CDraw::GetSelected()
{
	BOOL b;
	b = (m_Selected & FLAG_SELECT);
	return b;
}


void CDraw::SetFindAllow(BOOL bSelected)
{
	bSelected ^= 1;
	if(bSelected)
		m_Selected = m_Selected | FLAG_FIND_ABS;
	else
		m_Selected = m_Selected & (FLAG_FIND_ABS ^ 0xffff);
}

BOOL CDraw::IsFindAllow()
{
	BOOL b;
	b = (m_Selected & FLAG_FIND_ABS);
	return b;
}

void CDraw::SetDeleted(BOOL bSelected)
{
	if(bSelected)
		m_Selected = m_Selected | FLAG_DELETE;
	else
		m_Selected = m_Selected & (FLAG_DELETE ^ 0xffff);
}

BOOL CDraw::GetDeleted()
{
	BOOL b;
	b = (m_Selected & FLAG_DELETE);
	return b;
}

void CDraw::ClearSelect(BOOL bAll)
{
	if(bAll)
		m_Selected = 0;
	else
	m_Selected = m_Selected & 0xfffc;
}

bool CDraw::IsLTypeContinuos()
{
	bool rt = true;
	int ltype;
	ltype = GetLineType();
	if(ltype == LINETYPE_CONTINUOS)
		return true;
	else
	{
		PLTYPE ptype = g_pDArray->GetLineTypeHandle(ltype);
		if(ptype->ElementsNumber == 0)
			rt = true;
		else
			rt = false;
	}
	return rt;
}

double CDraw::GetLineWidth()
{
	return (double)m_Header.Thickness;
}

LTYPE * CDraw::GetLineTypePoint()
{
	PLTYPE ptype = g_pDArray->GetLineTypeHandle(m_Header.LTypeObjhandle);
	return ptype;
}

float CDraw::s_fHiLightWidth = 0.0f;

void CDraw::SetHiLightWidth(float w)
{
	s_fHiLightWidth = w;
}

void CDraw::glSetLineType(int ltype,double scale)
	{
		GLint listIndex = 0;
		glGetIntegerv(GL_LIST_INDEX, &listIndex);
		if(s_fHiLightWidth > 0.0f && listIndex == 0)
			glLineWidth(s_fHiLightWidth);
		else
			glLineWidth((float)GetLineWidth());
	if(ltype == LINETYPE_CONTINUOS)
		glDisable(GL_LINE_STIPPLE);
	else
	{
		PLTYPE ptype = g_pDArray->GetLineTypeHandle(ltype);
		if(ptype->ElementsNumber > 1)
		{
			glEnable(GL_LINE_STIPPLE);
			int style[30];
			for(int i = 0; i < ptype->ElementsNumber; i++)
			{
				style[i] = (int)((ptype->Elements[i]*16) / ptype->PatternLength);
				if(style[i] == 1) 
					style[i] += 1;
				else if(style[i] == -1) 
					style[i] -= 1;
			}
			int bit = 0xffff;
			int cnt=0;
			for(int i = 0; i < ptype->ElementsNumber; i++)
			{
				if(style[i] > 0)
					cnt += style[i];
				else
				{
					for(int j=0; j< fabs((double)style[i]); j++)
					{
						int zerobit = 1;
						zerobit = 1 << (16-cnt);
						bit ^= zerobit;
						cnt++;
					}
				}
			}
			glLineStipple(1,bit);
		}
		else
			glDisable(GL_LINE_STIPPLE);
	}
}

int CDraw::GetLineType()
{
	int ltype = m_Header.LTypeObjhandle;
	if(ltype == 0)
		ltype = g_GetLineType(GetLayer());
	return ltype;// & 0x7fff;
}

#define	U2PX(units)	pView->WindowLeft + (int)((-pView->ViewLeft + x+(units)*xScale) * pView->PPU * pView->ZoomLevel)
#define	U2PY(units)	pView->View.WindowBottom - (int)((-pView->ViewBottom + y+(units)*yScale) * pView->PPU * pView->ZoomLevel)
#define	U2PXROT(xUnits,yUnits)	pView->WindowLeft + (int)((-pView->ViewLeft + x+((xUnits)*xScale*cos(Rotation*PI/180)-(yUnits)*yScale*sin(Rotation*PI/180))*1) * pView->PPU * pView->ZoomLevel)
#define	U2PYROT(xUnits,yUnits)	pView->WindowBottom - (int)((-pView->ViewBottom + y+((xUnits)*xScale*sin(Rotation*PI/180)+(yUnits)*yScale*cos(Rotation*PI/180))*1) * pView->PPU * pView->ZoomLevel)


void CDraw::DrawRect(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

	CDPoint ptlt,ptrb;
	ptlt = GetPointRectTopLeft();
	ptrb = GetPointRectButtomRight();
 glLineWidth(1);  
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	glBegin(GL_LINE_STRIP);
		glVertex2d(ptlt.x, ptlt.y);
		glVertex2d(ptrb.x, ptlt.y);
		glVertex2d(ptrb.x, ptrb.y);
		glVertex2d(ptlt.x, ptrb.y);
		glVertex2d(ptlt.x, ptlt.y);
   glEnd();
}

void CDraw::DrawLine(VIEW * pView,HDC hdc, COLORREF rgbcolor,int ltype,CDPoint pt1,CDPoint pt2)
{
	int x1,y1,x2,y2;
	CPoint pts,pte;
	pts = pt1.Real2Screen(pView);
	pte = pt2.Real2Screen(pView);
	x1 = pts.x;
	y1 = pts.y;
	x2 = pte.x;
	y2 = pte.y;

	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	CPen pen;
	HPEN hpen,hOldPen;
	GetPenStyle(rgbcolor,ltype,pen);
	hpen = (HPEN)pen;

	hOldPen = (HPEN)SelectObject(hdc,hpen);
	MoveToEx(hdc,x1,y1,NULL);
	LineTo(hdc,x2,y2);
	SelectObject(hdc,hOldPen);
	DeleteObject(pen);

/*
	if(abs(x2-x1)>abs(y2-y1))
	{
		if(x1>x2)
		{
			int dummy;
			dummy = x1; x1 = x2; x2 = dummy;
			dummy = y1; y1 = y2; y2 = dummy;
		}
//		if((y2>pDrawing->View.WindowTop) && (y1<pDrawing->View.WindowBottom))
		{
			m = (double)(y2-y1)/(x2-x1);
			for(int i=__max(x1,pView->WindowLeft); i<=__min(x2,pView->WindowRight); i++)
			{
				int j = int(m*(i-x1))+y1;
				if((j>=pView->WindowTop) && (j<=pView->WindowBottom))
				  SetPixel( hdc, i, j, rgbcolor );
			}
		}
	}
	else
	{
		if(y1>y2)
		{
			int dummy;
			dummy = x1; x1 = x2; x2 = dummy;
			dummy = y1; y1 = y2; y2 = dummy;
		}
//		if((x2>pDrawing->View.WindowLeft) && (x1<pDrawing->View.WindowRight))
		{
			m = (double)(x2-x1)/(y2-y1);
			for(int j=__max(y1,pView->WindowTop); j<=__min(y2,pView->WindowBottom); j++)
			{
				int i = int(m*(j-y1))+x1;
				if((i>=pView->WindowLeft) && (i<=pView->WindowRight))
				  SetPixel( hdc, i, j, rgbcolor );
			}
		}
	}
*/
}

double GetBetweenAng(double sa,double ea,int dir)
{
	double ang;
	if(dir == DIR_CCW)
		ang = ea - sa;
	else
		ang = sa - ea;
	if(ang < 0.)
		ang = ang + PI + PI;
	if(fabs(ang) < 1e-10) 
		ang = PI + PI;
	return ang;
}

BOOL CDraw::IsPtOnArc(CDPoint ptCen,double rad,double sa,double ea,int dir,CDPoint v)
{
	BOOL rt = FALSE;

	double lng = GetCenterPoint().Length(v);
	if(fabs(lng-rad) > ZERO)
		rt = FALSE;
	else
	{
		double ang = GetCenterPoint().Angle(v);
		double ba = GetBetweenAng(sa,ea,dir);
		double b1,b2;
		if(GetDir() == 1)
		{
			b1 = BetweenAng(sa,ang);
			b2 = BetweenAng(ang,ea);
		}
		else
		{
			b1 = BetweenAng(ang,sa);
			b2 = BetweenAng(ea,ang);
		}
		b1 += b2;
		if(ba + (ZERO / rad) > b1)
			rt = TRUE;
		else
			rt = FALSE;
	}
	return rt;
}

void CDraw::DrawDashLine(VIEW * pView, HDC hdc, LTYPE & pLType, double x1, double y1, double x2, double y2, COLORREF rgbcolor, double Scale, double PatternStartPoint, double x, double y, double xScale, double yScale, double Rotation)
{
	double x11, y11;
	double x12, y12;
	double m;
	double cosalpha;
	double l1, l2=0;
	double xend, yend;
	double MoveDirection = 1;
	int ElementNum;

	if(fabs(x2-x1)>fabs(y2-y1))
	{
		if(x1>x2)
			MoveDirection = -1;

		m = (y2-y1)/(x2-x1);
		cosalpha = 1 / sqrt(1+m*m);

		x11 = x1;//__max(x1,pDrawing->View.ViewLeft);
		y11 = y1 + m*(x11-x1);
		l1 = sqrt((x1-x11)*(x1-x11)+(y1-y11)*(y1-y11));
		l2 = fmod(PatternStartPoint + l1, pLType.PatternLength*Scale); 
		for(ElementNum=0; ElementNum<pLType.ElementsNumber; ElementNum++)
		{
			if(l2<fabs(pLType.Elements[ElementNum]*Scale))
				break;
			l2 = l2 - fabs(pLType.Elements[ElementNum]*Scale);
		}

		x12 = x11 + MoveDirection * (fabs(pLType.Elements[ElementNum]*Scale)-l2)*(cosalpha);
		y12 = y11 + (x12-x11)*(m);

		xend = x2;//__min(x2,pDrawing->View.ViewRight);
		while(MoveDirection*x12<MoveDirection*xend)
		{
			if(pLType.Elements[ElementNum]>=0)
//				DrawLine( pDrawing, hdc, rgbcolor, U2PX(x11), U2PY(y11), U2PX(x12), U2PY(y12) );
				DrawLine( pView, hdc, rgbcolor, 1,CDPoint(x11,y11) , CDPoint(x12,y12));
	
			ElementNum++;
			if(ElementNum>=pLType.ElementsNumber)
				ElementNum=0;

			x11 = x12;
			y11 = y12;
			x12 = x11 + MoveDirection * fabs(pLType.Elements[ElementNum]*Scale)*(cosalpha);
			y12 = y11 + (x12-x11)*(m);
		}
		if(pLType.Elements[ElementNum]>=0)
//			DrawLine( pDrawing, hdc, rgbcolor, U2PX(x11), U2PY(y11), U2PX(x2), U2PY(y2) );
			DrawLine( pView, hdc, rgbcolor, 1,CDPoint(x11,y11) , CDPoint(x2,y2));
	//*****************************************************************************************
	}
	else
	{
		if(y1>y2)
			MoveDirection = -1;

		m = (x2-x1)/(y2-y1);
		cosalpha = 1 / sqrt(1+m*m);

		y11 = y1;//__max(y1,pDrawing->View.WindowBottom);
		x11 = x1 + m*(y11-y1);
		l1 = sqrt((x1-x11)*(x1-x11)+(y1-y11)*(y1-y11));
		l2 = fmod(PatternStartPoint + l1, pLType.PatternLength*Scale); 
		for(ElementNum=0; ElementNum<pLType.ElementsNumber; ElementNum++)
		{
			if(l2<fabs(pLType.Elements[ElementNum]*Scale))
				break;
			l2 = l2 - fabs(pLType.Elements[ElementNum]*Scale);
		}

		y12 = y11 + MoveDirection * (fabs(pLType.Elements[ElementNum]*Scale)-l2)*(cosalpha);
		x12 = x11 + (y12-y11)*(m);

		yend = y2;//__min(y2,pDrawing->View.ViewTop);
		while(MoveDirection*y12<MoveDirection*yend)
		{
			if(pLType.Elements[ElementNum]>=0)
//				DrawLine( pDrawing, hdc, rgbcolor, U2PX(x11), U2PY(y11), U2PX(x12), U2PY(y12) );
				DrawLine( pView, hdc, rgbcolor,1, CDPoint(x11,y11) , CDPoint(x12,y12));
	
			ElementNum++;
			if(ElementNum>=pLType.ElementsNumber)
				ElementNum=0;

			y11 = y12;
			x11 = x12;
			y12 = y11 + MoveDirection * fabs(pLType.Elements[ElementNum]*Scale)*(cosalpha);
			x12 = x11 + (y12-y11)*(m);
		}
		if(pLType.Elements[ElementNum]>=0)
//			DrawLine( pDrawing, hdc, rgbcolor, U2PX(x11), U2PY(y11), U2PX(x2), U2PY(y2) );
			DrawLine( pView, hdc, rgbcolor,1, CDPoint(x11,y11) , CDPoint(x2,y2));
	}
}


void CDraw::BeginList(GLuint n,GLuint no_com)
{
    glNewList(n, no_com);
    s_bInListCompile = true;
}

void CDraw::EndList()
{
    glEndList();
    s_bInListCompile = false;
    g_FlushDeadLists();
}

void CDraw::SetNoGenList(GLuint no)
{
#ifdef _DEBUG
    if(m_ngenList == 0xDEADBEEF && no != 0xDEADBEEF)
    {
        // ?????? ???? u ???? ???? ???? - OK
    }
    else if(no == 0 && m_ngenList != 0 && m_ngenList != 0xDEADBEEF)
    {
        TRACE(_T("### LEAK list=%d type=%d\n"), m_ngenList, GetShapeType());
    }
#endif
	m_ngenList = no;
}

void CDraw::Remove_CallList()
{
	if(m_ngenList != 0)
	{
//        TRACE(_T("Remove_CallList: type=%d list=%d\n"), 
//              GetShapeType(), m_ngenList);
	  if(s_bInListCompile) g_QueueDeadList(m_ngenList,2); else glDeleteLists(m_ngenList,2);
		m_ngenList = 0;
	}
	if(m_ngenGeom != 0)
	{
	  if(s_bInListCompile) g_QueueDeadList(m_ngenGeom,1); else glDeleteLists(m_ngenGeom,1);
		m_ngenGeom = 0;
	}
}

void CDraw::Rotate(CDPoint ptCen,double ang)
{
	if(ang != 0.)
		m_ptOrigin = m_ptOrigin.Rotate(ptCen,ang);
}

void CDraw::Mirror(CDPoint pt1,CDPoint pt2)
{
	m_ptOrigin = GetOriginPoint().Mirror(pt1,pt2);
	return;
}

void CDraw::Insert(CDraw * pNext)
{
	ASSERT(pNext);
	if(m_pNext == NULL)
	{
		m_pNext = pNext;
		pNext->m_pPre = this;
	}
	else
	{
		pNext->m_pNext = m_pNext;
		m_pNext->m_pPre = pNext;
		m_pNext = pNext;
		pNext->m_pPre = this;
	}
}

void CDraw::SetRect(REALRECT * rect)
{
	CopyMemory(m_pRect,rect,sizeof(REALRECT));
}

void CDraw::MoveRect(double x,double y,double z)
{
	m_pRect->top += y;
	m_pRect->bottom += y;
	m_pRect->left += x;
	m_pRect->right += x;
}


void CDraw::SetRectAdd(CDraw * pDraw)
{
	ASSERT(pDraw);
	REALRECT	* pRect;
	pRect = GetRect();
	m_pRect->top = __max(pRect->top, m_pRect->top);
	m_pRect->left = __min(pRect->left, m_pRect->left);
	m_pRect->bottom = __min(pRect->bottom, m_pRect->bottom);
	m_pRect->right = __max(pRect->right, m_pRect->right);
}

void CDraw::Move(double x,double y,double z)
{
	m_ptOrigin.x += x;
	m_ptOrigin.y += y;
	m_ptOrigin.z += z;
}

void CDraw::Move(CDPoint pt)
{
	Move(pt.x,pt.y,pt.z);
}

int CDraw::L2LInt(CDPoint a1, CDPoint a2,CDPoint b1, CDPoint b2, CDPoint &ptOut)
 {
/*	double a,b,c,a1,b1,c1;
  g_PointFn(Spt1.x,Spt1.y,Ept1.x,Ept1.y,a,b,c);
  g_PointFn(Spt2.x,Spt2.y,Ept2.x,Ept2.y,a1,b1,c1);
	CDPoint iipt;;
  int kk = g_IntSecL2L(a,b,c,a1,b1,c1,iipt.x,iipt.y);
	IntPt.x=iipt.x;
	IntPt.y=iipt.y;
	IntPt.z=iipt.z = Spt1.z;
	return kk;
 */
  const double dAngTol = 1.7e-4;      // sin(0.01??) ? ???? ???? ???? ????

  double d1x = a2.x - a1.x,  d1y = a2.y - a1.y;
  double d2x = b2.x - b1.x,  d2y = b2.y - b1.y;

  double len1 = sqrt(d1x*d1x + d1y*d1y);
  double len2 = sqrt(d2x*d2x + d2y*d2y);
  if(len1 < 1.0e-9 || len2 < 1.0e-9)      // ???? 0 ???
      return FALSE;

  double den = d1x*d2y - d1y*d2x;

  // ?? den ?? 0 ?? ???? ????? ?? ??.
  //    |den| = len1 * len2 * sin(??) ???? ????? ???????? ???????.
  if(fabs(den) < len1 * len2 * dAngTol)
      return FALSE;                        // ???? / ???? ????

  double rx = b1.x - a1.x,  ry = b1.y - a1.y;

  double t = (rx*d2y - ry*d2x) / den;
  double u = (rx*d1y - ry*d1x) / den;

  ptOut.x = a1.x + t * d1x;
  ptOut.y = a1.y + t * d1y;
	double dExtA,dExtB;
  dExtA = (t < 0.0) ? (-t) * len1 : ((t > 1.0) ? (t - 1.0) * len1 : 0.0);
  dExtB = (u < 0.0) ? (-u) * len2 : ((u > 1.0) ? (u - 1.0) * len2 : 0.0);
  return TRUE;
}


int CDraw::IntSL2CFun(double a,double b,double c, CDPoint ptCnt, double dRad,CDPoint & ptInt,CDPoint & ptInt2)
{
	int rt = 0;
	MyPoint myInt,myInt2,myCen;
	myCen.x = ptCnt.x;
	myCen.y = ptCnt.y;
	rt = g_IntSL2CFun(a,b,c,myCen,dRad,myInt,myInt2);
	ptInt=CDPoint(myInt.x,myInt.y,0);
	ptInt2=CDPoint(myInt2.x,myInt2.y,0);
	return rt;
}

int CDraw::IntSL2C(CDPoint pt1st, CDPoint pt2nd, CDPoint ptCnt, double dRad,CDPoint & ptInt,CDPoint & ptInt2)
{
	int rt = 0;
	double a,b,c;
  g_PointFn(pt1st.x,pt1st.y,pt2nd.x,pt2nd.y,a,b,c);
	rt = IntSL2CFun(a,b,c,ptCnt,dRad,ptInt,ptInt2);
	return rt;
}

CDPoint CDraw::LineTangent(CDPoint ptC1, CDPoint ptC2, double radC2,ELEMENT & ele)
{
	double x12,y12,r12,D,rt;
  r12 = radC2;
  x12 = ptC2.x - ptC1.x;
  y12 = ptC2.y - ptC1.y;
  D = x12 * x12 + y12 * y12;
  if(D < INTS_TOL) return ele.Strp;
  rt = D - r12 * r12;
  if(rt < -INTS_TOL) return ele.Strp;
  rt = sqrt(fabs(rt));
  D = 1/D;
  double a = D * (-r12*x12 - y12 * rt);
  double b = D * (-r12*y12 + x12 * rt);
  double c = - (radC2 + a * ptC2.x + b * ptC2.y);
  IntSL2CFun(a,b,c,ptC2,radC2,ele.Strp,ele.Endp);
	ele.style = 1;
	return ele.Strp;
}


void CDraw::LineTanC2C(CDPoint ptC1, double radC1, CDPoint ptC2, double radC2, ELEMENT &ele)
{
	 double x12,y12,r12,D,rt;
	 ele.style = 0;
	 ele.Strp = CDPoint(0,0);
	 ele.Endp = CDPoint(0,0);
	 ele.r = 0.0;
   r12 = radC2-radC1;
   x12 = ptC2.x - ptC1.x;
   y12 = ptC2.y - ptC1.y;
   D = x12 * x12 + y12 * y12;
   if(D < INTS_TOL) return;
   rt = D - r12 * r12;
   if(rt < -INTS_TOL) return;
   rt = sqrt(fabs(rt));
   D = 1/D;
   double a = D * (-r12*x12 - y12 * rt);
   double b = D * (-r12*y12 + x12 * rt);
   double c = - (radC2 + a * ptC2.x + b * ptC2.y);
   IntSL2CFun(a,b,c,ptC1,radC1,ele.Strp,ele.Endp);
   ELEMENT eleT1;
	 IntSL2CFun(a,b,c,ptC2,radC2,eleT1.Strp,eleT1.Endp);
	 ele.Endp = eleT1.Strp;
	 ele.style = 1;
	 return;
}


int CDraw::IntSC2C(CDPoint pt1st, double c1r,CDPoint pt2nd, double c2r, CDPoint & pt1,CDPoint &pt2)
{
	/*
	  style = ???? ????
		Strp = u???? ????
		Endp = ?????? ????
	*/
	int rt;
	MyPoint my1,my2,myint1,myint2;
	my1.x = pt1st.x;
	my1.y = pt1st.y;
	my2.x = pt2nd.x;
	my2.y = pt2nd.y;

	rt = g_IntSC2C(my1,c1r,my2,c2r,myint1,myint2);
	pt1.x = myint1.x;
	pt1.y = myint1.y;
	pt2.x = myint2.x;
	pt2.y = myint2.y;
	return rt;
 } // of PROCEDURE IntCircleToCircle 

void CDraw::glPlotEntityLine(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, int ltype, CDPoint pt1,CDPoint pt2)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);

	DisplayLine(pt1,pt2);

	glFlush();

	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CDraw::DisplayArc(VIEW * pView, int dir,CDPoint ptCen,double rad,double sa,double ea)
{
	CDPoint new_pt;
	double angInc;
	angInc= g_GetTolerance(rad,GetCircleTolerance());
//	angInc = 0.05;
	double bwang = g_GetbetweenAngDir(dir,sa,ea);
	double ang = 0;
	if(angInc <= 0.0) angInc = 0.01;   // avoid infinite loop on degenerate tolerance/radius

	std::vector<double> v;
	if(dir == DIR_CCW)
	{
		while (ang <= bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,rad);
			ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
			v.push_back(new_pt.x);
			v.push_back(new_pt.y);
			v.push_back(new_pt.z);
			ang += angInc;
		}
	}
	else
	{
		bwang = 0 - bwang;
		while (ang > bwang)
		{
			new_pt = ptCen.Rotate(sa+ang,rad);
			ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
			v.push_back(new_pt.x);
			v.push_back(new_pt.y);
			v.push_back(new_pt.z);
			ang -= angInc;
		}
	}
	new_pt = ptCen.Rotate(ea,rad);
	ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
	v.push_back(new_pt.x);
	v.push_back(new_pt.y);
	v.push_back(new_pt.z);

	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_DOUBLE, 0, &v[0]);
	glDrawArrays(GL_LINE_STRIP, 0, (GLsizei)(v.size() / 3));
	glDisableClientState(GL_VERTEX_ARRAY);
//	glDisable(GL_LINE_STIPPLE);
}
void CDraw::DisplayLine(CDPoint pt1,CDPoint pt2)
{
//	glPushMatrix();
	glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(pt1.x,pt1.y,pt1.z);
		glVertex3d(pt2.x,pt2.y,pt2.z);
	glEnd();
//	glPopMatrix();
}


void CDraw::PlotEntityLine(VIEW * pView, HDC hdc, COLORREF rgbcolor,int ltype, CDPoint pt1,CDPoint pt2)
{
	CPoint ptStart,ptEnd;
	ptStart = pt1.Real2Screen(pView);
	ptEnd = pt2.Real2Screen(pView);
	PlotEntityLine(pView,hdc,rgbcolor,ltype,ptStart,ptEnd);
}
void CDraw::PlotEntityLine(VIEW * pView, HDC hdc, COLORREF rgbcolor,int ltype, CPoint pt1,CPoint pt2)
{
	CPen pen;
	HPEN hpen,hOldPen;
	GetPenStyle(rgbcolor,ltype,pen);
	hpen = (HPEN)pen;

	hOldPen = (HPEN)SelectObject(hdc,hpen);
	MoveToEx(hdc,pt1.x,pt1.y,NULL);
	LineTo(hdc,pt2.x,pt2.y);
	SelectObject(hdc,hOldPen);
	DeleteObject(pen);

}

void CDraw::OnPrintLine(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,CDPoint pt1,CDPoint pt2,REALRECT rect ,COLORREF color,int ltype,int penwidth)
{
	MyELEMENT ele;
	CDPoint prt1,prt2;
	double scale;
	scale = ptBase.z;
//	pt1 = pt1.Scale(ptBase,scale,scale);
//	pt2 = pt2.Scale(ptBase,scale,scale);
	if(g_DetectLine2In(rect.left,rect.bottom,rect.right,rect.top,pt1.x,pt1.y,pt2.x,pt2.y,ele))
	{

		prt1.x = ele.ptStart.x;
		prt1.y = ele.ptStart.y;
		prt2.x = ele.ptEnd.x;
		prt2.y = ele.ptEnd.y;
		prt1 = prt1.Scale(ptBase,scale,scale);
		prt2 = prt2.Scale(ptBase,scale,scale);

		CPen pen,* pOldPen;
		GetPenStyle(color,ltype,penwidth,pen,TRUE);
		pOldPen = pDC->SelectObject(&pen);
		prt1 *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		prt2 *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		CDPoint ptPrintPageCenter = CDPoint(pInfo->m_rectDraw.right/2.,fabs(pInfo->m_rectDraw.top/2.));

		ptBase *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		prt1 += (ptPrintPageCenter - ptBase);
		prt2 += (ptPrintPageCenter - ptBase);

//    pDC->MoveTo(100,2000);
//		pDC->LineTo(300,2000);


    pDC->MoveTo((int)prt1.x,(int)prt1.y);
		pDC->LineTo((int)prt2.x,(int)prt2.y);
		pDC->SelectObject(pOldPen);	
	}
}

void CDraw::OnPrintLineReal(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALPOINT pt1,REALPOINT pt2,REALRECT rect ,COLORREF color,int ltype,int penwidth)
{
	MyELEMENT ele;
	CDPoint prt1,prt2;
	double scale;
	scale = ptBase.z;
//	pt1 = pt1.Scale(ptBase,scale,scale);
//	pt2 = pt2.Scale(ptBase,scale,scale);
	if(g_DetectLine2In(rect.left,rect.bottom,rect.right,rect.top,pt1.x,pt1.y,pt2.x,pt2.y,ele))
	{

		prt1.x = ele.ptStart.x;
		prt1.y = ele.ptStart.y;
		prt2.x = ele.ptEnd.x;
		prt2.y = ele.ptEnd.y;
		prt1 = prt1.Scale(ptBase,scale,scale);
		prt2 = prt2.Scale(ptBase,scale,scale);

		CPen pen,* pOldPen;
		GetPenStyle(color,ltype,penwidth,pen,TRUE);
		pOldPen = pDC->SelectObject(&pen);
		prt1 *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		prt2 *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		CDPoint ptPrintPageCenter = CDPoint(pInfo->m_rectDraw.right/2.,fabs(pInfo->m_rectDraw.top/2.));

		ptBase *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		prt1 += (ptPrintPageCenter - ptBase);
		prt2 += (ptPrintPageCenter - ptBase);

//    pDC->MoveTo(100,2000);
//		pDC->LineTo(300,2000);


    pDC->MoveTo((int)prt1.x,(int)prt1.y);
		pDC->LineTo((int)prt2.x,(int)prt2.y);
		pDC->SelectObject(pOldPen);	
	}
}

BOOL CDraw::Extrusion(double * pExt)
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
	else if((nex < ZERO) && (ney < ZERO) && (ez < 0))
		rt = 3;
	else
		rt =FALSE;
	return rt;
}


int CDraw::clipper(double mx1,double my1 ,double mx2,double my2, double x1,double y1 ,double x2,double y2, CDPoint & cpt1,CDPoint & cpt2)
{
	MyELEMENT ele;
	double box_in = g_clipper(mx1,my1,mx2,my2,x1,y1,x2,y2,ele);
	cpt1.x = ele.ptStart.x;
	cpt1.y = ele.ptStart.y;
	cpt1.z = ele.ptStart.z;

	cpt2.x = ele.ptEnd.x;
	cpt2.y = ele.ptEnd.y;
	cpt2.z = ele.ptEnd.z;
 return (int)box_in;
}



BOOL CDraw::RectInWindow(double x1,double y1,double x2,double y2,double sx,double sy,double ex,double ey) 
{
	 BOOL rt;
	 double MinX,MinY,MaxX,MaxY;
	 short aa1,bb1;
	 if(x1 < x2)
	 {
		 MinX = x1;
		 MaxX = x2;
	 }
	 else
	 {
		 MinX = x2;
		 MaxX = x1;
	 }

	 if(y1 < y2)
	 {
		 MinY = y1;
		 MaxY = y2;
	 }
	 else
	 {
		 MinY = y2;
		 MaxY = y1;
	 }

	 if(sx < MinX)
	   aa1 = 1;
   else if(sx > MaxX) 
		 aa1 = 2;
   else aa1 = 0;

	 if(sy < MinY) 
    aa1 = aa1 + 4;
  else if(sy > MaxY)
    aa1 = aa1 + 8;
    
  if(ex < MinX) 
     bb1 = 1;
  else if(ex > MaxX) 
	   bb1 = 2;
  else bb1 = 0;
  
	if(ey < MinY) 
		bb1 = bb1 + 4;
  else if(ey > MaxY) 
		bb1 = bb1 + 8;

	if((aa1 != 0) || (bb1 !=0))
	{
		if ((aa1 & bb1) == 0)
			rt = 1;
		else 
		rt = 0;
	}
	else
		rt = 1;
return rt;
}


BOOL CDraw::ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2)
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
	return TRUE;
}

BOOL CDraw::dxfSaveHeaderAC1014(FILE* pFile, LPTSTR pLType)
{
    static int s_handle1014 = 0x1000;
    _ftprintf(pFile, _T("%d\n%X\n"), 5, ++s_handle1014);
    _ftprintf(pFile, _T("%d\n%s\n"), 8, GetLayerName());
    if((GetColorNo() > 0) && (GetColorNo() < 256))
        _ftprintf(pFile, _T("%d\n%d\n"), 62, GetColorNo());
    if(m_Header.Visible != 0)
        _ftprintf(pFile, _T("%d\n%d\n"), 60, 1);
    if(pLType != NULL) {
        TCHAR* pch = _tcsstr(pLType, _T("."));
        if(pch != NULL) _tcsncpy(pch, _T("_"), 1);
        _ftprintf(pFile, _T("%d\n%s\n"), 6, pLType);
    }
    return TRUE;
}
BOOL CDraw::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    return TRUE;
}