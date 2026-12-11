#pragma once
#include "stdafx.h"
#include "draw.h"
#include "drawlinkarray.h"

#define NO_MAX_UNDO 50
class DRAW_EXPORT CUndo :public  CObject
{
public:
	CUndo(void);
	virtual ~CUndo(void);

  void ClearAll();
  int m_UndoIndex,m_RedoIndex;
	CPtrArray * m_pUndoArr;
	CPtrArray * m_pRedoArr;

	void SaveUndoGroup (CDrawLinkProperty * pGrp);
	CDrawLinkProperty * SaveUndo (CDraw * pDraw = NULL);
	CDrawLinkProperty * SaveUndoDelete (CDraw * pDraw);
	void SaveRedo (CDrawLinkProperty * pGrp);
	CDrawLinkProperty * SaveRedo (CDraw * pDraw);
	void glUndo (HDC hdc, HGLRC hRC,VIEW * pView,CDrawLinkArray * pArr);
	void glRedo (HDC hdc, HGLRC hRC,VIEW * pView,CDrawLinkArray * pArr);
	void Undo (CDC * pDC,VIEW * pView,CDrawLinkArray * pArr);
	void Redo (CDC * pDC,VIEW * pView,CDrawLinkArray * pArr);
  void UpdateUndo (CCmdUI* pCmdUI);
	void UpdateRedo (CCmdUI* pCmdUI);

};

