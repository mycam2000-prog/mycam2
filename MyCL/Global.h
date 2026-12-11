#ifndef __GLOBAL__
#define __GLOBAL__

#pragma once
//#include "dll.h"   // ssdk

#include "..\Interface\VC\drawingdef.h"
#include "..\Interface\VC\mydrawdef.h"
#include "..\Interface\VC\globalarr.h"

#define SIZE_MAX_CHAR 10
#define SIZE_MAX_ARR 20
#define ROUNDING(x, dig)    (floor((x) * _Pow_int(10, dig) + 0.5f) / _Pow_int(10, dig));

class CDrawLinkArray;
class CCreateDraw;

extern HINSTANCE g_hInstanceEmt;
extern HDC g_hdcView;
extern HGLRC g_hglrc;
extern HWND g_hwnd_Gl_View;
extern HMODULE g_hModMath;
extern HMODULE g_hModDraw;
extern CWnd * g_pCWnd;
extern CDrawLinkArray * g_pDArray;
extern PVIEW g_pViewProperty;

extern void g_SendMessageGL_VIEW(int mode,PVOID pVoid = NULL);
extern "C" __declspec(dllexport) void g_SendMessageCommand(int mode,int n,PVOID pVoid);
extern "C" __declspec(dllexport) void g_RemoveTail_Str(CString & str);
//extern "C" __declspec(dllexport) void g_DoubleToStr(int no,double val,CString * str);

extern "C" __declspec(dllexport) 	void g_SetHandleCommandWindow(HWND hwnd);
extern "C" __declspec(dllexport) 	void g_SetDrawLinkArrary(CDrawLinkArray * pArr);
extern "C" __declspec(dllexport) 	void g_SetDrawView(CView * pView,CDC * pDC,HGLRC hglrc);
extern "C" __declspec(dllexport) 	void g_SetViewProperty(PVIEW  pView,HWND hWnd,HWND hWndmsg);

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
#endif //__GLOBAL__
