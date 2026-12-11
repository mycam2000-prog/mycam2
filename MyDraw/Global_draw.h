
#pragma once

#include "dll.h"   // ssdk
//#include "../interface/vc/dxfdef.h"
#include "../interface/vc/drawingdef.h"
#include "../Interface/VC/mydrawdef.h"
#include "../Interface/VC/globalArr.h"
#include "../Interface/VC/messagedef.h"
#include "SGLMatrix44.h"

#define NO_OFFSET_ARR 1000
#define NO_VERTEX_ARR 6000
#include "drawlinkarray.h"
#include "companylist.h"

#include <ft2build.h>
#include FT_FREETYPE_H
#define ROUNDING(x, dig)    (floor((x) * _Pow_int(10, dig) + 0.5f) / _Pow_int(10, dig));

#define INI_WIRE_DRAW_OFFSET  0x200000
#define INI_WIRE_OPENCOM_AUTO  0x400000

//#include "../Interface/VC/colors.h"

class CDrawLinkArray;
extern HINSTANCE g_hInstance;
extern HMODULE g_hModMath;
extern GLUtriangulatorObj * g_pTess;
//extern FT_Library g_freetypelib;

class COneFont
{
public:
	char m_cCode; // character code
	int m_nLine; // 줄수..
	CUIntArray m_arrX; // 갯수 : 줄수 * 4
	CUIntArray m_arrY; // 갯수 : 줄수 * 4
};

//  Lock
extern  ELE_DEVICE_CONTEXT g_EleDevCtx;
extern unsigned short g_OldLockcnt;

extern	"C" __declspec(dllexport) BOOL g_bLock;
extern "C" __declspec(dllexport)  BOOL findlock(bool bIni);
extern "C" __declspec(dllexport)  BOOL Checklock();
extern "C" __declspec(dllexport)  BOOL get_approve_Mycam2();
extern 	CWireSetInfor * g_pWireSetInfor;


//extern void g_PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
extern "C" __declspec(dllexport) HINSTANCE GetInstance();
extern "C" __declspec(dllexport) CPtrArray  * g_Matrix_arr;
extern "C" __declspec(dllexport) void RemoveMatrix(int cnt);
extern "C" __declspec(dllexport) void RemoveAllMatrix();
extern "C" __declspec(dllexport) void ConvertMatrix(CDPoint pt,double& x,double &y,double &z);
extern "C" __declspec(dllexport) void ConvertMatrixReal(REALPOINT & pt,double& x,double &y,double &z);
extern "C" __declspec(dllexport) BOOL g_IsDraw_CL_Arrow();  // 1=가공 경로 화살표 그리기
extern "C" __declspec(dllexport)	BOOL g_IsFirstCnd_Approach();
extern "C" __declspec(dllexport) BOOL g_isCLDrawTaper();
extern "C" __declspec(dllexport) BOOL g_isWire_Ini_DrawText();
extern "C" __declspec(dllexport) BOOL g_isMoveUCSOnly();
extern "C" __declspec(dllexport) short g_Color_Select();
extern "C" __declspec(dllexport) REALRECT g_RotateRect(const REALRECT & rect, const CDPoint center,double angleRad);
extern "C" __declspec(dllexport) REALRECT g_MoveCenterThenRotateRect(const REALRECT & rect,
												const CDPoint & move, double angleRad);

extern "C" __declspec(dllexport) int g_CadColorRGB2No(COLORREF col);
extern "C" __declspec(dllexport) UINT g_GetDrawItemMask();
extern "C" __declspec(dllexport) BOOL g_isDraw_ItemMask_Rvs();
extern "C" __declspec(dllexport) BOOL g_isAutoChangeDiaTaper();
extern "C" __declspec(dllexport) BOOL g_isAutoChangeThreadRetract();
extern "C" __declspec(dllexport) BOOL g_isRButton_Enter();
extern "C" __declspec(dllexport) BOOL g_isShow_MessageBox();
extern "C" __declspec(dllexport) BOOL g_isAutoChange_Origin();
extern "C" __declspec(dllexport) BOOL g_isRectPolygon();
extern "C" __declspec(dllexport) BOOL g_isShowInfor();
extern "C" __declspec(dllexport) BOOL g_isLandGlobal();
extern "C" __declspec(dllexport) BOOL g_isUseAnglrVal();
extern "C" __declspec(dllexport) BOOL g_isCylinder4Axis();
extern "C" __declspec(dllexport) BOOL g_isCircle_One_Block();
extern "C" __declspec(dllexport) BOOL g_isDrawOffset_CL();
extern "C" __declspec(dllexport) void g_SetDrawOffset_CL(BOOL bon);
extern "C" __declspec(dllexport) BOOL g_isOpenCom_Auto();
extern "C" __declspec(dllexport) void g_SetOpenCom_Auto(BOOL bon);
extern "C" __declspec(dllexport) void g_SetWire_Ini_DrawText(BOOL bon);
extern "C" __declspec(dllexport)	void g_DefCenterPt(VIEW * pView,double x11,double y11,double x12,double y12);

extern "C" __declspec(dllexport) UINT g_GetGrobalSnapMode();
extern "C" __declspec(dllexport) double g_GetAngleUnderCut();
extern "C" __declspec(dllexport) double g_GetWireDiameter();
extern "C" __declspec(dllexport) double g_GetLength_Short();
extern "C" __declspec(dllexport) int g_Get_Select_Length();
extern "C" __declspec(dllexport) void g_Set_Select_Length(int val);
extern "C" __declspec(dllexport) void g_Set_Number_Height(double val);
extern "C" __declspec(dllexport) double g_Get_CornerFillet_Length();
extern "C" __declspec(dllexport) void g_Set_CornerFillet_Length(double val);
extern "C" __declspec(dllexport) double g_Get_Number_Height();
extern "C" __declspec(dllexport) double g_GetIngore_EntLength();
extern "C" __declspec(dllexport) void g_SetIngore_EntLength(int val);
extern "C" __declspec(dllexport) double g_GetSizePoint();
extern "C" __declspec(dllexport) double g_GetLngSelectEleWire(); //경로생성시 선택 길이
extern "C" __declspec(dllexport) double g_GetAngleJoinCutApp(); //지그자그 연결 각도
extern "C" __declspec(dllexport) double g_GetAngleCircle(); //와이어 원 접근 각도
extern "C" __declspec(dllexport) double g_GetAngleTaperMin();
extern "C" __declspec(dllexport) double g_GetIniHt_Taper_Z5();
extern "C" __declspec(dllexport) double g_GetIniHT_Taper_Z2();
extern "C" __declspec(dllexport) double g_GetIniHT_Taper_Z1();
extern "C" __declspec(dllexport) double g_GetIniHT_Product();
//////////////////////waterjet
extern CClLinkList * g_pWaterArrange;
extern "C" __declspec(dllexport) void g_SetWaterArrange(CClLinkList * pLink);
extern "C" __declspec(dllexport) CClLinkList * g_GetWaterArrange();
extern "C" __declspec(dllexport) int g_Get_Water_HighPressCode();
extern "C" __declspec(dllexport) int g_Get_Water_HighPressCancel();
extern "C" __declspec(dllexport) int g_Get_Water_LowPressCode();
extern "C" __declspec(dllexport) int g_Get_Water_LowerPressCancel();
extern "C" __declspec(dllexport) int g_Get_Water_MarkingCode();
extern "C" __declspec(dllexport) int g_Get_Water_MarkingCancel();
extern "C" __declspec(dllexport) int g_Get_Water_UltraCode();
extern "C" __declspec(dllexport) int g_Get_Water_UltraCancel();
extern "C" __declspec(dllexport) double g_Get_Water_Matirial_X();
extern "C" __declspec(dllexport) double g_Get_Water_Matirial_Y();
extern "C" __declspec(dllexport) double g_Get_Water_Margin();
extern "C" __declspec(dllexport) void g_Set_Water_Matirial_X(double val);
extern "C" __declspec(dllexport) void g_Set_Water_Matirial_Y(double val);
extern "C" __declspec(dllexport) void g_Set_Water_Magent(double val);

//////////////////////////////////////////////
extern "C" __declspec(dllexport) CString * g_Get_Height_Land();
extern "C" __declspec(dllexport) double g_GetAutoCutDist();
extern "C" __declspec(dllexport) double g_GetAutoCutWidth();
extern "C" __declspec(dllexport) void g_Set_Taper_Z1(double val);
extern "C" __declspec(dllexport) void g_Set_Taper_Z2(double val);
extern "C" __declspec(dllexport) void g_Set_Taper_Z5(double val);
extern "C" __declspec(dllexport) void g_Set_HT_Product(double val);
extern "C" __declspec(dllexport) void g_Set_Height_Land(CString * str);
extern "C" __declspec(dllexport) void g_SetAngleTaperMin(double val);
extern "C" __declspec(dllexport) void g_SetAutoCutDist(double val);
extern "C" __declspec(dllexport) void g_SetAutoCutWidth(double val);
extern "C" __declspec(dllexport) void g_PrintText(CDC* pDC, CPrintInfo* pInfo, COLORREF col,CDPoint pt, CDPoint ptTar, REALRECT * rect,CString * pStr,double dFSize,int PenWidth,int justfication);
extern "C" __declspec(dllexport) void g_PrintLine(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,CDPoint pt1,CDPoint pt2,REALRECT * rect ,COLORREF color,int ltype,int penwidth);
extern "C" __declspec(dllexport) BOOL  g_StrSlash2double(CString str,double & drad,double & srad);

extern "C" __declspec(dllexport) void g_GetPenStyle(COLORREF col,int ltype,int wd,CPen & pen,BOOL bPrint);
extern "C" __declspec(dllexport) int g_RGB2ColorNo(COLORREF color);

extern "C" __declspec(dllexport) double g_GetLengthWireChain();
extern "C" __declspec(dllexport) double g_GetHeightText();
extern "C" __declspec(dllexport) void g_SetHeightDim(double ht);
extern "C" __declspec(dllexport) double g_GetHeightDim();
extern "C" __declspec(dllexport) double g_GetDimArrowSize();
extern "C" __declspec(dllexport) void g_SetDimArrowSize(double ht);
extern "C" __declspec(dllexport) double g_GetDimGap();
extern "C" __declspec(dllexport) void g_SetDimGap(double ht);

extern "C" __declspec(dllexport) unsigned short g_iSizeClArror;  // 1=가공 경로 화살표 그리기
extern "C" __declspec(dllexport) WIRE_COLOR_DATA * g_pWireColorData;
extern "C" __declspec(dllexport) double * g_pOffset_arr;
extern "C" __declspec(dllexport) UINT * g_pPrintColor;
extern "C" __declspec(dllexport) double * g_GetOffsetData();
// 와이어 색깔 조건
extern "C" __declspec(dllexport) WIRE_COLOR_DATA * g_GetWireColorData();
extern "C" __declspec(dllexport) void g_WriteColorCndData();

extern "C" __declspec(dllexport) UINT * g_GetPrintColorData();
extern "C" __declspec(dllexport) UINT g_GetPrintColorNo(int no);
extern"C" __declspec(dllexport) double g_GetOffsetValue(int no);
extern"C" __declspec(dllexport) void g_SetOffsetValue(int no,double val);
extern "C" __declspec(dllexport) void g_WriteOffsetData();
extern "C" __declspec(dllexport)	TCHAR ** g_Arr_ch;
extern "C" __declspec(dllexport)	double * g_GetIniArray();
extern "C" __declspec(dllexport)	double g_GetAutoSaveTime();
extern "C" __declspec(dllexport)	CWireSetInfor * g_GetWireSetInfor();
extern "C" __declspec(dllexport) CCompanyList * g_GetCompanyList();
extern "C" __declspec(dllexport) TCHAR ** g_GetStr_Array();
extern "C" __declspec(dllexport)	double g_Arr_Ini[g_NO_ARR];
extern "C" __declspec(dllexport) void g_SaveIni();
extern "C" __declspec(dllexport) void g_SaveIni_AutoCut_Param();
extern "C" __declspec(dllexport) void g_SaveTextHeight();
extern "C" __declspec(dllexport) 	CWireSetInfor * g_GetWireCondition();
//////////////////////
// array char
extern "C" __declspec(dllexport)	TCHAR * g_GetConcaveText(); //오목
extern "C" __declspec(dllexport)	TCHAR * g_GetConcaveRadius();
extern "C" __declspec(dllexport)	void g_SetConcaveText(TCHAR *ch);
extern "C" __declspec(dllexport)	void g_SetConcaveRadius(TCHAR *ch);
extern "C" __declspec(dllexport)	TCHAR * g_GetConvexText(); //볼록
extern "C" __declspec(dllexport)	TCHAR * g_GetConvexRadius();
extern "C" __declspec(dllexport)	void g_SetConvexText(TCHAR *ch);
extern "C" __declspec(dllexport)	void g_SetConvexRadius(TCHAR *ch);
extern "C" __declspec(dllexport)	void g_SetName_Post(int no,TCHAR *ch);
extern "C" __declspec(dllexport)	TCHAR * g_GetName_Post(int no);
extern "C" __declspec(dllexport)	void g_SetName_USBFolder(TCHAR *ch);
extern "C" __declspec(dllexport)	TCHAR * g_GetName_USBFolder();
/////////////////
/////////////////////////////
extern "C" __declspec(dllexport)	TCHAR * g_GetArrCharName(int no);
extern "C" __declspec(dllexport)	void g_SetArrCharName(int no,TCHAR *ch);
extern "C" __declspec(dllexport)	void g_InitGlobalData();
//extern double g_GetHeightText();
extern double GetSplineTolerance();
extern double GetCircleTolerance();
extern double GetLengthWireJoin();
extern "C" __declspec(dllexport) double GetTolerance4Axis();
extern double GetLengthWireChaiin();

extern "C" __declspec(dllexport) void g_SetValueArr(int no,double val);
extern "C" __declspec(dllexport) double g_GetValueArr(int no);

extern "C" __declspec(dllexport) void g_RemoveTail_Zero_Str(CString & str);
extern "C" __declspec(dllexport) void g_DoubleToStr(int no,double val,CString * str);
extern "C" __declspec(dllexport) double g_Str2Double(int no,CString str);

extern "C" __declspec(dllexport) CDrawLinkArray * g_pDArray;
extern  HWND g_hwndCommand;
extern  HDC g_hdcDrawView;
extern	HGLRC g_gl_hRC;			// Rendering Context
extern	FT_Library g_ft_lib;
extern	FT_Face g_face;
extern CString g_stLandHeight;
extern "C" __declspec(dllexport)	VIEW * g_pDrawView;

extern "C" __declspec(dllexport) int g_nFont,g_EMT_VERSION;  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport)	COneFont * g_pFont;

//extern "C" __declspec(dllexport) bool  g_bRedrawing;
extern "C" __declspec(dllexport) double * g_Trnaslate(double x,double y,double z);

extern "C" __declspec(dllexport) UINT g_GetVersionDoc();
extern "C" __declspec(dllexport) double g_RateAcute();  // 오목 들어 잡기 비율
extern "C" __declspec(dllexport) double g_RateObtuse();  // 볼록 들어 잡기 비율
extern "C" __declspec(dllexport) double g_RateAppHole();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) double g_Waterjet_Home_X();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) double g_Waterjet_Home_Y();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) double g_angUnderAcuteMin();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) double g_angUnderAcuteMax();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) double g_angUnderObtuseMin();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) double g_angUnderObtuseMax();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) double g_radCornerRound();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) double g_lngChain_cl();  // 접근시 들어 잡기 비율

extern int g_GetLayerColor(int no);  // 접근시 들어 잡기 비율
extern int g_GetLineType(int layer);
extern LTYPE * g_pGetLineType(int layer);

extern "C" __declspec(dllexport) HDC g_GetHDC();
extern "C" __declspec(dllexport) HGLRC g_GetHGLRC();
extern "C" __declspec(dllexport) VIEW * g_GetVIEW();
extern "C" __declspec(dllexport) double g_lngChain_cl();  // 접근시 들어 잡기 비율
extern "C" __declspec(dllexport) 	CCompanyList * g_pCompanyList;
extern "C" __declspec(dllexport) 	void g_GetMachineNo(UINT & no_mach,UINT & no_cut,UINT & no_mat,UINT & no_thick);

extern "C" __declspec(dllexport) 	double g_getBetweenAng(double a1,double b1);
																 
//extern "C" __declspec(dllexport) double g_angAppCircle;  // 접근시 들어 잡기 비율
//HDC GetHDC(){return g_hdcView;}
//PVIEW GetViewProperty(){return g_pView;}
//////////////////////
// MagneticAttach
extern "C" __declspec(dllexport) void g_SendMessageLog(int mode,int n,PVOID pVoid);

extern "C" __declspec(dllexport) SGLMatrix44 * g_New_Matrix();
extern "C" __declspec(dllexport) SGLMatrix44 * g_Get_Matrix();
extern "C" __declspec(dllexport) void g_Delete_Matrix(SGLMatrix44 * pMat);
extern "C" __declspec(dllexport) void g_Get_Matrix_identity();
extern "C" __declspec(dllexport) void g_Get_Matrix_transpose();
extern "C" __declspec(dllexport) void g_Get_Matrix_rotateZ(double angle);
extern "C" __declspec(dllexport) void g_Get_Matrix_translate(double x, double y, double z);
extern "C" __declspec(dllexport) void g_Get_Matrix_scale(double x, double y, double z);
extern "C" __declspec(dllexport) void g_Get_Matrix_mirror_X();
extern "C" __declspec(dllexport) void g_Get_Matrix_mirror_Y();

extern "C" __declspec(dllexport) void g_Get_Matrix_accumrotateZ(double angle);
extern "C" __declspec(dllexport) void g_Get_Matrix_accumtranslate(double x, double y, double z);
extern "C" __declspec(dllexport) void g_Get_Matrix_accumMove(double x, double y, double z);
extern "C" __declspec(dllexport) void g_Get_Matrix_accumscale(double x, double y, double z);
extern "C" __declspec(dllexport) void g_Get_Matrix_accummirror_X();
extern "C" __declspec(dllexport) void g_Get_Matrix_accummirror_Y();
///////////////////////////////////


typedef double (*lpfnprocdist)(double ,double,double,double);
typedef double (*lpfnprocvector)(double ,double,double,double);
typedef void (*lpfnprocpolar)(double ,double,double,double,double & ,double &);
typedef int (*lpfnprocDetectLine2In)(double ,double,double,double,double ,double,double,double, MyELEMENT  &);
typedef double (*lpfnproc2)(double ,double);
typedef int (*lpfnproc4)(double ,double,double& ,double&);
typedef double (*lpfnproc5)(double);
typedef double (*lpfnproc6)(double,double);
typedef double (*lpfnproc7)(double,double,double,double,double,double,double,double, MyELEMENT  &);
typedef int (*lpfnproc8)(double,double,double,double,double,double);
typedef void (*lpfnproc9)(double,double,double,double,double&,double&);
typedef int (*lpfnproc10)(double a,double b,double c,double a1,double b1,double c1,double &ix,double & iy);
typedef void (*lpfnproc11)(double x1,double y1,double x2,double y2,double & a,double & b,double &c);
typedef void (*lpfnproc12)(double x1,double y1,double x2,double y2,double & a,double & b,double &c);
typedef void (*lpfnproc13)(double a, double b,double c,MyPoint &lxy, MyPoint &lfg);
typedef int (*lpfnproc14)(double a,double b,double c, MyPoint ptCnt, double dRad,MyPoint & ptInt,MyPoint & ptInt2);
typedef int (*lpfnproc15)(MyPoint pt1st, double c1r,MyPoint pt2nd, double c2r, MyPoint & pt1,MyPoint &pt2);
typedef void (*lpfnproc16)(double ,double ,double ,double ,double ,double ,double &,double &);
typedef int (*lpfnproc17)(double ,double ,double ,double ,double ,double );
typedef MyPoint (*lpfnproc18)(MyPoint pt1st, MyPoint pt2nd, MyPoint pt3rd,double & rad);
typedef BOOL (*lpfnproc19)(double ,double ,double ,double ,double ,double,double &,double &,double &);
typedef double (*lpfnproc20)(double ,double);
typedef double (*lpfnproc21)(double ,double);
typedef double (*lpfnproc23)(int, double ,double);
typedef double (*lpfnproc24)(double ,double);

extern lpfnprocdist g_dist;
extern lpfnprocvector g_vector;
extern lpfnprocpolar g_polarRad;
extern lpfnprocDetectLine2In g_DetectLine2In;
extern lpfnproc2 g_angbt;
extern lpfnproc4 g_swap;
extern lpfnproc5 g_d2r;
extern lpfnproc6 g_GetTolerance;
extern lpfnproc7 g_clipper;
extern lpfnproc8 g_DetectRectIn;
extern lpfnproc9 g_MiddlePoint;
extern lpfnproc10 g_IntSecL2L;
extern lpfnproc11 g_PointFn;
extern lpfnproc12 g_LineEquation;
extern lpfnproc13 g_EqToPara;
extern lpfnproc14 g_IntSL2CFun;
extern lpfnproc15 g_IntSC2C;
extern lpfnproc16 g_GetNearPoint;
extern lpfnproc17 g_IsPtOn;
extern lpfnproc18 g_Circle3Point;
extern lpfnproc19 g_GetCircle3Point;
extern lpfnproc20 g_BetweenAng;
extern lpfnproc21 g_BetweenAngSmall;
extern lpfnproc23 g_GetbetweenAngDir;
extern lpfnproc24 g_BetweenAngAbs;


