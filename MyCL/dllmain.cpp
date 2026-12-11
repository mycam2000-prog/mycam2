// dllmain.cpp : DLL    ? ?   ?        ?? .
//

#include "stdafx.h"
#include <afxwin.h>
#include <afxdllx.h>

#include "Global_wire.h"
#include "LangManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE MyCLDLL = { NULL, NULL };

//BOOL CreateMsgWnd(HINSTANCE hInst, HWND *phWnd);
//LRESULT CALLBACK WndProc(HWND hWnd, UINT uiMsg, WPARAM wParam, LPARAM lParam);

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// lpReserved       ?                  ??y .
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("MyCL.DLL    ? ? ?   ?  ? .\n");
		
			// 확장 DLL을 한 번만 초기화합니다.
		if (!AfxInitExtensionModule(MyCLDLL, hInstance))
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

		new CDynLinkLibrary(MyCLDLL);
		g_hInstanceWire = hInstance;

		#ifdef _DEBUG
			g_hModMath = LoadLibrary(_T("mymathd.dll"));
	//		g_hModDraw = LoadLibrary(_T("mydrawd.dll"));
		#else
			g_hModMath = LoadLibrary(_T("mymath.dll"));
//			g_hModDraw = LoadLibrary(_T("mydraw.dll"));
		#endif
			if(g_hModMath)
			{
				g_wired2r = (lpfnproc5)GetProcAddress(g_hModMath,"deg2rad");//RotatePoint
				g_wireGetTolerance = (lpfnproc1)GetProcAddress(g_hModMath,"GetTolerance");
			}
			else
			{
				AfxMessageBox(_T("mymath.dll file not found"));
			}
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		CLangManager::DestroyInstance();
		TRACE0("MyCL.DLL을 종료하고 있습니다.\n");
		if(g_hModMath)
		{
			FreeLibrary(g_hModMath);
		}
//		if(g_hModDraw)
//		{
//			FreeLibrary(g_hModDraw);
//		}

		AfxTermExtensionModule(MyCLDLL);
	}
	return 1;   // 확인
}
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
    stWndClass.lpszClassName = _T("WireMsgWnd");
    stWndClass.lpszMenuName = NULL;
    stWndClass.style = CS_HREDRAW | CS_VREDRAW;
    RegisterClass(&stWndClass);
 
    *phWnd = CreateWindow(_T("WireMsgWnd"), NULL, WS_OVERLAPPEDWINDOW,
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
// 				if(g_pCreateWire)
//					g_pCreateWire->OnChar((UINT)wParam);
			}break;
			case WM_KEYDOWN:
			{
// 				if(g_pCreateWire)
//					g_pCreateWire->OnKeyDown((UINT)wParam);
// TRACE(_T("LRESULT CALLBACK WndProc UINT uiMsg %d  LPARAM%d\n"),uiMsg,(int)lParam);
			}break;
			case WM_MOUSEMOVE:
					//    ?  ?    o  
				{
				CPoint pt;
				 pt.x = LOWORD(lParam);
				 pt.y = HIWORD(lParam);
				}break;
			case WM_LBUTTONDOWN:
					//    ?  ?    o  
					 break;
			case WM_RBUTTONDOWN:
					//    ?  ?    o  
					break;
			case WM_MOUSEWHEEL:
					//    ?  ?    o  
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