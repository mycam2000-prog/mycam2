#pragma once
//#include "dll.h"   // ssdk

#include "..\Interface\VC\drawingdef.h"
#include "..\Interface\VC\mydrawdef.h"
#include "..\Interface\VC\globalarr.h"

#define SIZE_MAX_CHAR 20
#define SIZE_MAX_ARR 20
enum {CIR_DIA,FIL_RAD,CHAM_DIST,OFF_DIST,RECT_CEN,RECT_ANG,ARC_RAD,ARC_RAD_TAN,POINT_INC,POINT_PER,TXT_ANG,_ANG_TAN,LNG_EXT};
#define ROUNDING(x, dig)    (floor((x) * _Pow_int(10, dig) + 0.5f) / _Pow_int(10, dig));

class CDrawLinkArray;
class CCreateDraw;
class CDPoint;
extern HINSTANCE g_hInstanceEmt;
extern HMODULE g_hModMath;
//extern HMODULE g_hModDraw;
extern CPoint g_ptPrePos;
extern CPoint g_ptCurPos;
extern CCreateDraw * g_pCreateDraw;
extern	"C" HWND g_hMsgWnd;
extern	int m_nRButtonMode;
extern	int g_PostType;
extern	double g_DimScale;

extern HDC g_hdcView;
extern HGLRC g_hglrc;
extern HWND g_hwnd_Gl_View;
extern "C" __declspec(dllexport)	CDrawLinkArray * g_pDArray;
//extern  ELE_DEVICE_CONTEXT g_EleDevCtx;
//extern unsigned short g_OldLocjcnt;
extern 	PVIEW g_pViewProperty;
extern HWND g_hwndCommand;
extern "C" __declspec(dllexport)	CWnd * g_pCWnd;
extern "C" __declspec(dllexport)	CDC * g_pDCBackGround;
extern "C" __declspec(dllexport)	CBitmap * g_pBitmapBackGround;
extern "C" __declspec(dllexport)	HMODULE g_hMyMod;
extern wchar_t szLineExt;
extern wchar_t szCir_Dia[SIZE_MAX_ARR][SIZE_MAX_CHAR];
extern HWND GetMessageWnd();
extern UINT g_backgrpund_scale;


extern	"C" __declspec(dllexport) HWND g_GetMessageHandle();

//extern	"C" __declspec(dllexport) unsigned int g_ListFont;
extern	"C" __declspec(dllexport) unsigned int g_GetListFontNo();

//extern  void BuildFont();
//  Lock
extern	"C" __declspec(dllexport) BOOL g_bLock;
extern "C" __declspec(dllexport)  void emt_InitSet();
extern "C" __declspec(dllexport)  void emt_Close();
//extern "C" __declspec(dllexport)  BOOL emtio_findlock(bool bIni);
//extern "C" __declspec(dllexport)  BOOL emtio_Checklock();

extern "C" __declspec(dllexport)	LPCTSTR g_LoadStringInstance(int no);
extern "C" __declspec(dllexport)	void g_SetToolSnapPerpendicular();
extern "C" __declspec(dllexport)	void g_SetSnapDefAbs(BOOL rt);
extern "C" __declspec(dllexport)	BOOL g_IsSnapDefAbs();
extern "C" __declspec(dllexport)	BOOL g_IsSnapMode();
extern "C" __declspec(dllexport)	void g_SetSnapMode(BOOL rt);
extern "C" __declspec(dllexport)	BOOL g_IsOrthoMode();
extern "C" __declspec(dllexport)	int g_GetSelectMode();
extern "C" __declspec(dllexport)	void g_SetSelectMode(int mode);
extern "C" __declspec(dllexport)	wchar_t g_GetszDefaultLineExt();
extern "C" __declspec(dllexport)	void g_SetszDefaultLineExt(wchar_t ch);
extern "C" __declspec(dllexport)	wchar_t * g_GetDefaultChar(int mode);
extern "C" __declspec(dllexport)	double g_GetDefaultValue(int mode);
extern "C" __declspec(dllexport)	void g_SetHandleCommandWindow(HWND hwnd);
extern "C" __declspec(dllexport)	void g_SetDrawLinkArrary(CDrawLinkArray * pArr);
extern "C" __declspec(dllexport)	void g_SetDrawView(CView * pView,CDC * pDC,HGLRC hglrc);
extern "C" __declspec(dllexport)	void g_Emt_SetViewProperty(PVIEW  pView,HWND hWnd);
extern "C" __declspec(dllexport)	void g_SetDefaultChar(int mode,wchar_t * ch);
extern "C" __declspec(dllexport)	void g_SetDefaultValue(int mode,double val,int no = 3);
extern "C" __declspec(dllexport)	void g_SetDefaultValue_XY(int mode,double x,double y);
extern "C" __declspec(dllexport)	void emtio_gInitGlobalData();

extern "C" __declspec(dllexport)	 double g_GetDimScale();//{return g_DimScale;}
extern "C" __declspec(dllexport)	 void g_SetDimScale(double scale);//{return g_DimScale;}
extern "C" __declspec(dllexport)	void g_SendMessageGL_VIEW(int mode,PVOID pVoid = NULL);
extern "C" __declspec(dllexport) void g_EnterGLFront();
extern "C" __declspec(dllexport) void g_LeaveGLFront();
extern void g_SendMessageCommand(int mode,int n,PVOID pVoid);
extern CString g_DoubleToStr(double val, int nDecimal);
extern CString g_PositionToStr(CDPoint pt, int nDecimal);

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

typedef double (*lpfnprocdist)(double ,double,double,double);
typedef double (*lpfnprocvector)(double ,double,double,double);
typedef void (*lpfnprocpolar)(double ,double,double,double,double & ,double &);
typedef int (*lpfnprocDetectLine2In)(double ,double,double,double,double ,double,double,double, MyELEMENT  &);
typedef double (*lpfnproc2)(double ,double);
typedef int (*lpfnproc4)(double ,double,double& ,double&);
typedef double (*lpfnproc5)(double);
typedef double (*lpfnproc6)(double,double);
typedef void (*lpfnproc11)(double x1,double y1,double x2,double y2,double & ,double & ,double &);
typedef int (*lpfnproc15)(MyPoint pt1st, double c1r,MyPoint pt2nd, double c2r, MyPoint & pt1,MyPoint &pt2);
typedef void (*lpfnproc16)(double ,double ,double ,double ,double ,double ,double &,double &);
typedef double (*lpfnproc20)(double ,double);
typedef double (*lpfnproc21)(double ,double);
typedef BOOL (*lpfnproc22)(double , double ,double ,double ,double ,double ,double & ,double & ,double &);
extern lpfnprocdist g_dist;
extern lpfnprocvector g_vector;
extern lpfnprocpolar g_polarRad;
extern lpfnprocDetectLine2In g_DetectLine2In;
extern lpfnproc2 g_angbt;
extern lpfnproc4 g_swap;
extern lpfnproc5 g_d2r;
extern lpfnproc11 g_PointFn;
extern lpfnproc15 g_Int_C2C;
extern lpfnproc6 g_GetTolerance;
extern lpfnproc16 g_GetNearPoint;
extern lpfnproc20 g_BetweenAng;
extern lpfnproc21 g_BetweenAngSmall;
extern lpfnproc22 g_GetCen_3Point;
