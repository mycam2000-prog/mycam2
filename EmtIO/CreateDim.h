#pragma once
#include "createdraw.h"
#include "../mydraw/arc.h"

class EMTIO_EXPORT CCreateDim :	public CCreateDraw
{
public:
	CCreateDim(void);
	virtual ~CCreateDim(void);

protected:
	double m_Height,m_dScale,m_dasz,m_dlngoff;
	CDrawLinkProperty * m_pProperty;
public:
	virtual void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void OnMouseMove(UINT nFlags, CPoint point);
	virtual BOOL SetInput(UINT nChar,LPCTSTR str);
//	void DrawRuler(CDPoint ptCnt, CDPoint ptS, CDPoint ptE, BOOL reset = FALSE);
	virtual bool Escape(int mode=RT_ESC);

	void SetTextHeight(double ht){m_Height = ht;}
	double GetTextHeight(){return m_Height;}
	void SetDimScale(double scale){m_dScale = scale;}
	double GetDimScale(){return m_dScale;}
	void SetDimArrowSize(double size){m_dasz = size;}
	double GetDimArrowSize(){return m_dasz;}
	void SetLengthOffset(double size){m_dlngoff = size;}
	double GetLengthOffset(){return m_dlngoff;}
	void PreSet();
};

//////////////////////////////////////////////////////
// 선형
//////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateDimLiner :	public  CCreateDim//public CCreateDraw
{
public:
	CCreateDimLiner(void);
	CCreateDimLiner(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateDimLiner(void);

public:
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
protected:
	double m_lng_x,m_lng_y;
	bool m_bxDir,m_bUserInput;
	CString m_szDim;
	void Add();

};

//////////////////////////////////////////////////////
// 정형
//////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateDimAligned :	public CCreateDim//public CCreateDraw
{
public:
	CCreateDimAligned(void);
	CCreateDimAligned(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateDimAligned(void);

public:
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
protected:
	double m_lng;
	bool m_bxDir;

	void Add();

};

//////////////////////////////////////////////////////
// 지름
//////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateDimDiameter :	public CCreateDim//public CCreateDraw
{
public:
	CCreateDimDiameter(void);
	CCreateDimDiameter(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateDimDiameter(void);

public:
	void SetCircleMode(bool bCircle){m_bCircle = bCircle;}
protected:
	double m_rad,m_lngMouse,lngBend;
	double m_ang,m_lngX,m_lngY;
	CDPoint m_ptCen,m_ptBend,m_ptPoint;
	bool m_bBend,m_bLeft;
	unsigned short int m_bCircle;
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	void DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset = FALSE);
	unsigned short int IsCircleMode(){return m_bCircle;}

	void Add();

};

//////////////////////////////////////////////////////
// 점좌표
//////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateDimPosition :	public CCreateDim//public CCreateDraw
{
public:
	CCreateDimPosition(void);
	CCreateDimPosition(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateDimPosition(void);

public:
	void SetCircleMode(bool bCircle){m_bCircle = bCircle;}
	void SetPoint1st(CDPoint pt){m_pt1st = pt;}
	void SetPoint3rd(CDPoint pt){m_pt3rd = pt;}
	void SetPointBend(CDPoint pt){m_ptBend = pt;}
	void SetAngle();
	void AddText(CString txt);

protected:
	double m_ang,m_lngX,m_lngY,m_angArr;
	CDPoint m_ptBend;
	bool m_bBend,m_bLeft;
	unsigned short int m_bCircle;
	CString m_szDim;

	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	void DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset = FALSE);
	void Add();
	bool ReDraw(int mode=0);
	CString DefaultString(CDPoint pt);

};

//////////////////////////////////////////////////////
// 수평
//////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateDimHori :	public CCreateDim//public CCreateDraw
{
public:
	CCreateDimHori(void);
	CCreateDimHori(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateDimHori(void);
protected:
	double m_lngX,m_lngY,m_LngPosi,m_ang,m_dimexo;
	bool m_bLeft,m_bBend;
	CDPoint m_ptLast,m_ptBend;
	double lngBend;
	CString m_szDim;
	CMyText * m_pTextHori;

public:
	CString GetTextString();
	void SetTextString(LPCTSTR txt);
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	void DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset = FALSE);
	void Add();
	void SetDimText();
};

