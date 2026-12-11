#pragma once
#include "polyline.h"
#include "mytext.h"

class CMyText;
class DRAW_EXPORT CMyMText : public CDraw
{
public:
	CMyMText(void);
	CMyMText(int color,int layer);
	~CMyMText(void);

	STYLE m_TextStyle;
	UINT m_uFormat;
	std::vector<CDPoint> m_vecPoints;
	const std::vector<CDPoint>& GetPoints() const;

	ENTMTEXT m_TextStruct;
	virtual void Serialize(CArchive& ar);
protected:
	CDPoint m_ptDir;
	int m_alignment;
	double  m_dLineSpaceFactor;   // DXF group 44, default 1.0
	double  m_dRefWidth;          // DXF group 41, reference rectangle width (0 = no wrap)

public:
	UINT GetShapeTypeBits(){return MY_TEXT;}
	double GetAngle(){return m_TextStruct.TextData.RotationAngle;}
	double GetAngleRadian(){return m_TextStruct.TextData.RotationAngle*PI/180;}
	void SetAngle(double ang){m_TextStruct.TextData.RotationAngle = ang;}
	double GetHeight(){return m_TextStruct.TextData.Height;}
	double GetRotationAngle(){return m_TextStruct.TextData.RotationAngle;}
	double GetWidthFactor(){return m_TextStruct.TextData.WidthFactor;}
	void SetHeight(double hg){m_TextStruct.TextData.Height = hg;}
	void SetRotationAngle(double hg,bool bRad = false);
	void SetWidthFactor(double hg){m_TextStruct.TextData.WidthFactor = hg;}
	UINT GetTextAglin(BOOL bPrint,HDC hdc, short justfication,CPoint ptBase,LPCTSTR szText,UINT szLen,REALRECT &rect);
	void SetAglinMode(UINT mode){	m_uFormat = mode;}
	UINT GetAglinMode(){return m_uFormat;}
	void SetJustification(short no){m_TextStruct.TextData.Justification = no;}
	short GetJustification(){return m_TextStruct.TextData.Justification;}
	LPTSTR GetText(){return m_TextStruct.strText;}
	LPTSTR ConvertSpecialText(LPTSTR str);
	UINT DecodeText(LPCTSTR TextIn, LPTSTR TextOut);
	void SetSecondAlignmentPoint(CDPoint pt);
	CDPoint GetSecondAlignmentPoint();
	void SetOriginTextPoint(CDPoint pt);
	void Move(CDPoint pt);
	void Move(double x,double y,double z);
	CDPoint GetTextPoint(){return CDPoint(m_TextStruct.Point0.x,m_TextStruct.Point0.y,m_TextStruct.Point0.z);}
	void SetMTextData(LPVOID pEntityData);
	CDraw * CreateEle();
	void Duplicate(CDraw * pDraw);
	CString GetMessageInfo(CDPoint ptOrg,int mode);

	void    SetText(HDC hdc, PVIEW pView, LPTSTR txt = NULL);
	void    SyncToBase();   // sync ENTMTEXT -> CMyText::m_TextStruct(ENTTEXT)
	void    DrawMTextPoints(COLORREF rgb);   // render m_vecPoints as GL_LINES
	void    GetAttachment(int& nHor, int& nVer);
	virtual BOOL dxfSaveLine(FILE* pFile, LPTSTR pLType);
	virtual BOOL dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);

	// OpenGL / print output
	void SetRect();
	 void Display(VIEW * pView, COLORREF rgbcolor, int ltype,
												double x = 0, double y = 0, double xScale = 1, double yScale = 1,
	                     double Rotation = 0, double cx = 0, double cy = 0);
	virtual void DisplaySub(VIEW * pView, COLORREF rgbcolor, int ltype,
	                     double x = 0, double y = 0, double xScale = 1, double yScale = 1,
	                     double Rotation = 0, double cx = 0, double cy = 0);
	virtual void glPlotEntity(HDC hdc, HGLRC hRC, VIEW * pView, COLORREF rgbcolor,
	                     double x = 0, double y = 0, double xScale = 1, double yScale = 1,
	                     double Rotation = 0, double cx = 0, double cy = 0);
	virtual void OnPrint(HDC hdc, CDC* pDC, CPrintInfo* pInfo, VIEW * pView,
	                     CDPoint ptBase, REALRECT rect, COLORREF color, int ltype, int penwidth,
	                     double x = 0, double y = 0, double xScale = 1, double yScale = 1,
	                     double Rotation = 0, double cx = 0, double cy = 0);

	DECLARE_SERIAL(CMyMText)
};