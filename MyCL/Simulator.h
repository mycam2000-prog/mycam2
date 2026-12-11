#pragma once
#include "ToolModify.h"
class CCl_Ele;
///////////////////////////////////////////////
// 시물레이터 데이터를 생성한다
//////////////////////////////////////////////
#define MODE_PIERCING 0
#define MODE_BLANKING 1
class WIRE_EXPORT CNC_Trace :	public CToolModify
{
public:
	CNC_Trace(CString * szFileName,int axis, int mode = MODE_BLANKING);
	~CNC_Trace(void);

private:
	UINT m_Count,m_CurkeyNo;
	CCl_Ele * m_pEleCur,* m_pOrigin,* m_pTail;
	CCl_Ele * m_pStepEle;
	CCl_Group * m_pCl;
	CWinThread* m_pTransferThread;
	HANDLE m_hTransferAbortEvent;
	int m_mode;
	bool m_bWireframe;	// F2: wireframe (no fill/caps) vs shaded surface
public:
	UINT m_delayTime;
	bool m_bresume,m_bDone,m_bIsExit;
	HDC m_oldhDC;
	HGLRC m_oldhglRC;
public:
	void InitSetCreateMessage(CString * pName,int axis);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnKeyDown(UINT nChar);
	void ThreadCreateSimulator();
	static UINT ThreadFunction(LPVOID pParam); 

	void OnMouseMove(UINT nFlags, CPoint point);
	bool ReDraw(int mode=0);
	void Draw();
	void DrawRuled4Axis(CCl_Ele * pEle);
	CCl_Ele * GetTraceHead(){return m_pOrigin;}   // head element for NC list fill
	void OnNcListGoto(void* pEle);                // jump trace to a picked NC list row
	void DrawPageUp(int cnt);
	void DrawPageDown(int cnt);
};
