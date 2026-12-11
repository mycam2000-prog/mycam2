#pragma once
#include "ToolModify.h"
class CSimulator :	public CToolModify
{
public:
	CSimulator(void);
	CSimulator(CWnd * pMainWnd,CDrawLinkArray * pArr);
	~CSimulator(void);

private:
	UINT m_Count;
	CCl_Ele * m_pEleCur,* m_pOrigin;
public:
	CWinThread* m_pTransferThread;
	HANDLE m_hTransferAbortEvent;
	UINT m_delayTime;
	bool m_bresume;
public:
	void InitSetCreateMessage();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnKeyDown(UINT nChar);
	CCl_Ele * FindItem(CDPoint pt);
	void ThreadCreateSimulator();
	static UINT ThreadFunction(LPVOID pParam); 

	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
};
///////////////////////////////////////////////
// 시물레이터 데이터를 생성한다
//////////////////////////////////////////////
class CNC_Trace :	public CToolModify
{
public:
	CNC_Trace(void);
	CNC_Trace(CWnd * pMainWnd,CDrawLinkArray * pArr,CString * szFileName);
	~CNC_Trace(void);

private:
	UINT m_Count,m_CurkeyNo;
	CCl_Ele * m_pEleCur,* m_pOrigin,* m_pTail;
	CCl_Group * m_pCl;
	CWinThread* m_pTransferThread;
	HANDLE m_hTransferAbortEvent;
public:
	UINT m_delayTime;
	bool m_bresume,m_bDone,m_bIsExit;
	HDC m_oldhDC;
	HGLRC m_oldhglRC;
public:
	void InitSetCreateMessage(CString * pName);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnKeyDown(UINT nChar);
	void ThreadCreateSimulator();
	static UINT ThreadFunction(LPVOID pParam); 

	void OnMouseMove(UINT nFlags, CPoint point);
	bool ReDraw(int mode=0);
	void Draw();
	void DrawPageUp(int cnt);
	void DrawPageDown(int cnt);
};
///////////////////////////////////////////////
// 시물레이터 데이터를 생성한다
//////////////////////////////////////////////
class CMakeSimulator :	public CCreateDraw
{
public:
	CMakeSimulator(void);
	CMakeSimulator(CWnd * pMainWnd,CDrawLinkArray * pArr);
	~CMakeSimulator(void);

public:
	void InitSetCreateMessage();

};

//////////////////////////////////////////////
// 가공 경로의 옵셋값을 화면에 출력한다
//////////////////////////////////////////////
class CWireInforSummary :	public CCreateDraw
{
public:
	CWireInforSummary(void);
	CWireInforSummary(CWnd * pMainWnd,CDrawLinkArray * pArr);
	~CWireInforSummary(void);

	CStringArray m_arrStr;
	int m_mode;
	double m_ht;
	double m_x,m_y;
	CDraw * m_pDraw;
public:
	void Done();
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	void SetData();
	void DrawPrintRect(CPoint point,bool bReset = false);
	void Move(double x,double y,double z=0);
	BOOL SetInput(UINT nChar,LPCTSTR str);

};

