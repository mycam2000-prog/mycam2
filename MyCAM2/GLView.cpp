// GLView.cpp : implementation file
//

#include "stdafx.h"
#include "DxfLoadThread.h"
#include "GLView.h"
//#include "MyFileDialog.h"
#include "dib2.h"
#include "dib.h"
#include "dibstatic.h"
#include "previewfiledlg.h"

#include "../emtio/CreateLine.h"
#include "../emtio/CreateLine_tan2tan.h"
#include "../emtio/CreateLineExt.h"
#include "../emtio/CreateCircle.h"
#include "../emtio/CreateCircle_tagent.h"
#include "../emtio/CreateText.h"
#include "../emtio/CreatePolygon.h"
#include "../emtio/CreateRectangle.h"
#include "../emtio/Createarc.h"
#include "../emtio/CreateArc_Point_Rad_Tan.h"
#include "../emtio/deleteelement.h"
#include "../emtio/ElementInfo.h"
#include "../emtio/Edit_Explode.h"
#include "../emtio/createfillet.h"
#include "../emtio/createeditarray.h"
#include "../emtio/createtrim.h"
#include "../emtio/createtrimmulty.h"
#include "../emtio/CreateChamfer.h"
#include "../emtio/CreateOffset.h"
#include "../emtio/ChangeProperty_Entity.h"
#include "../emtio/ChangeCircle_Property.h"
#include "../emtio/ChangeLayer.h"
#include "../emtio/CreateEdit_Copy.h"
#include "../emtio/CreateEdit_mirror.h"
#include "../emtio/CreateEdit_Scale.h"
#include "../emtio/CreateEdit_Clip.h"
#include "../emtio/PLineBySection.h"
#include "../emtio/ExChangeProperty.h"
#include "../emtio/ChangeDrawPropertyDlg.h"
#include "../emtio/CreateDim.h"
#include "../emtio/CreateDimAngle.h"
#include "../emtio/CreateGear.h"
#include "../emtio/serialdlg.h"
#include "../emtio/ChangeColor.h"
#include "../emtio/EditDivide.h"
#include "../emtio/Createblock.h"
#include "../emtio/MagneticCopy.h"
#include "../emtio/dimset.h"
#include "../emtio/createspline.h"
#include "../emtio/CreatePerpendicular.h"
#include "../emtio/Createkmd_draw.h"
#include "../emtio/CreateOffset_byPoint.h"
#include "../emtio/CreateLoopArc.h"


#include "../mydraw/databasedlg.h"
#include "../mydraw/OffsetDataDlg.h"
#include "../mydraw/ProgDlg.h"
#include "../Mypoint/pointdef.h"
#include "../mydraw/GLTypeEnums.h"
#include "../mydraw/global_draw.h"

#include "../mycl/SetLinkOriginPoint.h"
#include "../mycl/createwireclose.h"
#include "../mycl/CutPropertychange.h"
#include "../mycl/ClTraceInformation.h"
#include "../mycl/WireColorCnd.h"
#include "../mycl/CreateWireOpenCut.h"
#include "../mycl/simulator.h"
#include "../mycl/CreateWireAuto.h"
#include "../mycl/cl_copy.h"
#include "../mycl/CreateWiretrace.h"
#include "../mycl/clinsert_delete.h"
#include "../mycl/ClModifyProperty.h"
#include "../mycl/CreateToolMultyCopy.h"
#include "../mycl/PlotCutStartPoints.h"
#include "../mycl/ClAddPunchLead.h"
#include "../mycl/Cl_InsertRapidPoint.h"
#include "../mycl/ChangePropertyRapid.h"
#include "../mycl/rapid2line.h"
#include "../mycl/wireinforsummary.h"
#include "../mycl/Point_Circle2DXF.h"
#include "../mycl/TraceInsert_Part.h"
#include "../mycl/postprocessor.h"

#include "jxglTracker.h"

//#include "jxglTracker.h"
#include "resource.h"
#include "tabeditdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#include <map>

//#define	U2PX(units)	m_pView->WindowLeft + (int)((-m_pView->ViewLeft + x+units*xScale) * View.PPU * View.ZoomLevel)
//#define	U2PY(units)	m_pView->WindowBottom - (int)((-m_pView->ViewBottom + y+units*yScale) * View.PPU * View.ZoomLevel)
#define	S2R_X(units) ((units - m_pView->WindowCen_X) * (1. / m_pView->ZoomLevel)) + m_pView->CenterX;
#define	S2R_Y(units)((units - m_pView->WindowCen_Y) * (1. / m_pView->ZoomLevel)) + m_pView->CenterY;

/*
#define STR_SWITCH_BEGIN(key) \
{ \
　　static stdext::hash_map< string, int > s_hm; \
　　static bool s_bInit = false; \
　　bool bLoop = true; \
　　while(bLoop) \
　　{ \
　　　　int nKey = -1; \
　　　　if(s_bInit) { nKey=s_hm[key]; bLoop = false; } \
　　　　switch(nKey) \
　　　　{ \
　　　　　　case -1: {

#define CASE(token)  } case __LINE__: if(!s_bInit) s_hm[token] = __LINE__; else {
#define DEFAULT()    } case 0: default: if(s_bInit) {

#define STR_SWITCH_END()   \
　　　　　　}      \
　　　　}       \
　　　　if(!s_bInit) s_bInit=true; \
　　}        \
}
*/
/*
#define STR_SWITCH(x)  {CString switchval(x); if (false) {;} // Semicolon is necessary
  #define CASE(y)  else if (switchval == y) {;
  #define DEFAULT else if (true) {;
  #define BREAK  }
  #define END_SWITCH }
*/

/*
GLdouble ov[8][3] = {
					{0.0f, 1.0f, 0.0f},
					{0.4f, 0.4f, 0.0f},
					{1.0f, 0.0f, 0.0f},
					{0.4f, -0.4f, 0.0f},
					{0.0f, -1.0f, 0.0f},
					{-0.4f, -0.4f, 0.0f},
					{-1.0f, 0.0f, 0.0f},
					{-0.4f, 0.4f, 0.0f} };

GLdouble iv[4][3] = {{0.0f, 0.2f, 0.0f},
					{0.2f, 0.0f, 0.0f},
					{0.0f, -0.2f, 0.0f},
					{-0.2f, 0.0f, 0.0f} };
*/

GLdouble ov[4][3] = {
					{0.0f, 0.0f, 10.0f},
					{100.0f, 0.f, 10.0f},
					{100.0f, 100.0f, 10.0f},
					{0.0f, 100.0f, 10.0f}};

GLdouble ov1[4][3] = {
					{200.0f, 0.0f,   0.0f},
					{300.0f, 0.f,    0.0f},
					{300.0f, 100.0f, 0.0f},
					{200.0f,   100.0f, 0.0f}};

GLdouble iv[4][3] = {
					{20.0f, 20.0f, 10.0f},
					{40.f,  20.0f, 10.0f},
					{40.0f, 40.0f, 10.0f},
					{20.0f, 40.0f, 10.0f} };

void __stdcall CustomTessBegin(GLenum prim)
{
   glBegin(prim);
}

void __stdcall CustomTessVertex(void *data)
{
   glVertex3dv((GLdouble *)data);
}

void __stdcall CustomTessEnd()
{
   glEnd();
}

void __stdcall CustomTessError(GLenum errorCode)
{
	char err[256];

	sprintf(err, "Tessellation Error: %s\n", gluErrorString(errorCode));
//	if(errorCode!=GL_NO_ERROR)
//		MessageBox(g_hdcView, err, _T("TESSELLATION Error"), MB_OK);
}


/////////////////////////////////////////////////////////////////////////////
// CGLView

CGLView::CGLView(CWnd* pWnd, CDrawLinkArray* aContext,PVIEW pview) : m_pWnd(pWnd), m_pDataArr(aContext),m_pView(pview)
{
	CString str;
	str = "L";
	m_strCmdList.Add(str.GetBuffer());
	str = "C";
	m_strCmdList.Add(str.GetBuffer());
	str = "W";
	m_strCmdList.Add(str.GetBuffer());
	str = "F";
	m_strCmdList.Add(str.GetBuffer());
	str = "O";
	m_strCmdList.Add(str.GetBuffer());
	str = "E";
	m_strCmdList.Add(str.GetBuffer());
	str = "Z";
	m_strCmdList.Add(str.GetBuffer());
	str = "X";
	m_strCmdList.Add(str.GetBuffer());
	str = "P";
	m_strCmdList.Add(str.GetBuffer());
	str = "R";
	m_strCmdList.Add(str.GetBuffer());
	str = "U";
	m_strCmdList.Add(str.GetBuffer());
	str = "A";
	m_strCmdList.Add(str.GetBuffer());
//	m_strCmdList = _T("LCWFOEZXPRUA"); //count 11
	m_noCreateno = -1;
	m_ptLastCursor = CPoint(-10,-10);
	ZeroMemory(m_pView,sizeof(VIEW));
	m_pView->Theta = -PI/2.;
	m_pView->ZoomLevel = m_pView->ArrowSize = 1.;
	m_pView->layer = 1;

	m_pView->itemmask = MY_MASK_ALL;
	m_pView->snap = g_GetGrobalSnapMode();
	m_pView->snap <<= 16;
	m_pView->color = COLOR_WHITE;
	m_pView->linetype = LINETYPE_CONTINUOS;
	m_pView->PPU = 20;
	m_pView->LineTypeScale = 10;
	m_pView->SelectMode = 0x100;
	m_bIsRuler = true;
	m_modeDraw = 0;
	m_bZoomFirst = m_bZoom = m_bIsMyPrinting = false;

	xRot = -45.0f;
	zRot = -45.0f;
	yRot = 0;
	xTrans = yTrans = zTrans = 0.0f;

	myCamera = new CGLCamera();

	myViewType = GLAXONVIEW;
	myProjType = GLORTHOGRAPHIC;

	nRange = 200;

	m_bkRed = 0;
	m_bkGreen = 0.27450980392156862745098039215686;
	m_bkBlue = 0.27450980392156862745098039215686;

	displayMode = GLWIREFRAME;//GLSHADED;GLWIREFRAME

	m_antialias = false;

	//1
	colorv[0].amb[0] =  0.0F;	colorv[0].amb[1] =  0.0F;	colorv[0].amb[2] =  0.0F;
	colorv[0].diff[0] =  0.1F;	colorv[0].diff[1] =  0.6F;	colorv[0].diff[2] =  0.3F;
	colorv[0].spec[0] =  1.0F;	colorv[0].spec[1] =  1.0F;	colorv[0].spec[2] =  1.0F;
	colorv[0].ratio =  0.75F;
	colorv[0].indexes[0] =  0;	colorv[0].indexes[1] =  0;	colorv[0].indexes[2] =  0;

	//2
	colorv[1].amb[0] =  0.0F;	colorv[1].amb[1] =  0.0F;	colorv[1].amb[2] =  0.0F;
	colorv[1].diff[0] =  0.0F;	colorv[1].diff[1] =  0.2F;	colorv[1].diff[2] =  0.5F;
	colorv[1].spec[0] =  1.0F;	colorv[1].spec[1] =  1.0F;	colorv[1].spec[2] =  1.0F;
	colorv[1].ratio =  0.75F;
	colorv[1].indexes[0] =  0;	colorv[1].indexes[1] =  0;	colorv[1].indexes[2] =  0;

	//3
	colorv[2].amb[0] =  0.0F;	colorv[2].amb[1] =  0.05F;	colorv[2].amb[2] =  0.05F;
	colorv[2].diff[0] =  0.6F;	colorv[2].diff[1] =  0.0F;	colorv[2].diff[2] =  0.8F ;
	colorv[2].spec[0] =  1.0F;	colorv[2].spec[1] =  1.0F;	colorv[2].spec[2] =  1.0F ;
	colorv[2].ratio =  0.75F;
	colorv[2].indexes[0] =  0;	colorv[2].indexes[1] =  0;	colorv[2].indexes[2] =  0 ;

	ZoomON = false;
	PanON = false;
	RotON = false;

	gridOn = false;



	myTrihedron = new CGLTrihedron;
//	myGrid = new CGLGrid;

	InitGL();
	TopView();

	m_pCreateDraw = NULL;
	m_pCreateWire = NULL;
	m_pTess = NULL;
	m_ptCurrentCursor = CPoint(0,0);

}

CGLView::~CGLView()
{
	if(GetCreateDraw())
		delete m_pCreateDraw;
	m_pCreateDraw = NULL;

	if(GetCreateWire())
		delete m_pCreateWire;
	m_pCreateWire = NULL;

	delete m_pDataArr;
	m_pDataArr = NULL;

	delete myTrihedron;
//	delete myGrid;

	delete myCamera;
	if(m_pTess)
		gluDeleteTess(m_pTess);

	 glDeleteLists(m_ListFont, 96);

	wglMakeCurrent(NULL, NULL) ; 
	if (m_hRC) 
	{
//		::wglDeleteContext(m_hRC);
		wglDeleteContext(m_hRC) ;
		m_hRC = NULL ;
	}		
	m_pWnd->ReleaseDC(m_pWnd->GetDC());


}

/////////////////////////////////////////////////////////////////////////////
// CGLView drawing
/////////////////////////////////////////////////////////////////////////////

void CGLView::LoadDirectCommand()
{
}

void CGLView::ReSize(int cx, int cy) 
{
	
	// TODO: Add your message handler code here
	m_pView->WindowRight = cx;
	m_pView->WindowBottom = cy;
	m_pView->WindowCen_X = m_pView->WindowRight / 2;
	m_pView->WindowCen_Y = m_pView->WindowBottom / 2;


	::wglMakeCurrent(m_hDC,m_hRC);
			
	GLsizei w, h;
	w = cx;
	h = cy;

	//prevent divide by 0
	if (h==0)
		h=1;
	if(w==0)
		w=1;
	
//	::glViewport(0, 0, w, h);

	// Reset coordinate system
	::glMatrixMode(GL_PROJECTION);
	::glLoadIdentity();

	/*
	// Ortho Viewing
    if (w <= h) 
		::glOrtho (-nRange-xTrans, nRange-xTrans, -(nRange*h/w)-yTrans,
		(nRange*h/w)-yTrans, -(nRange*5000.0f)-zTrans, (nRange*5000.0f)-zTrans);
	else 
		::glOrtho (-(nRange*w/h)-xTrans, (nRange*w/h)-xTrans, -nRange-yTrans,
		nRange-yTrans, -nRange*5000.0f, nRange*5000.0f);
	*/
	m_pView->ViewBottom = cy - ((m_pView->WindowBottom-m_pView->WindowTop)/(m_pView->ZoomLevel*m_pView->PPU) - cy)/2;
	m_pView->ViewLeft = cx - ((m_pView->WindowRight-m_pView->WindowLeft)/(m_pView->ZoomLevel*m_pView->PPU) - cx)/2;

	m_pView->ViewTop = m_pView->ViewBottom + (m_pView->WindowBottom-m_pView->WindowTop)/m_pView->ZoomLevel/m_pView->PPU;
	m_pView->ViewRight = m_pView->ViewLeft + (m_pView->WindowRight-m_pView->WindowLeft)/m_pView->ZoomLevel/m_pView->PPU;

	double x1,x2,y1,y2;
	x1 = -m_pView->WindowCen_X * (1. / m_pView->ZoomLevel) + m_pView->CenterX;
	x2 = ((cx - m_pView->WindowCen_X) * (1. / m_pView->ZoomLevel)) + m_pView->CenterX;
	y2 = -(-m_pView->WindowCen_Y * (1. / m_pView->ZoomLevel)) + m_pView->CenterY;
	y1 = -((cy - m_pView->WindowCen_Y) * (1. / m_pView->ZoomLevel)) + m_pView->CenterY;

	if(myProjType == GLORTHOGRAPHIC)//orthographic projection
   {
			if(w <= h)
			{
					glOrtho(x1, x2,y1,y2,-(nRange*5000.0f)-zTrans, (nRange*5000.0f)-zTrans);
			}
			else
			{
					glOrtho(x1, x2,y1,y2,-(nRange*5000.0f)-zTrans, (nRange*5000.0f)-zTrans);
			}
    }
	::glViewport(0, 0, w, h);
/*			m_pView->ViewBottom -= myCamera->GetPosition().y;
			m_pView->ViewTop -=  myCamera->GetPosition().y;
			m_pView->ViewLeft -= myCamera->GetPosition().x;
			m_pView->ViewRight -= myCamera->GetPosition().x;
*/
			m_pView->ViewBottom = y1;
			m_pView->ViewTop = y2;
			m_pView->ViewLeft = x1;
			m_pView->ViewRight =x2;
/*    if(myProjType == GLPERSPECTIVE)//perspective projection
    {
	if(w <= h)
	    gluPerspective(30, (GLdouble)h/(GLdouble)w, 1, nRange*50000.0f);
	else
	    gluPerspective(30, (GLdouble)w/(GLdouble)h, 1, nRange*50000.0f);
	glTranslatef(0, 0, -nRange*4);
    }
*/
	::glMatrixMode(GL_MODELVIEW);
	::glLoadIdentity();
//	gluLookAt((x1+x2)/2,(y1+y2)/2,100,0,0,0,0,0,1);

	::wglMakeCurrent(NULL,NULL);


}

void CGLView::Refresh()
{
	m_pWnd->Invalidate(FALSE);
}

int CGLView::InitGLTess()										// All Setup For OpenGL Goes Here
{
	glShadeModel(GL_SMOOTH);							// Enable Smooth Shading
	glClearDepth(1.0f);									// Depth Buffer Setup
	glEnable(GL_DEPTH_TEST);							// Enables Depth Testing
	glDepthFunc(GL_LEQUAL);								// The Type Of Depth Testing To Do
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);	// Really Nice Perspective Calculations
	
  glClearDepth(1.0);
  // 삼각형 컬링은 끈다.
  glDisable(GL_CULL_FACE);
  //glFrontFace(GL_CW);
  // Enable Gouraud shading
  glShadeModel(GL_SMOOTH);

  // 알파테스트 켜기.
  glEnable(GL_ALPHA_TEST);
  glAlphaFunc(GL_GEQUAL, 0.01);
  // Enable blending of source pixel data with frame buffer
  glEnable(GL_BLEND);

  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  // 깊이 테스트 설정.
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);
  // 광원 설정.  광원계산이 스케일 변환에 영향받지 않도록 하자.
  glEnable(GL_NORMALIZE);
  //glEnable(GL_LIGHTING);
  glDisable(GL_LIGHTING);

  // 픽셀스토어는 4바이트로.
//  glPixelStorei(GL_UNPACK_ALIGNMENT, DEFAULT_PIXEL_STORE);

  glEnable(GL_COLOR_MATERIAL);
  // 퍼스펙티브 보정 힌트값 설정.
  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

//  glLightfv(GL_LIGHT0, GL_AMBIENT, @LightAmbient);
//  glLightfv(GL_LIGHT0, GL_DIFFUSE, @LightDiffuse);
  glEnable(GL_LIGHT0);

  // 라인이 씹히지 않도록 폴리곤 옵셋 켜준다.
  glEnable (GL_POLYGON_OFFSET_FILL);
  glPolygonOffset (1.0, 1.0);

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

// New Adding
	m_pTess=gluNewTess();
	gluTessProperty(m_pTess, GLU_TESS_BOUNDARY_ONLY, false);
	gluTessCallback(m_pTess, GLU_TESS_BEGIN, (void (__stdcall *)(void))CustomTessBegin);
	gluTessCallback(m_pTess, GLU_TESS_VERTEX, (void (__stdcall *)(void))CustomTessVertex);
	gluTessCallback(m_pTess, GLU_TESS_END, (void (__stdcall *)(void))CustomTessEnd);
	gluTessCallback(m_pTess, GLU_TESS_ERROR, (void (__stdcall *)(void))CustomTessError);

	return TRUE;										// Initialization Went OK
}


void CGLView::InitGL() 
{
//	int nPixelFormat;					// Pixel format index
	m_hDC = m_pWnd->GetDC()->m_hDC;			// Get the Device context

/*
	static PIXELFORMATDESCRIPTOR pfd = {
		sizeof(PIXELFORMATDESCRIPTOR),	// Size of this structure
		1,								// Version of this structure	
		PFD_DRAW_TO_WINDOW |			// Draw to Window (not to bitmap)
		PFD_SUPPORT_OPENGL |			// Support OpenGL calls in window
		PFD_DOUBLEBUFFER,				// Double buffered mode
		PFD_TYPE_RGBA,					// RGBA Color mode
		24,								// Want 24bit color 
		0,0,0,0,0,0,					// Not used to select mode
		0,0,							// Not used to select mode
		0,0,0,0,0,						// Not used to select mode
		32,								// Size of depth buffer
		0,								// Not used to select mode
		0,								// Not used to select mode
		PFD_MAIN_PLANE,					// Draw in main plane
		0,								// Not used to select mode
		0,0,0 };						// Not used to select mode
		int nPixelIndex = ChoosePixelFormat( hDC, &pixelDesc);

*/

	PIXELFORMATDESCRIPTOR pixelDesc;
	
	pixelDesc.nSize				= sizeof(PIXELFORMATDESCRIPTOR);
	pixelDesc.nVersion			= 1;
	pixelDesc.dwFlags	=		PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER | PFD_STEREO_DONTCARE;  
	pixelDesc.iPixelType		= PFD_TYPE_RGBA;
	pixelDesc.cColorBits		= 32;	// with transparency support
	//pixelDesc.cColorBits		= 24;	// without transparency support
	pixelDesc.cRedBits			= 8;
	pixelDesc.cRedShift			= 16;
	pixelDesc.cGreenBits		= 8;
	pixelDesc.cGreenShift		= 8;
	pixelDesc.cBlueBits			= 8;
	pixelDesc.cBlueShift		= 0;
	pixelDesc.cAlphaBits		= 0;
	pixelDesc.cAlphaShift		= 0;
	pixelDesc.cAccumBits		= 64;	
	pixelDesc.cAccumRedBits		= 16;
	pixelDesc.cAccumGreenBits	= 16;
	pixelDesc.cAccumBlueBits	= 16;
	pixelDesc.cAccumAlphaBits	= 0;
	pixelDesc.cDepthBits		= 32;
	pixelDesc.cStencilBits		= 8;
	pixelDesc.cAuxBuffers		= 0;
	pixelDesc.iLayerType		= PFD_MAIN_PLANE;
	pixelDesc.bReserved			= 0;
	pixelDesc.dwLayerMask		= 0;
	pixelDesc.dwVisibleMask		= 0;
	pixelDesc.dwDamageMask		= 0;
	
	int nPixelIndex = ChoosePixelFormat( m_hDC, &pixelDesc);
	::DescribePixelFormat(m_hDC, nPixelIndex, pixelDesc.nSize, &pixelDesc);

	// Choose a pixel format that best matches that described in pfd

	// Set the pixel format for the device context
	VERIFY(SetPixelFormat(m_hDC, nPixelIndex, &pixelDesc));

	// Create the rendering context
	m_hRC = wglCreateContext(m_hDC);
//	m_pDataArr->SetHdc(m_hDC,m_hRC);

	// Make the rendering context current, perform initialization, then
	// deselect it
	VERIFY(wglMakeCurrent(m_hDC,m_hRC));

//	glClearColor(m_bkRed, m_bkGreen, m_bkBlue, 1.0);
	glClearColor(0,0,0, 1.0);

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glDisable(GL_COLOR_MATERIAL);
//	BOOL zz = wglMakeCurrent(m_hDC, NULL);
//     glShadeModel(GL_FLAT);
//     glEnable(GL_DEPTH_TEST);


    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

GLfloat ambient[] = { 1.0, 1.0, 1.0, 1.0 };
    glLightfv(GL_LIGHT0,GL_AMBIENT,ambient);
    GLfloat diffuse[] = { 0.3, 0.3, 0.3, 1.0 };
    glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuse);
    GLfloat spec[] = { 1.0, 1.0, 1.0, 1.0 };
    glLightfv(GL_LIGHT0,GL_SPECULAR,spec);
 

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

//	BuildFont();

	// Create the palette if needed
	InitializePalette();
//	InitGLTess();

	// [snap-invisible fix] Release the GL context after init so the finder
	// thread can make its own RC current on this HDC (an HDC can be current in
	// only one thread at a time). All render paths make-current as needed.
	::wglMakeCurrent(m_hDC, NULL);
}

/*
void CGLView::BuildFont()
{
    HFONT font; // <1>
		m_ListFont = 0;
    m_ListFont = glGenLists(96); // <2>
    font = CreateFont(-20, // <3-1>
                0,
                0,
                0,
                FW_BOLD, // <3-2>
                FALSE, // <3-3>
                FALSE, // <3-4>
                FALSE, // <3-5>
                ANSI_CHARSET, // <3-6>
                OUT_TT_PRECIS,
                CLIP_DEFAULT_PRECIS,
                ANTIALIASED_QUALITY,
                FF_DONTCARE|DEFAULT_PITCH,
                _T("Courier New")); // <3-6>
    
    SelectObject(m_hDC, font); // <4>
    wglUseFontBitmaps(m_hDC, 32, 96, m_ListFont); // <5>}
}
*/
// Initializes the CPalette object
void CGLView::InitializePalette(void)
{

	PIXELFORMATDESCRIPTOR pfd;
    LOGPALETTE* pPal;
    int pixelFormat = GetPixelFormat(m_hDC);
    int paletteSize;

    DescribePixelFormat(m_hDC, pixelFormat, sizeof(PIXELFORMATDESCRIPTOR), &pfd);

    /*
    ** Determine if a palette is needed and if so what size.
    */
    if (pfd.dwFlags & PFD_NEED_PALETTE) 
	{
		paletteSize = 1 << pfd.cColorBits;
    }else 
	if (pfd.iPixelType == PFD_TYPE_COLORINDEX) 
	{
		paletteSize = 4096;
    }else 
	{
		return;
    }

    pPal = (LOGPALETTE*)
	malloc(sizeof(LOGPALETTE) + paletteSize * sizeof(PALETTEENTRY));
    pPal->palVersion = 0x300;
    pPal->palNumEntries = paletteSize;

    if (pfd.iPixelType == PFD_TYPE_RGBA) 
	{
		/*
		** Fill the logical paletee with RGB color ramps
		*/
		int redMask = (1 << pfd.cRedBits) - 1;
		int greenMask = (1 << pfd.cGreenBits) - 1;
		int blueMask = (1 << pfd.cBlueBits) - 1;
		int i;

		for (i=0; i<paletteSize; ++i) 
		{
			pPal->palPalEntry[i].peRed =
				(((i >> pfd.cRedShift) & redMask) * 255) / redMask;
			pPal->palPalEntry[i].peGreen =
				(((i >> pfd.cGreenShift) & greenMask) * 255) / greenMask;
			pPal->palPalEntry[i].peBlue =
				(((i >> pfd.cBlueShift) & blueMask) * 255) / blueMask;
			pPal->palPalEntry[i].peFlags = 0;
		}
    }else 
	{
		int numRamps = NUM_COLORS;
		int rampSize = (paletteSize - 20) / numRamps;
		int extra = (paletteSize - 20) - (numRamps * rampSize);
		int i, r;

		GetSystemPaletteEntries(m_hDC, 0, paletteSize, &pPal->palPalEntry[0]);

		for (r=0; r<numRamps; ++r) 
		{
			int rampBase = r * rampSize + 10;
			PALETTEENTRY *pe = &pPal->palPalEntry[rampBase];
			int diffSize = (int) (rampSize * colorv[r].ratio);
			int specSize = rampSize - diffSize;

			for (i=0; i<rampSize; ++i) 
			{
				GLfloat *c0, *c1;
				GLint a;
	
				if (i < diffSize) 
				{
					c0 = colorv[r].amb;
					c1 = colorv[r].diff;
					a = (i * 255) / (diffSize - 1);
				}else 
				{
					c0 = colorv[r].diff;
					c1 = colorv[r].spec;
					a = ((i - diffSize) * 255) / (specSize - 1);
				}

				pe[i].peRed = (BYTE) (a * (c1[0] - c0[0]) + 255 * c0[0]);
				pe[i].peGreen = (BYTE) (a * (c1[1] - c0[1]) + 255 * c0[1]);
				pe[i].peBlue = (BYTE) (a * (c1[2] - c0[2]) + 255 * c0[2]);
				pe[i].peFlags = PC_NOCOLLAPSE;
			}

			colorv[r].indexes[0] = rampBase;
			colorv[r].indexes[1] = rampBase + (diffSize-1);
			colorv[r].indexes[2] = rampBase + (rampSize-1);
		}

		for (i=0; i<extra; ++i) 
		{
			int index = numRamps*rampSize+10+i;
			PALETTEENTRY *pe = &pPal->palPalEntry[index];

			pe->peRed = (BYTE) 0;
			pe->peGreen = (BYTE) 0;
			pe->peBlue = (BYTE) 0;
		    pe->peFlags = PC_NOCOLLAPSE;
		}
    }

   m_hPalette2 = CreatePalette(pPal);
   free(pPal);

    if(m_hPalette2) 
	{
		SelectPalette(m_hDC, m_hPalette2, FALSE);
		RealizePalette(m_hDC);
    }		
	
}

BOOL CGLView::EnableRC(HDC m_hDC, HGLRC m_hRC, BOOL bEnable)
{
	if(bEnable)
	{
		if(!wglMakeCurrent(m_hDC, m_hRC))
		{
			CString err("CGLView::EnableRC - wglMakeCurrent failed\n");
			MessageBox(0, err, _T("OpenGL ERROR"), MB_OK);
			return FALSE;
		}
	}
	else
		wglMakeCurrent(m_hDC, NULL);

	return TRUE;
}



BOOL CGLView::QueryNewPalette() 
{
	int nRet;
	// If the palette was created.
	if((HPALETTE)m_GLPalette)
	{
		// Selects the palette into the current device context
		SelectPalette(m_hDC, (HPALETTE)m_GLPalette, FALSE);

		// Map entries from the currently selected palette to
		// the system palette.  The return value is the number 
		// of palette entries modified.
		nRet = RealizePalette(m_hDC);

		// Repaint, forces remap of palette in current window
		m_pWnd->InvalidateRect(NULL,FALSE);

	}
	return nRet;
}

void CGLView::PaletteChanged() 
{
	
		// Select the palette into the device context
		SelectPalette(m_hDC,(HPALETTE)m_GLPalette,FALSE);

		// Map entries to system palette
		RealizePalette(m_hDC);
				
		// Remap the current colors to the newly realized palette
		UpdateColors(m_hDC);
}

void GetNormal(GLfloat a[3], GLfloat b[3], GLfloat c[3], GLfloat normal[3])
{
     GLfloat ba[3];
     GLfloat ca[3];
     GLfloat n[3];
 
     // 두 정점간의 벡터 계산
     ba[0]=b[0]-a[0];ba[1]=b[1]-a[1];ba[2]=b[2]-a[2];
     ca[0]=c[0]-a[0];ca[1]=c[1]-a[1];ca[2]=c[2]-a[2];
    
     // 외적 구함
     n[0]=ba[1]*ca[2]-ca[1]*ba[2];
     n[1]=ca[0]*ba[2]-ba[0]*ca[2];
     n[2]=ba[0]*ca[1]-ca[0]*ba[1];
 
     // 정규화
     GLfloat l=sqrt(n[0]*n[0] + n[1]*n[1] + n[2]*n[2]);
     normal[0]=n[0]/l;normal[1]=n[1]/l;normal[2]=n[2]/l;
}
 

void CGLView::DrawTryAngle()
{

		 bool bNormal = true;
	//Scene and View Rotations
	glRotated(xRot,1,0,0);		//I am not happy with this b'cos the rotations are always
	glRotated(yRot,0,1,0);		//about the origin and not about the screen center but
	glRotated(zRot,0,0,1);		//haven,t yet found out any other method


     // 아랫면 흰 바닥
     glBegin(GL_QUADS);
     glVertex2f(-50, 50);
     glVertex2f(50, 50);
     glVertex2f(50, -50);
     glVertex2f(-50, -50);
     glEnd();
 
     GLfloat normal[3];
     glColor3ub(128, 128, 128);
 
     // 위
     glBegin(GL_TRIANGLES);
     GLfloat up[3][3]= {
          {0.0, 0.0, 80.},
          {50, 50, 0.0,},
          {-50, 50, 0.0},
     };
     GetNormal(up[0], up[1], up[2], normal);
     if (bNormal) glNormal3fv(normal);
     glVertex3fv(up[0]);
     glVertex3fv(up[1]);
     glVertex3fv(up[2]);
 
     // 왼쪽
     GLfloat left[3][3]= {
          {0.0, 0.0, 80.},
          {-50, 50, 0.0},
          {-50, -50, 0.0},
     };
     GetNormal(left[0], left[1], left[2], normal);
     if (bNormal) glNormal3fv(normal);
     glVertex3fv(left[0]);
     glVertex3fv(left[1]);
     glVertex3fv(left[2]);
 
     // 아래
     GLfloat down[3][3]= {
          {0.0, 0.0, 80.},
          {-50, -50, 0.0},
          {50, -50, 0.0},
     };
     GetNormal(down[0], down[1], down[2], normal);
     if (bNormal) glNormal3fv(normal);
     glVertex3fv(down[0]);
     glVertex3fv(down[1]);
     glVertex3fv(down[2]);
 
     // 오른쪽
     GLfloat right[3][3]= {
          {0.0, 0.0, 80.},
          {50, -50, 0.0},
          {50, 50, 0.0},
     };
     GetNormal(right[0], right[1], right[2], normal);
     if (bNormal) glNormal3fv(normal);
     glVertex3fv(right[0]);
     glVertex3fv(right[1]);
     glVertex3fv(right[2]);
 
     glEnd();
}

void CGLView::RenderScene(GLenum mode)
{
	// Clear the window
#ifdef _DEBUG
		clock_t start_time, end_time; 
		start_time = clock();
#endif

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	
	if(m_antialias)
	{
		glEnable (GL_LINE_SMOOTH);
		glEnable (GL_BLEND);
		glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glHint (GL_LINE_SMOOTH_HINT, GL_NICEST);
	    glLineWidth (1.125);
		glDepthFunc(GL_LESS);
		glDisable(GL_DEPTH_TEST);


     glShadeModel(GL_FLAT);
     glEnable(GL_DEPTH_TEST);
 
     // 조명을 켠다.
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat ambient[] = { 0.5, 0.5, 0.5, 1.0 };
    glLightfv(GL_LIGHT0,GL_AMBIENT,ambient);
    GLfloat diffuse[] = { 0.5, 0.5, 0.5, 1.0 };
    glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuse);
    GLfloat spec[] = { 1.0, 1.0, 1.0, 1.0 };
    glLightfv(GL_LIGHT0,GL_SPECULAR,ambient);
 
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

	}
	else
	{
		glDisable(GL_DEPTH_TEST);
		glDisable (GL_LINE_SMOOTH);
		glLineWidth (1);
		glDisable (GL_BLEND);

    glDisable(GL_LIGHTING);
    GLfloat ambient[] = { 1.0, 1.0, 1.0, 1.0 };
    glLightfv(GL_LIGHT0,GL_AMBIENT,ambient);
    GLfloat diffuse[] = {1.0, 1.0, 1.0, 1.0 };
    glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuse);
//    GLfloat spec[] = { 1.0, 1.0, 1.0, 1.0 };
//    glLightfv(GL_LIGHT0,GL_SPECULAR,ambient);
 
//    glEnable(GL_COLOR_MATERIAL);
//    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
 //   glEnable(GL_LIGHT0);
	}

	glPushMatrix();

	myCamera->Render();

	//Scene and View Rotations
	glRotatef(xRot,1,0,0);		//I am not happy with this b'cos the rotations are always
	glRotatef(yRot,0,1,0);		//about the origin and not about the screen center but
	glRotatef(zRot,0,0,1);		//haven,t yet found out any other method


//		DrawTryAngle();

	myTrihedron->SetSize(nRange/2,m_pView->Origin_X,m_pView->Origin_Y,m_pView->ZoomLevel);
	myTrihedron->Display();

	m_pDataArr->Render(displayMode);
//	if(gridOn)
//		myGrid->Display();

	//Get the Display Context;

	glPopMatrix();

	glFlush();
#ifdef _DEBUG
		end_time = clock();
		 TRACE(_T("CGLView::RenderScene time: %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif

}

void CGLView::OnZoomIn(CPoint pt,bool in) 
{
//	G_Scale *= ZOOMSCALE;
//	m_pView = pView;
//	m_pMainView = pMainView;
	CDPoint ptMouse,ptCen,ptPre;
	double dx,dy;
	ptMouse = pt;
	ptPre = ptMouse.Screen2Real(m_pView);
	if(in)
		m_pView->ZoomLevel /= ZOOMSCALE;
	else
		m_pView->ZoomLevel *= ZOOMSCALE;

	ptCen = ptMouse.Screen2Real(m_pView);
	dx = ptPre.x - ptCen.x;
	dy = ptPre.y - ptCen.y;
	m_pView->CenterX += dx;
	m_pView->CenterY += dy;

	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	ReSize(w, h);
}

void CGLView::ZoomView(CPoint dPoint, CPoint mPoint)
{
	if(!ZoomON)
		DownPoint = dPoint;
	ZoomON = true;

	if(DownPoint.x > mPoint.x || DownPoint.y < mPoint.y)
		nRange *= 1.05;
	else
		nRange /= 1.05;

	DownPoint = mPoint;

	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	ReSize(w, h);

}


void CGLView::MoveView(CPoint dPoint, CPoint mPoint)
{
	CDPoint pt1st,pt2nd;
	pt2nd = dPoint;
	pt1st = mPoint;
	pt1st = pt1st.Screen2Real(m_pView);
	pt2nd = pt2nd.Screen2Real(m_pView);
	m_pView->CenterX += (pt2nd.x - pt1st.x);
	m_pView->CenterY  += (pt2nd.y - pt1st.y);

	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	ReSize(w, h);
}
void CGLView::PanView(CPoint dPoint, CPoint mPoint)
{
	if(!PanON)
		DownPoint = dPoint;
	PanON = true;
	CSize pan = DownPoint - mPoint;
	DownPoint = mPoint;	

	CDPoint pt1st,pt2nd;
	pt2nd = dPoint;
	pt1st = mPoint;
	pt1st = pt1st.Screen2Real(m_pView);
	pt2nd = pt2nd.Screen2Real(m_pView);
	m_pView->CenterX += (pt2nd.x - pt1st.x);
	m_pView->CenterY  += (pt2nd.y - pt1st.y);

	myCamera->StrafeRight(0.01*nRange/2*pan.cx);
	myCamera->Move(F3dVector(0.0,-0.01*nRange/2*pan.cy,0.0));
	TRACE(_T("myCamera pos x=%0.3f,y=%0.3f\n"),myCamera->GetPosition().x,myCamera->GetPosition().y);

	DownPoint = mPoint;

	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	ReSize(w, h);
}

void CGLView::RotateView(CPoint dPoint, CPoint mPoint)
{
//	if(!RotON)
//		DownPoint = dPoint;
	RotON = true;
	CSize rotate = DownPoint - mPoint;
	myCamera->RotateX(rotate.cy/2);
	myCamera->RotateY(rotate.cx/2);
	myViewType = GLUNDEFINEDVIEW;
	DownPoint = mPoint;
}

void CGLView::RotateView_Z(CPoint dPoint, CPoint mPoint)
{
//	if(!RotON)
//		DownPoint = dPoint;
//	RotON = true;
	CSize rotate = DownPoint - mPoint;
	myCamera->RotateZ(rotate.cy/2);
//	myCamera->RotateY(rotate.cx/2);
	myViewType = GLUNDEFINEDVIEW;
	DownPoint = mPoint;
}


void CGLView::RotateViewStep(int dx, int dy)
{
	// incremental orbit of the axonometric view (arrow-key driven)
	myCamera->RotateX(dy);
	myCamera->RotateY(dx);
	myViewType = GLUNDEFINEDVIEW;
	Refresh();
}

void CGLView::TraceStep()
{
	// incremental animation: draw only the current trace element, under the
	// same rotated view transform RenderScene uses (depth buffer is kept so
	// the new element is hidden-surface removed against what is already drawn)
	::wglMakeCurrent(m_hDC,m_hRC);
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	myCamera->Render();
	glRotatef(xRot,1,0,0);
	glRotatef(yRot,0,1,0);
	glRotatef(zRot,0,0,1);
	::wglMakeCurrent(m_hDC,NULL);
	if(GetCreateWire())
		GetCreateWire()->ReDraw(EMT_TRACE_STEP);
	else if(GetCreateDraw())
		GetCreateDraw()->ReDraw(EMT_TRACE_STEP);
	::wglMakeCurrent(m_hDC,m_hRC);
	glPopMatrix();
	::wglMakeCurrent(m_hDC,NULL);
}

void CGLView::TraceGoto(void* pEle)
{
	// jump the running NC trace to the element picked in the NC list pane
	if(GetCreateWire())
		GetCreateWire()->OnNcListGoto(pEle);
}

void CGLView::TopView() 
{
	// TODO: Add your command handler code here
//	SF3dVector pos;
	
//	pos.x = m_pView->CenterX;
//	pos.y = m_pView->CenterY;
//	pos.z = 0.;
//	myCamera->SetPosition(pos);

	xRot = 0;
	yRot = 0;
	zRot = 0;
	myViewType = GLTOPVIEW;
	myCamera->ResetCamera();
	Refresh();
}

void CGLView::BottomView() 
{
	// TODO: Add your command handler code here
	xRot = -180;
	yRot = 0;
	zRot = 0;
	myViewType = GLBOTTOMVIEW;
	myCamera->ResetCamera();
	Refresh();
}

void CGLView::FrontView() 
{
	// TODO: Add your command handler code here
	xRot = -90;
	yRot = 0;
	zRot = 0;
	myViewType = GLFRONTVIEW;
	myCamera->ResetCamera();
	Refresh();
}

void CGLView::BackView() 
{
	// TODO: Add your command handler code here
	xRot = -90;
	yRot = 0;
	zRot = -180;
	myViewType = GLBACKVIEW;
	myCamera->ResetCamera();
	Refresh();
}

void CGLView::LeftView() 
{
	// TODO: Add your command handler code here
	xRot = -90;
	yRot = 0;
	zRot = 90;
	myViewType = GLLEFTVIEW;
	myCamera->ResetCamera();
	Refresh();
}

void CGLView::RightView() 
{
	// TODO: Add your command handler code here
	xRot = -90;
	yRot = 0;
	zRot = -90;
	myViewType = GLRIGHTVIEW;
	myCamera->ResetCamera();
	Refresh();
}

void CGLView::AxonView() 
{
	// TODO: Add your command handler code here
//	GLdouble mviewMat[16];
//glGetDoublev(GL_MODELVIEW_MATRIX, mviewMat);
//	SF3dVector pos;
//	pos.x = m_pView->CenterX;
//	pos.y = m_pView->CenterY;
//	pos.z = 0.;
//	myCamera->SetPosition(pos);
	xRot = -45;
	yRot = 0;
	zRot = -45;
	myViewType = GLAXONVIEW;
	myCamera->ResetCamera();
//glGetDoublev(GL_MODELVIEW_MATRIX, mviewMat);

	Refresh();
}

void CGLView::SetProjectionType(const GLProjectionType& aType)
{
	myProjType = aType;
	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	ReSize(w, h);
	Refresh();
}

void CGLView::FitAll() 
{
	// TODO: Add your command handler code here
//	if(theContext->IsEmpty())
//		return;
	FitView();
	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	ReSize(w, h);

	Refresh();
}


// 현재 zoom 상태 저장
void CGLView::PushZoomState()
{
    ZoomState state;
    // 현재 중심점과 스케일 저장
    // (GetDrawLinkArray()에서 현재 center/scale 가져오기)
    state.center = GetZoomCenterPoint();
    state.scale  = GetZoomScale();
    
    m_zoomStack.push_back(state);
    
    // 최대 개수 초과 시 오래된 것 제거
    if ((int)m_zoomStack.size() > MAX_ZOOM_STACK)
        m_zoomStack.erase(m_zoomStack.begin());
}

CDPoint CGLView::GetZoomCenterPoint()
{
	return CDPoint(m_pView->CenterX,m_pView->CenterY);
}

double CGLView::GetZoomScale()
{
	return m_pView->ZoomLevel;
}

void CGLView::SetZoomCenterPoint(CDPoint ptcen,double scale)
{
	m_pView->CenterX = ptcen.x;
	m_pView->CenterY = ptcen.y;
	m_pView->ZoomLevel = scale;
}

// 이전 zoom으로 복원
void CGLView::ZoomPrevious()
{
    if (m_zoomStack.empty())
        return;
    
    ZoomState state = m_zoomStack.back();
    m_zoomStack.pop_back();
    
    // 이전 중심점과 스케일 복원
    SetZoomCenterPoint(state.center,state.scale);
    
    CRect rect;
    m_pWnd->GetClientRect(&rect);
    ReSize(rect.Width(), rect.Height());
    Refresh();
}

// ZoomWindow에 저장 추가
void CGLView::ZoomWindow(CDPoint pt1, CDPoint pt2)
{
    PushZoomState(); // ← 줌 전에 현재 상태 저장

    GetDrawLinkArray()->DefCenterPt(m_pView, pt1, pt2);
    CRect rect;
    m_pWnd->GetClientRect(&rect);

    int w = rect.Width();
    int h = rect.Height();
    ReSize(w, h);
    Refresh();
}


void CGLView::ResetView() 
{
	// TODO: Add your command handler code here
	xRot = -45;
	yRot = 0;
	zRot = -45;
	xTrans = 0;
	yTrans = 0;
	zTrans = 0;
	nRange = 500;
	myCamera->ResetCamera();
	myViewType = GLAXONVIEW;

	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	ReSize(w, h);

	Refresh();
}

void CGLView::SetBackgroundColor(GLfloat r, GLfloat g, GLfloat b)
{
	m_bkRed = r;
	m_bkGreen = g;
	m_bkBlue = b;
	wglMakeCurrent(m_hDC, m_hRC);
	glClearColor(m_bkRed, m_bkGreen, m_bkBlue, 1.0f);
	::wglMakeCurrent(m_hDC, NULL);
	m_pWnd->InvalidateRect(NULL, FALSE);
}

void CGLView::GetBackgroundColor(GLfloat& r, GLfloat& g, GLfloat& b)
{
	r = m_bkRed;
	g = m_bkGreen;
	b = m_bkBlue;
}

void CGLView::SetDisplayMode(const GLDisplayMode& aMode)
{
	displayMode = aMode;
	m_pWnd->InvalidateRect(NULL, FALSE);
}

void CGLView::SetAntiAliasing(const bool& mode)
{
	m_antialias = mode;
	m_pWnd->InvalidateRect(NULL, FALSE);
}

void CGLView::SetGridOn(const bool& mode)
{
	gridOn = mode;
	m_pWnd->InvalidateRect(NULL, FALSE);
}

/*
void CGLView::SetGridPara(const CPlane& plane, const double& size, const double& step)
{
	myGrid->SetPlane(plane);
	myGrid->SetSize(size);
	myGrid->SetStep(step);
	ptrWnd->InvalidateRect(NULL, FALSE);
}
*/

void CGLView::PointToScreen(const CDPoint& P, int& x, int& y)
{
	CDPoint p = P;
	GLint viewport[4];
	GLdouble mvmatrix[16],projmatrix[16];
	GLdouble wx, wy, wz;
	::wglMakeCurrent(m_hDC,m_hRC);
	glPushMatrix();
	glRotatef(xRot, 1.0f, 0.0f, 0.0f);
	glRotatef(yRot, 0.0f, 1.0f, 0.0f);
	glRotatef(zRot, 0.0f, 0.0f, 1.0f);
	glGetIntegerv(GL_VIEWPORT,viewport);
	glGetDoublev(GL_MODELVIEW_MATRIX,mvmatrix);
	glGetDoublev(GL_PROJECTION_MATRIX,projmatrix);
	gluProject((GLdouble)p.x, p.y, p.x, mvmatrix, projmatrix, viewport,
				&wx, &wy, &wz);
	wx = sround(wx);
	wy = sround(wy);
	x = (int)wx; y = (int)wy;
	glPopMatrix();
	::wglMakeCurrent(NULL,NULL);
}

void CGLView::ScreenToPoint(const int& x, const int& y, CDPoint&  P)
{
	CPoint point(x,y);
	GLint viewport[4];
	GLdouble mvmatrix[16],projmatrix[16];
	GLint realy;
	GLdouble wx, wy, wz;
	::wglMakeCurrent(m_hDC,m_hRC);
	glPushMatrix();
	glRotated(xRot, 1.0f, 0.0f, 0.0f);
	glRotated(yRot, 0.0f, 1.0f, 0.0f);
	glRotated(zRot, 0.0f, 0.0f, 1.0f);
	glGetIntegerv(GL_VIEWPORT,viewport);
	glGetDoublev(GL_MODELVIEW_MATRIX,mvmatrix);
	glGetDoublev(GL_PROJECTION_MATRIX,projmatrix);
	realy=viewport[3]-(GLint)point.y-1;
	gluUnProject((GLdouble)point.x, (GLdouble)realy, 0.5, mvmatrix, projmatrix, viewport,
				&wx, &wy, &wz);
	P.SetPoint(wx, wy, wz);
	glPopMatrix();
	::wglMakeCurrent(NULL,NULL);
}

void CGLView::FitView()
{
/*
	GLint viewport[4];
	GLdouble mvmatrix[16],projmatrix[16];
	CRect volRect;
	GLdouble cx, cy, cz;
	GLdouble mx, my, mz;
	GLdouble lx, ly, lz, sx, sy, sz;
//	CBoundingBox B = theContext->GetBoundingBox();
//	lx = B.XMax(); ly = B.YMax(); lz = B.ZMax();
//	sx = B.XMin(); sy = B.YMin(); sz = B.ZMin();
	wglMakeCurrent(m_hDC, m_hRC);
	glPushMatrix();

	glRotatef(xRot, 1.0f, 0.0f, 0.0f);
	glRotatef(yRot, 0.0f, 1.0f, 0.0f);
	glRotatef(zRot, 0.0f, 0.0f, 1.0f);

	glGetIntegerv(GL_VIEWPORT,viewport);
	glGetDoublev(GL_MODELVIEW_MATRIX,mvmatrix);
	glGetDoublev(GL_PROJECTION_MATRIX,projmatrix);

	gluProject(lx, ly, lz, mvmatrix, projmatrix, viewport,
				&mx, &my, &mz);

	gluProject(sx, sy, sz, mvmatrix, projmatrix, viewport,
				&cx, &cy, &cz);

	glPopMatrix();
	::wglMakeCurrent(m_hDC, NULL);

	volRect.SetRect(cx,cy,mx,my);
	volRect.NormalizeRect();

	Fit3d(volRect);
*/
}

void CGLView::Fit3d(CRect rect)
{	
	CRect zcRect = rect;
	CRect rcRect;
	m_pWnd->GetClientRect(&rcRect);

	int rcWidth, rcHeight, zcWidth, zcHeight;
	CPoint rcCentre, zcCentre;
	GLdouble dx, dy, dw, dh;
	GLdouble wRatio, hRatio;
	GLdouble dRange;

	GLint viewport[4];
	GLdouble mvmatrix[16],projmatrix[16];
	GLint realy;

	GLdouble cx, cy, cz;
	GLdouble mx, my, mz;

	rcWidth = rcRect.Width();
	rcHeight = rcRect.Height();

	zcWidth = zcRect.Width();
	zcHeight = zcRect.Height();

	rcCentre = rcRect.CenterPoint();
	zcCentre = zcRect.CenterPoint();

	::wglMakeCurrent(m_hDC, m_hRC);

	glPushMatrix();

	glGetIntegerv(GL_VIEWPORT,viewport);
	glGetDoublev(GL_MODELVIEW_MATRIX,mvmatrix);
	glGetDoublev(GL_PROJECTION_MATRIX,projmatrix);

	realy=viewport[3]-(GLint)zcCentre.y-1;
	gluUnProject((GLdouble)zcCentre.x, (GLdouble)realy, 0.5, mvmatrix, projmatrix, viewport,
				&mx, &my, &mz);

	realy=viewport[3]-(GLint)rcCentre.y-1;
	gluUnProject((GLdouble)rcCentre.x, (GLdouble)realy, 0.5, mvmatrix, projmatrix, viewport,
				&cx, &cy, &cz);

	glPopMatrix();

	::wglMakeCurrent(m_hDC, NULL);

	dx = cx - mx;
	dy = cy - my;

	dw = rcWidth - zcWidth;
	dh = rcHeight - zcHeight;

	wRatio = (GLdouble) zcWidth/rcWidth;
	hRatio = (GLdouble) zcHeight/rcHeight;

	dRange = (wRatio < hRatio) ? hRatio : wRatio;

	nRange *= dRange/(double)0.8;

	myCamera->SetPosition(F3dVector(0,0,0));
	xTrans += dx;
	yTrans -= dy;
}

void CGLView::Select(const int &x, const int &y)
{
//	theContext->Select(this, x, y);
}

void CGLView::MultiSelect(const int &x, const int &y)
{
//	theContext->MultiSelect(this, x, y);
}

void CGLView::SweepSelect(const CRect& swRect)
{
//	theContext->SweepSelect(this, swRect);
}

int CGLView::ProcessSelection(const int& xPos, const int& yPos , const int& sensitivity)
{
	int id = 0;

	::wglMakeCurrent(m_hDC,m_hRC);

	// Space for selection buffer
	GLuint selectBuff[512];

	// Hit counter and viewport storeage
	GLint hits, viewport[4];

	// Setup selection buffer
	glSelectBuffer(512, selectBuff);
	
	// Get the viewport
	glGetIntegerv(GL_VIEWPORT, viewport);

	// Switch to projection and save the matrix
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();

	// Change render mode
	glRenderMode(GL_SELECT);

	// Establish new clipping volume to be unit cube around
	// mouse cursor point (xPos, yPos) and extending n pixels
	// in the vertical and horzontal direction
	int n = sensitivity;
	glLoadIdentity();
	gluPickMatrix(xPos, viewport[3] - yPos, n, n, viewport);

	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	// Ortho Viewing
    if (w <= h) 
		glOrtho (-nRange-xTrans, nRange-xTrans, -(nRange*h/w)-yTrans,
		(nRange*h/w)-yTrans, -(nRange*5000.0f)-zTrans, (nRange*5000.0f)-zTrans);
	else 
		glOrtho (-(nRange*w/h)-xTrans, (nRange*w/h)-xTrans, -nRange-yTrans,
		nRange-yTrans, -nRange*5000.0f, nRange*5000.0f);

	// Draw the scene
	RenderScene(GL_SELECT);

	// Collect the hits
	hits = glRenderMode(GL_RENDER);

	// Restore the projection matrix
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	// Go back to modelview for normal rendering
	glMatrixMode(GL_MODELVIEW);

	// If a single hit occured, display the info.
	if(hits)
	{
		id =  selectBuff[3];		
	}

	::wglMakeCurrent(m_hDC, NULL);

	return id;

}

int CGLView::ProcessSweepSelection(const CRect& swRect, unsigned long int* id)
{
	GLint i;
	GLuint j;
	::wglMakeCurrent(m_hDC,m_hRC);

	// Space for selection buffer
	GLuint selectBuff[512];

	// Hit counter and viewport storeage
	GLint hits = 0, viewport[4];

	// Setup selection buffer
	glSelectBuffer(512, selectBuff);
	
	// Get the viewport
	glGetIntegerv(GL_VIEWPORT, viewport);

	// Switch to projection and save the matrix
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();

	// Change render mode
	glRenderMode(GL_SELECT);

	// Establish new clipping volume to be cube around
	// center point of sweeping rectangle and extending pixels
	// falling within the height and width of the sweep rectangle
	// in the vertical and horzontal direction
	glLoadIdentity();
	gluPickMatrix(swRect.CenterPoint().x, viewport[3] - swRect.CenterPoint().y, swRect.Width(), swRect.Height(), viewport);

	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();

	// Ortho Viewing
    if (w <= h) 
		glOrtho (-nRange-xTrans, nRange-xTrans, -(nRange*h/w)-yTrans,
		(nRange*h/w)-yTrans, -(nRange*5000.0f)-zTrans, (nRange*5000.0f)-zTrans);
	else 
		glOrtho (-(nRange*w/h)-xTrans, (nRange*w/h)-xTrans, -nRange-yTrans,
		nRange-yTrans, -nRange*5000.0f, nRange*5000.0f);

	// Draw the scene
	RenderScene(GL_SELECT);

	// Collect the hits
	hits = glRenderMode(GL_RENDER);

	// Restore the projection matrix
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	// Go back to modelview for normal rendering
	glMatrixMode(GL_MODELVIEW);

	// If hits occured, display the info.
	if(hits)
	{
		GLuint *ptr, names;
		ptr = (GLuint*) selectBuff;
		for(i=0; i < hits; i++)
		{
			names = *ptr;
			ptr++; ptr++; ptr++;
			for(j = 0; j < names; j++)
			{
				id[i] = *ptr;
				ptr++;
			}
		}
	}

	::wglMakeCurrent(m_hDC, NULL);

	return hits;
}


void CGLView::DrawScaleRect(CDPoint pivot,CDPoint tail,BOOL reset /* FALSE */)
{
	static CDPoint lastPivot(pivot);
	static CDPoint last(tail);
//TRACE(_T("CGLView::DrawScaleRect %s\n"),(reset == true) ? _T("ON") : _T("OFF"));
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hDC,m_hRC);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

//  glPushAttrib(GL_ALL_ATTRIB_BITS);
//	glDisable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_LOGIC_OP);
	glLineWidth(0);  
	glLogicOp(GL_XOR);
	glColor3ub(128, 128, 128);
	glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(lastPivot.x,lastPivot.y,lastPivot.z);
		glVertex3d(last.x,lastPivot.y,lastPivot.z);
		glVertex3d(last.x,last.y,lastPivot.z);
		glVertex3d(lastPivot.x,last.y,lastPivot.z);
	glEnd();
	if(!reset)
	{
	glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(pivot.x,pivot.y,lastPivot.z);
		glVertex3d(tail.x,pivot.y,lastPivot.z);
		glVertex3d(tail.x,tail.y,lastPivot.z);
		glVertex3d(pivot.x,tail.y,lastPivot.z);
	glEnd();
	}

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);

	wglMakeCurrent(hDC, hglRC);

	lastPivot = pivot;
	last = tail;
}

////////////////////////////////////////////////////////////////////////////
// print
void CGLView::OnPrintMove(CPoint point) 
{
		if(m_bIsRuler)
			DrawRuler(point,true);
		m_bIsRuler = FALSE;
		DrawPrintRect(point);
	/*
//////////  프린터 종이 사이즈 커서를 움직인다.
		CDC * pDC = GetDC();
		PrintRect(pDC,point,m_bIsRuler,&(m_ptLastCursor));
		m_bIsRuler = FALSE;
//		PrintRect(pDC,point,pFrame->m_pView->m_bIsRuler,&m_ptLastCursor);
		ReleaseDC(pDC);
*/
	/////////////////////////////////////////////
}
void CGLView::PrintRect(CDC * pDC,CPoint point,BOOL bFlags,CPoint * ptLastCursor)
{
	RemovePrintRect(bFlags,pDC,ptLastCursor);
	DrawPrintRect(point,true);
}

void CGLView::RemovePrintRect(BOOL bIsRuler, CDC * pDC,CPoint* ptLastCursor)
{
	if (bIsRuler) return;

	int Width,Height;	

	Width = (int)(m_prtSize.right * m_pView->ZoomLevel);
	Height = (int)(m_prtSize.top * m_pView->ZoomLevel);
	
	CPen pen(PS_SOLID, 1, RGB(128,128,128)), *pOldPen;
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);
	
	pDC->Rectangle(ptLastCursor->x - (Width/2), ptLastCursor->y - (Height/2), ptLastCursor->x + (Width/2), ptLastCursor->y + (Height/2));
// 중앙에 십자가를 그린다.
  pDC->MoveTo(ptLastCursor->x,ptLastCursor->y-(Height/2));
  pDC->LineTo(ptLastCursor->x,ptLastCursor->y+(Height/2));

  pDC->MoveTo(ptLastCursor->x - (Width/2),ptLastCursor->y);
  pDC->LineTo(ptLastCursor->x + (Width/2),ptLastCursor->y);
//	

 	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
}

void CGLView::DrawPrintRect(CPoint point,bool bReset/* false */)
{
		static CPoint last(point);
		if(bReset)
		{
			last = point;
		}

		int Width,Height;	

		Width = (int)(m_prtSize.right /* m_pView->ZoomLevel*/);
		Height = (int)(m_prtSize.top /** m_pView->ZoomLevel*/);

    CRect rectClient;
    m_pWnd->GetClientRect(&rectClient);

    HDC hDC = wglGetCurrentDC();
    HGLRC hglRC = wglGetCurrentContext();
		wglMakeCurrent(m_hDC, m_hRC);

	// set drawing mode to front-buffer, etc
    glDrawBuffer(GL_FRONT);

//		glPushAttrib(GL_ALL_ATTRIB_BITS);
		glEnable(GL_COLOR_LOGIC_OP);
		glLogicOp(GL_XOR);
		glDisable(GL_LINE_STIPPLE);
		glLineWidth(0);  

	// restore the old modelview and projection matrices
		glPushMatrix();
		glLoadIdentity();

		CDPoint pt,ptReal,ptLB,ptUT;
		double rl,rr,rt,rb;
		CDPoint ptCir;
		if(!bReset)  //m_ptLastCursor
		{
			pt = last;
			ptReal = pt.Screen2Real(m_pView);
			rl = ptReal.x - (Width/2);
			rr = ptReal.x + (Width/2);
			rb = ptReal.y - (Height/2);
			rt = ptReal.y + (Height/2);
			glColor3ub(128, 128, 128);
//			glRectf(rl, rt, rr, rb); 
			// 사각
			glBegin(GL_LINE_LOOP);
			glVertex3d(rl, rt, 0.0f);
			glVertex3d(rr, rt, 0.0f);
			glVertex3d(rr, rb, 0.0f);
			glVertex3d(rl, rb, 0.0f);
			glEnd();
			//X Axis
			glBegin(GL_LINES);
			glVertex3d(rl, ptReal.y, 0.0f);
			glVertex3d(rr, ptReal.y, 0.0f);
			glEnd();
			//Y Axis
			glBegin(GL_LINES);
			glVertex3d(ptReal.x, rt, 0.0f);
			glVertex3d(ptReal.x, rb, 0.0f);
			glEnd();
		}
		pt = point;
		ptReal = pt.Screen2Real(m_pView);
		rl = ptReal.x - (Width/2);
		rr = ptReal.x + (Width/2);
		rb = ptReal.y - (Height/2);
		rt = ptReal.y + (Height/2);
    glColor3ub(128, 128, 128);
			// 사각
			glBegin(GL_LINE_LOOP);
			glVertex3d(rl, rt, 0.0f);
			glVertex3d(rr, rt, 0.0f);
			glVertex3d(rr, rb, 0.0f);
			glVertex3d(rl, rb, 0.0f);
			glEnd();
    //X Axis
    glBegin(GL_LINES);
    glVertex3d(rl, ptReal.y, 0.0f);
    glVertex3d(rr, ptReal.y, 0.0f);
    glEnd();
    //Y Axis
    glBegin(GL_LINES);
    glVertex3d(ptReal.x, rt, 0.0f);
    glVertex3d(ptReal.x, rb, 0.0f);
    glEnd();

	// restore all the drawing modes
//	glPopAttrib();
	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);

	glPopMatrix();

	glFlush();

	wglMakeCurrent(hDC, hglRC);
	last = point;	
}

void CGLView::ResetPrintPaperSize(double x1,double y1,double x2,double y2)
{
	REALRECT rect;
	rect.left = x1;
	rect.right = x2;
	rect.bottom = y1;
	rect.top = y2;
	::SendMessage(m_pWnd->GetSafeHwnd(),WM_USER_RUNCOMMAND,-2,(LPARAM)&rect);
}
void CGLView::SetPrintPaperSize(double px,double py,double scale)
{
	m_prtSize.right = px / scale;
	m_prtSize.top = py / scale;
}
void CGLView::BeginSetPrint(BOOL mode)
{
	m_bPrintWindow = mode;
	m_bIsMyPrinting = TRUE;
	if(m_bPrintWindow == 1)
	{
		m_prtSize.left = 0;
		m_prtSize.bottom = 0;
		DrawRuler(m_ptCurrentCursor,true);
		DrawPrintRect(m_ptLastCursor,true);
		m_bIsRuler = false;
	}
	else
		m_bIsRuler = true;
}


void CGLView::Draw(UINT nFlags)
{
	// Make the rendering context current
	if(g_nDxfCompiling)
		return;  // background thread owns the GL context
	::wglMakeCurrent(m_hDC,m_hRC);
	glDrawBuffer(GL_BACK);
	// Call to the rendering function
	RenderScene(GL_RENDER);
	
	// Swap our scene to the front
	::SwapBuffers(m_hDC);

	// Apply the same view transform RenderScene uses, so the active tool's
	// front-buffer drawing (e.g. the NC trace ruled surface) follows the
	// rotated axon view. In top view this is identity, so 2D tools are safe.
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	myCamera->Render();
	glRotatef(xRot,1,0,0);
	glRotatef(yRot,0,1,0);
	glRotatef(zRot,0,0,1);

	// Allow other rendering contexts to co-exist
	::wglMakeCurrent(m_hDC,NULL);
	if(GetCreateDraw())
		GetCreateDraw()->ReDraw(nFlags);
	else if(GetCreateWire())
		GetCreateWire()->ReDraw(nFlags);

	::wglMakeCurrent(m_hDC,m_hRC);
	glPopMatrix();
	::wglMakeCurrent(m_hDC,NULL);

	if(m_bIsRuler == true)
		DrawRuler(m_ptCurrentCursor,true);
	else if(m_bPrintWindow == 1)
	{
		DrawPrintRect(m_ptCurrentCursor,true);
	}
}


void CGLView::OnMouseMove(UINT nFlags, CPoint point)
{
//	 TRACE(_T("CGLView::OnMouseMove()\n"));  
	m_ptCurrentCursor = point;
	if(((nFlags & MK_SHIFT) > 0) && (m_pDataArr != NULL) && (m_pDataArr->IsWorkArea()))
	{
		// Shift + mouse move -> rotate about the Z axis only (NC trace only)
		if(!RotON)
			DownPoint = point;
		else
		{
			RotateView_Z(point, point);
			Draw(nFlags);
		}
		RotON = true;
		m_ptLastCursor = point;
		return;
	}
	if(((nFlags & MK_CONTROL) > 0) && (m_pDataArr != NULL) && (m_pDataArr->IsWorkArea()))
	{
		// Ctrl + mouse move -> orbit (rotate) the view (NC trace only)
		if(!RotON)
			DownPoint = point;	// anchor the gesture, no rotation on first move
		else
		{
			RotateView(point, point);	// rotate by delta from DownPoint
			Draw(nFlags);
		}
		RotON = true;
		m_ptLastCursor = point;
		return;
	}
	RotON = false;
	if((nFlags & MK_MBUTTON) > 0)
	{
		static CPoint lastptS;
		CDPoint pt1st,pt2nd;
//		::SetCursor(LoadCursor(NULL, MAKEINTRESOURCE(IDC_HAND)));
		if(m_bWheelDown)
		{
//			RotateView(lastptS,point);
			MoveView(m_ptLastCursor, point);
//			PanView(m_ptLastCursor, point);
//			glFlush();
//	::SwapBuffers(m_hDC);

			Draw(nFlags);
//			m_pWnd->Invalidate(FALSE);
//			if(GetCreateDraw())
//				GetCreateDraw()->OnMouseMove(nFlags, point);
//TRACE("CMyView::OnMouseMove m_pView->CenterX %0.3f,%0.3f\n",m_pView->CenterX ,m_pView->CenterY);
			int dx,dy;
			dx = lastptS.x - point.x + m_ptPanBaseOrg.x;
			dy = lastptS.y - point.y + m_ptPanBaseOrg.y;
			m_ptPanBase = point;
			m_ptPanBaseOrg.x = dx;
			m_ptPanBaseOrg.y = dy;
		}
		lastptS = point;
		m_bWheelDown = TRUE;
	}
	else
	{
		m_bWheelDown = FALSE;
	}

	if(m_bZoom)
	{  // zoom 
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(m_pt1st,m_pt2nd);
	}
	else if(m_bIsMyPrinting)
	{
		if((m_bPrintWindow == 0) && (m_bIsRuler))
		{
			DrawRuler(point);
		}
		else if((m_bPrintWindow == 0) && (!m_bIsRuler))
		{
			DrawScaleRect(point,m_ptLastCursor);
		}
		else if(m_bPrintWindow == 1)
		{
			OnPrintMove(point);
		}
	}
	else if((GetCreateDraw() != NULL) && (m_bZoomFirst == false))
	{
		DrawRuler(point);
		GetCreateDraw()->OnMouseMove(nFlags, point);
	}
	else if((GetCreateWire() != NULL) && (m_bZoomFirst == false))
	{
		DrawRuler(point);
		GetCreateWire()->OnMouseMove(nFlags, point);
	}
	else
	{
//		RemoveRuler();
		DrawRuler(point);
	}

	m_ptLastCursor = point;
}

void CGLView::OnRButtonUp(UINT  nFlags , CPoint point)
{
}

void CGLView::OnRButtonDown(UINT  nFlags , CPoint point)
{
	if(m_bZoom == true)
	{
		m_bZoomFirst = false;
		m_bZoom = false;
		CString str= _T("**Zoom Cancel");
		SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
		if(GetCreateDraw() != NULL)
			GetCreateDraw()->SendMessagePrevious();
		else if(GetCreateWire() != NULL)
			GetCreateWire()->SendMessagePrevious();
		DrawScaleRect(m_pt1st,m_pt2nd,TRUE);
		m_bIsRuler = TRUE;
		DrawRuler(point,true);
	}
 	else if(m_bZoomFirst == true)
	{
		m_bZoomFirst = false;
		m_bZoom = false;
		CString str= _T("**Zoom Cancel");
		SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
		if(GetCreateDraw() != NULL)
			GetCreateDraw()->SendMessagePrevious();
		else if(GetCreateWire() != NULL)
			GetCreateWire()->SendMessagePrevious();
	}
	else
	{
		if(m_bIsMyPrinting)
		{
			m_bIsRuler = TRUE;
			m_bPrintWindow = m_bIsMyPrinting = false;
			OnPrintMove(point);
//			DrawRuler(nFlags, point);
//			DrawRuler(nFlags, point);
			m_bIsRuler = TRUE;
		}
		if(GetCreateDraw())
		{
			GetCreateDraw()->OnRButtonDown(nFlags,point);
		}
		else if(GetCreateWire())
		{
			GetCreateWire()->OnRButtonDown(nFlags,point);
		}
		else
			SendMessageGL_VIEW(RE_COMMAND,NULL);
	}
}

void  CGLView::SendMessageCommand(int mode,int n,PVOID pVoid)
{
	CString str;
	str.LoadString(n);
//	::SendMessage((HWND)m_hDrawMod, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&str);
	switch(mode)
	{
		case MSG_COMMAND:
		{
			::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_DONE:
		{
			if(n == -1)
			{
				str.LoadStringW(IDS_MESSAGE_61);
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)str);
			}
			else
			{
				CString * temp,sz,szform;
				szform.LoadStringW(n);
				temp = (CString*)pVoid;
				sz.Format(szform,*temp);
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)sz.GetBuffer());
			}
		}break;
		case MSG_COMMAND_DEFAULT:
		{
			double * pdreal;
			pdreal = (double*)pVoid;
			double dVal = ROUNDING(*pdreal,3);
			CString strRad;
			g_DoubleToStr(3,*pdreal,&strRad);
			str = str + '<' + strRad + '>';
			::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_COMMAND_DEFAULT_STR:
		{
			CString * strRad = (CString*)pVoid;;
//			strRad.Format(_T("%s"),&strRad);
			str = str + '<' + *strRad + '>';
			::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_COMMAND_DEFAULT_PNT:
		{
			CString stMsg;
			CDPoint * pt= (CDPoint*)pVoid;
			stMsg.Format(_T("%0.3f,%0.3f"),pt->x,pt->y);
//			strRad.Format(_T("%s"),&strRad);
			str = str + '<' + stMsg + '>';
			::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_INFO:
		{
			if(n == MSG_INFO_ADD_PROMPT)
			{
				CString * strTemp = (CString*)pVoid;
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strTemp->GetBuffer());
			}
			else
			::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_POINT:
		{
			CString stMsg;
			CDPoint * pt= (CDPoint*)pVoid;
			stMsg.Format(_T("%0.3f,%0.3f"),pt->x-m_pView->Origin_X,pt->y-m_pView->Origin_Y);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)stMsg);
			else
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)(LPCTSTR)stMsg);
		}break;
		case MSG_DOUBLE:
		{
			CString stMsg;
			double * lng = (double*)pVoid;
			stMsg.Format(_T("%0.3f"),*lng);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)stMsg);
			else
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)(LPCTSTR)stMsg);
		}break;
		case MSG_INT:
		{
			CString stMsg;
			double * lng = (double*)pVoid;
			stMsg.Format(_T("%d"),*lng);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)stMsg);
			else
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)(LPCTSTR)stMsg);
		}break;
		case MSG_COMMAND_STR:
		{
			CString * strTemp = (CString*)pVoid;
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)strTemp->GetBuffer());
			else
				::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)strTemp->GetBuffer());
		}break;
		case MSG_ERROR:
		{
			::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)(LPCTSTR)str);
		}break;
		case IDS_MESSAGE_ERR_NOTFOUND:
		{
			::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)(LPCTSTR)str);
		}break;
		default:
		{
			::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, -1,(LPARAM)(LPCTSTR)str);
		}break;
	}
}


void CGLView::SendMessageGL_VIEW(int mode,PVOID pVoid)
{
	switch(mode)
	{
		case EMT_ZOOM_WINDOW_RECT:
			::SendMessage(m_HwndView, WM_USER_RULER, EMT_ZOOM_WINDOW_RECT, (LPARAM)pVoid);	break;
		case EMT_ZOOM_WINDOW_CEN:
			::SendMessage(m_HwndView, WM_USER_RULER, EMT_ZOOM_WINDOW_CEN, (LPARAM)pVoid);		break;
		case EMT_REDRAW:
			::SendMessage(m_HwndView, WM_USER_RULER, EMT_REDRAW, NULL);		break;
		case BOOL_RULER_ON:
			::SendMessage(m_HwndView, WM_USER_RULER, BOOL_RULER_ON, (LPARAM)pVoid);break;
		case RULER_ON:
			::SendMessage(m_HwndView, WM_USER_RULER, RULER_ON, NULL);	break;
		case EMT_ZOOM_EXT:
			::SendMessage(m_HwndView, WM_USER_RULER, EMT_ZOOM_EXT, NULL);	break;
		case RULER_OFF:
			{
				int i = (LPARAM)pVoid;
				::SendMessage(m_HwndView, WM_USER_RULER, RULER_OFF, (LPARAM)pVoid);	
				if(i == 1) m_bZoom = true;
			}break;
		case EMT_DONE_BREAK:
			::SendMessage(m_HwndView, WM_USER_RULER, EMT_DONE_BREAK, NULL);	break;
		case RE_COMMAND:
			::SendMessage(m_HwndView, WM_USER_RULER, RE_COMMAND, NULL);
		break;
	}
}


void CGLView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
 	if(GetCreateDraw())
	{
			SendMessageGL_VIEW(RULER_OFF,NULL);
			GetCreateDraw()->OnLButtonDblClk(nFlags, point);
			SendMessageGL_VIEW(RULER_ON,NULL);
	}
 	else if(GetCreateWire())
	{
			SendMessageGL_VIEW(RULER_OFF,NULL);
			GetCreateWire()->OnLButtonDblClk(nFlags, point);
			SendMessageGL_VIEW(RULER_ON,NULL);
	}
}

void CGLView::OnLButtonDown(UINT nFlags, CPoint point)
{
/*
	jxglTracker tracker;
	tracker.SetContext(m_hDC, m_hRC);
	BOOL bSuccess = tracker.TrackRubberBand(m_pWnd, point, TRUE);
	if(bSuccess)
	{
		CString strMsg;
		CRect rect = tracker.GetTrackRect();
		strMsg.Format(_T("(left = %d, top = %d, right = %d, bottom = %d)\n"),
						rect.left, rect.top, rect.right, rect.bottom);
		OutputDebugString(strMsg);
	}
*/
	m_ptCurrentCursor = point;

 	if(GetCreateDraw())
	{
		if((m_bZoomFirst == false) && (m_bZoom == false))
		{
			SendMessageGL_VIEW(RULER_OFF,NULL);
			GetCreateDraw()->OnLButtonDown(nFlags, point);
		 	if(GetCreateDraw())
				GetCreateDraw()->SetSnapZero();
			SendMessageGL_VIEW(RULER_ON,NULL);
		}
	}
 	else if(GetCreateWire())
	{
		if((m_bZoomFirst == false) && (m_bZoom == false))
		{
			SendMessageGL_VIEW(RULER_OFF,NULL);
			GetCreateWire()->OnLButtonDown(nFlags, point);
			if(GetCreateWire())
				GetCreateWire()->SetSnapZero();
				SendMessageGL_VIEW(RULER_ON,NULL);
		}
	}

	if(m_bIsMyPrinting && (m_bPrintWindow == 0))
	{//프린터 상태이고 사용자 스케일 정의 상태이면.
		if(m_bZoom == false)
		{//마우스를 움직이며 사각형을 그리지 않도록 되어 있으면.
			SendMessageGL_VIEW(RULER_OFF,NULL);
			m_bZoomFirst = m_bIsRuler = false;
//			DrawRuler(m_ptLastCursor,false);
			m_pt1st = point;
			m_pt1st = m_pt1st.Screen2Real(m_pView);
			DrawScaleRect(m_pt1st,m_pt1st,TRUE);
			m_bZoom = true;
			m_bIsRuler = false;
			::PostMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_MESSAGE_22);
		}
		else//마우스를 움직이며 사각형을 그리도록 되어 있으면.
		{
//			CursorShapeRect(point);  // 사각 커서를 만든다.
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(m_pt1st,m_pt2nd,TRUE);
			ResetPrintPaperSize(m_pt1st.x,m_pt1st.y,m_pt2nd.x,m_pt2nd.y);
			m_bZoom = false;
			m_bIsRuler = true;
			m_bIsMyPrinting = FALSE;
			DrawRuler(m_ptLastCursor,true);
//			Invalidate();
		}		
	}	
	else if(m_bIsMyPrinting && (m_bPrintWindow == 1))
	{
		m_bPrintWindow = FALSE;
		m_PrintCenterPoint = point;
//		SetPrintArea();
		CDPoint pt = point;
		pt = pt.Screen2Real(m_pView);
		m_prtSize.right = pt.x;
		m_prtSize.top = pt.y;
		::PostMessage(m_pWnd->GetSafeHwnd(),WM_USER_RUNCOMMAND,-1,(LPARAM)&m_prtSize);
		m_bIsRuler = true;		
		DrawRuler(m_ptCurrentCursor,true);
		m_bIsMyPrinting = FALSE;
		m_pWnd->Invalidate();
	}
	else
	{
		if(m_bZoomFirst)
		{
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_22,NULL);
			DrawRuler(m_ptLastCursor,true);
			m_bZoomFirst = m_bIsRuler = false;
			m_pt1st = point;
			m_pt1st = m_pt1st.Screen2Real(m_pView);
			DrawScaleRect(m_pt1st,m_pt1st,TRUE);
			m_bZoom = true;
			m_bIsRuler = false;
			::PostMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_MESSAGE_22);
		}
		else if(m_bZoom)
		{
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_21,NULL);
			m_bZoomFirst = true;
			m_bIsRuler = true;
			m_bZoom = false;
			DrawRuler(m_ptCurrentCursor,true);
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);

			ZoomWindow(m_pt1st,m_pt2nd);
			::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_MESSAGE_21);
//			m_pDataArr->GetDoc()->UpdateAllViews(NULL);
//			if(GetCreateDraw())
//					GetCreateDraw()->Escape(RT_WHILL);
		}
	}
}

BOOL CGLView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	BOOL rt = FALSE;
	if(nFlags == 0)
	{
		if(zDelta > 0)
			OnZoomIn(m_ptCurrentCursor,false);
		else
			OnZoomIn(m_ptCurrentCursor);
		if(GetCreateDraw() || GetCreateWire())
			Draw(nFlags);
		else
			m_pWnd->Invalidate();
	}
	else
	{
		m_pWnd->Invalidate();
	}
	if(GetCreateDraw())
	{
		GetCreateDraw()->OnMouseWheel(nFlags,zDelta,pt);
	}
	else if(GetCreateWire())
	{
		GetCreateWire()->OnMouseWheel(nFlags,zDelta,pt);
	}
//	m_pWnd->Invalidate();
	//	DrawRuler(pt,true);
	return rt;
}
void CGLView::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_lbutdown = false;
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

}
void CGLView::OnMButtonDown(UINT nFlags, CPoint point)
{
			TRACE(_T("CGLView::OnMButtonDown\n"));
/*	if(GetCreateDraw())
		GetCreateDraw()->OnMButtonUp(nFlags, point);
	else
	{
		DrawRuler(point,true);
		m_mDownPnt = point;
		m_bIsRuler = false;
	}
*/
		DrawRuler(point,true);
		m_mDownPnt = point;
		m_bIsRuler = false;
}
void CGLView::OnMButtonUp(UINT nFlags, CPoint point)
{
			TRACE(_T("CGLView::OnMButtonUp\n"));
    PushZoomState(); // ← 줌 전에 현재 상태 저장
	if(GetCreateDraw())
		GetCreateDraw()->OnMButtonUp(nFlags, point);

		m_bIsRuler = true;
		DrawRuler(point,true);
}

void CGLView::RemoveCreateDraw()
{
	if((m_bZoomFirst == false) && (m_bZoom == true))
	{
			DrawScaleRect(m_pt1st,m_pt2nd,TRUE);
			m_bZoom = false;
			m_bIsRuler = true;
			DrawRuler(m_ptCurrentCursor,true);
	}
	m_bZoomFirst = false;
	m_bZoom = false;
//	m_bIsRuler = true;
	::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);

	if(GetCreateDraw())
	{
		::SendMessage(m_HwndView,WM_USER_LOADTOOLBAR,(WPARAM)0,(LPARAM)0);
		delete GetCreateDraw();
		SetCreateDraw(NULL);
	}

	if(GetCreateWire())
	{
		::SendMessage(m_HwndView,WM_USER_LOADTOOLBAR,(WPARAM)0,(LPARAM)0);
		delete GetCreateWire();
		SetCreateWire(NULL);
		m_pWnd->Invalidate(FALSE);
	}
//	::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
}


void CGLView::RemoveCreateWire()
{
	if((m_bZoomFirst == false) && (m_bZoom == true))
	{
			DrawScaleRect(m_pt1st,m_pt2nd,TRUE);
			m_bZoom = false;
			m_bIsRuler = true;
			DrawRuler(m_ptCurrentCursor,true);
	}
	m_bZoomFirst = false;
	m_bZoom = false;
//	m_bIsRuler = true;

	::PostMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
	if(GetCreateDraw())
	{
		RemoveCreateDraw();
	}

	if(GetCreateWire())
	{
		delete GetCreateWire();
		SetCreateWire(NULL);
		m_pWnd->Invalidate(FALSE);
	}
}
void CGLView::SetSnapMode()
{
	m_pView->SelectMode ^= 0x100;
}
void CGLView::SetOrthoMode()
{
	m_pView->SelectMode ^= 0x200;
}

void CGLView::OnKeyDown(UINT nChar)
{
	switch(nChar)
	{
		case VK_F3:
			if((m_pDataArr != NULL) && (m_pDataArr->IsWorkArea()))
			{
				if(GetCreateDraw())
					GetCreateDraw()->OnKeyDown(VK_F3);
				else if(GetCreateWire())
					GetCreateWire()->OnKeyDown(VK_F3);
			}
			else
				SetSnapMode();
			break;
		case VK_F8:SetOrthoMode();break;
		default:
		{
			if(GetCreateDraw())
			{
				GetCreateDraw()->OnKeyDown(nChar);
			}
			else if(GetCreateWire())
			{
				GetCreateWire()->OnKeyDown(nChar);
			}
		}break;
	}
}

void CGLView::ProcessInputs(UINT nChar,LPCTSTR str)
{
	switch(nChar)
	{
		case VK_TAB:
		{
			// during NC trace: toggle blanking <-> piercing display
			if((m_pDataArr != NULL) && (m_pDataArr->IsWorkArea()))
			{
				if(GetCreateDraw())
					GetCreateDraw()->OnKeyDown(VK_TAB);
				else if(GetCreateWire())
					GetCreateWire()->OnKeyDown(VK_TAB);
				break;
			}
//				CString str = _T("**tab key**");
//			::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_ESCAPE,(LPARAM)&(CString)str);
			if(GetCreateDraw())
			{
				GetCreateDraw()->Escape(RT_TAB);
				Draw();
			}
		}break;
		case VK_ESCAPE:
		{
//			CString str = _T("**escape key**");
//			::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_ESCAPE,(LPARAM)&(CString)str);
//			::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)NULL,(LPARAM)BAR_SNAP);
			if(m_bZoomFirst == true)
			{
				m_bZoomFirst = false;
				m_bIsRuler = true;
//				CString str= _T("**Zoom Cancel");
//				SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
				::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
//				SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_68,NULL);
				if(GetCreateDraw())
					GetCreateDraw()->Escape(RT_ZOOM_ESC);
				else if(GetCreateWire())
					GetCreateWire()->Escape(RT_ZOOM_ESC);
				return;
			}
			else if(m_bZoom == true)
			{
				if(m_bZoomFirst == false)
				{
					DrawScaleRect(m_pt1st,m_pt2nd,TRUE);
					m_bIsRuler = true;
					DrawRuler(m_ptLastCursor,true);
				}
				m_bZoom = false;
				m_bIsRuler = true;
//				CString str= _T("**Zoom Cancel");
//				SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
				if(GetCreateDraw())
					GetCreateDraw()->Escape(RT_RETURN);
				else if(GetCreateWire())
					GetCreateWire()->Escape(RT_RETURN);
				else
					::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
			}

			else if(m_bIsMyPrinting)
			{
				m_bIsMyPrinting = FALSE;
				if(m_bPrintWindow == 1)
				{
					DrawPrintRect(m_ptLastCursor,true);
					m_bIsRuler = true;
					DrawRuler(m_ptCurrentCursor,true);
					m_bPrintWindow = 0;
				}
			}

			if(GetCreateDraw())
			{
				if(GetCreateDraw()->Escape() == FALSE)
				{
					RemoveCreateDraw();
//					delete m_pCreateDraw;
//					SetCreateDraw(NULL);
//					::PostMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
				}
			}
			else if(GetCreateWire())
			{
				if(!GetCreateWire()->Escape())
				{
					delete m_pCreateWire;
					SetCreateWire(NULL);
					m_pWnd->Invalidate(FALSE);
//					::PostMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
				}
			}
			else
				::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
		}break;
/*		case VK_F1:
		case VK_F2:
		case VK_F3:
			SetSnapMode();break;
		case VK_F4:
		case VK_F5:
		case VK_F6:
		case VK_F7:
		case VK_F8:
			SetOrthoMode();break;
		case VK_F9:
		case VK_F10:
		case VK_F11:
		case VK_F12:
		{
		}break;
*/
		case VK_SPACE:
		case VK_RETURN:
		{
			if(wcslen(str) > 0)
			{
				if(GetCreateDraw() != NULL)
				{
					if(GetCreateDraw()->SetInput(nChar,str) == FALSE)
					{
						::SendMessage(m_HwndMsgDlg, WM_USER_MESSAGE_INFO, MSG_SPACE,(LPARAM)&nChar);
					}
					else
					{
						DirectCommandZoom(str);
						DirectCommand(str);
					}
				}
				else if(GetCreateWire() != NULL)
				{
					if(GetCreateWire()->SetInput(nChar,str) == FALSE)
					{
						::SendMessage(m_HwndMsgDlg, WM_USER_MESSAGE_INFO, MSG_SPACE,(LPARAM)&nChar);
					}
					else
					{
						DirectCommandZoom(str);
						DirectCommand(str);
					}
				}
				else
					DirectCommandZoom(str);
			
			}
			else
			{
				if(GetCreateDraw() != NULL)
				{
					if(GetCreateDraw()->SetInput(nChar,NULL) == FALSE)
					{
						if(m_bZoomFirst == true)
						{
							GetCreateDraw()->Escape(RT_ZOOM_ESC);
							m_bZoomFirst = false;
						}
						else 
						{
							GetCreateDraw()->Escape();
							delete m_pCreateDraw;
							SetCreateDraw(NULL);
							::PostMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
						}
					}
				}
				else if(GetCreateWire() != NULL)
				{
					if(GetCreateWire()->SetInput(nChar,NULL) == FALSE)
					{
						if(m_bZoomFirst == true)
						{
							GetCreateWire()->Escape(RT_ZOOM_ESC);
							m_bZoomFirst = false;
						}
						else 
						{
							GetCreateWire()->Escape();
							delete m_pCreateDraw;
							SetCreateDraw(NULL);
							::PostMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
						}
					}
				}
				else
				{
					DirectCommandZoom(str);
					DirectCommand(str);
				}
			}
		}break;
		default:
			{
//					DirectCommand(str);
			}break;
	}
	// Notify all the views to refresh
	//CCadDoc *pDoc = GetDocument();
	//pDoc->UpdateAllViews(NULL, 0L, NULL);
}
bool CGLView::DirectCommandZoom(CString cmd)
{
	bool rt = true;
	m_bZoomFirst = false;
	cmd.MakeUpper();
	if(cmd == "W")
	{
		CString str= _T("**Zoom Window");
		SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
		SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_21,NULL);
		SetZoomFlag(true);
	}
	else if(cmd == "X")
	{
				CString str;
			str = _T("**Zoom Extend");
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			ZoomExtend();
	}
	else if(cmd == "RE") // R = regenx
	{
			m_pDataArr->ReGenerate();
			Draw();
	}
	else
		rt = false;
	return rt;
}

bool CGLView::DirectCommand(CString cmd)
{
	bool rt = true;
	m_bZoomFirst = false;
	//	int noCmd = _wtoi(cmd);
	cmd.MakeUpper();
	if((m_noCreateno != -1) && (cmd.IsEmpty()))
	{
 		if((m_noCreateno >= ID_DRAW_POINT) && (m_noCreateno <= ID_SUPER_GEAR))
			CreateEntities(m_noCreateno);
		else if((m_noCreateno >= ID_EDIT_DUPLICATE) && (m_noCreateno <= ID_BLOCKINS))
			ToolEdit(m_noCreateno);
		else if((m_noCreateno >= ID_EDIT_FILLET) && (m_noCreateno <= ID_EDIT_JOIN))
			ToolTrim(m_noCreateno);
		else if((m_noCreateno >= ID_W_LINK_START) && (m_noCreateno <= ID_ELE_PROPERTY_CHANGE))
			ToolWire(m_noCreateno);
		else if((m_noCreateno >= ID_MISC_ORG) && (m_noCreateno <= ID_ZOOM_WINDOW))
			ToolMisc(m_noCreateno);
		else if((m_noCreateno >= ID_WIRE_CLEARALL) && (m_noCreateno <= ID_DELETE_CL_ZOOM))
			ToolWireEdit(m_noCreateno);
		else if((m_noCreateno >= ID_W_INS_TRY) && (m_noCreateno <= ID_W_INS_RAPID))
			ToolWireInsert(m_noCreateno);
		else if((m_noCreateno >= ID_W_MODI_REVERSE) && (m_noCreateno <= ID_RESET_ST_POINT))
			ToolWireModify(m_noCreateno);
		else if((m_noCreateno >= ID_DIM_LINER) && (m_noCreateno <= ID_DIM_UPDATE))
			ToolDim(m_noCreateno);

	}
	else 
		rt = false;

	return rt;
}

bool CGLView::SetLayer(int lay)
{
	bool rt = true;
	if(lay == 0) return false;
	int no = m_pDataArr->GetLayerMaxNo();
	no--;
	if(lay > no )
	{
		rt = false;
		CString str,strinfo;
		str.LoadString(IDS_MESSAGE_151);
		strinfo.Format(str,no);
//		Beep(151*pow((double)1.06,12), 1000);
		MessageBeep((WORD)-1);
		::SendMessage(m_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strinfo.GetBuffer());
	}
	else
	{
		m_pDataArr->GetViewProperty()->layer = lay;
	}
	return rt;
}
void CGLView::SetZoomFlag(bool bz)
{
	m_bZoomFirst = bz;
	if(GetCreateDraw())
		GetCreateDraw()->Escape(RT_ZOOM);
	else if(GetCreateWire())
		GetCreateWire()->Escape(RT_ZOOM);
	::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_MESSAGE_21);
}

void CGLView::ZoomExtend()
{
//	ZoomPrevious();
//	m_pWnd->SetFocus();
	m_pWnd->SetCapture();
//	ASSERT(m_pWnd == CWnd::GetCapture());
//	m_bZoomFirst = false;
	m_pDataArr->ZoomExtend();
	CRect rect;
	m_pWnd->GetClientRect(&rect);

	int w = rect.Width();
	int h = rect.Height();
	ReSize(w, h);
	m_pDataArr->GetDoc()->UpdateAllViews(NULL);
//	pWnd->UpdateWindow();
	ReleaseCapture();
}

extern "C" void g_EnterGLFront();   // [crosshair-ghost fix] EmtIO, serialize vs finder-thread snap
extern "C" void g_LeaveGLFront();

void CGLView::DrawRulerCurrent(bool bReset)
{
	DrawRuler(m_ptCurrentCursor,bReset);
}

void CGLView::RemoveRuler()
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hDC, m_hRC);

// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

//		glPushAttrib(GL_ALL_ATTRIB_BITS);
	glLineWidth(0);  
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glDisable(GL_LINE_STIPPLE);
	glLineWidth(1);
// restore the old modelview and projection matrices
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(0.0, m_pView->WindowRight, m_pView->WindowBottom, 0.0, -1.0, 1.0);
	glMatrixMode(GL_MODELVIEW);

	CDPoint pt;
	double sa;
	const double step = 0.5;
	const double angEnd = PI + PI + 0.3;
		pt = m_ptLastCursor;
		glColor3ub(128, 128, 128);
		glBegin(GL_LINES);
			glVertex2i(0, (int)pt.y);
			glVertex2i(m_pView->WindowRight, (int)pt.y);
		glEnd();
		glBegin(GL_LINES);
			glVertex2i((int)pt.x, 0);
			glVertex2i((int)pt.x, m_pView->WindowBottom);
		glEnd();

		sa = 0;
		glColor3ub(255, 0, 0);
		glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
			while (sa <= angEnd)
			{
				glVertex2f((float)(pt.x + FIND_RADIUS * cos(sa)), (float)(pt.y + FIND_RADIUS * sin(sa)));
				sa += step;
			}
		glEnd();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);

	glFlush();
	wglMakeCurrent(hDC, hglRC);
	glPopMatrix();
	g_LeaveGLFront();
}
#if 0
void CGLView::DrawRuler(CPoint point,bool bReset)
{
	if (!m_bIsRuler) return;
	HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hDC, m_hRC);

// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

//		glPushAttrib(GL_ALL_ATTRIB_BITS);
	glLineWidth(0);  
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glDisable(GL_LINE_STIPPLE);
	glLineWidth(1);
// restore the old modelview and projection matrices
	glPushMatrix();
	glLoadIdentity();

	CDPoint pt,ptReal,ptLB,ptUT;
	double rl,rr,rt,rb;
	CDPoint ptCir;
	double sa;
	const double step = 0.5;
	const double angEnd = PI + PI + 0.3;
	pt = point;
	ptReal = pt.Screen2Real(m_pView);
//		rl = S2R_X(0);
//		rr = S2R_X(m_pView->WindowRight);
//		rt = S2R_Y(0);
//		rb = S2R_Y(m_pView->WindowBottom);
  glColor3ub(128, 128, 128);
  //X Axis
  glBegin(GL_LINES);
//			glVertex2i(0,point.y);
//			glVertex2i(200,point.y);
	glVertex3f(m_pView->ViewLeft, ptReal.y, 0.0f);
  glVertex3f(m_pView->ViewRight, ptReal.y, 0.0f);
  glEnd();
  //Y Axis
  glBegin(GL_LINES);
	glVertex3f(ptReal.x, m_pView->ViewTop, 0.0f);
	glVertex3f(ptReal.x, m_pView->ViewBottom, 0.0f);
  glEnd();

	sa = 0;
	glColor3ub(255, 0, 0);
	glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
		while (sa <= angEnd)
		{
			ptCir = ptReal.Rotate(sa,FIND_RADIUS/m_pView->ZoomLevel);
			glVertex3d(ptCir.x, ptCir.y, ptCir.z);
			sa += step;
		}
	glEnd();

	// restore all the drawing modes
//	glPopAttrib();
	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);

	glFlush();
	wglMakeCurrent(hDC, hglRC);
	glPopMatrix();
}
#endif


void CGLView::DrawRuler(CPoint point,bool bReset)
{
	if (!m_bIsRuler) return;
//TRACE(_T("CGLView::DrawRuler %s\n"),(bReset == true) ? _T("OFF") : _T("ON"));

    CRect rectClient;
    m_pWnd->GetClientRect(&rectClient);

    HDC hDC = wglGetCurrentDC();
    HGLRC hglRC = wglGetCurrentContext();
		g_EnterGLFront();
		wglMakeCurrent(m_hDC, m_hRC);

	// set drawing mode to front-buffer, etc
    glDrawBuffer(GL_FRONT_AND_BACK);

//		glPushAttrib(GL_ALL_ATTRIB_BITS);
		glLineWidth(0);  
		glEnable(GL_COLOR_LOGIC_OP);
		glLogicOp(GL_XOR);
		glDisable(GL_LINE_STIPPLE);
		glLineWidth(1);
	// restore the old modelview and projection matrices
		glPushMatrix();
		glLoadIdentity();

		glMatrixMode(GL_PROJECTION);
		glPushMatrix();
		glLoadIdentity();
		glOrtho(0.0, m_pView->WindowRight, m_pView->WindowBottom, 0.0, -1.0, 1.0);
		glMatrixMode(GL_MODELVIEW);

		CDPoint pt;
		double sa;
		const double step = 0.5;
		const double angEnd = PI + PI + 0.3;
		if(!bReset)  //m_ptLastCursor
		{
			pt = m_ptLastCursor;
			glColor3ub(128, 128, 128);
			glBegin(GL_LINES);
				glVertex2i(0, (int)pt.y);
				glVertex2i(m_pView->WindowRight, (int)pt.y);
			glEnd();
			glBegin(GL_LINES);
				glVertex2i((int)pt.x, 0);
				glVertex2i((int)pt.x, m_pView->WindowBottom);
			glEnd();

			sa = 0;
			glColor3ub(255, 0, 0);
			glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				while (sa <= angEnd)
				{
					glVertex2f((float)(pt.x + FIND_RADIUS * cos(sa)), (float)(pt.y + FIND_RADIUS * sin(sa)));
					sa += step;
				}
			glEnd();

		}
		pt = point;
		glColor3ub(128, 128, 128);
		glBegin(GL_LINES);
			glVertex2i(0, (int)pt.y);
			glVertex2i(m_pView->WindowRight, (int)pt.y);
		glEnd();
		glBegin(GL_LINES);
			glVertex2i((int)pt.x, 0);
			glVertex2i((int)pt.x, m_pView->WindowBottom);
		glEnd();

		sa = 0;
		glColor3ub(255, 0, 0);
		glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
			while (sa <= angEnd)
			{
				glVertex2f((float)(pt.x + FIND_RADIUS * cos(sa)), (float)(pt.y + FIND_RADIUS * sin(sa)));
				sa += step;
			}
		glEnd();

	// restore all the drawing modes
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);

	glFlush();
	wglMakeCurrent(hDC, hglRC);
	glPopMatrix();
	g_LeaveGLFront();
}

void CGLView::CreateEntities(UINT nID)
{
	m_noCreateno = nID;
  TRACE("CGLView::CreateEntities = %d\n", m_noCreateno);
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	RemoveCreateDraw();
	switch(nID)
	{
//		case ID_DRAW_KMT:
//			m_pCreateDraw = new CCreateKMD_Draw(m_hDC, m_hRC,m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_LINE_TAN2TAN:
			m_pCreateDraw = new CCreateLine_Tan2Tan(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_LINE_PT_TAN:
			m_pCreateDraw = new CCreateLine_Point2Tan(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_LINE:
			m_pCreateDraw = new CCreateLine(m_pWnd,m_pDataArr,m_pView);
				break;
		case ID_DRAW_POINT:	m_pCreateDraw = new CCreatePoint(m_pWnd,m_pDataArr,m_pView,MODE_ABS);	break;
		case ID_DRAW_POINT_INC:	m_pCreateDraw = new CCreatePoint(m_pWnd,m_pDataArr,m_pView,MODE_INC);	break;
		case ID_DRAW_POINT_MID:	m_pCreateDraw = new CCreatePoint(m_pWnd,m_pDataArr,m_pView,MODE_MID);	break;
		case ID_DRAW_POINT_PER:	m_pCreateDraw = new CCreatePoint(m_pWnd,m_pDataArr,m_pView,MODE_PER);	break;
		case ID_DRAW_POINT_CEN:	m_pCreateDraw = new CCreatePoint(m_pWnd,m_pDataArr,m_pView,MODE_CIR);	break;
		case ID_SPLINE2ARC:
			m_pCreateDraw = new CCreateSpline2Arc(m_pWnd,m_pDataArr);break;
		case ID_DRAW_LINE_EXT:
			m_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_LINE_HORI:
			m_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView,TYPE_HORI);break;
		case ID_DRAW_LINE_VERT:
			m_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView,TYPE_VERT);break;
		case ID_DRAW_LINE_ANGLE:
			m_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView,TYPE_ANGLE);break;
		case ID_DRAW_LINE_PERPEN_FULL:
			m_pCreateDraw = new CCreatePerpendicular_Full(m_pWnd,m_pDataArr,m_pView,TYPE_NORMAL);break;
		case ID_DRAW_LINE_PERPEN:
			m_pCreateDraw = new CCreatePerpendicular(m_pWnd,m_pDataArr,m_pView,TYPE_NORMAL);break;
//			m_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView,TYPE_NORMAL);break;
		case ID_DRAW_LINE_NOR:
			m_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView,TYPE_PERPEN);break;
		case ID_DRAW_LINE_MIDDLE:
			m_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView,TYPE_MIDDLE);break;
		case ID_DRAW_LINE_ROTATE:
			m_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView,TYPE_ROTATE);break;
		case ID_DRAW_LINE_ANGLE_TAN:
			m_pCreateDraw = new CCreateLineAngle_Tan(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_LINE_ANGLE_TAN_ST:
			m_pCreateDraw = new CCreateLineAngle_Tan_St(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_CIR_CEN:
			m_pCreateDraw = new CCreateCircle(m_pWnd,m_pDataArr,m_pView,CIR_CEN);break;
		case ID_DRAW_CIR_3P:
			m_pCreateDraw = new CCreateCircle(m_pWnd,m_pDataArr,m_pView,CIR_3P);break;
		case ID_DRAW_CIR_3TAN:
			m_pCreateDraw = new CCreateCircleTangent(m_pWnd,m_pDataArr,m_pView,CIR_3P_TAN);break;
		case ID_DRAW_TAN_ON:
			m_pCreateDraw = new CCreateTangent_On(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_1P_TAN:
			m_pCreateDraw = new CCreateCircle_Tagent(m_pWnd,m_pDataArr,m_pView);break;
//			m_pCreateDraw = new CCreateArc_TanTanRad(m_pWnd,m_pDataArr,m_pView);break;
			
		case ID_DRAW_ARC_CEN: 
			m_pCreateDraw = new CCreateArc(m_pWnd,m_pDataArr,m_pView,ARC_CEN);break;
		case ID_DRAW_ARC_3P: 
			m_pCreateDraw = new CCreateArc(m_pWnd,m_pDataArr,m_pView,ARC_3P);break;
		case ID_DRAW_ARC_2PR: 
			m_pCreateDraw = new CCreateArc_Point_Rad_Tan(m_pWnd,m_pDataArr,m_pView,ARC_2PR);break;
		case ID_DRAW_ARC_2PR_TAN:
			m_pCreateDraw = new CCreateArc_TanTanRad(m_pWnd,m_pDataArr,m_pView,ARC_2PR_TAN);break;
		case ID_DRAW_ARC_PR_TAN: 
			m_pCreateDraw = new CCreateArc_Tagent(m_pWnd,m_pDataArr,m_pView);break;
//			m_pCreateDraw = new CCreateArc_Point_Rad_Tan(m_pWnd,m_pDataArr,m_pView,ARC_PTAN_R);break;
		case ID_DRAW_RECT:
			m_pCreateDraw = new CCreateRectangle_Center(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_RECT2:
			m_pCreateDraw = new CCreateRectangle(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_TEXT:
			m_pCreateDraw = new CCreateText(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_ELLIPSE:
			m_pCreateDraw = new CCreateEllipse(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_JANG_TAN:
			m_pCreateDraw = new CCreateJanggongTangent(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_JANG_INT:
			m_pCreateDraw = new CCreateJanggongInt_Lift(m_pWnd,m_pDataArr,m_pView,MY_JANG_INT);break;
		case ID_DRAW_SPLINE_FIT:
			m_pCreateDraw = new CCreateSpline(m_pWnd,m_pDataArr,m_pView,MODE_FIT);break;
		case ID_DRAW_SPLINE_CTRL:
			m_pCreateDraw = new CCreateSpline(m_pWnd,m_pDataArr,m_pView,MODE_CTRL);break;
		case ID_DRAW_LIFT:
			m_pCreateDraw = new CCreateJanggongInt_Lift(m_pWnd,m_pDataArr,m_pView,MY_JANG_LIFT);break;
		case ID_DRAW_PLOYGON:
			m_pCreateDraw = new CCreatePolygonCircle(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_EJECTE:
			m_pCreateDraw = new CPLineBySection(m_pWnd,m_pDataArr,m_pView);break;
//		case ID_DRAW_EXPLODE:
//			m_pCreateDraw = new CEdit_Explode(m_pWnd,m_pDataArr,m_pView);break;
/*		case ID_PLANAR_FG_CONE:
			m_pCreateDraw = new CCreatePlabar_Fg_Cone(m_pWnd,m_pDataArr,m_pView,UNFOLD_CONE);
			break;
		case ID_PLANAR_FG_ELLIPSE:
			m_pCreateDraw = new CCreatePlabar_Fg_Cone(m_pWnd,m_pDataArr,m_pView,UNFOLD_ELLIPSE);
//			m_pCreateDraw = new CCreateUnFold_Fg_PolyGon(m_pWnd,m_pDataArr,m_pView);
			break;
		case ID_PLANAR_FG_POLYGON:
//			m_pCreateDraw = new CCreatePlabar_Fg_Cone(m_pWnd,m_pDataArr,m_pView);
			m_pCreateDraw = new CCreateUnFold_Fg_PolyGon(m_pWnd,m_pDataArr,m_pView);
			break;
*/
		case ID_SUPER_GEAR:
			m_pCreateDraw = new CCreateGear(m_hDC, m_hRC,m_pWnd,m_pDataArr,m_pView);break;
		default: m_noCreateno = -1;break;
	}
	if(GetCreateDraw())
		GetCreateDraw()->SetContext(m_hDC, m_hRC);

}

bool CGLView::ToolSnapHotKey(UINT nID)
{
	int nsnap = m_pView->snap &  0xffff;
	m_pView->snap &=  0xffff0000;
	if(nsnap != nID)
		m_pView->snap |= nID;
#if 0
	/*	if(nID == 1)
		m_pView->snap = FIND_NONE;
	else
	{
		m_pView->snap =  nID;
	}
*/
 
	if(nID == 0)
		m_pView->snap = 0;
	else
	{
/*		switch(nID)
		{
			case FIND_END:
			case FIND_MID:
			case FIND_CEN:
			{
				m_pView->snap &=  (FIND_END | FIND_MID | FIND_CEN);
			}break;
			case FIND_TAN:
			case FIND_INT:
			case FIND_PER:
			case FIND_QRT:
			case FIND_NEAR:
			{
//				m_pView->snap &=  (FIND_TAN | FIND_INT | FIND_PER | FIND_QRT | FIND_NEAR);
				m_pView->snap =  0;
			}break;
		}
*/
		m_pView->snap ^=  nID;
	}
#endif
	return true;
}
void CGLView::ToolSnap(UINT nID)
{
	int n = nID - ID_SNAP_END;
	n = 1 << n;
/*
	if(n != 0)
		n = 1 << n;
	else
		n = 1;
*/
	ToolSnapHotKey(n);
}

void CGLView::ToolItemMask(UINT nID)
{
	if(GetCreateDraw())
		GetCreateDraw()->SetItemMaskUI();
}

void CGLView::ToolMode(UINT nID)
{
	int n = nID - ID_MODE_SNAP;
	n = 1 << n;
/*
	if(n != 0)
		n = 1 << n;
	else
		n = 1;
*/
	ToolSnapHotKey(n);
}


void CGLView::ToolSelect(UINT nID)
{
	if(GetCreateDraw())
	{
		GetCreateDraw()->ExecSelectMode(nID);
/*		switch(nID)
		{
			case ID_SEL_OVERLAP:
			{
				g_pDArray->FindDuplicateItem();
			}break;
			default:GetCreateDraw()->SetSelectMode(nID - ID_SEL_CLICK);break;
		}
		*/
//		GetCreateDraw()->SetContext(m_hDC, m_hRC);
	}
}

void CGLView::ToolIni_Hide(UINT nID)
{
	m_noCreateno = nID;
	if(GetCreateDraw())
		GetCreateDraw()->SetContext(m_hDC, m_hRC);
}

void CGLView::ToolMisc(UINT nID)
{
	m_noCreateno = nID;
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	if((nID != ID_ZOOM_WINDOW) && (nID != ID_ZOOM_EXT))
		RemoveCreateDraw();
	switch(nID)
	{
		case ID_DNC:
		{
			CSerialDlg dlg;
			dlg.DoModal();
		}break;
		case ID_ZOOM_WINDOW:
		{
			CString str= _T("**Zoom Window");
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_21,NULL);
			SetZoomFlag(true);
		}break;
		case ID_ZOOM_PRE:
		{
			CString str;
			str = _T("**Zoom Previous");
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			ZoomPrevious();
		}break;
		case ID_ZOOM_EXT:
		{
			CString str;
			str = _T("**Zoom Extend");
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			ZoomExtend();
		}break;
		case ID_SUM_LENGTH:
			m_pCreateDraw = new CCalculateLength(m_pWnd,m_pDataArr);break;
//		case ID_SUM_LENGTH_CL:
//			m_pCreateDraw = new CCutLength(m_pWnd,m_pDataArr);break;
		case ID_MISC_DEL:
			m_pCreateDraw = new CDeleteElement(m_pWnd,m_pDataArr);break;
//			m_pCreateDraw = new CRemoveElement(m_pWnd,m_pDataArr);break;
		case ID_MISC_INFO:
			m_pCreateDraw = new CElementInfo(m_pWnd,m_pDataArr);break;
	  case ID_MISC_ORG:
		{
			m_pCreateDraw = new CSetOriginPoint(m_pWnd,m_pDataArr);
		}break;
		case ID_CHANGE_COLOR:
			{
				m_pCreateDraw = new CChangeProperty_Entity(m_pWnd,m_pDataArr,_PRT_COLOR);
				((CChangeProperty_Entity*)m_pCreateDraw)->LoadDlg();
//			m_pCreateDraw = new CChangeDrawProperty(m_pWnd,m_pDataArr,_PRT_COLOR);
//			m_pCreateDraw = new CChangeColor(m_pWnd,m_pDataArr);
			}break;
		case ID_CHANGE_LTYPE:
		{
				m_pCreateDraw = new CChangeLineType(m_pWnd,m_pDataArr);
//			m_pCreateDraw = new CChangeProperty_Entity(m_pWnd,m_pDataArr,_PRT_LTYPE);
//			((CChangeProperty_Entity*)m_pCreateDraw)->LoadDlg();
		}break;
		case ID_CHANGE_LAYER:
		{
				m_pCreateDraw = new CChangeLayer(m_pWnd,m_pDataArr);
//			m_pCreateDraw = new CChangeProperty_Entity(m_pWnd,m_pDataArr,_PRT_LAYER);
//			((CChangeProperty_Entity*)m_pCreateDraw)->LoadDlg();
		}break;
		case ID_CHANGE_DIA:m_pCreateDraw = new CChangeCircle_Property(m_pWnd,m_pDataArr,_CIR_RAD);break;
		case ID_CHANGE_CIR_COL:m_pCreateDraw = new CChangeCircle_Property(m_pWnd,m_pDataArr,_CIR_COL);break;
		case ID_CHANGE_ELE_PRO:m_pCreateDraw = new CExChangeProperty(m_pWnd,m_pDataArr);break;
		case ID_DIVIDE:
			m_pCreateDraw = new CMeasureLength(m_pWnd,m_pDataArr);break;
		case ID_LENGTH:
			m_pCreateDraw = new CMeasureLineLength(m_pWnd,m_pDataArr);break;
	}
	if(GetCreateDraw())
		GetCreateDraw()->SetContext(m_hDC, m_hRC);
}
void CGLView::ClipPaste(CPtrList * pClipBoard)
{
	m_noCreateno = ID_EDIT_PASTE;
	RemoveCreateDraw();
	m_pCreateDraw = new CCreate_Clip_Paste(m_pWnd,m_pDataArr,pClipBoard);
	if(GetCreateDraw())
		GetCreateDraw()->SetContext(m_hDC, m_hRC);
}

void CGLView::ClipCopy(CPtrList * pClipBoard)
{
	m_noCreateno = ID_EDIT_COPY;////
	RemoveCreateDraw();
	m_pCreateDraw = new CCreate_Clip_Copy(m_pWnd,m_pDataArr,pClipBoard);
//	m_pCreateDraw = new CCreate_Clip_Copy(m_pWnd,m_pDataArr,_COPY,true);
	if(GetCreateDraw())
		GetCreateDraw()->SetContext(m_hDC, m_hRC);
}
void CGLView::ToolEdit(UINT nID)
{
	m_noCreateno = nID;
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_EDIT_DUPLICATE:
			m_pCreateDraw = new CCreateEdit_Copy(m_pWnd,m_pDataArr,_COPY,true);break;
		case ID_EDIT_MOVE:
			m_pCreateDraw = new CCreateEdit_Copy(m_pWnd,m_pDataArr,_COPY,false);break;
		case ID_EDIT_MIRROR:
			m_pCreateDraw = new CCreateEdit_Mirror(m_pWnd,m_pDataArr,_MIRROR,true);break;
		case ID_EDIT_ROTATE:
			m_pCreateDraw = new CCreateEdit_Rotate(m_pWnd,m_pDataArr,_ROTATE,true);break;
		case ID_EDIT_SCALE:
			m_pCreateDraw = new CCreateEdit_Scale(m_pWnd,m_pDataArr,_SCALE,true);break;
		case ID_EDIT_ARR_RECT:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_RECT);break;
		case ID_EDIT_ARR_POLAR:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_POLAR);break;
		case ID_EDIT_ARR_ANGLE:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_ANGLE);break;
		case ID_BLOCKINS:
			m_pCreateDraw = new CCreateBlockInsert(m_pWnd,m_pDataArr,m_pView); break;
		case ID_BLOCK:
			m_pCreateDraw = new CCreateBlock(m_pWnd,m_pDataArr,m_pView);   break;
		case ID_EDIT_MAGNETIC_COPY:
			m_pCreateDraw = new CMagneticCopy(m_pWnd,m_pDataArr);   break;
		case ID_EDIT_MAGNETIC_VERIFY:
			m_pCreateDraw = new CMagneticVerify(m_pWnd,m_pDataArr);   break;
		case ID_HIDE_EMT:
		{
/*			m_pWnd->SetCapture();
			UINT id = MY_DIM | MY_TEXT;
			UINT mask,mbtm,mtop;
			mbtm = mtop = g_GetDrawItemMask();
			mbtm &= 0xffff;
			mtop >>=  16;
			mtop ^= id;
			mtop <<= 16;
			g_GetDrawItemMask() = mtop | mbtm;
			m_pDataArr->GetDoc()->UpdateAllViews(NULL);
			ReleaseCapture();
*/
			m_pCreateDraw = new CHiddenDimText(m_pWnd,m_pDataArr);break;
		}break;
	}
	if(GetCreateDraw())
		GetCreateDraw()->SetContext(m_hDC, m_hRC);
}

void CGLView::ToolDim(UINT nID)
{
	m_noCreateno = nID;
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_DIM_LINER:
			m_pCreateDraw = new CCreateDimLiner(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DIM_HORI:
			m_pCreateDraw = new CCreateDimHori(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DIM_RAD:
			m_pCreateDraw = new CCreateDimDiameter(m_pWnd,m_pDataArr,m_pView);
			((CCreateDimDiameter*)m_pCreateDraw)->SetCircleMode(1);
			break;
		case ID_DIM_ALIGNED:
			m_pCreateDraw = new CCreateDimAligned(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DIM_POINT:
			m_pCreateDraw = new CCreateDimPosition(m_pWnd,m_pDataArr,m_pView);
			break;
		case ID_DIM_ANGLE:
			m_pCreateDraw = new CCreateDimAngle(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DIM_DIA:
			m_pCreateDraw = new CCreateDimDiameter(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DIM_ARCLENGTH:
		{
		}break;
		case	ID_DIM_SET:
		{
			int no = m_pDataArr->GetViewProperty()->layer;
			CDrawLinkProperty * parr = m_pDataArr->GetAt(no,true);
			CDimSetDlg dlg(parr);
			if(dlg.DoModal() == IDOK)
			{
				double tmp;
				tmp = dlg.m_dHgt;
				g_SetHeightDim(tmp);
				parr->SetDimTextHeight(tmp);
				tmp = dlg.m_dScale;
				g_SetDimScale(tmp);
				parr->SetDimScaleSize(tmp);
			}
		}break;
		case	ID_DIM_UPDATE:
			m_pCreateDraw = new CDimAUpdate(m_pWnd,m_pDataArr,m_pView);break;
	}
	if(GetCreateDraw())
		GetCreateDraw()->SetContext(m_hDC, m_hRC);
}
void CGLView::ToolTrim(UINT nID)
{
	m_noCreateno = nID;
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_EDIT_BREAK:
			m_pCreateDraw = new CCreateBreak(m_pWnd,m_pDataArr,CCreateBreak::BREAK_BOTH);break;
		case ID_EDIT_BREAK_2:
			m_pCreateDraw = new CCreateBreak(m_pWnd,m_pDataArr,CCreateBreak::BREAK_DETAIL);break;
		case ID_EDIT_EXTEND2:
			m_pCreateDraw = new CCreateExtendMulty(m_pWnd,m_pDataArr);break;
		case ID_EDIT_EXTEND:
			m_pCreateDraw = new CCreateExtend(m_pWnd,m_pDataArr);break;
		case ID_EDIT_ARC2CIR:
			m_pCreateDraw = new CCreateArc2Circle(m_pWnd,m_pDataArr);break;
		case ID_EDIT_ROUND:
			m_pCreateDraw = new CCreateFillet(m_pWnd,m_pDataArr,_ROUND);break;
		case ID_EDIT_FILLET:
			m_pCreateDraw = new CCreateFillet(m_pWnd,m_pDataArr,_FILLET);break;
		case ID_EDIT_LOOPARC:
			m_pCreateDraw = new CCreateLoopArc(m_pWnd,m_pDataArr);break;
		case ID_EDIT_FIL_ADJUST:
			m_pCreateDraw = new CCreateFillet_Adjust(m_pWnd,m_pDataArr,_FILLET);break;
		case ID_TRIM_BOTH:
			m_pCreateDraw = new CCreateFillet(m_pWnd,m_pDataArr,_JOIN);break;
		case ID_TRIM_BOTH_CONTINUE:
			m_pCreateDraw = new CCreateFillet(m_pWnd,m_pDataArr,_JOIN_CONTINUE);break;
		case ID_OFFSET_POLY:
			m_pCreateDraw = new CCreateOffsetPoly(m_pWnd,m_pDataArr,TYPE_CORNER_SHARP);break;
		case ID_OFFSET_POLY_REMOVE:
			m_pCreateDraw = new CCreateOffsetPoly(m_pWnd,m_pDataArr,TYPE_CORNER_ARC);break;
		case ID_EDIT_OFFSET:
			m_pCreateDraw = new CCreateOffset(m_pWnd,m_pDataArr);break;
		case ID_EDIT_OFFSET_PT:
			m_pCreateDraw = new CCreateOffset_byPoint(m_pWnd,m_pDataArr);break;
		case ID_EDIT_CHAMFER:
			m_pCreateDraw = new CCreateChamfer(m_pWnd,m_pDataArr);break;
		case ID_EDIT_JOIN:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_JOIN);break;
		case ID_EDIT_TEXT:	
			m_pCreateDraw = new CCreateText(m_pWnd,m_pDataArr,m_pView,MODE_TEXT_MODEFY);break;
		case ID_TRIM_ONE:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_ONE);break;
		case ID_TRIM_TWO:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_TWO);break;
		case ID_TRIM_OUT:	
			m_pCreateDraw = new CCreateTrimMulty(m_pWnd,m_pDataArr,TRIM_OUT);break;
		case ID_TRIM_IN:	
			m_pCreateDraw = new CCreateTrimMulty(m_pWnd,m_pDataArr,TRIM_IN);break;
		case ID_TRIM_REMAIN:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_IN_REMAIN);break;
		case ID_TRIM_COPY:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_COPY);break;
		case ID_EDIT_QUADRANT:
			m_pCreateDraw = new CCreateQuadrant(m_pWnd,m_pDataArr);break;
		case ID_EDIT_PEDIT:
			m_pCreateDraw = new CCreatePolyEdit(m_pWnd,m_pDataArr);break;
		case ID_EDIT_POLY2CIR:
			m_pCreateDraw = new CPolyLine2Circle(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DIVIDE_N:
			m_pCreateDraw = new CEditDivide(m_pWnd,m_pDataArr);break;
		case ID_DRAW_EXPLODE:
			m_pCreateDraw = new CEdit_Explode(m_pWnd,m_pDataArr,m_pView);break;
	}
	if(GetCreateDraw())
		GetCreateDraw()->SetContext(m_hDC, m_hRC);
}

void CGLView::ToolWireInsert(UINT nID)
{
#ifdef _WIRE_
 	m_noCreateno = nID;
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	RemoveCreateDraw();
TRACE("CMyView::OnToolWireInsert ID = %u \n",nID);
	switch(nID)
	{
		case ID_W_CHANGE_BREAK:
			m_pCreateWire = new CClChangeBreakType();break;
		case ID_W_INSERT_MANUAL:
			m_pCreateWire = new CClInsertCommand();break;
		case ID_W_INSERT_ELE:
			m_pCreateWire = new CClInsert(INS_ELE);break;
		case ID_W_INSERT_BLOCK:
			m_pCreateWire = new CClInsert(INS_BLOCK);break;
		case ID_W_INSERT_BLOCK_4AXIS:
			m_pCreateWire = new CClInsert_Main();break;
		case ID_W_INSERT_BLOCK_CMD:
			m_pCreateWire = new CClInsert(INS_BLOCK_CMD);break;
		case ID_W_OFFSET:
			m_pCreateWire = new CPlotCutStartPoints();break;
		case ID_W_INS_TRY:
			m_pCreateWire = new CCreateCornerCtrl();break;
		case ID_W_SPLIT_PUNCH:
			m_pCreateWire = new CClInsertPunchLead();break;
		case ID_W_INS_RAPID:
			m_pCreateWire = new CCl_InsertRapidPoint();break;
		case ID_W_SQC_CHANGE_BRIDGE:
			m_pCreateWire = new CCl_Exchange_Bridge();break;
	}
#endif
}

void CGLView::ToolWireModify(UINT nID)
{
 	m_noCreateno = nID;
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	RemoveCreateDraw();
TRACE("CMyView::OnToolWireModify ID = %u \n",nID);
	switch(nID)
	{
		case ID_W_MODI_REVERSE:m_pCreateWire = new CReversePath(0);break;
		case ID_W_MODI_LEAD:m_pCreateWire = new CChangeLeadPoint();break;
		case ID_RESET_ST_POINT:m_pCreateWire = new CChangeStartPoint();break;
		case ID_W_MODI_COPY: m_pCreateWire = new CCl_Copy_Property();break;
		case ID_W_MODI_END: m_pCreateWire = new CClModifyProperty(WM_MODI_END);break;
		case ID_W_MODI_SEQUENCE:m_pCreateWire = new CClModifyProperty(WM_MODI_SQC);break;
		case ID_W_MODI_CHG:m_pCreateWire = new CClModifyProperty(WM_MODI_CHG);break;
		case ID_W_MODI_INS:m_pCreateWire = new CCreateToolMultyCopy(MULTI_COPY);break;
		case ID_W_MODI_RAPID2LINE:
		{
			m_pCreateWire = new CRapid2Line();
			if(((CRapid2Line*)m_pCreateWire)->LoadDlg() == false)
			{
				RemoveCreateDraw();
			}
		}break;
		case ID_W_MODI_ROTATE:
			m_pCreateWire = new CCreateToolMultyCopy(MULTI_ROTATE);break;
//		case ID_BOX_ARRAY:m_pCreateDraw = new CCreateToolMultyCopy(m_pWnd,m_pDataArr,BOX_ARRAY);break;
		case ID_W_MODI_ARRAY:
			m_pCreateWire = new CCreateToolMultyCopy(MULTI_ARRAY);break;
		case ID_W_MODI_POLAR:
			m_pCreateWire = new CCreateToolMultyCopy(MULTI_ARRAY_POLAR);break;
		case ID_W_MODI_LINE2RAPID:
			m_pCreateWire = new CChangePropertyRapid();break;
	}
}

void CGLView::ToolWireEdit(UINT nID)
{
 	m_noCreateno = nID;
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_WIRE_CLEARALL:m_pCreateWire = new CCutDelete(WIRE_CLEARALL);break;
		case ID_DELETE_CL:m_pCreateWire = new CCutDelete();break;
		case ID_W_REMOVEAT:m_pCreateWire = new CCutDeleteElement();break;
		case ID_DELETE_CL_ZOOM:m_pCreateWire = new CCl_Delete();break;
		case ID_SHOWNO_CLELEMENT:
		{	
			BOOL rt = m_pDataArr->IsCl_Visible(); 
			rt ^= 1;
			m_pDataArr->SetCl_Visible(rt);
			CString str = (rt == TRUE) ? _T("Toggled On") : _T("Toggled Off");
//			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)str.GetBuffer());
			SendMessageCommand(WM_USER_MESSAGE_INFO,MSG_DONE,(PVOID)(LPCTSTR)&str);
			::SendMessage(m_HwndView, MSG_COMMAND_STR,MSG_COMMAND_STR, (LPARAM)&str);
			::SendMessage(m_HwndView, WM_USER_RULER, EMT_REDRAW, NULL);
		}
		break;
		case ID_DEL_CL_ORIGIN:
		{
			m_pCreateWire = new CClDelete_Main();break;
		}break;
	}
}

void CGLView::ToolTrace(UINT nID)
{
 	m_noCreateno = nID;
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_TRACE_INFOR: 
			m_pCreateWire = new CClTraceInformation_2();break;
		case ID_CUT_TRACE: 
			m_pCreateWire = new CCreateWireTrace();break;
		case ID_W_INSERT_TRACE:
			m_pCreateWire = new CTraceInsert_Pitch(FALSE);break;
		case ID_W_INSERT_PART:
			m_pCreateWire = new CTraceInsert_Part(FALSE);break;
	}
}

void CGLView::ToolWire(UINT nID)
{
 	m_noCreateno = nID;
	::SendMessage(m_HwndView,WM_USER_RULER,SEND_COMMAND,(LPARAM)&m_noCreateno);
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_REGEN_DRAW:
		{
			m_pDataArr->MoveDXF_Recovery();
			m_pDataArr->ReGenerateElement();
			ZoomExtend();
		}break;
		case ID_REGEN_CL:
			m_pDataArr->ReGenerate();
			Draw();
		break;
		case ID_DATABASE:
		{
			CDataBaseDlg dlg(m_pDataArr);
			dlg.DoModal();
		}break;
		case ID_WIRE_OPEN:
		{
			CWinApp *pApp = AfxGetApp();
//			CString ext = pApp->GetProfileString(_T("DIRECTORY"), _T("EXTENTION"), _T(".nc?"));
			CString ext = _T(".nc");
			CString str,s1,s2,s3,s4;
			s1 = _T("NC Files(*")+ext+_T(")|*");
			s2 = _T("|NC files(*.ncM)|*.ncM|NC files(*.ncF)|*.ncF|NC files(*.nc?)|*.nc?|Agie files(*.geo)|*.geo|Job files(*.job)|*.job|Drill files(*.drl)|*.drl|ISO files(Charmill)(*.iso)|*.iso|command files(Charmill)(*.cmd)|*.cmd|post files(*.pst)|*.pst|header files(*.hed)|*.hed|Lib. files(*.lib)|*.lib|All files(*.*)|*.*||");
			str.Format(_T("%s%s%s"),s1,ext,s2);
			CString strFile = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
			CString strDir = pApp->GetProfileString(_T("DIRECTORY"), _T("CURRENTDIR_NC"), _T("c:\\"));

			CFileDialog dlg(TRUE, ext, strDir+strFile,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
			if(dlg.DoModal()==IDOK)
			{
#ifdef _DEBUG
				CTabEditDlg Tabdlg(AfxGetMainWnd());
				Tabdlg.AddFile(dlg.GetPathName());
				Tabdlg.DoModal();
#else
				ShellExecute(NULL, _T("open"), _T("notepad.exe"), dlg.GetPathName(), NULL, SW_SHOW);
#endif
/*
				str = _T("NotePad.exe ")+dlg.GetPathName();
//				str = _T("__cpy__.exe ")+dlg.GetPathName()+ _T(" 0");
				USES_CONVERSION;
				WinExec(T2A(str),SW_SHOW);
//				ShellExcute(
//				WinExec((_T("NotePad.exe ")+str,SW_SHOW);
*/
			}
		}break;
		case ID_NC_TRACE:
		{
			CString str =_T("NC Files (*.nc;*.nc?)|*.nc;*.nc?|PRT Files (*.prt)|*.prt|Exellon Files (*.nc)|*.nc|Mill Files (*.nc)|*.nc|Drill Files (*.nc,*.drl)|*.nc;*.drl|Syntonic Files (*.nc,*.drl)|*.nc;*.drl|ISO Files (*.iso)|*.iso|GEO Files (*.geo)|*.geo|All Files (*.*)|*.*||");
			CString extention = _T(".nc?");

			CWinApp *pApp = AfxGetApp();
			CString strFile = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
			CString strDir = pApp->GetProfileString(_T("DIRECTORY"), _T("CURRENTDIR_NC"), _T("c:\\"));
/*			CMyFileDialog dlg(
					TRUE,                                   // 1. 열기 다이얼로그
					extention,                              // 2. 기본 확장자
					strDir + strFile,                       // 3. 초기 파일명  ← 여기로 이동
					OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, // 4. 플래그
					str,                                    // 5. 필터 문자열
					NULL                                    // 6. 부모 윈도우
			);
*/
			CPreviewFileDlg dlg(TRUE, extention, strDir+strFile,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
			dlg.m_ofn.lpstrTitle = TEXT("EMT File Open");	
			if(dlg.DoModal()==IDOK)
			{
				CString ncpath = dlg.GetPathName();
				CNC_Trace * pTrace = new CNC_Trace(&ncpath,dlg.m_bLaySplit<<1|dlg.m_bAllView,MODE_PIERCING);
				m_pCreateWire = pTrace;

				::SendMessage(m_HwndView, WM_USER_RULER, EMT_NC_LIST_FILL, (LPARAM)pTrace->GetTraceHead());
				::SendMessage(m_HwndView, WM_USER_RULER, EMT_NC_LIST_TITLE, (LPARAM)(LPCTSTR)ncpath);
			}
		}break;
//		case ID_MACRO_SIMULATE:
//			m_pCreateWire = new CSimulator();break;
		case ID_CUT_AUTO:
			m_pCreateWire = new CCreateWireAuto();break;
		case ID_SUPER_NC:
		{
			m_pCreateWire = new CPoint_Circle2DXF();
//			((CPoint_Circle2DXF*)m_pCreateWire)->SetFileName();
		}break;
		case ID_CUT_4AXIS:
			m_pCreateWire = new CCreate4Axis();break;
		case ID_WIRE_INFOR_SUMMARY:
			m_pCreateWire = new CWireInforSummary();break;
		case ID_ELE_PROPERTY_CHANGE:
			m_pCreateWire = new CCutPropertyChange_Indi();break;
		case ID_W_PROPERTY_LIST:
			m_pCreateWire = new CClTraceInformation();
			break;
		case ID_HARD2USB:
			CopyHard2USB();break;
		case ID_W_LINK_START_UCS:
			m_pCreateWire = new CSetLinkOriginPoint_UCS();break;
		case ID_W_LINK_START:
			{
			m_pCreateWire = new CSetLinkOriginPoint();
			}break;
		case ID_W_MODI_PROPERTY:
			m_pCreateWire = new CCutPropertyChange();break;
		case ID_WIRE_SAVE:
		{
			m_pCreateWire = new CPostProcessor(WIRE_SAVE);
			CString szdefault = AfxGetApp()->GetProfileString(_T("POST"), _T("MachName"),_T("mycam"));
			((CPostProcessor*)m_pCreateWire)->SetMachine(m_HwndView,szdefault);

/*			m_pCreateWire = new CDefineMachine();
			BOOL rt;
			rt = ((CDefineMachine*)m_pCreateWire)->SetMode(WIRE_SAVE);
			if(rt == TRUE)
			{
				RemoveCreateDraw();
				if(g_isShowInfor() == TRUE)
				{
					delete m_pCreateWire;
					m_pCreateWire = NULL;
					m_pCreateWire = new CWireInforSummary();
				}
			}
			else

				RemoveCreateDraw();
*/
		}break;
		case ID_WIRE_MACH_SET:
		{
			m_pCreateWire = new CDefineMachine(WIRE_MACH_SET);
		}break;
		case ID_CUT_CLOSE_COLOR:
			m_pCreateWire = new CCreateWireOpenCut();break;
		case ID_CUT_4AXIS_O:
			m_pCreateWire = new CCreateWireOpenCut(AXIS_4_O);break;
		case ID_CUT_4AXIS_C:
			m_pCreateWire = new CCreateWireClose(AXIS_4_C);break;
		case ID_W_AUTOZOOM:m_pCreateWire = 	new CCl_AutoZOOMIN();break;
		case ID_CUT_CLOSE:
		{
			m_pCreateWire = new CCreateWireClose(FILE_CUT);
		}break;
		case ID_CUT_CLOSE_COPY:
		{
//			m_pCreateWire = new CCreateWireClose(COPY_CUT);
		}break;
		case ID_COLOR_SET:
		{
			CWireColorCnd dlg(g_GetWireColorData(),g_GetIniArray());
			if(dlg.DoModal() ==  IDOK)
			{
			}
		}break;
		case ID_OFFSET_DATA:
		{
			COffsetDataDlg dlg(g_GetOffsetData(),FALSE);
			if(dlg.DoModal() ==  IDOK)
			{
			}
		}break;
		case ID_OFFSET_ON_OFF:
		{
			BOOL bon = g_isDrawOffset_CL();
			bon ^= 1;
			g_SetDrawOffset_CL(bon);
			SendMessageCommand(MSG_INFO,IDS_MESSAGE_140+bon,NULL);
			Draw();
		}break;
		case ID_CUT_OPEN_PER:
		{
			m_pCreateWire = new CCreateWireClose(CUT_OPEN_PER);
		}break;
	}
}

void CGLView::ExecCutSummary()
{
	if(g_isShowInfor() == TRUE)
	{
		m_pCreateWire = new CWireInforSummary();
	}
}

void CGLView::CopyHard2USB()
{
			CWinApp *pApp = AfxGetApp();
//			CString ext = pApp->GetProfileString(_T("DIRECTORY"), _T("EXTENTION"), _T(".nc?"));
			CString ext = _T(".nc");
			CString str,s1,s2,s3,s4,strFileList;
			s1 = _T("NC Files(*")+ext+_T(")|*");
			s2 = _T("|NC files(*.ncM)|*.ncM|NC files(*.ncF)|*.ncF|NC files(*.nc?)|*.nc?|Agie files(*.geo)|*.geo|Job files(*.job)|*.job|Drill files(*.drl)|*.drl|ISO files(Charmill)(*.iso)|*.iso|command files(Charmill)(*.cmd)|*.cmd|post files(*.pst)|*.pst|header files(*.hed)|*.hed|Lib. files(*.lib)|*.lib|All files(*.*)|*.*||");
			str.Format(_T("%s%s%s"),s1,ext,s2);
			CString strFile = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
			CString strDir = pApp->GetProfileString(_T("DIRECTORY"), _T("CURRENTDIR_NC"), _T("c:\\"));

/*
  CString strPreNetLinkDownPath = _T("d:\\aaa.exe");

  CString strNextNetLinkDownPath = _T("d:\\bbb.exe");   // C:\AAA\DDD 라는 폴더가 이미 있음.



	SHFILEOPSTRUCT	shfo;

	TCHAR	pszTo[1024] = {0,};        // 이렇게 따로 Buffer를 잡아서 처리해주지 않으면 이상하게 동작않함.

	TCHAR	pszFrom[1024] = {0,};

	TCHAR	pszTitle[MAX_PATH] = _T("파일이동");

	memset(pszTo, 0, sizeof(pszTo));

	memset(pszFrom, 0, sizeof(pszFrom));



	_tcscpy(pszTo, strNextNetLinkDownPath);

	_tcscpy(pszFrom, strPreNetLinkDownPath);



	ZeroMemory(&shfo, sizeof(shfo));

	if (AfxGetMainWnd() != NULL)
		shfo.hwnd = AfxGetMainWnd()->m_hWnd;
	else
		shfo.hwnd = NULL;



	shfo.wFunc = FO_COPY;            // Copy sample은 많은데, Move sample은 작더라

	shfo.lpszProgressTitle=pszTitle;

	shfo.pTo=pszTo;

	shfo.pFrom=pszFrom;

	shfo.fFlags=FOF_NOCONFIRMATION|FOF_NOCONFIRMMKDIR|FOF_SILENT|FOF_NO_UI|FOF_NOERRORUI; 



	int ret = SHFileOperation(&shfo);   // ret으로  동작의 성패를 보장할 수 없다.

*/

	CFileDialog dlg(TRUE, ext, strDir+strFile,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_ALLOWMULTISELECT,str,NULL );
			const int c_cMaxFiles = 400 /*선택할 파일 숫자*/ ;	// 메모리 부족현상으로 확장 안해주면 몇개 못씀
			const int c_cbBuffSize = (c_cMaxFiles * (MAX_PATH + 1)) + 1;
			dlg.GetOFN().lpstrFile = strFileList.GetBuffer(c_cbBuffSize);
			dlg.GetOFN().nMaxFile = c_cbBuffSize;

			if(dlg.DoModal()==IDOK)
			{
//				HWND m_hProgWnd;
//				CProgressDlg ProgDlg;
//				int		m_ProgPercent;
//				int		m_NewProgPercent;
				CString path,szdis;

/*				ProgDlg.Create(m_pDataArr->GetMainView());
				ProgDlg.SetRange(0, 100);
				m_hProgWnd = ProgDlg.m_hWnd;
				m_ProgPercent = 0;
				SendMessage(m_hProgWnd, WM_PROGRESS, m_ProgPercent, 0);
*/
				CString strTargetDir = pApp->GetProfileString(_T("DIRECTORY"), _T("COPYDIR"),_T("A:\\"));
				POSITION pos = dlg.GetStartPosition();
				while( NULL != pos )
				{
						path = dlg.GetNextPathName( pos );
						int i = path.ReverseFind('\\');
						CString strOut = path.Mid(i+1);
						CString strSrc = strTargetDir + _T("\\") + strOut;
						szdis.Format(_T("%s ==>> %s"),path,strSrc);
						SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&szdis);
						::CopyFile(path,strSrc,false); 
				}
				SendMessageCommand(MSG_DONE,-1,NULL);
			}
}

void CGLView::Redo()
{
	m_pDataArr->m_pUndo->glRedo(m_hDC,m_hRC,m_pView,m_pDataArr);
	m_pDataArr->SetRect(TRUE);
}
void CGLView::Undo()
{
	m_pDataArr->m_pUndo->glUndo(m_hDC,m_hRC,m_pView,m_pDataArr);
	m_pDataArr->SetRect(TRUE);
}
