#ifndef __GLOBAL__WIRE__
#define __GLOBAL__WIRE__

#pragma once
//#include "dll.h"   // ssdk
//#include "StdAfx.h"

#include "..\Interface\VC\drawingdef.h"
#include "..\Interface\VC\mydrawdef.h"
#include "..\Interface\VC\globalarr.h"
#include "..\Interface\VC\colors.h"

//#define SIZE_MAX_CHAR 10
#define SIZE_MAX_ARR 20
#define ROUNDING(x, dig)    (floor((x) * _Pow_int(10, dig) + 0.5f) / _Pow_int(10, dig));
//#include <ft2build.h>
//#include FT_FREETYPE_H

class CDrawLinkArray;
class CCreateWire;
class CWireSetInfor;

extern HINSTANCE g_hInstanceWire;
extern HDC g_hdcView;
extern HGLRC g_hglrc;
extern HWND g_hwnd_View;
extern HWND g_hwndCommand;
extern HMODULE g_hModMath;
extern HMODULE g_hModDraw;
extern CWnd * g_pCWnd;
extern CDrawLinkArray * g_pDArrayWire;
extern PVIEW g_pViewProperty;
extern CCreateWire * g_pCreateWire;
extern	int g_PostType;

extern void g_SendMessage_VIEW(int mode,PVOID pVoid = NULL);
extern void SendMessageCommand(int mode,int n,PVOID pVoid = NULL);
extern void WireTranslate(CString& s);
extern HWND  g_GetWireCommandWnd();
extern HWND  g_GetWireViewWnd();
extern CDrawLinkArray * g_GetArrayWire();
extern PVIEW g_GetViewProperty();
extern void g_RemoveTail_Str(CString & str);
extern void g_Double2Str(int no,double val,CString * str);

extern "C" __declspec(dllexport) 	void g_WireSetDrawLinkArrary(CDrawLinkArray * pArr);
extern "C" __declspec(dllexport) 	void g_WireSetDrawView(CView * pView,CDC * pDC,HGLRC hglrc);
extern "C" __declspec(dllexport) 	void g_WireSetViewProperty(PVIEW  pView,HWND hWnd,HWND hWndmsg);
extern "C" __declspec(dllexport) 	HDC g_GetViewHDC();
extern "C" __declspec(dllexport) 	HGLRC g_GetOpenGLHDC();

extern "C" __declspec(dllexport) int g_GetPostType();
extern "C" __declspec(dllexport) void g_SetPostType(int no);


typedef double (*lpfnproc1)(double,double);
typedef double (*lpfnproc5)(double);

extern lpfnproc1 g_wireGetTolerance;
extern lpfnproc5 g_wired2r;

/*
void CALLBACK OnTimer(HWND hwnd, UINT uMsg, UINT idEvent, DWORD dwTime)
{
  //  AfxMessageBox("»£√‚");
}


extern "C"__declspec(dllexport) void timerdll()
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
    ::SetTimer(g_hMsgWnd, 1, 2000, OnTimer);
}
*/
#endif //__GLOBAL__WIRE__
