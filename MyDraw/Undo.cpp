#include "StdAfx.h"
#include "Undo.h"


CUndo::CUndo(void)
{
  m_UndoIndex = 0;
  m_RedoIndex = 0;
	m_pUndoArr = new CPtrArray();
	m_pRedoArr = new CPtrArray();
}


CUndo::~CUndo(void)
{
	CDrawLinkProperty * pGrp;
	CDraw * pDraw;
	int size = m_pUndoArr->GetSize();
	int arrsize;
	for(int i = 0; i < size; i++)
	{
		pGrp = (CDrawLinkProperty *)m_pUndoArr->GetAt(i);
		arrsize = pGrp->GetHead()->m_pArrDelete->GetSize();
		for(int j=0; j<arrsize; j++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArrDelete->GetAt(j);
			delete pDraw;
		}
		pGrp->GetHead()->m_pArr->RemoveAll();
		pGrp->GetHead()->m_pArrDelete->RemoveAll();
		delete pGrp;
	}
	size = m_pRedoArr->GetSize();
	for(int i = 0; i < size; i++)
	{
		pGrp = (CDrawLinkProperty *)m_pRedoArr->GetAt(i);
		arrsize = pGrp->GetHead()->m_pArrDelete->GetSize();
		for(int j=0; j<arrsize; j++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArrDelete->GetAt(j);
			delete pDraw;
		}
		pGrp->GetHead()->m_pArr->RemoveAll();
		pGrp->GetHead()->m_pArrDelete->RemoveAll();
		delete pGrp;
	}
	m_pUndoArr->RemoveAll();
	m_pRedoArr->RemoveAll();
	delete m_pUndoArr;
	delete m_pRedoArr;
}

void CUndo::ClearAll ()
{
	m_pUndoArr->RemoveAll();
	m_pRedoArr->RemoveAll();
  m_UndoIndex = 0;
  m_RedoIndex = 0;
 }
 
void CUndo::SaveUndoGroup (CDrawLinkProperty * pGrp)
{
	int size;
  if (m_UndoIndex < NO_MAX_UNDO)
	{
    m_UndoIndex++;
		m_pUndoArr->Add(pGrp);
		size = m_pUndoArr->GetSize();
  }
  else
	{
		size = m_pUndoArr->GetSize();
		CDrawLinkProperty * pRemove;
		pRemove = (CDrawLinkProperty*)m_pUndoArr->GetAt(0);
		pRemove->GetHead()->ExtractUndoElement();
		delete pRemove;

		m_pUndoArr->RemoveAt(0);
		size = m_pUndoArr->GetSize();
		m_pUndoArr->Add(pGrp);
		size = m_pUndoArr->GetSize();
  }
}

CDrawLinkProperty * CUndo::SaveUndo (CDraw * pDraw)
{
	CDrawLinkProperty * pGrp;
	pGrp = new CDrawLinkProperty();
	if(pDraw)
		pGrp->GetHead()->AddUndo(pDraw);
	SaveUndoGroup(pGrp);
	return pGrp;
}

CDrawLinkProperty * CUndo::SaveUndoDelete (CDraw * pDraw)
{
	CDrawLinkProperty * pGrp;
	pGrp = new CDrawLinkProperty();
	pGrp->GetHead()->AddUndoDelete(pDraw);
	SaveUndoGroup(pGrp);
	return pGrp;
}

void CUndo::SaveRedo (CDrawLinkProperty * pGrp)
{
  if (m_RedoIndex < NO_MAX_UNDO)
	{
      m_RedoIndex++;
			m_pRedoArr->Add(pGrp);
  }
  else
	{
  }
}

CDrawLinkProperty * CUndo::SaveRedo (CDraw * pDraw)
{
	CDrawLinkProperty * pGrp;
	pGrp = new CDrawLinkProperty();
	if(pDraw)
		pGrp->GetHead()->m_pArr->Add(pDraw);
	SaveRedo(pGrp);
	return pGrp;
}

void CUndo::glUndo(HDC hdc, HGLRC hRC,VIEW * pView,CDrawLinkArray * pArr)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
	if((m_pUndoArr->GetSize() > 0) && (m_UndoIndex > 0))
	{
		CDrawLinkProperty * pGrp,* pGrpUndo;
		pGrpUndo = new CDrawLinkProperty();
		pGrp = (CDrawLinkProperty *)m_pUndoArr->GetAt(m_UndoIndex-1);
		CDraw * pDraw;
		int layer;
		CDrawLinkProperty * pG;

		int size = pGrp->GetHead()->m_pArr->GetSize();
		for(int i = 0; i < size; i++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArr->GetAt(i);
			pDraw->DisplaySub(pView,COLOR_REMOVE);
			layer = pDraw->GetLayer();
			pG = pArr->GetAt(layer);
			pG->GetHead()->Extract(pDraw);
			pGrpUndo->GetHead()->AddUndoDelete(pDraw);
		}
		glFlush();
		Sleep(100);

		size = pGrp->GetHead()->m_pArrDelete->GetSize();
		for(int i = 0; i < size; i++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArrDelete->GetAt(i);
			switch(pDraw->GetShapeType())
			{
				case ENT_POINT:
				{
					pDraw->DefineDisplay(pView->ZoomLevel);
				}break;
				default:
				{
					pDraw->DefineDisplay();
				}break;
			}
			layer = pDraw->GetLayer();
			pG = pArr->GetAt(layer);
			pG->GetHead()->Add(pDraw);
			pGrpUndo->GetHead()->AddUndo(pDraw);
		}
		pGrp->GetHead()->m_pArr->RemoveAll();
		pGrp->GetHead()->m_pArrDelete->RemoveAll();
		delete pGrp;
		SaveRedo(pGrpUndo);
		m_pUndoArr->RemoveAt(m_UndoIndex-1);
		m_UndoIndex--;
	}

	glFlush();

	// restore all the drawing modes
//	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}

void CUndo::glRedo(HDC hdc, HGLRC hRC,VIEW * pView,CDrawLinkArray * pArr)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	CDrawLinkProperty * pGrp,*pGrpUndo;
	if((m_pRedoArr->GetSize() > 0) && (m_RedoIndex > 0))
	{
		pGrp = (CDrawLinkProperty *)m_pRedoArr->GetAt(m_RedoIndex-1);
		pGrpUndo = new CDrawLinkProperty();
		CDraw * pDraw;
		int layer;
		CDrawLinkProperty * pG;
		int size = pGrp->GetHead()->m_pArr->GetSize();
		for(int i = 0; i < size; i++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArr->GetAt(i);
			pDraw->DisplaySub(pView,COLOR_REMOVE);
			layer = pDraw->GetLayer();
			pG = pArr->GetAt(layer);
			pG->GetHead()->Extract(pDraw);
			pGrpUndo->GetHead()->AddUndoDelete(pDraw);
		}
		glFlush();
		Sleep(100);
		size = pGrp->GetHead()->m_pArrDelete->GetSize();
		for(int i = 0; i < size; i++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArrDelete->GetAt(i);
			pDraw->DefineDisplay();
			layer = pDraw->GetLayer();
			pG = pArr->GetAt(layer);
			pG->GetHead()->Add(pDraw);
			pGrpUndo->GetHead()->AddUndo(pDraw);
		}

		pGrp->GetHead()->m_pArr->RemoveAll();
		pGrp->GetHead()->m_pArrDelete->RemoveAll();
		delete pGrp;
		SaveUndoGroup(pGrpUndo);
		m_pRedoArr->RemoveAt(m_RedoIndex-1);
		m_RedoIndex--;
	}
	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}

 void CUndo::Undo (CDC * pDC,VIEW * pView,CDrawLinkArray * pArr)
 {
	if((m_pUndoArr->GetSize() > 0) && (m_UndoIndex > 0))
	{
		CDrawLinkProperty * pGrp,* pGrpUndo;
		pGrpUndo = new CDrawLinkProperty();
		pGrp = (CDrawLinkProperty *)m_pUndoArr->GetAt(m_UndoIndex-1);
		CDraw * pDraw;
		int layer;
		CDrawLinkProperty * pG;

		int size = pGrp->GetHead()->m_pArr->GetSize();
		for(int i = 0; i < size; i++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArr->GetAt(i);
			pDraw->PlotEntity(pView,pDC->GetSafeHdc(),COLOR_REMOVE);
//			pDraw->plotEntityScreen(pView,pDC,COLOR_REMOVE);
			layer = pDraw->GetLayer();
			pG = pArr->GetAt(layer);
			pG->GetHead()->Extract(pDraw);
			pGrpUndo->GetHead()->AddUndoDelete(pDraw);
		}
		Sleep(50);
		size = pGrp->GetHead()->m_pArrDelete->GetSize();
		for(int i = 0; i < size; i++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArrDelete->GetAt(i);
			pDraw->PlotEntity(pView,pDC->GetSafeHdc(),pDraw->GetColor());
//			pDraw->plotEntityScreen(pView,pDC,COLOR_NORMAL);
			layer = pDraw->GetLayer();
			pG = pArr->GetAt(layer);
			pG->GetHead()->Add(pDraw);
			pGrpUndo->GetHead()->AddUndo(pDraw);
		}
		pGrp->GetHead()->m_pArr->RemoveAll();
		pGrp->GetHead()->m_pArrDelete->RemoveAll();
		delete pGrp;
		SaveRedo(pGrpUndo);
		m_pUndoArr->RemoveAt(m_UndoIndex-1);
		m_UndoIndex--;
	}
 }

void CUndo::Redo (CDC * pDC,VIEW * pView,CDrawLinkArray * pArr)
{
	CDrawLinkProperty * pGrp,*pGrpUndo;
	if((m_pRedoArr->GetSize() > 0) && (m_RedoIndex > 0))
	{
		pGrp = (CDrawLinkProperty *)m_pRedoArr->GetAt(m_RedoIndex-1);
		pGrpUndo = new CDrawLinkProperty();
		CDraw * pDraw;
		int layer;
		CDrawLinkProperty * pG;
		int size = pGrp->GetHead()->m_pArr->GetSize();
		for(int i = 0; i < size; i++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArr->GetAt(i);
			pDraw->PlotEntity(pView,pDC->m_hDC,COLOR_REMOVE);
			layer = pDraw->GetLayer();
			pG = pArr->GetAt(layer);
			pG->GetHead()->Extract(pDraw);
			pGrpUndo->GetHead()->AddUndoDelete(pDraw);
		}
		Sleep(50);
		size = pGrp->GetHead()->m_pArrDelete->GetSize();
		for(int i = 0; i < size; i++)
		{
			pDraw = (CDraw*)pGrp->GetHead()->m_pArrDelete->GetAt(i);
			pDraw->PlotEntity(pView,pDC->m_hDC,pDraw->GetColor());
//			pDraw->plotEntityScreen(pView,pDC,COLOR_NORMAL);
			layer = pDraw->GetLayer();
			pG = pArr->GetAt(layer);
			pG->GetHead()->Add(pDraw);
			pGrpUndo->GetHead()->AddUndo(pDraw);
		}

		pGrp->GetHead()->m_pArr->RemoveAll();
		pGrp->GetHead()->m_pArrDelete->RemoveAll();
		delete pGrp;
		SaveUndoGroup(pGrpUndo);
		m_pRedoArr->RemoveAt(m_RedoIndex-1);
		m_RedoIndex--;
	}
}
void CUndo::UpdateUndo (CCmdUI* pCmdUI)
{
  if (m_UndoIndex > 0)
      pCmdUI->Enable(TRUE);
  else
      pCmdUI->Enable(FALSE);
}

void CUndo::UpdateRedo (CCmdUI* pCmdUI)
{
  if (m_RedoIndex > 0)
      pCmdUI->Enable(TRUE);
  else
      pCmdUI->Enable(FALSE);
}

