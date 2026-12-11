// stdafx.cpp : 표준 포함 파일만 들어 있는 소스 파일입니다.
// MyDraw.pch는 미리 컴파일된 헤더가 됩니다.
// stdafx.obj에는 미리 컴파일된 형식 정보가 포함됩니다.

#include "stdafx.h"

#include "global_draw.h"
#include "..\\Interface\\VC\\messagedef.h"
#include "..\Interface\VC\globalArr.h"
#include "lc.h"
//#include "DrawLinkProperty.h";
#include "resource.h"


BOOL g_bLock = FALSE;
unsigned short g_OldLockcnt = 0;
HINSTANCE g_hInstance = NULL;
HMODULE g_hModMath = NULL;
BOOL g_bClArror = TRUE;
ELE_DEVICE_CONTEXT g_EleDevCtx;
unsigned short g_OldLocjcnt = 0;

//FT_Library g_freetypelib;
unsigned short g_iSizeClArror = 12;
bool  g_bRedrawing = false;
unsigned long int g_ObjectID = 1000;
double g_angAppCircle = 45.;
CDrawLinkArray * g_pDArray = NULL;
CClLinkList * g_pWaterArrange = NULL;
HWND g_hwndCommand = NULL;
VIEW * g_pDrawView = NULL;
HDC g_hdcDrawView = NULL;
HGLRC g_gl_hRC = NULL;
CPtrArray * g_Matrix_arr = new CPtrArray;
TCHAR ** g_Arr_ch;
double g_Arr_Ini[g_NO_ARR];
UINT * g_pPrintColor = new UINT[MAX_COLOR];
double * g_pOffset_arr = new double[NO_OFFSET_ARR];
WIRE_COLOR_DATA * g_pWireColorData = new WIRE_COLOR_DATA[MAX_COLOR];
CString g_szMachName;
COneFont * g_pFont=NULL;
int g_nFont=0;
int g_EMT_VERSION = 0;
FT_Library g_ft_lib;
FT_Face g_face;
GLUtriangulatorObj * g_pTess;
CString g_stLandHeight = _T("");

lpfnprocdist g_dist;
lpfnprocvector g_vector;
lpfnprocpolar g_polarRad;
lpfnprocDetectLine2In g_DetectLine2In;
lpfnproc2 g_angbt;
lpfnproc4 g_swap;
lpfnproc5 g_d2r;
lpfnproc6 g_GetTolerance;
lpfnproc7 g_clipper;
lpfnproc8 g_DetectRectIn;
lpfnproc9 g_MiddlePoint;
lpfnproc10 g_IntSecL2L;
lpfnproc11 g_PointFn;
lpfnproc12 g_LineEquation;
lpfnproc13 g_EqToPara;
lpfnproc14 g_IntSL2CFun;
lpfnproc15 g_IntSC2C;
lpfnproc16 g_GetNearPoint;
lpfnproc17 g_IsPtOn;
lpfnproc18 g_Circle3Point;
lpfnproc19 g_GetCircle3Point;
lpfnproc20 g_BetweenAng;
lpfnproc21 g_BetweenAngSmall;
lpfnproc23 g_GetbetweenAngDir;
lpfnproc24 g_BetweenAngAbs;

CWireSetInfor * g_pWireSetInfor;
CCompanyList * g_pCompanyList = NULL;

		/*
		bBit;
		0   m_bArrow;
		1   m_bDefaultLoad; 
		2   m_bDrawTaper
*/
HINSTANCE GetInstance()
{
	return g_hInstance;
}
UINT g_GetVersionDoc()
{
	return (UINT)g_EMT_VERSION;
}
BOOL g_IsFirstCnd_Approach()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt >>= 1;
	return rt & 1;
}

TCHAR * g_GetArrCharName(int no)
{
	TCHAR * ch;
	ch = g_Arr_ch[no];
	return ch;
}

void g_SetArrCharName(int no,TCHAR *ch)
{
	int len;
	len = _tcslen(ch);
	_tcscpy_s(g_Arr_ch[no],len+1, ch);
}

double g_getBetweenAng(double a1,double b1)
{
	return g_BetweenAng(a1,b1);
}

TCHAR * g_GetConcaveText()
{
	TCHAR * ch;
	ch = g_Arr_ch[NO_DEFAULT_CONCAVE_TXT];
	return ch;
}


void g_SetConcaveText(TCHAR *ch)
{
	int len;
	len = _tcslen(ch);
	_tcscpy_s(g_Arr_ch[NO_DEFAULT_CONCAVE_TXT],len+1, ch);
}

TCHAR * g_GetConcaveRadius()
{
	TCHAR * ch;
	ch = g_Arr_ch[NO_DEFAULT_CONCAVE_RAD];
	return ch;
}

void g_SetConcaveRadius(TCHAR *ch)
{
	int len;
	len = _tcslen(ch);
	_tcscpy_s(g_Arr_ch[NO_DEFAULT_CONCAVE_RAD],len+1, ch);
}
/////

TCHAR * g_GetConvexText()
{
	TCHAR * ch;
	ch = g_Arr_ch[NO_DEFAULT_CONVEX_TXT];
	return ch;
}

void g_SetConvexText(TCHAR *ch)
{
	int len;
	len = _tcslen(ch);
	_tcscpy_s(g_Arr_ch[NO_DEFAULT_CONVEX_TXT],len+1, ch);
}

TCHAR * g_GetConvexRadius()
{
	TCHAR * ch;
	ch = g_Arr_ch[NO_DEFAULT_CONVEX_RAD];
	return ch;
}

void g_SetConvexRadius(TCHAR *ch)
{
	int len;
	len = _tcslen(ch);
	_tcscpy_s(g_Arr_ch[NO_DEFAULT_CONVEX_RAD],len+1, ch);
}

TCHAR * g_GetName_Post(int no)
{
	int i = NO_POST_NAME_0 + no;
	TCHAR * ch;
	ch = g_Arr_ch[i];
	return ch;
}

void g_SetName_Post(int no,TCHAR *ch)
{
	int len;
	int i = NO_POST_NAME_0 + no;
	len = _tcslen(ch);
	_tcscpy_s(g_Arr_ch[i],len+1, ch);
}

TCHAR * g_GetName_USBFolder()
{
	TCHAR * ch;
	ch = g_Arr_ch[NO_USB_FOLDER];
	return ch;
}

void g_SetName_USBFolder(TCHAR *ch)
{
	int len;
	len = _tcslen(ch);
	_tcscpy_s(g_Arr_ch[NO_USB_FOLDER],len+1, ch);
}


///////
BOOL g_isCLDrawTaper()
{
	int rt = (int)g_Arr_Ini[CHECK_ARROW];
	rt &= 4;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isAutoChangeDiaTaper()
{
	int rt = (int)g_Arr_Ini[CHECK_ARROW];
	rt &= 8;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isAutoChangeThreadRetract()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x10;
	return (rt > 0) ? TRUE : FALSE;
}
BOOL g_isRButton_Enter()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x20;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isShow_MessageBox()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x1000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isAutoChange_Origin()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x2000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isShowInfor()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x8000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isLandGlobal()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x10000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isUseAnglrVal()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x20000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isCylinder4Axis()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x40000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isCircle_One_Block()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x80000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isDrawOffset_CL()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= INI_WIRE_DRAW_OFFSET;
	return (rt > 0) ? TRUE : FALSE;
}

void g_SetDrawOffset_CL(BOOL bon)
{
	UINT rt = 0x200000;
	rt = ~rt;
	g_Arr_Ini[CHECK_ARROW] = rt & (UINT)g_Arr_Ini[CHECK_ARROW];
	if(bon)
	{
		bon <<= G_DRAW_CL_OFFSET;
		g_Arr_Ini[CHECK_ARROW] += bon;
	}
}


BOOL g_isOpenCom_Auto()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= INI_WIRE_OPENCOM_AUTO;
	return (rt > 0) ? TRUE : FALSE;
}

void g_SetOpenCom_Auto(BOOL bon)
{
	UINT rt = INI_WIRE_OPENCOM_AUTO;
	rt = ~rt;
	g_Arr_Ini[CHECK_ARROW] = rt & (UINT)g_Arr_Ini[CHECK_ARROW];
	if(bon)
	{
		bon <<= G_OPEN_COM_AUTO;
		g_Arr_Ini[CHECK_ARROW] += bon;
	}
}

UINT g_GetDrawItemMask() 
{
	UINT rt = 0xffffffff;
	if(g_isDraw_ItemMask_Rvs() == TRUE)
	{
		if(g_pDrawView->itemmask != 0xffffffff)
			rt ^= g_pDrawView->itemmask;
	}
	else
	{
		rt = g_pDrawView->itemmask;
	}
	return rt;
}

BOOL g_isWire_Ini_DrawText()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x800000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isDraw_ItemMask_Rvs()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x1000000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_isMoveUCSOnly()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x2000000;
	return (rt > 0) ? TRUE : FALSE;
}

 int g_CadColorRGB2No(COLORREF col)
{
	for(int i=0; i < MAX_COLOR; i++)
	{
		if(CadColor[i] == col)
			return i;
	}
	return 0;
}

// -------------------------------------------------------------------------
// RotateRect
//   rect     : 회전 전 axis-aligned rect (로컬 좌표)
//   center   : 회전 중심
//   angleRad : 회전각 (라디안, CCW 양수)
//   반환     : rect 의 4 모서리를 center 기준으로 회전시킨 뒤,
//              그 4점을 다시 감싸는 axis-aligned rect
// 주의: 회전된 사각형은 더 이상 축 정렬이 아니므로, 반환값은 그 사각형을
//       "감싸는" 새 rect 이지 원래 rect 를 회전한 도형 자체가 아니다.
//       (도면 rect/extents 갱신 용도로는 이게 맞는 동작)
// -------------------------------------------------------------------------
REALRECT g_RotateRect(const REALRECT & rect, const CDPoint center, double angleRad)
{
//	CDPoint center((rect.left + rect.right) / 2.0,
//	               (rect.bottom + rect.top) / 2.0, 0);

	double cosR = cos(angleRad);
	double sinR = sin(angleRad);

	double cx[4], cy[4];
	cx[0] = rect.left;  cy[0] = rect.bottom;
	cx[1] = rect.right; cy[1] = rect.bottom;
	cx[2] = rect.right; cy[2] = rect.top;
	cx[3] = rect.left;  cy[3] = rect.top;

	REALRECT out;
	out.left = out.bottom = DBL_MAX;
	out.right = out.top   = -DBL_MAX;

	for(int i = 0; i < 4; i++)
	{
		double lx = cx[i] - center.x;
		double ly = cy[i] - center.y;
		double wx = lx * cosR - ly * sinR + center.x;
		double wy = lx * sinR + ly * cosR + center.y;

		if(wx < out.left)   out.left   = wx;
		if(wx > out.right)  out.right  = wx;
		if(wy < out.bottom) out.bottom = wy;
		if(wy > out.top)    out.top    = wy;
	}
	return out;
}

REALRECT g_MoveCenterThenRotateRect(const REALRECT & rect,
												const CDPoint & move, double angleRad)
{
	CDPoint center((rect.left + rect.right) / 2.0,
	               (rect.bottom + rect.top) / 2.0, 0);

	CDPoint delta(move.x - center.x, move.y - center.y, 0);

	REALRECT moved;
	moved.left   = rect.left   + delta.x;
	moved.right  = rect.right  + delta.x;
	moved.bottom = rect.bottom + delta.y;
	moved.top    = rect.top    + delta.y;

	// center 는 이제 move 위치에 있으므로, move 를 회전 중심으로 사용
	return g_RotateRect(moved, center, angleRad);
}

short g_Color_Select()
{
	return (short)g_Arr_Ini[g_CUT_COLOT_10];
}
void g_SetWire_Ini_DrawText(BOOL bon)
{
	UINT rt = 0x800000;
	rt = ~rt;
	g_Arr_Ini[CHECK_ARROW] = rt & (UINT)g_Arr_Ini[CHECK_ARROW];
	if(bon)
	{
		bon <<= G_DRAW_EXT;
		g_Arr_Ini[CHECK_ARROW] += bon;
	}
}

BOOL g_isRectPolygon()
{
	UINT rt = (UINT)g_Arr_Ini[CHECK_ARROW];
	rt &= 0x4000;
	return (rt > 0) ? TRUE : FALSE;
}

BOOL g_IsDraw_CL_Arrow()
{
	BOOL rt = (int)g_Arr_Ini[CHECK_ARROW] & 1;
	return rt;
}

UINT g_GetGrobalSnapMode(){return (UINT)g_Arr_Ini[BIT_SNAP_MODE];}
void g_SetGrobalSnapMode(int val){g_Arr_Ini[BIT_SNAP_MODE] = (double)val;}
double g_GetAngleUnderCut(){return g_Arr_Ini[ANG_WIRE_UNDERCUT];}
double g_GetWireDiameter(){return g_Arr_Ini[LNG_WIRE_DIAMETER];}
double g_GetLength_Short(){return g_Arr_Ini[LNG_WIRE_SHORT];}

int g_Get_Select_Length(){return (int)g_Arr_Ini[g_ini_SEL_PIXEL];}
void g_Set_Select_Length(int val){g_Arr_Ini[g_ini_SEL_PIXEL] = (double)val;}

double g_Get_CornerFillet_Length(){return g_Arr_Ini[LNG_CL_CORNER_FILLET];}
void g_Set_CornerFillet_Length(double val){g_Arr_Ini[LNG_CL_CORNER_FILLET] = val;}

double g_Get_Number_Height(){return g_Arr_Ini[LNG_CL_NUM];}
void g_Set_Number_Height(double val){g_Arr_Ini[LNG_CL_NUM] = val;}
double g_GetIngore_EntLength(){return g_Arr_Ini[g_ini_INGORE_ENT_LENGTH];}
void g_SetIngore_EntLength(int val){g_Arr_Ini[g_ini_INGORE_ENT_LENGTH] = (double)val;}
CString *g_Get_Height_Land(){return &g_stLandHeight;}
double g_GetIniHT_Taper_Z1(){return g_Arr_Ini[LNG_HT_TAPER_Z1];}
double g_GetIniHT_Taper_Z2(){return g_Arr_Ini[LNG_HT_TAPER_Z2];}
double g_GetIniHt_Taper_Z5(){return g_Arr_Ini[LNG_HT_TAPER_Z5];}
double g_GetIniHT_Product(){return g_Arr_Ini[LNG_HT_PRODUCT];}
double g_GetAngleTaperMin(){return fabs(g_Arr_Ini[LNG_ANG_TP_MIN]);}
double g_GetAutoCutDist(){return g_Arr_Ini[LNG_AUTO_WIRE_DIST];}
double g_GetAutoCutWidth(){return g_Arr_Ini[LNG_AUTO_WIRE_WIDTH];}

void g_Set_Height_Land(CString * str){g_stLandHeight = *str;}
void g_Set_Taper_Z1(double val){g_Arr_Ini[LNG_HT_TAPER_Z1] = val;}
void g_Set_Taper_Z2(double val){g_Arr_Ini[LNG_HT_TAPER_Z2] = val;}
void g_Set_Taper_Z5(double val){g_Arr_Ini[LNG_HT_TAPER_Z5] = val;}
void g_Set_HT_Product(double val){g_Arr_Ini[LNG_HT_PRODUCT] = val;}
void g_SetAngleTaperMin(double val){g_Arr_Ini[LNG_ANG_TP_MIN] = val;}
void g_SetAutoCutDist(double val){g_Arr_Ini[LNG_AUTO_WIRE_DIST] = val;}
void g_SetAutoCutWidth(double val){g_Arr_Ini[LNG_AUTO_WIRE_WIDTH] = val;}

//////////////////////waterjet
void g_Set_Water_HighPressCode(double val){g_Arr_Ini[LNG_HT_TAPER_Z5] = val;}
void g_Set_Water_LowPressCode(double val){g_Arr_Ini[LNG_HT_TAPER_Z1] = val;}
void g_Set_Water_MarkingCode(double val){g_Arr_Ini[LNG_ANG_TP_MIN] = val;}
void g_Set_Water_CancelCode(double val){g_Arr_Ini[LNG_SELECT_ELE] = val;}
double g_Get_Water_Matirial_X(){return g_Arr_Ini[LNG_MAT_X];}
double g_Get_Water_Matirial_Y(){return g_Arr_Ini[LNG_MAT_Y];}
double g_Get_Water_Margin(){return g_Arr_Ini[LNG_MAGNET];}
void g_Set_Water_Matirial_X(double val){g_Arr_Ini[LNG_MAT_X] = val;}
void g_Set_Water_Matirial_Y(double val){g_Arr_Ini[LNG_MAT_Y] = val;}
void g_Set_Water_Magent(double val){g_Arr_Ini[LNG_MAGNET] = val;}

void g_SetWaterArrange(CClLinkList * pLink)
{
	g_pWaterArrange = pLink;
}

CClLinkList * g_GetWaterArrange()
{
	return g_pWaterArrange;
}

int g_Get_Water_HighPressCode()
{
	int sum = (int)g_Arr_Ini[LNG_HT_TAPER_Z5];
	sum = sum & 0xffff0000;
	sum = sum >> 16;
	return sum;
}
int g_Get_Water_HighPressCancel()
{
	int sum = (int)g_Arr_Ini[LNG_HT_TAPER_Z5];
	sum = sum & 0xffff;
	return sum;
}

int g_Get_Water_LowPressCode()
{
	int sum = (int) g_Arr_Ini[LNG_HT_TAPER_Z1];
	sum = sum & 0xffff0000;
	sum = sum >> 16;
	return sum;
}

int g_Get_Water_LowerPressCancel()
{
	int sum = (int)g_Arr_Ini[LNG_HT_TAPER_Z1];
	sum = sum & 0xffff;
	return sum;
}

int g_Get_Water_MarkingCode()
{
	int sum = (int)g_Arr_Ini[LNG_ANG_TP_MIN];
	sum = sum & 0xffff0000;
	sum = sum >> 16;
	return sum;
}

int g_Get_Water_MarkingCancel()
{
	int sum = (int)g_Arr_Ini[LNG_ANG_TP_MIN];
	sum = sum & 0xffff;
	return sum;
}

int g_Get_Water_UltraCode()
{
	int sum = (int)g_Arr_Ini[LNG_HT_TAPER_Z2];
	sum = sum & 0xffff0000;
	sum = sum >> 16;
	return sum;
}

int g_Get_Water_UltraCancel()
{
	int sum = (int)g_Arr_Ini[LNG_HT_TAPER_Z2];
	sum = sum & 0xffff;
	return sum;
}

//////////////////////////////////////////////
double g_GetAngleJoinCutApp(){return g_Arr_Ini[ANG_JOIN_APP];}
double g_GetLngSelectEleWire(){return g_Arr_Ini[LNG_SELECT_ELE];}
double g_GetSizePoint(){return g_Arr_Ini[g_ini_POINT_SIZE];}
double g_GetAngleCircle(){return g_Arr_Ini[ANGLE_CIRCLE];}
double g_GetLengthWireChain(){return g_Arr_Ini[LNG_APP_WIRE_CHAIN];}
double g_GetHeightText(){return g_Arr_Ini[g_ini_HT_TEXT];}
double g_GetHeightDim(){return g_Arr_Ini[g_ini_HT_DIM];}
void g_SetHeightDim(double ht){g_Arr_Ini[g_ini_HT_DIM] = ht;}
double g_GetDimArrowSize(){return g_Arr_Ini[g_ini_DIM_ASIZE];}
void g_SetDimArrowSize(double ht){g_Arr_Ini[g_ini_DIM_ASIZE] = ht;}
double g_GetDimGap(){return g_Arr_Ini[g_ini_DIM_GAP];}
void g_SetDimGap(double ht){g_Arr_Ini[g_ini_DIM_GAP] = ht;}

double GetSplineTolerance(){return g_Arr_Ini[g_ini_SPLINE_STEP];}
double GetCircleTolerance(){return g_Arr_Ini[g_ini_CIRCLE_TOL];}
double GetTolerance4Axis(){return g_Arr_Ini[LNG_APP_WIRE_JOIN];}
double GetLengthWireJoin(){return g_Arr_Ini[LNG_APP_WIRE_CHAIN];}
double GetLengthWireChaiin(){return g_Arr_Ini[LNG_APP_WIRE_CHAIN];}
void g_SetValueArr(int no,double val){g_Arr_Ini[no] = val;}
double g_GetValueArr(int no){return g_Arr_Ini[no];}
double * g_GetIniArray(){return g_Arr_Ini;}
double * g_GetOffsetData(){return g_pOffset_arr;}
double g_GetAutoSaveTime(){return g_Arr_Ini[g_ini_SAVETIME];}
WIRE_COLOR_DATA * g_GetWireColorData(){return g_pWireColorData;}
UINT * g_GetPrintColorData(){return g_pPrintColor;}
UINT g_GetPrintColorNo(int no){return g_pPrintColor[no];}
CWireSetInfor * g_GetWireSetInfor(){return g_pWireSetInfor;}
double g_GetOffsetValue(int no)
{
	double val = 0;
	if(no <= 999)
	{
		val = g_pOffset_arr[no];
//		if(fabs(val) > 1.)
//		{
	//		val = val / 100.;
//		}
	}
	return val;
}
void g_SetOffsetValue(int no,double val)
{
	if(no <= 999)
		g_pOffset_arr[no] = val;
}

CWireSetInfor * g_GetWireCondition(){return g_pWireSetInfor;}
CCompanyList * g_GetCompanyList(){return g_pCompanyList;}
TCHAR ** g_GetStr_Array(){return g_Arr_ch;}
double	g_RateAcute(){return g_Arr_Ini[RATE_APP_WIRE_ACUTE_HOLE];}
double	g_RateObtuse(){return  g_Arr_Ini[RATE_APP_WIRE_OBTUSE_HOLE];}
double	g_RateAppHole(){return  g_Arr_Ini[RATE_APP_WIRE_APP_HOLE];}
double	g_Waterjet_Home_X(){return  g_Arr_Ini[ANG_ACUTE_MIN];}
double	g_Waterjet_Home_Y(){return  g_Arr_Ini[ANG_ACUTE_MAX];}
double	g_angUnderAcuteMin(){return  g_Arr_Ini[ANG_ACUTE_MIN];}
double	g_angUnderAcuteMax(){return  g_Arr_Ini[ANG_ACUTE_MAX];}
double	g_angUnderObtuseMin(){return  g_Arr_Ini[ANG_OBTUSE_MIN];}
double	g_angUnderObtuseMax(){return  g_Arr_Ini[ANG_OBTUSE_MAX];}
double	g_lngChain_cl(){return  g_Arr_Ini[LNG_APP_WIRE_CHAIN];}
double	g_radCornerRound(){return  g_Arr_Ini[RAD_CORNER_ROUND];}

void g_WriteOffsetData()
{
	CString strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("post\\offset.dat");
	FILE * in = NULL;
	in = _tfopen(strFile.GetBuffer(),_T("wb"));
	if(in  == NULL)
	{
			AfxMessageBox(_T("Can't save offset.dat"));
	}
	else
	{
		fwrite(g_pOffset_arr, sizeof(double),NO_OFFSET_ARR, in);
	  fclose(in);
	}
}

void g_WriteColorCndData()
{
	CString strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("post\\color.cnd");
	FILE * in = NULL;
	in = _tfopen(strFile.GetBuffer(),_T("wb"));
	if(in  == NULL)
	{
			AfxMessageBox(_T("Can't save color.cnd"));
	}
	else
	{
		UINT ver = 0x100;
		fwrite(&ver, sizeof(UINT),1, in);
		for(int i = 0; i < MAX_COLOR; i++)
		{
			fwrite(&g_pWireColorData[i].nFlag, sizeof(UINT),1, in);
			for(int nCol = 0; nCol < MAX_WIRE_COLOR_DATA_COL; nCol++)
			{
				for(int nRow=0; nRow < MAX_WIRE_COLOR_DATA_ROW; nRow++)
					fwrite(g_pWireColorData[i].data[nCol][nRow], sizeof(double),MAX_MACHINE_NO, in);
			}
		}
	  fclose(in);
	}
}

BOOL  g_StrSlash2double(CString str,double & drad,double & srad)
{
	BOOL rt = TRUE;
	int n;
	n = str.Find('/');
	if(n < 0)
	{
		drad = _tstof(str);
		srad = 0;
		return rt;
	}
	CString s = str.Left(n);
	drad = _tstof(s);
	str.Delete(0,n+1);
	srad = _tstof(str);
	return rt;
}

void g_PrintLine(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,CDPoint pt1,CDPoint pt2,REALRECT * rect ,COLORREF color,int ltype,int penwidth)
{
	MyELEMENT ele;
	double scale;
	scale = ptBase.z;
	if(g_DetectLine2In(rect->left,rect->bottom,rect->right,rect->top,pt1.x,pt1.y,pt2.x,pt2.y,ele))
	{
//		PlotEntityLine(pView,hdc,RGB(255,0,0),CDPoint(ele.ptStart.x,ele.ptStart.y),CDPoint(ele.ptEnd.x,ele.ptEnd.y));

		CPen pen,* pOldPen;
		g_GetPenStyle(color,ltype,penwidth,pen,TRUE);
//		pDC->SetROP2(R2_COPYPEN);
		pOldPen = pDC->SelectObject(&pen);
		CDPoint pt;
		pt1 = pt1.Scale(ptBase,scale,scale);
		pt1 *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		pt2 = pt2.Scale(ptBase,scale,scale);
		pt2 *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		CDPoint ptPrintPageCenter = CDPoint(pInfo->m_rectDraw.right/2.,fabs(pInfo->m_rectDraw.top/2.));

		ptBase *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		pt1 += (ptPrintPageCenter - ptBase);
		pt2 += (ptPrintPageCenter - ptBase);

//    pDC->MoveTo(100,2000);
//		pDC->LineTo(300,2000);


    pDC->MoveTo((int)pt1.x,(int)pt1.y);
		pDC->LineTo((int)pt2.x,(int)pt2.y);
		pDC->SelectObject(pOldPen);	
	}
}

void g_PrintText(CDC* pDC, CPrintInfo* pInfo, COLORREF col,CDPoint pt, CDPoint ptTar, REALRECT * rect,CString * pStr,double dFSize,int PenWidth,int justfication)
{
	int size = pStr->GetLength();
	char cWrite;
	CDPoint pt1,pt2,ptOrg;
	ptOrg = ptTar;
	int just_x,just_y;
	just_x = justfication & TA_CENTER;
	just_y = justfication & TA_BOTTOM;
	switch(just_x)
	{
		case TA_RIGHT:break;
	}

	double scale = pt.z;
//	ptOrg = ptOrg.Scale(pt,scale,scale);
	pt.z = 1;  // 비율 고정

	for(int j = 0; j < size; j++)
	{
		cWrite = (char)*pStr[j];
		int nn;
		for (int n=0; n<g_nFont; n++)
		{
			if (g_pFont[n].m_cCode == cWrite)
				nn = n;
		}

		// Draw Font
		if (nn > -1)
		{
			for (int i=0; i<g_pFont[nn].m_nLine; i++)
			{
				pt1 = CDPoint(g_pFont[nn].m_arrX[i*2+0]*dFSize*0.7/12,g_pFont[nn].m_arrY[i*2+0]*dFSize/12);
				pt1.x = pt1.x + (dFSize * 0.7 * j);
				pt1 += ptOrg;

				pt2 = CDPoint(g_pFont[nn].m_arrX[i*2+1]*dFSize*0.7/12,g_pFont[nn].m_arrY[i*2+1]*dFSize/12);
				pt2.x = pt2.x + (dFSize * 0.7 * j);
				pt2 += ptOrg;
				g_PrintLine(pDC,pInfo,NULL,pt,pt1,pt2,rect,col,0,PenWidth);
			}
		}
	 }  // for
}
void RemoveMatrix(int cnt)
{
	int size = g_Matrix_arr->GetSize();
	SGLMatrix44 * pMat;
	pMat = (SGLMatrix44 *)g_Matrix_arr->GetAt(size-1);
	delete pMat;
	g_Matrix_arr->RemoveAt(size-1);
}
void RemoveAllMatrix()
{
	int size = g_Matrix_arr->GetSize();
	SGLMatrix44 * pMat;
	for(int i =0; i < size; i++)
	{
		pMat = (SGLMatrix44 *)g_Matrix_arr->GetAt(i);
		delete pMat;
	}
	g_Matrix_arr->RemoveAll();
}

void ConvertMatrix(CDPoint pt,double& x,double &y,double &z)
{
	CDPoint ptc;
	ptc = pt;
	SGLMatrix44 * pMat = NULL;
	int cntm = g_Matrix_arr->GetSize();
	for(int i = cntm-1; i >= 0; i--)
	{
		pMat = (SGLMatrix44*)g_Matrix_arr->GetAt(i);
		ptc = pMat->operator*(pt);
	}
	x = ptc.x;
	y = ptc.y;
	z = ptc.z;
}

void ConvertMatrixReal(REALPOINT & pt,double& x,double &y,double &z)
{
	REALPOINT ptc;
	ptc = pt;
	SGLMatrix44 * pMat = NULL;
	int cntm = g_Matrix_arr->GetSize();
	for(int i = cntm-1; i >= 0; i--)
	{
		pMat = (SGLMatrix44*)g_Matrix_arr->GetAt(i);
		ptc = pMat->operator*(pt);
	}
	x = ptc.x;
	y = ptc.y;
	z = ptc.z;
}


void g_GetPenStyle(COLORREF col,int ltype,int wd,CPen & pen,BOOL bPrint)
{
	PLTYPE ptype = g_pDArray->GetLineTypeHandle(ltype);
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


void g_RemoveTail_Zero_Str(CString & str)
{
////// 꼬리에 0를 버린다.
	int nFind = str.Find('.');
	if(nFind > 0)
	{
		CString strleft = str.Left(nFind);
		CString strright = str.Mid(nFind+1);
		do
		{
			nFind = strright.GetLength();
			if(nFind == 0)
				break;
			if(strright.GetAt(--nFind) == '0')
				strright = strright.Left(nFind);
			else
				break;
		}while(strright.GetLength() > 0);
		str.Format(_T("%s.%s"),strleft,strright);
	}
}

double g_Str2Double(int no,CString str)
{
	double val;
	val = _wtof(str);
	return val;
}
void g_DoubleToStr(int no,double val,CString * str)
{
	CString str1;
	switch (no)
	{
		case -1 : str1 = "%d"; break;
		case 0 : 
			str1 = "%0.0f"; 
			val = ROUNDING(val,0);
		break;
		case 1: 
			str1 = "%0.1f"; 
			val = ROUNDING(val,1);
		break;
		case 2: 
			str1 = "%0.2f"; 
			val = ROUNDING(val,2);
		break;
		case 3: 
			str1 = "%0.3f"; 
			val = ROUNDING(val,3);
		break;
		case 4: 
			str1 = "%0.4f"; 
			val = ROUNDING(val,4);
		break;
		case 5: 
			str1 = "%0.5f"; 
			val = ROUNDING(val,5);
		break;
		case 6: 
			str1 = "%0.6f"; 
			val = ROUNDING(val,6);
		break;
		default: 
			str1 = "%0.8f"; 
			val = ROUNDING(val,8);
		break;
	}
	if(no == -1)
	{
		str->Format(str1,(int)val);
		return;
	}
	else
		str->Format(str1,val);
	g_RemoveTail_Zero_Str(*str);
	return;
}

LTYPE * g_pGetLineType(int layer)
{
	CDrawLinkProperty * pGrp;
	pGrp = g_pDArray->GetAt(layer);
	return pGrp->GetLineType();
}

int g_GetLineType(int layer)
{
	int linetype;
	CDrawLinkProperty * pGrp;
	pGrp = g_pDArray->GetAt(layer);
	if(pGrp == NULL)
		linetype = LINETYPE_HIDDEN;
	else
		linetype = pGrp->GetNoLineType();
	return linetype;
}

HDC g_GetHDC()
{
	return g_hdcDrawView;
}

HGLRC g_GetHGLRC()
{
	return g_gl_hRC;
}

VIEW * g_GetVIEW()
{
	return g_pDrawView;
}

int g_GetLayerColor(int no)
{
	CDrawLinkProperty * pGrp;
	int col=0;
	pGrp = g_pDArray->GetAt(no);
	if(pGrp == NULL)
		col = COLOR_WHITE;
	else
		col = pGrp->GetColor();
	return col;
}
void g_GetMachineNo(UINT & no_mach,UINT & no_cut,UINT & no_mat,UINT & no_thick)
{
//	 no_mach = g_pWireSetInfor->GetMachineNo();
	 no_cut = g_pWireSetInfor->GetCutNoGrid();
	 no_mat = g_pWireSetInfor->GetMatrialNo();
	 no_thick = g_pWireSetInfor->GetThickNo();
	return;
}

void  g_SendMessageLog(int mode,int n,PVOID pVoid)
{
	CString str;
	CString * strTemp = (CString*)pVoid;
	switch(mode)
	{
		case MSG_COMMAND_STR:
		::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)strTemp->GetBuffer());break;
		case MSG_LOG:
		::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_LOG,(LPARAM)strTemp->GetBuffer());break;
		case MSG_NONE:
		::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)strTemp->GetBuffer());break;
	}
}


void g_InitGlobalData()
{
	int len;
	ZeroMemory(g_Arr_Ini,sizeof(double)*g_NO_ARR);
//	len = _msize(g_Arr_ch);
//	ZeroMemory(g_Arr_ch,len);

	for(int i = 0; i < g_NO_ARR; i++)
	{
		len = _msize(g_Arr_ch[i]);
		ZeroMemory(g_Arr_ch[i],len);
	}
}

void g_DefCenterPt(VIEW * pView,double x11,double y11,double x12,double y12)
{
	double x1 = x11;
	double y1 = y11;
	double x2 = x12;
	double y2 = y12;
	x1 = __min(x11,x12);
	y1 = __min(y11,y12);
	x2 = __max(x11,x12);
	y2 = __max(y11,y12);

	pView->CenterX = (x2 + x1) / 2.;
	pView->CenterY = (y2 + y1) / 2.;

	pView->ViewLeft = ((x1 - pView->CenterX) * 1.05) + pView->CenterX;
	pView->ViewBottom = ((y1 - pView->CenterY) * 1.05) + pView->CenterY;
	pView->ViewRight = ((x2 - pView->CenterX) * 1.05) + pView->CenterX;
	pView->ViewTop = ((y2 - pView->CenterY) * 1.05) + pView->CenterY;

//	pView->ViewBottom = y1 - VIEW_MARGIN;
//	pView->ViewLeft = x1 - VIEW_MARGIN;
//	pView->ViewTop = y2 + VIEW_MARGIN;
//	pView->ViewRight = x2 + VIEW_MARGIN;

	pView->WindowCen_X = (pView->WindowRight + pView->WindowLeft) / 2;
	pView->WindowCen_Y = (pView->WindowBottom + pView->WindowTop) / 2;

	double s1 = (pView->WindowRight - pView->WindowLeft) / (pView->ViewRight - pView->ViewLeft);
	double s2 = (pView->WindowBottom - pView->WindowTop) / (pView->ViewTop - pView->ViewBottom);
//		double s1 = pView->WindowRight / (pView->ViewRight - pView->ViewLeft);
//		double s2 = pView->WindowBottom  / (pView->ViewTop - pView->ViewBottom);
//	pView->CenterX = (x2 + x1) / 2.;
//	pView->CenterY = (y2 + y1) / 2.;
	pView->ZoomLevel = __min(s1,s2);
	return;
}

int g_RGB2ColorNo(COLORREF color)
{
	int r,g,b,col;
	int br,bg,bb;
  r = GetRValue(color);
  g = GetGValue(color); 
  b = GetBValue(color);
	int no_min=int(MAX_COLOR*3);
	int no;
	for(int i = 1; i< MAX_COLOR ; i++)
	{
		br = GetRValue(CadColor[i]);
		no = abs(r-br);
		bg = GetGValue(CadColor[i]); 
		no += abs(g-bg);
		bb = GetBValue(CadColor[i]);
		no += abs(b-bb);
		if(no < no_min)
		{
			no_min = no;
			col = i;
		}
	}
	return col;
}

void g_SaveTextHeight()
{
	CWinApp *pApp = AfxGetApp();
	CString str;
	str.Format(_T("%0.2f"),g_Arr_Ini[g_ini_HT_TEXT]);
	pApp->WriteProfileString(_T("INITIAL"), _T("HT_TEXT"),str);
}

void g_SaveIni()
{
	CString strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("post\\mycamini.cnd");
	FILE * in = NULL;
	in = _tfopen(strFile.GetBuffer(),_T("wb"));
	if(in  == NULL)
	{
			AfxMessageBox(_T("Can't save mycamini.cnd"));
	}
	else
	{
		int len;
		fwrite(g_Arr_Ini, sizeof(double),g_NO_ARR, in);
		for (int i =0; i < g_NO_ARR; i++)
		{
			len = _msize(g_Arr_ch[i]);
			fwrite(g_Arr_ch[i], len,1, in);
		}
	  fclose(in);
	}
	CWinApp *pApp = AfxGetApp();
	CString str;
	str = g_Arr_ch[NO_INW_FILENAME];
	pApp->WriteProfileString(_T("INITIAL"), _T("DEF_FNAME"),str);
	str = g_Arr_ch[NO_INW_POSTNAME];
	pApp->WriteProfileString(_T("POST"), _T("MachName"),str);
}

void g_SaveIni_AutoCut_Param()
{
	CString strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("post\\mycamini.cnd");
	FILE * in = NULL;
	in = _tfopen(strFile.GetBuffer(),_T("wb"));
	if(in  == NULL)
	{
			AfxMessageBox(_T("Can't save mycamini.cnd"));
	}
	else
	{
		int len;
		fwrite(g_Arr_Ini, sizeof(double),g_NO_ARR, in);
		for (int i =0; i < g_NO_ARR; i++)
		{
			len = _msize(g_Arr_ch[i]);
			fwrite(g_Arr_ch[i], len,1, in);
		}
	  fclose(in);
	}
}

#define READ_PASS "rpassoi"
#define WRITE_PASS "wpassch"
#define  WRITE_PASS_2 "wboyoun"
#define READ_PASS_2 "rjungwoo"

BOOL ReduceCount(char * wp,char * pID,int noMax)
{
		BOOL bRet = TRUE;
	char * szTemp;
	CString szPd;
  char ProductID[16];   
	memset(ProductID,0,sizeof(ProductID));
	szPd = CharToString(pID);
	int cnt;
	cnt = szPd.Find(_T("501"));
	if(cnt > 0)
		return bRet;
	else
	{
		cnt = szPd.Find('-');
		if(cnt < 0)
		{
			szPd = szPd + _T("-1\n");
			szTemp = StringToChar(szPd);
			strcpy(ProductID,szTemp);
			bRet = GA_SetProductID(&g_EleDevCtx, ProductID, wp);
			delete szTemp;
		}
		else
		{
			CString szDate,szNo;
			int no;
			szDate = szPd.Left(cnt);
			szNo = szPd.Mid(cnt+1);
			no = _ttoi(szNo);
			if(no == 0)
				return FALSE;
			else
			{
				if(g_OldLockcnt == no)
					return FALSE;
				if(no < noMax)
				{
					g_OldLockcnt = no;
					no++;
					szPd.Format(_T("%s-%d\n"),szDate,no);
					szTemp = StringToChar(szPd);
					strcpy(ProductID,szTemp);
					bRet = GA_SetProductID(&g_EleDevCtx, ProductID, wp);
					delete szTemp;
					return TRUE;
				}
				else
					return FALSE;
			}
		}
	}
	return bRet;
}

BOOL get_approve_Mycam2()
{
	BOOL bRet = FALSE;
	char ProductID[16];   
  char CompanyID[16];   
	char  DEF_C_ID[] = "WorldTech01";  //16 max
	int cnt;
	CString str;
	if(GA_FindOpenSenselock(&g_EleDevCtx))
	{
		bRet = GA_GetCompanyID(&g_EleDevCtx, CompanyID);
		if(bRet)
		{
			cnt = strcmp(CompanyID,DEF_C_ID);
			if(cnt != 0) 
			{
				str.Format(_T("**CompanyID is mitmatch"));
				g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
				return FALSE;
			}
		}

		char MaxCount[20];  // 
		memset(MaxCount,0,sizeof(MaxCount));
		bRet = GA_GetMaxCount(&g_EleDevCtx, MaxCount, READ_PASS);
		if(bRet == TRUE)
		{
			memcpy(MaxCount,"9999", sizeof("9999"));
			bRet = GA_SetMaxCount(&g_EleDevCtx, MaxCount, WRITE_PASS);
		}
		else
		{
			str.Format(_T("**serial number isn't matched"));
			g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
		}
	}
	else
	{
			str.Format(_T("**Lock not found"));
			g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
	}
	return bRet;
}

BOOL Checklock()
{
//	CString str= _T("**FindLock-start");
//	g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	BOOL bRet = FALSE;
	char ProductID[16];   
//  char inUserData[64]; //사용자 데이터 읽고 쓰기 가능
//	if(g_bLock == FALSE) return FALSE;
//	bRet = GA_FindOpenSenselock(&g_EleDevCtx);
	bRet = findlock(true);
	if(bRet == TRUE)
	{
//		CString str;
//		str= _T("**FindLock-Done");
//		g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
		return TRUE;
	}

	if(bRet == TRUE)
	{
		return TRUE;
		char MaxCount[20];  // 
		memset(MaxCount,0,sizeof(MaxCount));
		memset(ProductID,0,sizeof(ProductID));
		CString str;
		bRet = GA_GetMaxCount(&g_EleDevCtx, MaxCount, READ_PASS);
//		str.Format(_T("**FindLock-step %d,%d"), MaxCount,bRet);
//		g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
		if(bRet == TRUE)
		{
			unsigned short  no;
			no = atoi(MaxCount);
			str.Format(_T("no  = %d\n"),no);
			g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
			if(no == 0)
			{
//				str= _T("**FindLock-Done");
//				g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
				return TRUE;
			}
	/*		else if(no < 3)
			{
				char * szTemp;
				no++;
				memset(MaxCount,0,sizeof(MaxCount));
				CString szMax;
				szMax.Format(_T("%d"),no);
				szTemp = StringToChar(szMax);
				strcpy(MaxCount,szTemp);
				str.Format(_T("**FindLock-step-2%c"),szTemp);
				g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
				bRet = GA_SetMaxCount(&g_EleDevCtx, MaxCount, WRITE_PASS_2);
				delete szTemp;
			}
	*/
			else
				bRet = FALSE;
		}
		else
		{
			memset(MaxCount,0,sizeof(MaxCount));
//			str= _T("**FindLock-old-1");
//			g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			bRet = GA_GetProductID(&g_EleDevCtx, ProductID, READ_PASS);
			if(bRet == TRUE)
			{
//				str= _T("**FindLock-old-2");
//				g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
//				bRet = ReduceCount(WRITE_PASS,ProductID,500);
			}
		}
		GA_CloseSenselock(&g_EleDevCtx);
//		str= _T("**FindLock-Done");
//		g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	}
	else
	{
		char * error[] = {
			"LC_SUCCESS",
			"LC_OPEN_DEVICE_FAILED",
			"LC_FIND_DEVICE_FAILED",
			"LC_INVALID_PARAMETER",
			"LC_INVALID_BLOCK_NUMBER",
			"LC_HARDWARE_COMMUNICATE_ERROR",
			"LC_INVALID_PASSWORD",
			"LC_ACCESS_DENIED",
			"LC_ALREADY_OPENED",
			"LC_ALLOCATE_MEMORY_FAILED",
			"LC_INVALID_UPDATE_PACKAGE",
			"LC_OTHER_ERROR"
		};
		int res,handle;
    LC_software_info softInfo;
    res = LC_get_software_info(&softInfo);
    if(res) 
		{
      printf("get_software_info failed\n");
			printf("ERROR CODE: %s\n",error[res]);
       return FALSE;
    }
		CString str = _T("**Lock not found");
    res = LC_open(0x3f3f3f3f, 0, &handle);
    if(res != 0) 
		{
			g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
			MessageBeep((WORD)-1);
       return FALSE;
    }
 //   printf("\nopen success!\n");

    // verify normal user password
//    res = LC_passwd(handle, 1, (unsigned char *) "12345678");  
    res = LC_passwd(handle, 1, (unsigned char *) "wt4164hl");  
    if(res != 0) 
		{
			str = _T("**Invalid password");
			g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
			MessageBeep((WORD)-1);
		}
		else
		{
			bRet = TRUE;
		}
	CString szCnt,szno;
	unsigned char newoutdata[512];
  res = LC_read(handle, 0, newoutdata);
	szCnt = newoutdata;
	szno = szCnt.Left(3);
	int cnt = _wtoi(szno);
	if(cnt != 999)
	{
		if(cnt >= 998)
		{
			str = _T("**Invalid password No,Please check with worldtek.co.kr");
			g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str);
			MessageBeep((WORD)-1);
			bRet = FALSE;
		}
		else
		{
			cnt++;
			char buf[10];
			sprintf(buf,"%d",cnt);
			newoutdata[0] = (unsigned char)buf[0];
			newoutdata[1] = (unsigned char)buf[1];
			newoutdata[2] = (unsigned char)buf[2];
			res = LC_write(handle, 0, newoutdata);
//			memcpy(buf,"월드테크",8);
//			res = LC_write(handle, 64, newoutdata);
		}
	}
     LC_close(handle);
	}
	return bRet;
}
BOOL findlock(bool bIni)
{
	BOOL bRet = FALSE;
	int count = 1;
//  char sTemp[256];  //넉넉허게

  char SerialNum[8]={0};  // 
  char MaxCount[8]={0};  // 

//  char inProductID[16]; //사용자 제품명 읽고 쓰기 가능
//  char ProductID[16];   
//  char ProductIDRead[8];   
  char CompanyID[16];   
//  char inUserData[64]; //사용자 데이터 읽고 쓰기 가능
//  char nCntData[64]; 
  char MaxCount2[8]={0};


DWORD dwRet = 0;
//DWORD dwRealLen;
 /*lock open */

//	if(!m_bssdkRet) 
//		return false;
		//시리얼 번호 읽기
/*
			char sTemp[256];
		bRet = GA_GetSerialNum(&m_EleDevCtx, SerialNum);
		if (!bRet) return FALSE;
			int ir = atoi(SerialNum);
			wsprintf(sTemp, "Serial Number (헥사): %x ", ir);
			zzz.Format("Serial Number : %x ", SerialNum);
			m_pMDlg->AddString(zzz);

//		TextOut(hdc, 10, 40, sTemp, wsprintf(sTemp, "Serial Number (헥사): %x ", SerialNum));
//
	char UserData[64];
	CString sUsername;
	sUsername = "PD ID : NULL";
	if(GA_GetProductID(&m_EleDevCtx, UserData, READ_PASS))
	{
		int ir = atoi(UserData);
		wsprintf(sTemp, "Serial Number (헥사): %x ", ir);
	  sUsername.Format("PD ID : %s ", UserData);
	}
	m_pMDlg->AddString(sUsername);

*/
//	 bret = GA_CloseSenselock(&m_EleDevCtx);
	char  DEF_C_ID[] = "WorldTech01";  //16 max
	int cnt;
	if(GA_FindOpenSenselock(&g_EleDevCtx))
	{
		bRet = GA_GetCompanyID(&g_EleDevCtx, CompanyID);
		if(bRet)
		{
			cnt = strcmp(CompanyID,DEF_C_ID);
			if(cnt != 0) return FALSE;
		}
//		bRet = GA_GetProductID(&g_EleDevCtx, ProductID, READ_PASS);
//		bRet = GA_GetUserData(&g_EleDevCtx, inUserData, READ_PASS);
		bRet = GA_GetMaxCount(&g_EleDevCtx, MaxCount, READ_PASS);
		if (!bRet) return FALSE;
//		TextOut(hdc, 10, 60, sTemp, wsprintf(sTemp, "Max Count  : %s ", MaxCount));
		int imaxct = atoi(MaxCount);
		if(imaxct == 9999)
		{
			return TRUE;
		}
/*
else if((imaxct == 1) || (imaxct < 0))
		{
//				m_pMDlg->AddString(" S/N miss match ");
				return FALSE;
		}
		else if(imaxct > 1)
		{
			memset(MaxCount,0,8);
			imaxct--;
			memcpy(MaxCount,(LPSTR)"999",3);
			bRet = GA_SetMaxCount(&g_EleDevCtx, MaxCount, WRITE_PASS);
		}
//		GA_CloseSenselock(&g_EleDevCtx);
	}
*/
		else
			bRet = FALSE;
	}
/*lock close */
//  GA_CloseSenselock(&EleDevCtx);
	return bRet;
}

SGLMatrix44 * g_New_Matrix()
{
	SGLMatrix44 * pMat = new SGLMatrix44;
	g_Matrix_arr->Add(pMat);
	int size = g_Matrix_arr->GetSize();
	return pMat;
}

SGLMatrix44 * g_Get_Matrix()
{
	SGLMatrix44 * pMat;
	int size = g_Matrix_arr->GetSize();
	pMat = (SGLMatrix44*)g_Matrix_arr->GetAt(size-1);
	return pMat;
}

void g_Delete_Matrix(SGLMatrix44 * pMat)
{
	int size = g_Matrix_arr->GetSize();
	delete pMat;
	g_Matrix_arr->RemoveAt(size-1);
}

void g_Get_Matrix_identity()
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->identity();
}
void g_Get_Matrix_transpose()
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->identity();
}
void g_Get_Matrix_rotateZ(double angle)
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->rotateZ(angle);
}
void g_Get_Matrix_translate(double x, double y, double z)
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->translate(x,y,z);
}
void g_Get_Matrix_scale(double x, double y, double z)
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->scale(x,y,z);
}
void g_Get_Matrix_mirror_X()
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->mirror_X();
}
void g_Get_Matrix_mirror_Y()
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->mirror_Y();
}

void g_Get_Matrix_accumrotateZ(double angle)
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->accumRotateZ(angle);
}
void g_Get_Matrix_accumtranslate(double x, double y, double z)
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->accumTranslate(x,y,z);
}

void g_Get_Matrix_accumMove(double x, double y, double z)
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->m14 += x;
	pMat->m24 += y;
	pMat->m34 += z;
}

void g_Get_Matrix_accumscale(double x, double y, double z)
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->accumScale(x,y,z);
}
void g_Get_Matrix_accummirror_X()
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->accumMirror_X();
}
void g_Get_Matrix_accummirror_Y()
{
	SGLMatrix44 * pMat;
	pMat = g_Get_Matrix();
	pMat->accumMirror_Y();
}

