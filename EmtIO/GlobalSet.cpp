#include "StdAfx.h"
#include "GlobalSet.h"
#include "..\Interface\VC\globalArr.h"
//#include "..\mydraw\globalset_draw.h"

CGlobalSet::CGlobalSet(void)
{
}


CGlobalSet::~CGlobalSet(void)
{
}

void CGlobalSet::IniSet()
{
//	emtio_gInitGlobalData();
	CWinApp *pApp = AfxGetApp();
	g_PostType = pApp->GetProfileInt(_T("POST"), _T("OUTPUT_TYPE"),0);

//	m_name_0 = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_1"),_T("none"));
//	m_name_1 = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_2"),_T("none"));
//	m_name_2 = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_3"),_T("none"));
//	m_name_3 = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_4"),_T("none"));
//	m_name_4 = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_5"),_T("none"));

}

void CGlobalSet::SaveReg()
{
//	emtio_gSave();
}

void CGlobalSet::Reset()
{
//	CGlobalSet_Draw drawset;
//	g_angAppCircle = g_Arr_Ini[ANGLE_CIRCLE];
}

CCreateDraw * CGlobalSet::CreateEntities(int mode)
{
	CCreateDraw * pCreateDraw=NULL;
	return pCreateDraw;
}

void CGlobalSet::SetHandleCommandWindow(HWND hwnd)
{
	g_hwndCommand = hwnd;
}

void CGlobalSet::SetDrawLinkArrar(CDrawLinkArray * pArr)
 {
	 g_pDArray = pArr;
}
void CGlobalSet::SetDrawView(CView * pView,CDC * pDC,HGLRC hglrc)
{
	g_pCWnd = pView;
	g_hdcView = g_pCWnd->GetDC()->GetSafeHdc();
	g_hglrc = hglrc;
	g_pDCBackGround = pDC;
}

void CGlobalSet::SetViewProperty(PVIEW  pView,HWND hWnd)
{
	g_pViewProperty = pView;
	g_hwnd_Gl_View = hWnd;
}

