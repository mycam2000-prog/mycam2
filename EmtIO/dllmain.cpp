// dllmain.cpp : DLL의 초기화 루틴을 정의합니다.
//

#include "stdafx.h"
#include <afxwin.h>
#include <afxdllx.h>

#include "Global.h"
#include "Globalset.h"
#include <locale.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE EmtIODLL = { NULL, NULL };


//HWND g_hMsgWnd = NULL;
//BOOL CreateMsgWnd(HINSTANCE hInst, HWND *phWnd);
//LRESULT CALLBACK WndProc(HWND hWnd, UINT uiMsg, WPARAM wParam, LPARAM lParam);
/*
WNDPROC oldProc;
HWND hWnd = NULL;

LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch(message)
    {
        default: ;
    }
    return CallWindowProc(oldProc, hwnd, message, wParam, lParam);
}
*/
//BOOL CreateMsgWnd(HINSTANCE hInst, HWND *phWnd);
//LRESULT CALLBACK WndProc(HWND hWnd, UINT uiMsg, WPARAM wParam, LPARAM lParam);

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// lpReserved를 사용하는 경우 다음을 제거하십시오.
	UNREFERENCED_PARAMETER(lpReserved);

	switch(dwReason)
	{
		case DLL_PROCESS_ATTACH:
		{

			TRACE0("EmtIO.DLL을 초기화하고 있습니다.\n");
			_tsetlocale(LC_ALL, _T("korean")); 		
			// 확장 DLL을 한 번만 초기화합니다.
			if (!AfxInitExtensionModule(EmtIODLL, hInstance))
				return 0;

			// 이 DLL을 리소스 체인에 삽입합니다.
			// 참고: 이 확장 DLL이 MFC 응용 프로그램이
			//  아닌 ActiveX 컨트롤과 같은 MFC 기본 DLL에
			//  의해 명시적으로 링크되어 있는 경우에는
			//  DllMain에서 이 줄을 제거하고, 제거한 줄은 이 확장 DLL에서
			//  내보낸 별도의 함수에 추가합니다.
			//  그런 다음 이 확장 DLL을 사용하는 기본 DLL은
			//  해당 함수를 명시적으로 호출하여 이 확장 DLL을 추가해야 합니다.
			//  그렇지 않으면 CDynLinkLibrary 개체가
			//  기본 DLL의 리소스 체인에 추가되지 않으므로
			//  심각한 문제가 발생합니다.

			new CDynLinkLibrary(EmtIODLL);
			g_hInstanceEmt = hInstance;
//			CreateMsgWnd(g_hInstanceEmt, &g_hMsgWnd);
	#ifdef _DEBUG
		g_hModMath = LoadLibrary(_T("mymathd.dll"));
//		g_hModDraw = LoadLibrary(_T("mydrawd.dll"));
	#else
		g_hModMath = LoadLibrary(_T("mymath.dll"));
//		g_hModDraw = LoadLibrary(_T("mydraw.dll"));
	#endif
			if(g_hModMath)
			{
				g_dist =(lpfnprocdist)GetProcAddress(g_hModMath,"Dist");
				g_vector = (lpfnprocvector)GetProcAddress(g_hModMath,"Vector");
				g_polarRad = (lpfnprocpolar)GetProcAddress(g_hModMath,"PolarRad");
				g_DetectLine2In = (lpfnprocDetectLine2In)GetProcAddress(g_hModMath,"DetectLine2In");
				g_swap = (lpfnproc4)GetProcAddress(g_hModMath,"SwapPoint");//RotatePoint
				g_angbt = (lpfnproc2)GetProcAddress(g_hModMath,"angb");//RotatePoint
				g_d2r = (lpfnproc5)GetProcAddress(g_hModMath,"deg2rad");//RotatePoint
				g_PointFn = (lpfnproc11)GetProcAddress(g_hModMath,"Pointfn");
				g_Int_C2C = (lpfnproc15)GetProcAddress(g_hModMath,"IntSC2C");
				g_GetTolerance = (lpfnproc6)GetProcAddress(g_hModMath,"GetTolerance");
				g_GetNearPoint = (lpfnproc16)GetProcAddress(g_hModMath,"GetNearPoint");
				g_BetweenAng = (lpfnproc20)GetProcAddress(g_hModMath,"BetweenAng");
				g_BetweenAngSmall = (lpfnproc21)GetProcAddress(g_hModMath,"BetweenAngSmall");
				g_GetCen_3Point = (lpfnproc22)GetProcAddress(g_hModMath,"GetCircle3Point");
			}
			else
			{
				AfxMessageBox(_T("mymath.dll file not found"));
			}
//			g_bLock = emtio_findlock(true);
			emt_InitSet();
//			if(hWnd == NULL)
//			{
//				 oldProc=(WNDPROC)SetWindowLongPtr(hWnd, GWLP_WNDPROC, (LONG)WndProc);
//			}
			//CreateMsgWnd(g_hInstanceEmt, &g_hMsgWnd);
//		 oldProc = (WNDPROC)SetWindowLongPtr(g_hMsgWnd, GWLP_WNDPROC, (LONG)WndProc);
		}break;
		case DLL_PROCESS_DETACH:
		{
			TRACE0("EmtIO.DLL을 종료하고 있습니다.\n");

		// 소멸자가 호출되기 전에 라이브러리를 종료합니다.

				emt_Close();

       if(g_hMsgWnd != NULL)
			 {
            DestroyWindow(g_hMsgWnd);
            g_hMsgWnd = NULL;  


       }
			if(g_hModMath)
			{
				FreeLibrary(g_hModMath);
			}
//			if(g_hModDraw)
//			{
//				FreeLibrary(g_hModDraw);
//			}
			

//			if(g_bLock == TRUE)
//				GA_CloseSenselock(&g_EleDevCtx);


			AfxTermExtensionModule(EmtIODLL);
		}break;
	}
	return 1;   // 확인
}
/*
extern "C" AFX_EXT_API UINT InitView(CRuntimeClass** view)
{
	new CDynLinkLibrary(EmtIODLL);
	*view = RUNTIME_CLASS(CCustomView);

	return(0);
}
*/
/*
BOOL CreateMsgWnd(HINSTANCE hInst, HWND *phWnd)
{
    WNDCLASS stWndClass;
 
    stWndClass.cbClsExtra = 0;
    stWndClass.cbWndExtra = 0;
    stWndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    stWndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    stWndClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    stWndClass.hInstance = hInst;
    stWndClass.lpfnWndProc = (WNDPROC)WndProc;
    stWndClass.lpszClassName = _T("MsgWnd");
    stWndClass.lpszMenuName = NULL;
    stWndClass.style = CS_HREDRAW | CS_VREDRAW;
    RegisterClass(&stWndClass);
 
    *phWnd = CreateWindow(_T("MsgWnd"), NULL, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL, (HMENU)NULL, hInst, NULL);
    if(*phWnd == NULL){
        return FALSE;
    }
 
    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uiMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uiMsg)
		{
			case WM_CHAR:
			{
 				if(g_pCreateDraw)
					g_pCreateDraw->OnChar((int)wParam);
			}break;
			case WM_KEYDOWN:
			{
 				if(g_pCreateDraw)
					g_pCreateDraw->OnKeyDown((int)wParam);
// TRACE(_T("LRESULT CALLBACK WndProc UINT uiMsg %d  LPARAM%d\n"),uiMsg,(int)lParam);
			}break;
			case WM_MOUSEMOVE:
					// 여기서 메세지 처리
				{
				CPoint pt;
				 pt.x = LOWORD(lParam);
				 pt.y = HIWORD(lParam);
				}break;
			case WM_LBUTTONDOWN:
					// 여기서 메세지 처리
					 break;
			case WM_RBUTTONDOWN:
					// 여기서 메세지 처리
					break;
			case WM_MOUSEWHEEL:
					// 여기서 메세지 처리
					break;
    }
		switch((WPARAM)wParam)
		{
					case VK_F1:
						break;
		}
    return DefWindowProc(hWnd, uiMsg, wParam, lParam);
// return CallWindowProc(oldProc, hWnd, uiMsg, wParam, lParam);
}
*/