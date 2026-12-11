#pragma once
#include "polyline.h"

#define RAD(x) ((x) * 3.1415927 / 180)
#define DEG(x) ((x) * PI_DEG)

/*
CString ShxFontPath()
{
	CString sel = SelectedFontPath();
	if (ShxTypeOf(sel) == 1)
		return sel;
//	return ExeDir() + _T("font\\simplex.shx");
//	return ExeDir() + _T("font\\isocp.shx");
//	return ExeDir() + _T("font\\txt.shx");
	return ExeDir() + _T("font\\romans.shx");
}

*/

class DRAW_EXPORT CMyText : public CDraw
{
public:
	CMyText(void);
	CMyText(int color,int layer);
	virtual ~CMyText(void);
//	CMyFont * m_pFont;
	virtual void Serialize(CArchive& ar);
protected:
//	CString m_sText;
public:
  int    m_fwidths[256]; /* Width of each character in pixels */
  int    m_fheight;      /* Height of characters */
//	CPolyLine * m_pEnt;
	STYLE m_TextStyle;
	UINT m_uFormat;
	double m_lngMax;
	ENTTEXT m_TextStruct;
	std::vector<CDPoint> m_vecPoints;
	const std::vector<CDPoint>& GetPoints() const;

	void DrawStrokes(COLORREF rgb);


public:
	virtual void SetText(HDC hdc,PVIEW pView,LPCTSTR txt=NULL);
	void SetText(LPCTSTR txt);

	int GetPointCount() const;
	CDPoint ptDir;
	UINT GetShapeTypeBits(){return MY_TEXT;}
	TCHAR *TextOutExp(CDC *pDC, RECT rct,TCHAR *szValues,LOGFONT *lf,int iFontSize=11,int iGag=0,
               long nHeight=10,long nWidth=0,float fSpace=1);
	TCHAR *GetLine(CDC *pDC,TCHAR *pDest, TCHAR *pStr, int *len,int margin);

	LPTSTR GetText(){return m_TextStruct.strText;}
	LPTSTR ConvertSpecialText(LPTSTR str);
//	void AddTextData(CDraw * pDraw);
	double GetAngle(){return m_TextStruct.TextData.RotationAngle;}
	double GetAngleRadian(){return m_TextStruct.TextData.RotationAngle*PI/180;}
	void SetAngle(double ang){m_TextStruct.TextData.RotationAngle = ang;}
	double GetHeight(){return m_TextStruct.TextData.Height;}
	double GetRotationAngle(){return m_TextStruct.TextData.RotationAngle;}
	double GetWidthFactor(){return m_TextStruct.TextData.WidthFactor;}
	void SetHeight(double hg){m_TextStruct.TextData.Height = hg;}
	void SetRotationAngle(double hg,bool bRad = false);
	void SetWidthFactor(double hg){m_TextStruct.TextData.WidthFactor = hg;}
	void SetMisc(double hg,double ang,double fac);
	UINT GetTextAglin(BOOL bPrint,HDC hdc, short justfication,CPoint ptBase,LPCTSTR szText,UINT szLen,REALRECT &rect);
	void SetAglinMode(UINT mode){	m_uFormat = mode;}
	UINT GetAglinMode(){return m_uFormat;}
	void SetJustification(short no){m_TextStruct.TextData.Justification = no;}
	short GetJustification(){return m_TextStruct.TextData.Justification;}
	void makeStringFont(TCHAR *str,float ht,GLuint &noList);
	void getBitmap(BITMAP *bmp, LONG width, LONG height);
	char * getGLmonoBits(HDC hDC, HBITMAP hBmp, int* size);
	char * createStringBitmapFont(HDC hDC, HFONT hFont, TCHAR *str, PSIZEL size);
	CString Delete_Zero(CString str);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
	CString GetMessageInfo(CDPoint ptOrg,int mode);

	REALRECT* GetRect();
	void GetRect(REALRECT* pRect);
	CDraw * CreateEle();
	void Duplicate(CDraw * pDraw);
	UINT DecodeText(LPCTSTR TextIn, LPTSTR TextOut);
	void SetBlockScale(double mx,double my,double xs,double ys,double zs,double rot);
	void DrawT2Outline(HDC hDC, LPTTPOLYGONHEADER lpHeader, DWORD size,GLYPHMETRICS gm,CPoint ptMove);
	void SetSecondAlignmentPoint(CDPoint pt);
	CDPoint GetSecondAlignmentPoint();
//	void SetLengthMaxBoundary(double lng){m_lngMax = lng;}
	double GetLngRect_X(){return m_lngMax;}
	void ConvertDxf2MyStyle(PENTTEXT pEntityData,PSTYLE pStyle);
	CDPoint GetTextPoint(){return CDPoint(m_TextStruct.Point0.x,m_TextStruct.Point0.y,m_TextStruct.Point0.z);}
	void SetBasePoint(CDPoint pt){m_ptOrigin = pt;}
	CDPoint GetBasePoint(){return m_ptOrigin;}
	CDPoint GetPoint(BOOL start = TRUE);
	void SetDXFData(LPVOID pEntityData);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DrawEntity(VIEW * pView,CDPoint ptBase,CString stText,double scale, HDC hdc, COLORREF rgbcolor, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Print(CString stText,CDPoint ptOrg,HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int color,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);

	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);
	void Move(CDPoint pt);
	void Move(double x,double y,double z=0);
	void Scale(CDPoint ptbase,double sx,double sy);
	void Rotate(CDPoint ptCen,double ang);
	CSize GetSizeWidth(HDC hdc,CString str);
	virtual void SetRect();
	void SetOriginPoint(double x,double y,double z);
	void SetOriginPoint(CDPoint pt);
	CDPoint GetOriginPoint();
	virtual double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	DECLARE_SERIAL(CMyText)
};