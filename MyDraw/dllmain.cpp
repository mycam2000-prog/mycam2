// dllmain.cpp : DLL초기화 루틴을 정의합니다.
//

#include "stdafx.h"
#include "global_draw.h"
#include "LangManager.h"
//#include "globalset_draw.h"
#include <afxwin.h>
#include <afxdllx.h>
#include <locale.h>

#include "..\Interface\VC\globalArr.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


static AFX_EXTENSION_MODULE MyDrawDLL = { NULL, NULL };

void CreateWire_Condition();
void LoadWireConditionData();
void SaveWireConditionData();
void RemoveWire_Condition();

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

void __stdcall  CustomTessError(GLenum errorCode)
{
	char err[256];

	sprintf(err, "Tessellation Error: %s\n", gluErrorString(errorCode));
//	if(errorCode!=GL_NO_ERROR)
//		MessageBox(hWnd, err, "TESSELLATION Error", MB_OK);
}



extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// lpReserved를 사용하는 경우 다음을 제거하십시오.
	UNREFERENCED_PARAMETER(lpReserved);

	switch(dwReason)
	{
		case DLL_PROCESS_ATTACH:
		{
			TRACE(_T("MyDraw DLL initializing.\n"));
			_tsetlocale(LC_ALL, _T("korean")); 		
		
			// 확장 DLL을 한 번만 초기화합니다.
			if (!AfxInitExtensionModule(MyDrawDLL, hInstance))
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
			g_hInstance = hInstance;
//			CGlobalSet_Draw init;
//			init.SetOffsetData(NULL);
			new CDynLinkLibrary(MyDrawDLL);

//	#pragma comment(lib, "freetype26mt.lib")

	#ifdef _DEBUG
		g_hModMath = LoadLibrary(_T("mymathd.dll"));
	#else
		g_hModMath = LoadLibrary(_T("mymath.dll"));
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
					g_GetTolerance = (lpfnproc6)GetProcAddress(g_hModMath,"GetTolerance");
					g_clipper = (lpfnproc7)GetProcAddress(g_hModMath,"clipper");
					g_DetectRectIn = (lpfnproc8)GetProcAddress(g_hModMath,"DetectRectIn");
					g_MiddlePoint = (lpfnproc9)GetProcAddress(g_hModMath,"middleline");
					g_IntSecL2L = (lpfnproc10)GetProcAddress(g_hModMath,"IntSL2L");
					g_PointFn = (lpfnproc11)GetProcAddress(g_hModMath,"Pointfn");
					g_LineEquation = (lpfnproc12)GetProcAddress(g_hModMath,"LineEquation");
					g_EqToPara = (lpfnproc13)GetProcAddress(g_hModMath,"EqToPara");
					g_IntSL2CFun = (lpfnproc14)GetProcAddress(g_hModMath,"IntSL2CFun");
					g_IntSC2C = (lpfnproc15)GetProcAddress(g_hModMath,"IntSC2C");
					g_GetNearPoint = (lpfnproc16)GetProcAddress(g_hModMath,"GetNearPoint");
					g_IsPtOn = (lpfnproc17)GetProcAddress(g_hModMath,"IsPtOn");
					g_Circle3Point = (lpfnproc18)GetProcAddress(g_hModMath,"Circle3Point");
					g_GetCircle3Point = (lpfnproc19)GetProcAddress(g_hModMath,"GetCircle3Point");
					g_BetweenAng = (lpfnproc20)GetProcAddress(g_hModMath,"BetweenAng");
					g_BetweenAngSmall = (lpfnproc21)GetProcAddress(g_hModMath,"BetweenAngSmall");
					g_GetbetweenAngDir = (lpfnproc23)GetProcAddress(g_hModMath,"BetweenAngDir");
					g_BetweenAngAbs = (lpfnproc24)GetProcAddress(g_hModMath,"BetweenAngAbs");
				}
				else
				{

					AfxMessageBox(_T("mymath.dll file not found"));
				}

				if (FT_Init_FreeType(&g_ft_lib))
				{
					AfxMessageBox(_T("FT_Init_FreeType file not found"));
				}
				else
				{
					int error;
//					error=FT_New_Face(g_ft_lib,"c:\\windows\\fonts\\batang.ttc",2,&g_face);
					error=FT_New_Face(g_ft_lib,"c:\\windows\\fonts\\gulim.ttc",0,&g_face);
          if (error != 0) {
						AfxMessageBox(_T("c:\\windows\\fonts\\batang.ttc file not found"));
          }
				}

					g_Arr_ch = new TCHAR * [g_NO_ARR];
					int len;
					for (int i =0; i < g_NO_ARR; i++)
					{
						g_Arr_ch[i] = new TCHAR[NO_MAX_CHAR_ARR];
						len = _msize(g_Arr_ch[i]);
						ZeroMemory(g_Arr_ch[i],len);
					}

				g_InitGlobalData();

				g_pTess=gluNewTess();
				gluTessProperty(g_pTess, GLU_TESS_BOUNDARY_ONLY, false);
				gluTessCallback(g_pTess, GLU_TESS_BEGIN, (void (__stdcall *)(void))CustomTessBegin);
				gluTessCallback(g_pTess, GLU_TESS_VERTEX, (void (__stdcall *)(void))CustomTessVertex);
				gluTessCallback(g_pTess, GLU_TESS_END, (void (__stdcall *)(void))CustomTessEnd);
				gluTessCallback(g_pTess, GLU_TESS_ERROR, (void (__stdcall *)(void))CustomTessError);


		}break;
		case DLL_PROCESS_DETACH:
		{
			TRACE(_T("MyDraw DLL detaching.\n"));
			CLangManager::DestroyInstance();

		// 소멸자가 호출되기 전에 라이브러리를 종료합니다.
	     FT_Done_FreeType(g_ft_lib);
			if(g_hModMath)
			{
				FreeLibrary(g_hModMath);
			}
			if(g_pFont)
				delete [] g_pFont;

			for (int i =0; i < g_NO_ARR; i++)
			{
				delete [] g_Arr_ch[i];
			}
			delete [] g_Arr_ch;
			delete [] g_pOffset_arr;
//			delete [] g_pVertex_arr;
			delete [] g_pPrintColor;
			delete [] g_pWireColorData;
			delete g_pWireSetInfor;
			delete g_pCompanyList;
			gluDeleteTess(g_pTess);
			int size = g_Matrix_arr->GetSize();
			SGLMatrix44 * pMat;
			for(int i =0; i < size; i++)
			{
				pMat = (SGLMatrix44*)g_Matrix_arr->GetAt(i);
				delete pMat;
			}
			g_Matrix_arr->RemoveAll();
			delete g_Matrix_arr;

			AfxTermExtensionModule(MyDrawDLL);
		}break;
	}
	return 1;   // 확인
}

