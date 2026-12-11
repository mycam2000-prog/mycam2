#ifndef __CDraw__
#define __CDraw__
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "stdafx.h"
#include "float.h"
#include <vector>
#include <algorithm>   // std::sort#include <cmath>

#include  "resource.h"
#include "../mypoint/pointdef.h"
//#include "..\Mymath\dllmain.h"
#include "..\Interface\vc\drawingdef.h"
#include "uni2ansi.h"


#define MODE_MSG_FULL 0
#define MODE_MSG_POSI 1

#define MARGIN_CLIPPER 2
#define SIZE_ARRAW 15
#define  ZERO 1.e-5
#define  ZERO_3 1.e-3
#define  ZERO_UCS 1.e-4
#define  ZERO_SAME 1.e-7
#define  ZERO_7 1.e-7
#define INTS_TOL 1.e-3
#define TRIM_TOL 1.e-3
#define LASER_JOIN 1.e-3


#define NO_FIND_SNAP 10
#define FIND_NONE 0
#define FIND_END 1
#define FIND_MID 2
#define FIND_CEN 4
#define FIND_TAN 8
#define FIND_INT 0x10
#define FIND_PER 0x20
#define FIND_QRT 0x40
#define FIND_NEAR 0x80
#define FIND_NEAREST 0x100

#define MY_MASK_NONE 0
#define MY_MASK_ALL 0xffffffff
#define MY_LINE 0x01
#define MY_CIRCLE 0x02
#define MY_ARC 0x04
#define MY_POINT 0x8
#define MY_POLYLINE 0x10
#define MY_DIM 0x20
#define MY_TEXT 0x40
#define MY_INSERT 0x80
#define MY_ELLIPSE 0x100
#define MY_PATTERN 0x200
#define MY_LEADER 0x400
#define MY_SPLINE 0x800
#define MY_SOLID 0x1000
#define MY_LWPOLYLINE 0x2000

#define FLAG_SELECT 1
#define FLAG_DELETE 0x02
#define FLAG_FIRST 0x04
#define FLAG_LAST 0x08
#define FLAG_CL_CEN 0x10
#define FLAG_FIND_ABS 0x20
#define METRIC_SCALE 10

#define LINETYPE_BYLAYER 0
#define LINETYPE_CONTINUOS 1
#define LINETYPE_CENTER 2
#define LINETYPE_HIDDEN 3
#define LINETYPE_DASHDOT 4
#define LINETYPE_DASHDOT2 5
#define LINETYPE_RULER LINETYPE_HIDDEN

#define NULL_POINT_X 9999
#define NULL_POINT_Y 9999

#define OFF_LEFT 1
#define OFF_RIGHT 2
#define ARC_CW 2
#define ARC_CW 2
#define ARC_CCW 3
#define LNG_CL 0
#define LNG_DRAW 1
#define SIZE_ARROW 30

#define LASER_NON_CHANGE 0
#define LASER_ENT_HIDDEN 1
#define LASER_CHANGE_NEXT  2
#define LASER_CHANGE_PRE_BOTH  3
#define LASER_ENT_SPLIT  4
#define LASER_TAR_HIDDEN 5
#define LASER_CHANGE_PRE_END  6
#define LASER_CHANGE_NEXT_BOTH  7
#define SAME_NONE_POINT 10
#define SAME_START_POINT 11
#define SAME_END_POINT 12

#define DIR_TO_START 1
#define DIR_TO_END 2
#define DIR_TO_BOTH 3

#define NEAR_START 0
#define NEAR_END 1


class CDrawLinkGroup;
class CDPoint;
class SGLMatrix44;

class DRAW_EXPORT CDraw : public CObject
{
public:
	CDraw();
	~CDraw();
	virtual void Serialize(CArchive& ar) {}

	inline void Vec3Cross(const double a[3], const double b[3], double out[3])
	{
			out[0] = a[1]*b[2] - a[2]*b[1];
			out[1] = a[2]*b[0] - a[0]*b[2];
			out[2] = a[0]*b[1] - a[1]*b[0];
	}

	inline void Vec3Normalize(double v[3])
	{
			double len = sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
			if (len > 1e-12) { v[0]/=len; v[1]/=len; v[2]/=len; }
	}

	inline bool Vec3IsDefault(const double v[3])
	{
			return (fabs(v[0]) < 1e-10 &&
							fabs(v[1]) < 1e-10 &&
							fabs(v[2] - 1.0) < 1e-10);
	}

	// ============================================================
	//  Arbitrary Axis Algorithm
	// ============================================================

	inline void ArbitraryAxis(const double N[3], double Ax[3], double Ay[3])
	{
			static const double WorldZ[3] = {0.0, 0.0, 1.0};
			static const double WorldY[3] = {0.0, 1.0, 0.0};

			if (fabs(N[0]) < (1.0/64.0) && fabs(N[1]) < (1.0/64.0))
					Vec3Cross(WorldY, N, Ax);
			else
					Vec3Cross(WorldZ, N, Ax);

			Vec3Normalize(Ax);
			Vec3Cross(N, Ax, Ay);
			Vec3Normalize(Ay);
	}

// ============================================================
//  OCS point -> WCS point
// ============================================================

inline void OcsToWcs(
    double  px, double py, double pz,
    const double N[3],
    double& wx, double& wy, double& wz)
{
    double Ax[3], Ay[3];
    ArbitraryAxis(N, Ax, Ay);

    wx = px*Ax[0] + py*Ay[0] + pz*N[0];
    wy = px*Ax[1] + py*Ay[1] + pz*N[1];
    wz = px*Ax[2] + py*Ay[2] + pz*N[2];
}

// ============================================================
//  OCS angle -> WCS XY angle
//
//  OCS angle a means direction: cos(a)*Ax + sin(a)*Ay  in WCS
//  Project this direction onto WCS XY plane -> atan2(y, x)
// ============================================================

inline double OcsAngleToWcs2D(double angleDeg, const double Ax[3], const double Ay[3])
{
    double a  = angleDeg * (3.14159265358979323846 / 180.0);
    double dx = cos(a)*Ax[0] + sin(a)*Ay[0];  // WCS X component
    double dy = cos(a)*Ax[1] + sin(a)*Ay[1];  // WCS Y component
    double result = atan2(dy, dx) * (180.0 / 3.14159265358979323846);
    while (result <    0.0) result += 360.0;
    while (result >= 360.0) result -= 360.0;
    return result;
}

private:
	GLuint m_ngenList;

protected:

	REALRECT * m_pRect;
	CDPoint m_ptOrigin;
	UINT m_Selected;
	bool m_bDirty;
	GLuint m_ngenGeom;	// shared geometry list; colour is applied by the m_ngenList / m_ngenList+1 wrappers
//	HMODULE m_hMyMod;

public:
  CDraw * m_pNext, * m_pPre;
	ENTITYHEADER m_Header;
	static bool s_bInListCompile; 

protected:
	void PreSerialize(CArchive& ar);
public:

	void BeginList(GLuint n,GLuint no_com = GL_COMPILE);
	void EndList();

	void SetDisplayDirty(){m_bDirty = true;}
	CDraw * GetNext(){return m_pNext;}
	CDraw * GetPre(){return m_pPre;}
	BOOL dxfSaveHeader(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveHeaderAC1014(FILE* pFile,LPTSTR pLType);
	GLuint GetNoGenList(){return  m_ngenList;}
	void SetNoGenList(GLuint no);
	void CreateSelectList();
//	void SetObjectID(unsigned long int id){m_glObjID = id;}
//	unsigned long int GetObjectID(){return m_glObjID;}
	void SetProperty(VIEW * pView);
	void SetWidth(float wdt){m_Header.Thickness = wdt;}
	ENTITYHEADER * GetEntityHeader(){return &m_Header;}
	int GetShapeType();
	void SetShapeType(int type){m_Header.EntityType = type;}
	int GetLineType();
	LTYPE * GetLineTypePoint();
	void glSetLineType(int ltype,double scale);
	static float s_fHiLightWidth;				// > 0 ?´ë©´ glSetLineType ?ì„œ ???ê»˜ë¡??˜ì´?¼ì´??? ì„ ê·¸ë¦°??
	static void SetHiLightWidth(float w);
	double GetLineWidth();
	bool IsLTypeContinuos();

	unsigned short GetNoTextIndex();
	void SetVisible(unsigned short no);
	void SetCl_StartPoint(BOOL rt);
	BOOL GetCl_StartPoint(){return (m_Selected & FLAG_CL_CEN) ? TRUE : FALSE;}
	unsigned short IsVisible(){return (m_Header.Visible == 0) ? TRUE : FALSE;}
	unsigned short GetVisible(){return m_Header.Visible;}
	double GetLineTypeScale(){return m_Header.LineTypeScale;}
	void SetLineTypeScale(double scale){m_Header.LineTypeScale = scale;}
	unsigned short  GetLayer();
	LPCTSTR GetLayerName();
	int GetColorNo();
	void SetColorText(unsigned int col);
	unsigned int  GetColorText();
	void SetColorOrigin(unsigned int col);
	unsigned int GetColorOrigin();
	BOOL Append(CDraw * pDraw);
	CDPoint GetOriginPoint(CDPoint pt);
	CDPoint GetCenterPoint();
	void SetFindAllow(BOOL bSelected);
	void SetSelected(BOOL bSelected = TRUE);
	void SetDeleted(BOOL bSelected = TRUE);
	void SetFirst(BOOL bSelected = TRUE);
	void SetTrimEntity(BOOL bSelected);
	void SetSecond(BOOL bSelected =TRUE);
	double GetExtrusionX(){return m_Header.ExtrusionDirection[0];}
	double GetExtrusionY(){return m_Header.ExtrusionDirection[1];}
	double GetExtrusionZ(){return m_Header.ExtrusionDirection[2];}
	double * GetExtrusion(){return m_Header.ExtrusionDirection;}
	BOOL IsFindAllow();
	BOOL GetSelected();
	BOOL GetDeleted();
	BOOL GetSecond();
	BOOL IsTrimEntity();
	BOOL GetFirst();
	CDPoint GetPointRectTopLeft();
	CDPoint GetPointRectButtomRight();
	CDPoint GetPointRectMiddle();
	double GetLngRect_X();
	double GetLngRect_Y();
	void PreDuplicate(CDraw * pDraw);
	int RectIn(CDPoint ptMin, CDPoint ptMax,CDPoint pt);
	double BetweenAng(double a1,double a2);
	void PreSetData(int col,int layer,int ltype,float wdt);
	void ClearSelect(BOOL bAll = FALSE);
	void Insert(CDraw * pNext);
	CDPoint _EyeCoordi(double fTheta, double fPhi, CDPoint pt);
	void _Rotate_Z(CDPoint & pt, double mx,double my,double ang);
	void _Scale(CDPoint & pt, double mx,double my, double mz,double sx,double sy,double sz);
	void _Translation(CDPoint & pt, double tx,double ty,double tz=0.);
	bool Extract();
	int L2LInt(CDPoint a1, CDPoint a2,CDPoint b1, CDPoint b2, CDPoint &ptOut);
	int IntSL2C(CDPoint pt1st, CDPoint pt2nd, CDPoint ptCnt, double dRad,CDPoint & ptInt,CDPoint & ptInt2);
	int IntSL2CFun(double a,double b,double c, CDPoint ptCnt, double dRad,CDPoint & ptInt,CDPoint & ptInt2);
  int IntSC2C(CDPoint pt1st, double c1r,CDPoint pt2nd, double c2r, CDPoint & pt1,CDPoint &pt2);
	CDPoint LineTangent(CDPoint ptC1, CDPoint ptC2, double radC2,ELEMENT & ele);
	void LineTanC2C(CDPoint ptC1, double radC1, CDPoint ptC2, double radC2, ELEMENT & pele);
	COLORREF GetColor(int color = COLOR_NORMAL);
	COLORREF GetColorRGB();
	void GetPenStyle(COLORREF col,int ltype,CPen & pen,BOOL bPrint = FALSE);
	void GetPenStyle(COLORREF col,int ltype,int wd,CPen & pen,BOOL bPrint = FALSE);
	void OnPrintLine(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,CDPoint pt1,CDPoint pt2,REALRECT rect,COLORREF color,int ltype,int penwidth);
	void OnPrintLineReal(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALPOINT pt1,REALPOINT pt2,REALRECT rect,COLORREF color,int ltype,int penwidth);
	void Remove_CallList();
	int clipper(double mx1,double my1 ,double mx2,double my2, double x1,double y1 ,double x2,double y2, CDPoint & cpt1,CDPoint & cpt2);
	BOOL RectInWindow(double x1,double y1,double x2,double y2,double sx,double sy,double ex,double ey);
	BOOL IsInRect(CDPoint pt,RECT * pRect=NULL);
	BOOL IsInRect(CDPoint pt,REALRECT * pRect);
	BOOL IsInRect(double lx,double ly,double rx,double ry);
	void SetRect(REALRECT * rect);	
	
	void DrawDashLine(VIEW * pView, HDC hdc, LTYPE & pLType, double x1, double y1, double x2, double y2, COLORREF rgbcolor, double Scale, double PatternStartPoint, double x, double y, double xScale, double yScale, double Rotation);
	void DrawLine(VIEW * pView,HDC hdc, COLORREF rgbcolor,int ltype,CDPoint pt1,CDPoint pt2);
	void PlotEntityLine(VIEW * pView, HDC hdc, COLORREF rgbcolor,int ltype, CDPoint pt1,CDPoint pt2);
	void PlotEntityLine(VIEW * pView, HDC hdc, COLORREF rgbcolor,int ltype, CPoint pt1,CPoint pt2);
	void glDefineBlinked(HDC hdc, HGLRC hRC,double scale=1,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotHidden(HDC hdc, HGLRC hRC,double scale=1,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Set_glDrawColor(COLORREF rgbcolor);
	BOOL IsPtOnArc(CDPoint ptCen,double rad,double sa,double ea,int dir,CDPoint v);
	virtual void glDefineDisplay(HDC hdc, HGLRC hRC,VIEW * pView,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	virtual void DefineDisplay(double scale=1,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	virtual BOOL IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt){return FALSE;}

	virtual BOOL IsPtOnCross(CDPoint pt){return FALSE;}
	virtual  REALRECT * GetRect(){return m_pRect;}
	virtual  BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType){return TRUE;}
	virtual  BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);
	virtual  void Set_Z_Position(double zval){m_ptOrigin.z = zval;}
	virtual  void operator=(CDraw * pDraw);
	virtual CDPoint FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt,CDPoint * ptBase){return CDPoint(0,0,0);}
	virtual  void MoveRect(double x,double y,double z);
	virtual  CString PrintMessage(HWND hwnd,CDPoint * ptOrg){return _T("");}
	virtual  void plotEntityScreen(VIEW * pView, CDC * pDC,int color){}
	virtual  void plotEntityScreen(VIEW * pView, CDC * pDC,int color,CDPoint pt){}
	virtual  void plotEntityScreenCOLORREF(VIEW * pView, CDC * pDC,COLORREF col,BOOL blink){}
	virtual  void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0){}
	virtual  void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0){}
	virtual void DisplayArrow(VIEW * pView, COLORREF rgbcolor,BOOL rvs){};
	virtual void DrawFilledTriangle(CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs){};
	virtual void DrawOffsetArrowOn(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor){};
	virtual void DrawOffsetArrow(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor){};
	virtual void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0){}
	virtual void Display_Matrix(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0){}
	virtual void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0){}
	virtual void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0){}
	virtual void glPlotEntity_Direct(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,   double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0){}
	virtual void glPlotTrace(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0){}
	void glPlotEntityLine(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, int ltype, CDPoint pt1,CDPoint pt2);
	void DisplayLine(CDPoint pt1,CDPoint pt2);
	void DisplayArc(VIEW * pView, int dir,CDPoint ptCen,double rad,double sa,double ea);
	virtual void PrintProperty(){};
	virtual void SetEntityHeader(ENTITYHEADER * pHeader);
	virtual  double GetWeightCenter(double & cx,double & cy){return 0;}
	virtual  double GetAngle(BOOL bForward = TRUE){return 0;}
	virtual  double GetLength(){return 0.;}
	virtual  double GetLength(CDPoint pt){return 0.;}
	virtual  double GetRadius(){return 0.;}
	virtual  int GetDir(){return 0;}
	virtual  void SetDir(int dir) {};
	virtual CDraw * Fillet(CDraw * pNext,CDPoint pt1st,CDPoint pt2nd,double rad){return NULL;}
	virtual  void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo){};
	virtual void SetRect(){	
		m_pRect->bottom = m_pRect->left = DBL_MAX;
		m_pRect->right = m_pRect->top = -DBL_MAX;
	}
	virtual void DrawRect(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	virtual void SetRectAdd(CDraw * pDraw);
	virtual void SetLayer(short lay,bool bChild = false);
	virtual void SetLineType(int type,bool bChild = false);
	virtual void SetColor(short col,bool bChild = false);
	virtual BOOL Reverse();

	virtual CString GetMessageInfo(CDPoint ptOrg,int mode){return _T("Message None");}
	virtual UINT GetShapeTypeBits(){return MY_MASK_ALL;}
	virtual CString GetShapeTypeStr(){return _T("");}
	virtual void DrawBitMap(double dScale, int cx, int cy, double dex, double dey, 
																											double dRealScale, CDC* pDC) {};

	virtual BOOL isInViewableArea(VIEW * pView,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	virtual CString GetStringMisc(){return _T("");}
	virtual void SetStringMisc(CString str){}
//	virtual  void SetDir(short int dir) {}
//	virtual  short int GetDir() {return 0;}
	virtual  void SwapData(){;}
	virtual  double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase) {return 0.;}
	virtual  BOOL ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2);
	virtual int Intersection(ELEMENT * pTar,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele){return 0;}
	virtual  int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele){return 0;}
	virtual void Duplicate(CDraw * pDraw){};
	virtual void Duplicate(ELEMENT & ele){};
	virtual void DuplicateTrim(CDraw * pDraw,CDPoint ptClick,CDPoint ptInt,CDPoint ptCen){};
	virtual void TrimByTangent(double ang,CDPoint ptint,BOOL rvs,BOOL bFirst){};
	virtual int IsNear_Point_StorEnd(CDPoint v){return -1;}
	virtual BOOL IsPtOnLine(CDPoint v,CDPoint & ip,double & lng){return FALSE;}
	virtual BOOL IsPtOnLineLaser(CDPoint v,CDPoint & ip,double & lng){return FALSE;}
	virtual CDPoint GetNearPoint(CDPoint v){return CDPoint(1e5,1e5);}
	virtual CDPoint GetNear_Point_StorEnd(CDPoint v,BOOL brvs = FALSE){return CDPoint(1e5,1e5);}
	virtual BOOL IsPtOn(CDPoint v){return FALSE;}
	virtual BOOL IsPtCrossOn(CDPoint v){return FALSE;}
	virtual BOOL IsPtOnTrim(CDPoint v,double tol){return FALSE;}
	virtual BOOL GetPerpendicular(CDPoint v,CDPoint & ip,double & lng){return FALSE;}
	virtual BOOL IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type){return FALSE;}
	virtual void EyeCoordi(double ex, double ey, double ez){};
	virtual void Scale(double mx,double my,double mz,double sx,double sy,double sz=1.) {};
	virtual void Translation(double tx,double ty,double tz=0.) {};
	virtual void Rotate_Z(double mx,double my,double ang,BOOL bDEC) {};
	virtual void Move(double x,double y,double z=0);
	virtual void MoveMatrix(SGLMatrix44 * pMat){};
	virtual void Move(CDPoint pt);
	virtual void Mirror(CDPoint pt1,CDPoint pt2);
	virtual void Translate(double x, double y, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0,int Xmirror = 0,int Ymirror = 0) {};
	virtual void Rotate(CDPoint ptCen,double ang);
	virtual void Scale(CDPoint ptbase,double sx,double sy){};
	virtual void SetOriginPoint(CDPoint pt);
	virtual CDPoint GetOriginPoint();
	virtual void SetOriginPoint(double x,double y,double z=0){m_ptOrigin = CDPoint(x,y,z);}
	virtual CDPoint GetStartPoint(){return CDPoint(NULL_POINT_X,NULL_POINT_Y);}
	virtual CDPoint GetEndPoint(){return CDPoint(NULL_POINT_X,NULL_POINT_Y);}
	virtual int OffsetSide(CDPoint ptRef){return OFF_LEFT;}
	virtual void OffsetSelf(double OffDist){}
	virtual void OffsetSelf(CDPoint ptBase,double OffDist){}
	virtual CDraw * Offset(double OffDist){return NULL;}
	virtual CDraw * Offset(CDPoint ptBase,double OffDist){return NULL;}
	virtual int Offset(CDPoint ptBase,double OffDist,ELEMENT & ele){return 0;}
	virtual CDPoint GetFirstPoint(){return CDPoint(0,0);}
	virtual CDPoint FarPoint(CDPoint *pt, int &mode){return CDPoint(0,0);}
	virtual CDPoint NearPoint(CDPoint *pt, int &mode){return CDPoint(0,0);}
	virtual CDPoint GetMiddlePoint(){return CDPoint(0,0);}
	virtual CDPoint BreakPoint(double lng,BOOL bst = TRUE){return CDPoint(0,0);}
	virtual BOOL IsSamePosition(CDraw * pDraw){return FALSE;}
	virtual BOOL IsSamePositionLaser(CDraw * pDraw,CDPoint & pt1st,CDPoint & pt2nd,int & mode,double tol = ZERO_SAME){return FALSE;}
	virtual CDraw * CreateEle(){return NULL;}
	virtual CDraw * Create_ClEle(CDPoint pt,bool bstart=true){return NULL;}
	virtual CDraw * Create_ClEle(){return NULL;}
	virtual BOOL Add(CDraw * pDraw,CDPoint pt){return FALSE;}
	virtual BOOL DetectRectIn(CDPoint min,CDPoint max);
	virtual BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele){return FALSE;}
	virtual CDPoint GetPoint(BOOL start = TRUE){return CDPoint(0,0);}
	virtual CDPoint GetPointLength(double lng,BOOL bstart = TRUE){return CDPoint(0,0);}
	virtual void SetPoint(CDPoint pt,BOOL start = TRUE){m_ptOrigin = pt;}
	virtual BOOL Extrusion(double * pExt);
	virtual BOOL IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng){return FALSE;}
	virtual double GetLength(BOOL bStart,CDPoint pt){return 0;}
	virtual CDPoint Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE)
  {
		iNo = -1; 
		lngInt = 0.;
	  return CDPoint(0,0);
	};
	virtual CDPoint IntersectTrim(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE)
  {
		iNo = -1; 
		lngInt = 0.;
	  return CDPoint(0,0);
	};

	virtual BOOL IntersectExtend(BOOL st,double ang, CDraw * pDraw ,CDPoint ptPick,CDPoint & ptint, double & lngInt)
  {
		lngInt = 0.;
	  return FALSE;
	};

//	virtual void Offset(CDPoint ptBase,double OffDist,CLine & line){};

DECLARE_SERIAL(CDraw)
};
#endif __CDraw__

