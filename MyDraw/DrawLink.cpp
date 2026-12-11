// DrawLink.cpp : ???? ????????.
//

#include "stdafx.h"
#include "global_draw.h"
extern void g_QueueDeadList(unsigned int base, int count);
extern void g_FlushDeadLists();

#include "line.h"
#include "arc.h"
#include "circle.h"
#include "ellipse.h"
#include "dimension.h"
#include "mymtext.h"
#include "lwpolyline.h"
#include "polyline.h"
#include "insert.h"
#include "solid.h"
#include "Spline_NURBS.h"

#include "DrawLink.h"
#include "cl_ele.h"
#include "cl_group.h"
#include "..\\Interface\\VC\\mydrawdef.h"
#include "..\\Interface\\vc\\globalarr.h"
#include <vector>

inline void _swap(double a1,double a2,double &a3,double&a4)
{
	a3 = a2;
	a4 = a1;
}

// CDrawLink
IMPLEMENT_SERIAL(CDrawLinkGroup,CObject,1)
CDrawLinkGroup::CDrawLinkGroup()
{
	Initial();
}


CDrawLinkGroup::~CDrawLinkGroup()
{
	UINT size = GetSize();
	if(m_pHead)
	{
#ifdef _DEBUG
//		clock_t start_time, end_time; 
//		start_time = clock();
#endif
		CDraw * pDraw;
		while(m_pHead)
		{
			pDraw = m_pHead;
			m_pHead = m_pHead->m_pNext;
			pDraw->m_pNext = pDraw->m_pPre = NULL;
			delete pDraw;
		}
//		delete m_pHead;
#ifdef _DEBUG
//		end_time = clock();
//		 TRACE(_T("Size %d Delete Group Time : %f\n"),size, ((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif
	}

/*
clock_t start_time, end_time; 
		start_time = clock();
	delete m_pHead;
		end_time = clock();
		 TRACE(_T("Size %d Delete Group Time : %f\n"),size, ((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
*/
	UINT i;
	CDraw * pDraw;
	size = m_pArr->GetSize();
	for(i=0;i<size;i++)
	{
		pDraw = (CDraw*)m_pArr->GetAt(i);
		delete pDraw;
	}
	m_pArr->RemoveAll();

	size = m_pArrDelete->GetSize();
	for(i=0;i<size;i++)
	{
		pDraw = (CDraw*)m_pArrDelete->GetAt(i);
		delete pDraw;
	}
	m_pArrDelete->RemoveAll();

	delete m_pArr;
	delete m_pArrDelete;
	if(m_ngenList != 0)
	{
		if(CDraw::s_bInListCompile) g_QueueDeadList(m_ngenList,1);
		else                        glDeleteLists(m_ngenList,1);
	}
	m_ngenList = 0;
}

void CDrawLinkGroup::Initial()
{
	m_pHead = NULL;
	m_pTail = NULL;
	m_pArr = new CPtrArray();
	m_pArrDelete = new CPtrArray();
//	m_pClArray = new CPtrArray();
	m_color = COLOR_WHITE;
	m_ngenList = -1;
	m_Rect.left = DBL_MAX;
	m_Rect.top = -DBL_MAX;
	m_Rect.right = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;
	m_ngenList = 0;
}

void CDrawLinkGroup::SetTable(TABLES * pTable)
{
	m_pTable = pTable;
}


CDraw* CDrawLinkGroup::DuplicateElement(ELEMENT eleDraw)
{
	CDraw* pDrawNew = NULL;
	switch(eleDraw.style)
	{
		case ENT_LINE:
			pDrawNew = new CLine(eleDraw.Strp,eleDraw.Endp);	break;
		case ENT_CIRCLE:
			pDrawNew = new CCircle(0,0,eleDraw.Strp,eleDraw.r);	break;
		case ENT_ARC:
			pDrawNew = new CArc(0,0,0,1,eleDraw.Strp,eleDraw.r,eleDraw.Endp.x,eleDraw.Endp.y);	break;
		case ENT_POINT:
			pDrawNew = new CLine(0,0,eleDraw.Strp,eleDraw.Strp);break;
	}
  return pDrawNew;
}

void CDrawLinkGroup::ExtractUndoElement()
{
		m_pArr->RemoveAll();
}
void CDrawLinkGroup::AddUndo(CDraw * pDraw)
{
	if(pDraw)
		m_pArr->Add(pDraw);
}

int CDrawLinkGroup::GetUndoSize()
{
	return m_pArr->GetCount();
}

void CDrawLinkGroup::AddUndoDelete(CDraw * pDraw)
{
	if(pDraw)
	{
		pDraw->ClearSelect(TRUE);
		m_pArrDelete->Add(pDraw);
	}
}

void CDrawLinkGroup::AddPolyLine(CPolyLine * pLine)
{
	CDraw * pSt = pLine->GetHead();
	CDraw * pTail = pLine->GetTail();
	if(m_pHead == NULL)
	{
		m_pHead = pSt;
		m_pHead->m_pPre = NULL;
	}
	else
	{
		m_pTail->m_pNext = pSt;
		pSt->m_pPre = m_pTail;
	}
	m_pTail = pTail;
	SetRect(pLine);
	return;
}

bool CDrawLinkGroup::Add(CDraw * pDraw, BOOL bChkLng)
{
	ASSERT(pDraw);
	pDraw->m_pNext = NULL;
	if(m_pHead == NULL)
	{
		m_pHead = pDraw;
		m_pHead->m_pPre = NULL;
	}
	else
	{
		m_pTail->m_pNext = pDraw;
		pDraw->m_pPre = m_pTail;
	}
	m_pTail = pDraw;
	SetRect(pDraw);
	return true;
}
void CDrawLinkGroup::Append(CDrawLinkGroup * pDraw)
{
	ASSERT(pDraw);
	CDraw * pHead = pDraw->GetHead();
	if(m_pHead == NULL)
	{
		m_pHead = pHead;
	}
	else
	{
		CDraw * pTail;
		pTail = GetTail();
		pTail->m_pNext = pHead;
		pHead->m_pPre = pTail;
	}
	SetRect(pDraw->GetRect());
	m_pTail = pDraw->GetTail();
}

bool CDrawLinkGroup::AddHead(CDraw * pDraw, BOOL bChkLng)
{
	ASSERT(pDraw);
	//ele?? ???? ??? ????? ???????.
	pDraw->m_pNext = NULL;
	if(!m_pHead)
	{
		m_pHead = pDraw;
		m_pHead->m_pPre = NULL;
		m_pTail = pDraw;
		m_pHead->m_pNext = NULL;
	}
	else
	{
		m_pHead->m_pPre = pDraw;
		pDraw->m_pNext = m_pHead;
	}
	SetRect(pDraw);
	m_pHead = pDraw;
	return true;
}

#if 0
CDraw * CDrawLinkGroup::AddNew(CDraw ** pOld, BOOL bChkLng)
{
	ASSERT(pOld);
	CDraw * pDraw = NULL;

	if((pOld[0]->GetLength() < 1e-7) && (bChkLng))
	{
    pOld[0]->m_pPre = pOld[0]->m_pNext = NULL;
		delete *pOld;
    *pOld = NULL;
		return NULL;
	}
	pDraw = pOld[0]->CreateEle();
	ASSERT(pDraw);
	SetRect(pDraw);
	pDraw->m_pNext = NULL;
	if(!m_pHead)
	{
		m_pHead = pDraw;
		m_pHead->m_pPre = NULL;
	}
	else
	{
		m_pTail->m_pNext = pDraw;
		pDraw->m_pPre = m_pTail;
	}
	m_pTail = pDraw;
	delete *pOld;
	*pOld = NULL;
	return pDraw;
}
#endif

void CDrawLinkGroup::DefineDisplay()
{
    glCallList(m_ngenList);
}

bool CDrawLinkGroup::DuplicatePointXAxis(CDraw * pDraw, double Tolerance)
{
	//////////////////////////////////////
	//CDrawLinkEle??u?? ???? Y?? ?????? ????? 
	//X?? ?¿??? ??�??????Ѵ?.
	/////////////////////////////////////////
	CDraw * pDrawNew;

	int i = 0;
	//ele?? ???? ??? ????? ???????.
	CDraw * pEleTmp;
	double x = pDraw->GetOriginPoint().x;
	double y = pDraw->GetOriginPoint().y;
	
	if(!GetHead())
	{
  	pDrawNew = pDraw->CreateEle();
    Add(pDrawNew);
		return true;
	}

		i = 0;
		pEleTmp = GetHead();
		while(pEleTmp != NULL) 
		{
			 if((pEleTmp->GetOriginPoint().Length(pDraw->GetOriginPoint()) < 0.05))
			 {
				 return false;
			 }
			 if((fabs(pEleTmp->GetOriginPoint().y - y) < Tolerance) && 
				           (pEleTmp->GetOriginPoint().x < x) || ((pEleTmp->GetOriginPoint().y + Tolerance) < y))
			 {
					pDrawNew = pDraw->CreateEle();
					if(pEleTmp->m_pPre == NULL)
					{
						CDraw * pTemp;
						pTemp = pEleTmp;
						m_pHead = pDrawNew;
						m_pHead->m_pNext = pTemp;
						pTemp->m_pPre = m_pHead;
					}
					else
					{
						CDraw * pPre;
						pPre = pEleTmp->m_pPre;
						pDrawNew->m_pPre = pPre;
						pDrawNew->m_pNext = pEleTmp;
						pEleTmp->m_pPre = pDrawNew;
						pPre->m_pNext = pDrawNew;
					}
				  return true;
			 }
			 pEleTmp = pEleTmp->m_pNext;   
		}
		pDrawNew = pDraw->CreateEle();
		m_pTail->m_pNext = pDrawNew;
		pDrawNew->m_pPre = m_pTail;
		m_pTail = pDrawNew;
	  return true;
}

bool CDrawLinkGroup::DuplicatePointYAxis(CDraw* pDraw, double Tolerance)
{
	//////////////////////////////////////
	//CDrawLinkEle??u?? ???? Y?? ?????? ????? 
	//Y?? ?¿??? ??�??????Ѵ?.
	/////////////////////////////////////////
	CDraw* pDrawNew;
	int i = 0;
	//ele?? ???? ??? ????? ???????.
	CDraw * pEleTmp;
	double x = pDraw->GetOriginPoint().x;
	double y = pDraw->GetOriginPoint().y;
	
	if(!GetHead())
	{
		pDrawNew = pDraw->CreateEle();
    Add(pDrawNew);
		return true;
	}

	i = 0;
	pEleTmp = GetHead();
	while(pEleTmp != NULL) 
	{
			if((pEleTmp->GetOriginPoint().Length(pDraw->GetOriginPoint()) < 0.05))
			{
				return false;
			}
			if((fabs(pEleTmp->GetOriginPoint().x - x) < Tolerance) && 
				          (pEleTmp->GetOriginPoint().y < y) || 
									((pEleTmp->GetOriginPoint().x + Tolerance) < x))
			{
				pDrawNew = pDraw->CreateEle();
				if(pEleTmp->m_pPre == NULL)
				{
					CDraw * pTemp;
					pTemp = pEleTmp;
					m_pHead = pDrawNew;
					m_pHead->m_pNext = pTemp;
					pTemp->m_pPre = m_pHead;
				}
				else
				{
					CDraw * pPre;
					pPre = pEleTmp->m_pPre;
					pDrawNew->m_pPre = pPre;
					pDrawNew->m_pNext = pEleTmp;
					pEleTmp->m_pPre = pDrawNew;
					pPre->m_pNext = pDrawNew;
				}
				return true;
			}
			pEleTmp = pEleTmp->m_pNext;   
	}
	pDrawNew = pDraw->CreateEle();
	m_pTail->m_pNext = pDrawNew;
	pDrawNew->m_pPre = m_pTail;
	m_pTail = pDrawNew;
	return true;
}

BOOL CDrawLinkGroup::ExchangElement(int n1, int n2)
{
////////////////////////////////////////////////////
//???Լ??? ?׷�??? ????Ǿ�??ִ? Element	  //
//??u????? ????n1,n2?? ?????? ????? ?????? //
//?? ??u?? ????? ???? ??????.				  //
//???????:??? n1<n2?? ???????? ???.		  //
////////////////////////////////////////////////////
	CDraw * pN1,* pN2;
	pN1 = GetAt(n1);
	pN2 = GetAt(n2);
	CDraw * pPreEle1,* pPreEle2;
	CDraw * temp ;
	if(n1>=n2 || pN2 == NULL) return FALSE;
		
	if((n2-n1) != 1)
	{
		pPreEle2 = GetAt(n2-1);
		if(n1 != 0)
		{
			pPreEle1 = GetAt(n1-1);
		}

		pPreEle1->m_pNext = pN2;
		pPreEle2->m_pNext = pN1;
		temp = pN2->m_pNext;
		pN2->m_pNext = pN1->m_pNext;
		pN1->m_pNext = temp;
	}
	else
	{
		if(n1!=0)
		{
			pPreEle1 = GetAt(n1-1);
			pPreEle1->m_pNext = pN2;
		}
		temp = pN2->m_pNext;
		pN2->m_pNext = pN1;
		pN1->m_pNext = temp;
	}
	
	if(n1 == 0)
		m_pHead = pN2;
	
	return TRUE;
}


BOOL CDrawLinkGroup::SortZigZagXAxis(double Dist)
{
	BOOL okFirst = TRUE;
	BOOL goXPlus = TRUE;
	CDraw * pEle, *pEleTmp;
	double yy;

	int i = 1;
	int prei = 1;
	pEleTmp = GetAt(1); // 
	if(pEleTmp != NULL)
		yy = pEleTmp->GetOriginPoint().y;
	else
	  return FALSE;
	while(pEleTmp->m_pNext != NULL)
	{
		if((fabs(yy - pEleTmp->m_pNext->GetOriginPoint().y) > Dist))
		{
			if((!okFirst) && (!goXPlus))
			{
				pEle = pEleTmp->m_pNext;
				yy = pEle->GetOriginPoint().y;
				int ii = i;
				for(int j = 0; (i - prei) >= 1; j++)
				{ 
					ExchangElement(prei,i);
					prei++;
					i--;
				}
		    pEleTmp = pEle;
				i = ++ii;
				prei = i;
		    goXPlus = goXPlus ^ 1;
			}													
			else 
			{
			  prei = i + 1;
				yy = pEleTmp->m_pNext->GetOriginPoint().y;
		    goXPlus = goXPlus ^ 1;
			}
			if(okFirst) okFirst = okFirst ^ 1;
		}
	   pEleTmp = pEleTmp->m_pNext;
		if(pEleTmp == NULL)
			break;
	  i++;
	}
	if(!goXPlus)
	{
			for(int j = 0; (i - prei) >= 1; j++)
			{ 
				ExchangElement(prei,i);
				prei++;
				i--;
			}
	}
	return TRUE;
}


BOOL CDrawLinkGroup::SortZigZagYAxis(double Dist)
{
	BOOL okFirst = TRUE;
	BOOL goYPlus = TRUE;
	CDraw * pEle, *pEleTmp;

	double xx;
	int i = 1;
	int prei = 1;
	pEleTmp = GetAt(1); // 
	if(pEleTmp == NULL)
		return FALSE;
	else
		xx = pEleTmp->GetOriginPoint().x;

	while(pEleTmp->m_pNext != NULL)
	{
		if((fabs(xx - pEleTmp->m_pNext->GetOriginPoint().x) > Dist))
		{
			if((!okFirst) && (!goYPlus))
			{
				pEle = pEleTmp->m_pNext;
				xx = pEle->GetOriginPoint().x;
				int ii = i;
				for(int j = 0; (i - prei) >= 1; j++)
				{ 
					ExchangElement(prei,i);
					prei++;
					i--;
				}
		    pEleTmp = pEle;
				i = ++ii;
				prei = i;
		    goYPlus = goYPlus ^ 1;
			}													
			else 
			{
			  prei = i + 1;
				xx = pEleTmp->m_pNext->GetOriginPoint().x;
		    goYPlus = goYPlus ^ 1;
			}
			if(okFirst) okFirst = okFirst ^ 1;
		}
		pEleTmp = pEleTmp->m_pNext;
		if(pEleTmp == NULL)
			break;
	  i++;
	}
	if(!goYPlus)
	{
			for(int j = 0; (i - prei) >= 1; j++)
			{ 
				ExchangElement(prei,i);
				prei++;
				i--;
			}
	}
	return TRUE;
}


#if 0
CDraw * CDrawLinkArray::ConvertDxfFormatEntity(CDrawing * pDrawing,ENTITYHEADER	EntityHeader,LPVOID pEntityData)
{
	CDraw * pDraw = NULL;
	STYLE Style;
	CDPoint pt;
	switch(EntityHeader.EntityType)
	{
			case ENT_SOLID:
			{
				pDraw = new CSolid;
				((CSolid*)pDraw)->SetData(pEntityData);
			}break;
			case ENT_LWPOLYLINE:
			case ENT_POLYLINE:
			{
				pDraw = new CPolyLine(((PENTPOLYLINE)pEntityData)->nVertex);
				((CPolyLine*)pDraw)->SetVertex(pEntityData);
			}break;
			case ENT_LEADER:
			{
				pDraw = new CLeader(((PENTLEADER)pEntityData)->nNode);
				((CLeader*)pDraw)->SetVertex(pEntityData);
			}break;
			case ENT_LINE:
			{
				pDraw = new CLine();
				pDraw->SetOriginPoint(((PENTLINE)pEntityData)->Point0.x,((PENTLINE)pEntityData)->Point0.y,((PENTLINE)pEntityData)->Point0.z);
				((CLine*)pDraw)->SetEndPoint(((PENTLINE)pEntityData)->Point1.x,((PENTLINE)pEntityData)->Point1.y,((PENTLINE)pEntityData)->Point1.z);
			}break;
			case ENT_POINT:
			{
				pDraw = new CLinePoint();
				((CLine*)pDraw)->SetOriginPoint(((PENTPOINT)pEntityData)->Point0.x,((PENTLINE)pEntityData)->Point0.y,((PENTLINE)pEntityData)->Point0.z);
			}break;
			case ENT_CIRCLE:
			{
				pDraw = new CCircle();
				pDraw->SetOriginPoint(((PENTCIRCLE)pEntityData)->Point0.x,((PENTCIRCLE)pEntityData)->Point0.y,((PENTCIRCLE)pEntityData)->Point0.z);
				((CCircle*)pDraw)->SetRadius(((PENTCIRCLE)pEntityData)->Radius);
			}break;
			case ENT_ARC:
			{
				pDraw = new CArc();
				pDraw->SetOriginPoint(CDPoint(((PENTARC)pEntityData)->Point0.x,((PENTARC)pEntityData)->Point0.y,((PENTARC)pEntityData)->Point0.z));
				((CArc*)pDraw)->SetRadius(((PENTARC)pEntityData)->Radius);
				((CArc*)pDraw)->SetAngle(((PENTARC)pEntityData)->StartAngle * PI_RAD,((PENTARC)pEntityData)->EndAngle * PI_RAD);

			}break;
			case ENT_TEXT:
			{
				pDraw = new CMyText();
				((CMyText*)pDraw)->SetDXFData(pEntityData);
				// Looking for text style name
				if(((CMyText*)pDraw)->m_TextStyle.Objhandle>0)
				{
					Style = ((CMyText*)pDraw)->m_TextStyle;
					if(pDrawing->FindTableType(TAB_STYLE, FIND_BYHANDLE, &Style))
					{
						do
						{
							if(((CMyText*)pDraw)->m_TextStyle.Objhandle == Style.Objhandle)
								break;
						}while(pDrawing->FindTableType(TAB_STYLE, FIND_NEXT, &Style));
					}
					((CMyText*)pDraw)->m_TextStyle = Style;
				}
				((CMyText*)pDraw)->SetText(g_hdcDrawView,GetViewProperty());
				((CMyText*)pDraw)->SetOutLine(g_hdcDrawView);
//				pDraw->glPlotEntity(g_hdcDrawView,g_gl_hRC,GetViewProperty(),pDraw->GetColorRGB());
			}break;
			case ENT_MTEXT:
			{
				pDraw = new CMyMText();
				((CMyMText*)pDraw)->SetMTextData(pEntityData);
				// Looking for text style name
				if(((CMyMText*)pDraw)->m_TextStyle.Objhandle>0)
				{
					Style = ((CMyMText*)pDraw)->m_TextStyle;
					if(pDrawing->FindTableType(TAB_STYLE, FIND_BYHANDLE, &Style))
					{
						do
						{
							if(((CMyMText*)pDraw)->m_TextStyle.Objhandle == Style.Objhandle)
								break;
						}while(pDrawing->FindTableType(TAB_STYLE, FIND_NEXT, &Style));
					}
					((CMyMText*)pDraw)->m_TextStyle = Style;
				}
				((CMyMText*)pDraw)->SetText(g_hdcDrawView,GetViewProperty());
				((CMyMText*)pDraw)->SetSubAdjust(((CMyMText*)pDraw)->GetText());
				((CMyMText*)pDraw)->SetOutLine(g_hdcDrawView);
//				pDraw->glPlotEntity(g_hdcDrawView,g_gl_hRC,GetViewProperty(),pDraw->GetColorRGB());

			}break;
			case ENT_INSERT:
			{
				pDraw = new CInsert();
				((CInsert*)pDraw)->SetData(((PENTINSERT)pEntityData));
				CDrawLinkProperty * pBlock;
				pBlock = FindBlockHandle(((PENTINSERT)pEntityData)->BlockHeaderObjhandle);
				((CInsert*)pDraw)->SetBlock(pBlock);
			}break;
			case ENT_SPLINE:
			{
				pDraw = new CSpline_NURBS();
				((CSpline_NURBS*)pDraw)->SetContorlPoint(pEntityData);
			}break;
			case ENT_ELLIPSE:
			{
				pDraw = new CEllipse();
				((CEllipse*)pDraw)->ConvertDXF((PENTELLIPSE)pEntityData);
			}break;
	}
	return pDraw;
}
#endif


void CDrawLinkGroup::InitBlockDisplayLists(HDC hdc, HGLRC hRC,VIEW * pView)
{
/*  if(m_bfirstTime)
  {
		if(m_ngenList)
		{
				glDeleteLists(m_ngenList, 1);
		}
		m_ngenList = glGenLists(1);
		BeginList(m_ngenList, GL_COMPILE);
		m_bfirstTime = false;
  }
*/
	m_ngenList = glGenLists(1);
	glNewList(m_ngenList, GL_COMPILE);

	glDisable(GL_LIGHTING);
  glDisable(GL_COLOR_MATERIAL);
  glDisable(GL_DEPTH_TEST);

  glEndList();
}

void CDrawLinkGroup::ReverseSelected(CPtrList * pList)
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->SetSelected(!pEle->GetSelected());
		if(pEle->GetSelected())
			pList->AddHead(pEle);
		pEle = pEle->m_pNext;
	}
}

void CDrawLinkGroup::SetSelectAll()
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->SetSelected();
		pEle = pEle->m_pNext;
	}
}

void CDrawLinkGroup::ReverseDir()
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		if(pEle->GetShapeType() == ENT_ARC)
			((CArc*)pEle)->SwapAngle();
		pEle = pEle->m_pNext;
	}
}
void CDrawLinkGroup::Reverse()
{
	CDraw *ptemp, * pEle = m_pTail;

	CDraw * pTail = m_pTail;
	CDraw * pHead = m_pHead;
	
	while(pEle)
	{
		pEle->m_pNext = pEle->m_pPre;

		pEle = pEle->m_pNext;
	}

	pEle = m_pTail;
	pEle->m_pPre = NULL;
	while(pEle->m_pNext)
	{
		pEle->m_pNext->m_pPre = pEle;
		if(pEle->GetShapeType() == ENT_ARC)
			((CArc*)pEle)->SwapAngle();
		pEle = pEle->m_pNext;
	}
	ptemp = pHead;
	m_pHead = pTail;
	m_pTail = ptemp;
	if(m_pTail->GetShapeType() == ENT_ARC)
		((CArc*)m_pTail)->SwapAngle();
}


void CDrawLinkGroup::Copy(CDrawLinkGroup * pGrp)
{
	CDraw * pEle,* pNew;
	pEle = pGrp->m_pHead;
	while(pEle)
	{
		pNew = pEle->CreateEle();
		Add(pNew);
		pEle = pEle->m_pNext;
	}
	memcpy(&pGrp->m_Rect,&m_Rect,sizeof(REALRECT));
}

void CDrawLinkGroup::CopyTail(CDrawLinkGroup * pGrp)
{
	CDraw * pEle,* pNew;
	pEle = pGrp->m_pTail;
	while(pEle)
	{
		pNew = pEle->CreateEle();
		Add(pNew);
		pEle = pEle->m_pPre;
	}
	SetRect(&pGrp->m_Rect);
}

void CDrawLinkGroup::Scale(CDPoint ptbase,double sx,double sy)
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->Scale(ptbase,sx,sy);
		pEle->SetRect();
		pEle = pEle->m_pNext;
	}
	SetRect();
}
void CDrawLinkGroup::Rotate(CDPoint ptCen,double ang)
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->Rotate(ptCen,ang);
		pEle->SetRect();
		pEle = pEle->m_pNext;
	}
	SetRect();
}

BOOL CDrawLinkGroup::PushGroup_Arrange(CDrawLinkGroup * pLink)
{
	pLink->m_pHead = m_pHead;
	pLink->m_pTail = m_pTail;
	m_pHead = m_pTail = NULL;
	return TRUE;
}

BOOL CDrawLinkGroup::PopGroup_Arrange(CDrawLinkGroup * pLink)
{
	ASSERT(pLink);
	m_pHead = pLink->m_pHead;
	m_pTail = pLink->m_pTail;
	pLink->m_pHead = pLink->m_pTail = NULL;
	return TRUE;
}


void CDrawLinkGroup::Move(double x,double y,double z)
{
	if(m_pHead == NULL) return;
	CDraw * pEle = m_pHead;
	m_Rect.left += x;
	m_Rect.right += x;
	m_Rect.top += y;
	m_Rect.bottom += y;
	while(pEle)
	{
		pEle->Move(x,y,z);
		pEle->GetRect()->left += x;
		pEle->GetRect()->right += x;
		pEle->GetRect()->top += y;
		pEle->GetRect()->bottom += y;
		pEle = pEle->m_pNext;
	}
}

void CDrawLinkGroup::Mirror(CDPoint pt1,CDPoint pt2)
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->Mirror(pt1,pt2);
		pEle->SetRect();
		pEle = pEle->m_pNext;
	}
	SetRect();
}

CDraw * CDrawLinkGroup::GetTail()
{
	return m_pTail;
}

void CDrawLinkGroup::SetTail(CDraw * pDraw)
{
	m_pTail = pDraw;
}
CDraw * CDrawLinkGroup::GetAt(int n)
{
	int i = 0;
	CDraw * pEle = m_pHead;
	BOOL Flag = FALSE;
	while(pEle)
	{
		if(i++ == n)
		{
			Flag = TRUE;
			break;
		}
		pEle = pEle->m_pNext;
	}
	
	if(Flag == FALSE) pEle = NULL;
	
	return pEle;
}

unsigned long CDrawLinkGroup::GetSize()
{
	CDraw * pEle = m_pHead;
	long i = 0;
	while(pEle)
	{
		i++;
		pEle = pEle->m_pNext;	
	}
  return i;
}


int CDrawLinkGroup::GetSizePoint()
{
	CDraw * pEle = GetHead();
	if(pEle == NULL) 
		return 0;
	long i = 0;
	while(pEle)
	{
		if(pEle->GetShapeType() == ENT_POINT)
			i++;
		pEle = pEle->m_pNext;	
	}
  return i;
}



void CDrawLinkGroup::AppendGroup(int layer,CDrawLinkGroup * pGroup,double mx,double my,double mz,double sx,double sy, double sz,double ang)
{
	CDraw * pDraw = pGroup->m_pHead;
	CDraw * pDrawNew;
	CDPoint pt = CDPoint(mx,my,mz); 
	CDPoint ptS,ptE;
	while(pDraw)
	{
/*
		ptS = pDraw->GetOriginPoint() + pt;
		col = pDraw->GetColor();
		if(pDraw->GetShapeType() == MY_LINE)
		{
 			ptE = pDraw->GetLinePoint();
			ptE += pt;
			pDrawNew = new CLine(col,layer,ptS,ptE,FALSE);
		}
		else if(pDraw->GetShapeType() == MY_CIRCLE)
			pDrawNew = new CCircle(layer,col,ptS,pDraw->GetRadius(),FALSE);
		else if(pDraw->GetShapeType() == MY_ARC)
				pDrawNew = new CArc(layer,col,ptS,pDraw->GetAngle().x,pDraw->GetAngle().y,pDraw->GetRadius(),FALSE);
		else if(pDraw->GetShapeType() == MY_POINT)
				pDrawNew = new CLinePoint(layer,col,ptS,FALSE);

*/
		if(pDraw->GetShapeType() == ENT_LINE)
			pDrawNew = new CLine();
		else if(pDraw->GetShapeType() == ENT_CIRCLE)
			pDrawNew = new CCircle();
		else if(pDraw->GetShapeType() == ENT_ARC)
				pDrawNew = new CArc();
/*		else if(pDraw->GetShapeType() == ENT_POINT)
				pDrawNew = new CLinePoint();
		else if(pDraw->GetShapeType() == ENT_DIM)
				pDrawNew = new CDimtextVector();
*/
		pDrawNew->Duplicate(pDraw);
		pDrawNew->SetLayer(layer);

		pDrawNew->Scale(mx,my,mz,sx,sy,sz);
		pDrawNew->Translation(mx,my,mz);
		pDrawNew->Rotate_Z(mx,my,ang,TRUE);


		Add(pDrawNew);
		pDraw = pDraw->m_pNext;
	}
}


void CDrawLinkGroup::AddGroup(int layer, CDrawLinkGroup * pGroup)
{
	//////////////////////////////////////
	//Group?? ???? ??????.
	/////////////////////////////////////////
  if(!pGroup->m_pHead)
    return;
/*
	if(layer >= 0)
	{
		CDraw * pDraw = pGroup->m_pHead;
		while(pDraw)
		{
			pDraw->SetLayer(layer);
			pDraw = pDraw->m_pNext;
		}
	}
*/
	if(m_pHead)
	{	//?׷??? ?? ó?? ??Ұ�??ƴ? ??�?
		m_pTail->m_pNext = pGroup->m_pHead;  // ?????? ??Ҹ�????? ?׷??? ó?? ??Ҹ�?????Ų??.
		pGroup->m_pHead->m_pPre = m_pTail;
    m_pTail = pGroup->m_pTail;
	}	
	else
	{//?׷??? ?? ó?? ????�???�?
		m_pHead = pGroup->m_pHead; 
    m_pTail = pGroup->m_pTail;
	}
	pGroup->m_pHead = pGroup->m_pTail = NULL;
	return;
}

void CDrawLinkGroup::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int nColor)
{
	CDraw * pEle = m_pHead;
	COLORREF color= RGB(0,0,0);
	int no_col,no_col_prt;
	while(pEle)
	{
		if(nColor == 0)
		{
			if(pEle->GetColorNo() == COLOR_WHITE)
				color = 0;
			else
			{
				no_col = pEle->GetColorNo();
				no_col_prt = g_GetPrintColorNo(no_col);
				switch(no_col_prt)
				{
					case 1  : color = CadColor[1]; break;
					case 2  : color = CadColor[3]; break;
					case 3  : color = CadColor[4]; break;
					case 4  : color = CadColor[5]; break;
					case 5  : color = CadColor[6]; break;
					case 6  : color = CadColor[8]; break;
					case 7  : color = CadColor[9]; break;
					default : color = pEle->GetColorRGB(); break;
				}
			}
		}
		switch(pEle->GetShapeType())
		{
			case ENT_DIMENSION:
				pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,(int)pEle->GetLineType(),2);
//				pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,(int)pEle->GetLineType(),(int)pEle->GetLineWidth());
				break;
			case ENT_TEXT:
			case ENT_MTEXT:
			case ENT_TEXTSIMPLE:
				pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,(int)pEle->GetLineType(),2);
//				pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,(int)pEle->GetLineType(),(int)pEle->GetLineWidth());
				break;
			default:
				if(pEle->isInViewableArea(pView))
				{ 
					int wd = (int)pEle->GetLineWidth();
					if(wd <= 1)
					{
						 wd = 3;
					}
					pEle->OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,(int)pEle->GetLineType(),wd); 
				}
				break;
		}
		pEle = pEle->m_pNext;
	}
}

LTYPE * CDrawLinkGroup::GetLineType(unsigned int no)
{
	LTYPE * ptype = NULL;
	if(no <= m_pTable->NumLTypes)
	{
		ptype = &(m_pTable->LType[no]);
	}
	return ptype;
}


void CDrawLinkGroup::SetLTypeAndLayer(TABLES * pTable)
{
	CDraw * pDraw;
	pDraw = GetHead();
	while(pDraw)
	{
//		pDraw->SetLTypeAndLayer(pTable);
		pDraw = pDraw->m_pNext;
	}
}

void CDrawLinkGroup::SetRect(REALRECT	* pRect)
{
	if(pRect)
	{
		m_Rect.top = __max(pRect->top, m_Rect.top);
		m_Rect.left = __min(pRect->left, m_Rect.left);
		m_Rect.bottom = __min(pRect->bottom, m_Rect.bottom);
		m_Rect.right = __max(pRect->right, m_Rect.right);
	}
}

void CDrawLinkGroup::SetRect(CDraw * pDraw)
{
	ASSERT(pDraw);
	REALRECT	* pRect;
	// DXF group code 60 = 1 (Invisible) : excluded from display/extents in AutoCAD,
	// so do not accumulate it into the group rect. (Add / AddHead path)
	if(pDraw->IsVisible() == FALSE) return;
	pRect = pDraw->GetRect();
	if(pRect == NULL) return;

//	if(pRect->left > pRect->right || pRect->bottom > pRect->top)
		if(pRect->top > 1.7e308 || pRect->top < -1.7e308)
		{
		TRACE(_T("SetRect: invalid rect (empty draw?) type=%d\n"),
		      pDraw->GetShapeType());
		return;
	}
	SetRect(pRect);
}

void CDrawLinkGroup::SetRect()
{
	m_Rect.left = DBL_MAX;
	m_Rect.top = -DBL_MAX;
	m_Rect.right = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;

	CDraw * pEle = m_pHead;
	REALRECT	* pRect;
	while(pEle)
	{
		if(pEle->IsVisible() == TRUE)
		{
			pRect = pEle->GetRect();
			if(pRect != NULL)
			{
				m_Rect.top = __max(pRect->top, m_Rect.top);
				m_Rect.left = __min(pRect->left, m_Rect.left);
				m_Rect.bottom = __min(pRect->bottom, m_Rect.bottom);
				m_Rect.right = __max(pRect->right, m_Rect.right);
			}
		}
		else
		{
			TRACE(_T("SetRect: skip invisible entity (DXF 60=1)\n"));
		}
		pEle = pEle->m_pNext;
	}
}

REALRECT * CDrawLinkGroup::GetRect()
{
	REALRECT * rect;
	if(m_pHead == NULL)
		rect = NULL;
	else
		rect = &m_Rect;
	return rect;
}

CDPoint CDrawLinkGroup::GetPointRectTopLeft()
{
	return CDPoint(m_Rect.left,m_Rect.top);
}
CDPoint CDrawLinkGroup::GetPointRectButtomRight()
{
	return CDPoint(m_Rect.right,m_Rect.bottom);
}

void CDrawLinkGroup::PaintBlock(HDC hdc,RECT * pRect)
{
	CDC* pDC = CDC::FromHandle(hdc);
//	pDC->getcl
	VIEW view;
	view.ViewLeft = m_Rect.left;
	view.ViewBottom = m_Rect.bottom;
	view.ViewRight = m_Rect.right;
	view.ViewTop = m_Rect.top;

	view.CenterX = (m_Rect.left + m_Rect.right) / 2.;
	view.CenterY = (m_Rect.bottom + m_Rect.top) / 2.;

	view.ViewLeft = ((view.ViewLeft - view.CenterX) * 1.05) + view.CenterX;
	view.ViewBottom = ((view.ViewBottom - view.CenterY) * 1.05) + view.CenterY;
	view.ViewRight = ((view.ViewRight - view.CenterX) * 1.05) + view.CenterX;
	view.ViewTop = ((view.ViewTop - view.CenterY) * 1.05) + view.CenterY;

	view.WindowLeft = 0;
	view.WindowTop = 0;
	view.WindowRight = pRect->right;
	view.WindowBottom = pRect->bottom;


	view.WindowCen_X = view.WindowRight / 2;
	view.WindowCen_Y = view.WindowBottom / 2;

	double s1 = view.WindowRight / (view.ViewRight - view.ViewLeft);
	double s2 = view.WindowBottom / (view.ViewTop - view.ViewBottom);
	view.ZoomLevel = __min(s1,s2);
	PlotEntity(&view,hdc,RGB(255,255,255));
}

void CDrawLinkGroup::DrawRect(VIEW * pView,HDC hdc, COLORREF rgbcolor)
{
	CPen pen;
	HPEN hpen,hOldPen;
	HBRUSH hbrush,hOldbrush;
//	rgbcolor = GetColor(9);
	pen.CreatePen(PS_SOLID,1, rgbcolor);
	hpen = (HPEN)pen;

	CBrush brush;  
	brush.CreateStockObject(NULL_BRUSH);
	hbrush = (HBRUSH)brush;

	hOldbrush = (HBRUSH)SelectObject(hdc,hbrush);

	CDPoint ptlt,ptrb;
	ptlt = GetPointRectTopLeft().Real2Screen(pView);
	ptrb = GetPointRectButtomRight().Real2Screen(pView);
	hOldPen = (HPEN)SelectObject(hdc,hpen);
	Rectangle(hdc,(int)ptlt.x,(int)ptlt.y,(int)ptrb.x,(int)ptrb.y);
	SelectObject(hdc,hOldPen);
	SelectObject(hdc,hOldbrush);
	DeleteObject(pen);
	DeleteObject(brush);
	GetPointRectTopLeft().PlotEntity(pView,hdc,RGB(255,0,0));
	GetPointRectButtomRight().PlotEntity(pView,hdc,RGB(0,255,0));
}

void CDrawLinkGroup::glRedraw(HDC hdc, HGLRC hRC)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
	CDraw * pDraw;
	pDraw = m_pHead;
	while(pDraw)
	{
		pDraw->DefineDisplay();
		pDraw = pDraw->m_pNext;
	}

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}

void CDrawLinkGroup::WriteBitmap(VIEW * pView, CDC * pDC,HDC hdc, COLORREF rgbcolor, int ltype,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle = GetHead();
	COLORREF col;
	while(pEle)
	{
		switch(pEle->GetShapeType())
		{
				case ENT_POINT:	break;
				default:
				{
					if(pDC->IsPrinting() == TRUE)
						col = rgbcolor;
					else
						col = pEle->GetColorRGB();
					pEle->PlotEntity(pView,hdc,col
						,pEle->GetLineType(),x,y,xScale,yScale,Rotation);
				}break;
		}
		pEle = pEle->m_pNext;
	}
}

void CDrawLinkGroup::glGenPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT_AND_BACK);

	m_ngenList = glGenLists(1);	
	glNewList(m_ngenList, GL_COMPILE);
	CDraw::s_bInListCompile = true;
		Display(GetAt(0),pView,x,y,xScale,yScale,Rotation,cx,cy);
	CDraw::s_bInListCompile = false;
  glEndList();
	g_FlushDeadLists();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

void 	CDrawLinkGroup::ReGenerate()
{
	if(m_ngenList != 0)
	{
	  if(CDraw::s_bInListCompile) g_QueueDeadList(m_ngenList,1);
	  else                        glDeleteLists(m_ngenList,1);
		m_ngenList = 0;
	}
}

void CDrawLinkGroup::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT_AND_BACK);
	
 	ReGenerate();
	Display(GetAt(0),pView,x,y,xScale,yScale,Rotation,cx,cy);

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

UINT CDrawLinkGroup::DisplayBlock(VIEW * pView,COLORREF col,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	int linetype;
	UINT size = 0;
	CDraw * pDraw;
	pDraw = GetAt(0);
	while(pDraw)
	{
		if(pDraw->IsVisible() == FALSE)	// skip invisible (DXF 60=1)
		{
			pDraw = pDraw->m_pNext;
			continue;
		}
		switch(pDraw->GetShapeType())
		{
			case ENT_INSERT:
			{
				CDPoint ptMove = ((CInsert*)pDraw)->GetMovePoint();
				CDPoint ptScale = ((CInsert*)pDraw)->GetScaleXYZ();
				CDPoint ptBase =  ((CInsert*)pDraw)->GetBasePoint();
				double ang = ((CInsert*)pDraw)->glGetRotateAngle();
				linetype = pDraw->GetLineType();
				pDraw->Display(pView,pDraw->GetColorRGB(),linetype,(ptMove.x),(ptMove.y),(ptScale.x*xScale),(ptScale.y*yScale),(ang),(ptBase.x),(ptBase.y));
			}break;
			case ENT_SOLID:
			{
				pDraw->Display(pView,pDraw->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
			}break;
			default:
			{
				linetype = pDraw->GetLineType();
				pDraw->Display(pView,col,linetype,x,y,xScale,yScale,Rotation,cx,cy);
			}break;
		}
		pDraw = pDraw->m_pNext;
	}  // while
	return size;
}

void CDrawLinkGroup::RemoveAll_CallList(VIEW * pView)
{
	CDraw * pDraw;
	pDraw = GetAt(0);
	while(pDraw)
	{
		pDraw->Remove_CallList();
		pDraw = pDraw->m_pNext;
	}
}

UINT CDrawLinkGroup::Display(CDraw * pDraw,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	int linetype;
	UINT size = 0;

	// ---- �׷� ��ü bounding-box ���� Ż��: �׷��� bbox�� ����Ʈ ���̸� ----
	//      ��� ��ȯ; bbox�� ��ȿ���� ������(NULL)                          
	//      sentinel(��谪) �˻縦 �ǳʶپ� �����ϰ� ó����.               
	if(pDraw == NULL)
	{
		REALRECT * pR = GetRect();
		if(pR != NULL && pR->left <= pR->right && pR->bottom <= pR->top)
		{
			if(pR->right  < pView->ViewLeft   || pR->left   > pView->ViewRight ||
			   pR->top    < pView->ViewBottom || pR->bottom > pView->ViewTop)
				return 0;	// �׷� ��ü�� �� �� -> ��� ����
		}
	}

	// ���� ���� display list�� �� ���� glCallLists()/glPushMatrix()/glPopMatrix() ��
	// ó���Ͽ� glCallLists() ȣ�� Ƚ���� �ٿ� ������ ������ ����Ŵ.
	// (ENT_POINT �� �Ϻ� ���ܴ� ���� ó���Ͽ� �� ������ ���� ũ�Ⱑ �޶�����
	//  ��ƼƼ�� �ùٸ��� ǥ�õ�)
	static std::vector<GLuint> s_listBatch;
	s_listBatch.clear();
	if(s_listBatch.capacity() < 4096) s_listBatch.reserve(4096);	// �� ������ ���Ҵ� ����

	// �׷� ��ü bbox�� ����Ʈ �ȿ� ������ ������ ���� ��ƼƼ��
	// IsInRect() �˻縦 ������ �� ���� (�ֻ��� ȣ�⿡���� ����)
	bool bGroupInside = false;
	if(pDraw == NULL)
	{
		REALRECT * pRg = GetRect();
		if(pRg != NULL && pRg->left <= pRg->right && pRg->bottom <= pRg->top &&
		   pRg->left   >= pView->ViewLeft  && pRg->right <= pView->ViewRight &&
		   pRg->bottom >= pView->ViewBottom && pRg->top  <= pView->ViewTop)
			bGroupInside = true;
	}

	if(pDraw == NULL)
		pDraw = GetAt(0);

	while(pDraw)
	{
		size++;
#ifdef _DEBUG
		switch(pDraw->GetShapeType())
		{
			case ENT_INSERT:
			case ENT_TEXT:
			case ENT_MTEXT:
				pDraw->DrawRect(pView,RGB(128,50,50)); break;
		}
#endif
		if(pDraw->IsVisible())
		{
			if(bGroupInside || pDraw->IsInRect(pView->ViewLeft,pView->ViewBottom,pView->ViewRight,pView->ViewTop))
			{
				// LOD : ȭ�鿡�� 1�ȼ� �̸��� ��ƼƼ�� ����
				const double LOD_MIN_PIXELS = 1.0;
				if(LOD_MIN_PIXELS > 0.0 && pDraw->GetShapeType() != ENT_POINT)
				{
					REALRECT * pErc = pDraw->GetRect();
					if(pErc != NULL)
					{
						double ppx = pView->PPU * pView->ZoomLevel;
						double wpx = (pErc->right - pErc->left) * ppx;
						double hpx = (pErc->top   - pErc->bottom) * ppx;
						if(wpx < LOD_MIN_PIXELS && hpx < LOD_MIN_PIXELS)
						{
							pDraw = pDraw->m_pNext;
							continue;
						}
					}
				}
				if(pDraw->GetNoGenList() != 0)
				{
					if(pDraw->GetShapeType() == ENT_POINT)
					{
						// ENT_POINT�� �� ������ ���� ũ�Ⱑ �޶����Ƿ�
						// ��ġ ó�� ���� flush �ϰ� ���� ó��
						if(!s_listBatch.empty())
						{
							glCallLists((GLsizei)s_listBatch.size(),GL_UNSIGNED_INT,&s_listBatch[0]);
							s_listBatch.clear();
						}
						((CLinePoint*)pDraw)->DefineDisplay(pView->ZoomLevel);
					}
					else
					{
						// ���� �����̸� ���û� ����Ʈ(+1��) ���
						GLuint nList = pDraw->GetNoGenList();
						if(pDraw->GetSelected() == TRUE)
							nList += 1;
						s_listBatch.push_back(nList);
					}
				}
				else
				{
					// display list ���� -> ��ġ flush �� ���� ������
					if(!s_listBatch.empty())
					{
						glCallLists((GLsizei)s_listBatch.size(),GL_UNSIGNED_INT,&s_listBatch[0]);
						s_listBatch.clear();
					}
					switch(pDraw->GetShapeType())
					{
						case ENT_SOLID:
						{
							pDraw->Display(pView,pDraw->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
						}break;
						case ENT_INSERT:
						{
							pDraw->Display(pView,pDraw->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
						}break;
						case ENT_LWPOLYLINE:
						{
							pDraw->Display(pView,pDraw->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
						}break;
						default:
						{
							linetype = pDraw->GetLineType();
							pDraw->Display(pView,pDraw->GetColorRGB(),linetype,x,y,xScale,yScale,Rotation,cx,cy);
						}break;
					}
				}
			}
		}
		else
		{
			TRACE(_T("CDrawLinkGroup::pDraw->IsVisible(pView->itemmask) = FALSE\n"));
		}
		pDraw = pDraw->m_pNext;
	}  // while

	// ���� ���� �� ��ġ�� �����ִ� ����Ʈ flush
	if(!s_listBatch.empty())
	{
		glCallLists((GLsizei)s_listBatch.size(),GL_UNSIGNED_INT,&s_listBatch[0]);
		s_listBatch.clear();
	}
	return size;
}

#if 0
void CDrawLinkGroup::Display(CDraw * pDraw,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	int linetype;
	COLORREF rgb;
	if(pDraw == NULL)
		pDraw = GetAt(0);

		if(m_ngenList != 0)
				glCallList(m_ngenList);
		else
		{
			m_ngenList = glGenLists(1);
			BeginList(m_ngenList,GL_COMPILE);
			while(pDraw)
			{
				switch(pDraw->GetShapeType())
				{
					case 0:
							TRACE("CDrawLinkArray::drawPlot type Unknowed Element \n");
						break;
					case ENT_INSERT:
					{
							CDPoint ptMove = ((CInsert*)pDraw)->GetMovePoint();
							CDPoint ptScale = ((CInsert*)pDraw)->GetScaleXYZ();
							CDPoint ptBase;
							ptBase =  ((CInsert*)pDraw)->GetBasePoint();
							CDraw * pEle;
							pEle = ((CInsert*)pDraw)->m_pBlock->GetHead()->GetAt(0);
							double rot = ((CInsert*)pDraw)->glGetRotateAngle();
		//					Display(pEle,pView,ptMove.x,ptMove.y,ptScale.x,ptScale.y,rot+Rotation,ptBase.x,ptBase.y);
							glPushMatrix();
								glTranslated(ptBase.x+ptMove.x,ptBase.y+ptMove.y,0);
								glRotated(rot,0,0,1);		//haven,t yet found out any other method
								glScaled(ptScale.x,ptScale.y,1.0f);
								glTranslated(-ptBase.x,-ptBase.y,0);

							((CInsert*)pDraw)->m_pBlock->GetHead()->DefineDisplay();
						glPopMatrix();
					}
					break;
					case ENT_DIMENSION:
					{
							CDraw * pEle;
							pEle = ((CDimension*)pDraw)->GetElement()->GetHead()->GetAt(0);
							double rot = ((CInsert*)pDraw)->glGetRotateAngle();
							Display(pEle,pView,x,y,xScale,yScale,Rotation,cx,cy);
					}break;
					case ENT_LWPOLYLINE:
					case ENT_POLYLINE:
					{
							CDraw * pEle;
							pEle = ((CPolyLine*)pDraw)->GetVertex();
							double rot = ((CInsert*)pDraw)->glGetRotateAngle();
							Display(pEle,pView,x,y,xScale,yScale,Rotation,cx,cy);
					}break;
					default:
						if(pDraw->isInViewableArea(pView,x,y,xScale,yScale,Rotation,cx,cy))
						{
							rgb = pDraw->GetColorRGB();
							linetype = pDraw->GetLineType();
							pDraw->Display(pView,rgb,linetype,x,y,xScale,yScale,Rotation,cx,cy);
						}
						break;
				}
				pDraw = pDraw->m_pNext;
			}
			EndList();
			glCallList(m_ngenList);
		}
	return;
}
#endif

void CDrawLinkGroup::PlotEntity(VIEW * pView, HDC hdc,int color, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pEle = m_pHead;
	if(color < COLOR_BYLAYER)
	{
		COLORREF col;
		col = CadColor[color];
		while(pEle)
		{
			pEle->PlotEntity(pView,hdc,col,1,x,y,xScale,yScale,Rotation);
			pEle = pEle->m_pNext;
		}
	}
	else
	{
		while(pEle)
		{
			pEle->PlotEntity(pView,hdc,pEle->GetColorRGB(),1,x,y,xScale,yScale,Rotation);
			pEle = pEle->m_pNext;
		}
	}
}

void CDrawLinkGroup::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
	CDraw * pEle = m_pHead;
	while(pEle)
	{
		pEle->plotEntityScreen(pView,pDC,color);
		pEle = pEle->m_pNext;
	}
}

// CDrawLink ??�??Լ?


void CDrawLinkGroup::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		//?Ѱ??? ?׷�?? ????�??????? ??�?�?
	  unsigned int size = GetSize();
		ar << size;
		CDraw * pEle = m_pHead;
		while(pEle)
		{
//			if(pEle->GetShapeType() > 39)
			ar << pEle->GetShapeType();
			pEle->Serialize(ar);
			pEle = pEle->m_pNext;
		}
	}
	else
	{	// loading code
		CDraw * pDraw; 
		unsigned int size;
		int type;
		ar >> size;

		for(UINT i=0; i < size; i++)
		{
			pDraw = NULL;
			ar >> type;
#ifdef _DEBUG
if(i == 43)
{
TRACE(_T("       CDrawLinkGroup::Serialize loading code Count =%u,Type = %u\n"),i,type);
}
#endif
			switch(type)
			{
				case ENT_LINE:
				{
					pDraw = new CLine();;
					pDraw->Serialize(ar);
				}	break;
				case ENT_POINT:
				{
					pDraw = new CLinePoint();
					pDraw->Serialize(ar);
				}	break;
				case ENT_CIRCLE:
				{
					pDraw = new CCircle();
					pDraw->Serialize(ar);
				}break;
				case ENT_ARC:
				{
					pDraw = new CArc();
					pDraw->Serialize(ar);
				}break;
				case ENT_ELLIPSE:
				{
					pDraw = new CEllipse();
					pDraw->Serialize(ar);
				}break;
				case ENT_RECT:
				{
					pDraw = new CMyRect();
					pDraw->Serialize(ar);
				}break;
				case ENT_LEADER:
				{
					pDraw = new CLeader();
					pDraw->Serialize(ar);
				}break;
				case ENT_PATTERN_JANG_TAN:
				{
					pDraw = new CMyJangTan();
					pDraw->Serialize(ar);
				}break;
				case ENT_PATTERN_JANG_INT:
				{
					pDraw = new CMyJangInt();
					pDraw->Serialize(ar);
				}break;
				case ENT_PATTERN_JANG_LIFT:
				{
					pDraw = new CMyJangLift();
					pDraw->Serialize(ar);
				}break;
				case ENT_TEXT:
				{
					pDraw = new CMyText();
					pDraw->Serialize(ar);
				}break;
				case ENT_TEXTSIMPLE:
				{
				}break;
				case ENT_MTEXT:
				{
					pDraw = new CMyMText();
					pDraw->Serialize(ar);
				}break;
				case ENT_INSERT:
				{
					pDraw = new CInsert();
					pDraw->Serialize(ar);
					SetInsertParam(pDraw);
				}break;
				case ENT_DIMENSION:
				{
					pDraw = new CDimension();
					pDraw->Serialize(ar);
					SetInsertParam(pDraw);
				}break;
				case ENT_SOLID:
				{
					pDraw = new CSolid();
					pDraw->Serialize(ar);
				}break;
				case ENT_SPLINE:
				{
					pDraw = new CSpline_NURBS();
					pDraw->Serialize(ar);
				}break;
				case ENT_POLYLINE:
				{
					pDraw = new CPolyLine();
					pDraw->Serialize(ar);
				}break;
				case ENT_LWPOLYLINE:
				{
					if(g_GetVersionDoc() < 612)
					{
						CDraw * pTemp;
						pTemp = new CPolyLine();
						pTemp->Serialize(ar);

						pDraw = new CLWPolyLine();
						((CPolyLine*)pTemp)->Convert_LWPLine((CLWPolyLine*)pDraw);
						pTemp->m_pNext = NULL;
						delete pTemp;
					}
					else
					{
						pDraw = new CLWPolyLine();
						pDraw->Serialize(ar);
					}
				}break;
				default:
					CString str;
					str.Format(_T("CDrawLinkGroup::Serialize Unknowed Entitiy type =  %d"),type);
					return;
				break;
			}
			ASSERT(pDraw);
			pDraw->SetRect();
			TRACE("[Rect] %0.3f,%0.3f=>%0.3f,%0.3f\n",pDraw->GetRect()->left
				,pDraw->GetRect()->bottom
				,pDraw->GetRect()->right
				,pDraw->GetRect()->top);
			Add(pDraw);
		}
	}
}



void CDrawLinkGroup::SetInsertParam(CDraw * pDraw)
{
	int type;
	type = pDraw->GetShapeType();
	switch(type)
	{
		case ENT_INSERT:
		{
			CDrawLinkProperty * pBlock;
			OBJHANDLE obhandle;
			obhandle = ((CInsert*)pDraw)->GetBlockHandle();
			pBlock = g_pDArray->FindBlockHandle(obhandle);
			if(pBlock)
				((CInsert*)pDraw)->SetBlock(pBlock);
		}break;
		case ENT_DIMENSION:
		{
			if(((CDimension*)pDraw)->m_DimBase.BlockheaderObjhandle > 0)
			{
				CDrawLinkProperty * pTemp;
				pTemp = g_pDArray->FindBlockHandle(((CDimension*)pDraw)->m_DimBase.BlockheaderObjhandle);
				if(pTemp == NULL)
				{
					((CDimension*)pDraw)->m_pEnt = NULL;
				}
				else
				{
					((CDimension*)pDraw)->SetBlockHeader(pTemp->GetBlockHeader());
					((CDimension*)pDraw)->m_pEnt = pTemp;
						CDraw * pInner;
						pInner = ((CDimension*)pDraw)->m_pEnt->GetHead()->GetAt(0);
						while(pInner)
						{
							SetInsertParam(pInner);
							pInner = pInner->m_pNext;
						}
				}
			}
			else
			{
				((CDimension*)pDraw)->m_pEnt = NULL;
			}
		}break;
/*
		case ENT_POLYLINE:
		{
			CDraw * pInner;
			pInner = ((CPolyLine*)pDraw)->GetVertex();
			while(pInner)
			{
				SetInsertParam(pInner);
				pInner = pInner->m_pNext;
			}
		}break;
*/
	}
}

CDraw * CDrawLinkGroup::SplitEnt(double lng, CDPoint & pt)
{
	CDraw * pEle;
	double tl = GetLength();
	double dec = tl - lng;
	pEle = m_pTail;
	while(pEle)
	{
		tl -= pEle->GetLength();
		if(tl < dec)
		{
			pt = pEle->BreakPoint(lng,0);
			return pEle;
		}
		lng -= pEle->GetLength();
		pEle = pEle->m_pPre;
	}
	return NULL;
}

double CDrawLinkGroup::GetLength()
{
	CDraw * pEle;
	double tl = 0.;
	pEle = m_pHead;
	while(pEle)
	{
		tl += pEle->GetLength();
		pEle = pEle->m_pNext;
	}
	return tl;
}

void CDrawLinkGroup::DrawtoCl(CDPoint pt1,CDPoint pt2)
{
	CDraw *pEle;
	pEle = m_pHead;
	while(pEle)
	{
		switch(pEle->GetShapeType())
		{
		  case ENT_LINE:
			{
			}break;
		  case ENT_ARC:
			{
			}break;
			default:break;
		}
		pEle = pEle->m_pNext;
	}
}

ULONG CDrawLinkGroup::FindItemRect(UINT pitemmask,VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr,int nCol)
{
	CDraw* pDraw;
	ULONG cnt = 0;
	ELEMENT ele;
	pDraw = m_pHead;
	if(pDraw)
	{
		if(ptMin.x > ptMax.x)
			g_swap(ptMin.x,ptMax.x,ptMin.x,ptMax.x);
		if(ptMin.y > ptMax.y)
			g_swap(ptMin.y,ptMax.y,ptMin.y,ptMax.y);
	}
	else
		return 0;

	while(pDraw)
	{
//		if((pDraw->IsVisible(0) == TRUE) && (pDraw->GetShapeTypeBits() & item) 
//			&& (pDraw->GetShapeTypeBits() & pitemmask))
		if((pDraw->IsVisible() == TRUE) && (pDraw->GetShapeTypeBits() & item))
		{
			if(pDraw->DetectRectIn(ptMin,ptMax))
			{
				if((nFlags & MK_SHIFT) > 0)
				{
					if(pDraw->GetSelected() == TRUE)
					{
						pDraw->SetSelected(FALSE);
						cnt--;
					}
				}
				else
				{
					if(pDraw->GetSelected() == FALSE)
					{
						if((pDraw->GetColorNo() == nCol) || (nCol == -1))
						{
							pDraw->SetSelected();
							if(pArr)
								pArr->AddTail(pDraw);
							cnt++;
						}
					}
				}
			}
			else if((nFlags & MK_CONTROL) > 0)
			{
				if(pView == NULL)
				{
					if(pDraw->IsIntersectRect(ptMin,ptMax,ele))
					{
						if((nFlags & MK_SHIFT) > 0)
						{
							if(pDraw->GetSelected() == TRUE)
							{
								pDraw->SetSelected(FALSE);
								cnt--;
							}
						}
						else
						{
							if(pDraw->GetSelected() == FALSE)
							{
								if((pDraw->GetColorNo() == nCol) || (nCol == -1))
								{
									pDraw->SetSelected();
									if(pArr)
										pArr->AddTail(pDraw);
									cnt++;
								}
							}
						}
					}
				}
				else
				{
					if(pDraw->isInViewableArea(pView))
					{
						if(pDraw->IsIntersectRect(ptMin,ptMax,ele))
						{
							if((nFlags & MK_SHIFT) > 0)
							{
								if(pDraw->GetSelected() == TRUE)
								{
									pDraw->SetSelected(FALSE);
									cnt--;
								}
							}
							else
							{
								if(pDraw->GetSelected() == FALSE)
								{
									if((pDraw->GetColorNo() == nCol) || (nCol == -1))
									{
										pDraw->SetSelected();
										if(pArr)
											pArr->AddTail(pDraw);
										cnt++;
									}
								}
							}
						}
					}
				}
			}
		}
		pDraw = pDraw->m_pNext;
	}	// while
	return cnt;
}


ULONG CDrawLinkGroup::FindItemRectAll(UINT pitemmask,VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr)
{
	CDraw* pDraw;
	ULONG cnt = 0;
	ELEMENT ele;
	pDraw = m_pHead;
	if(ptMin.x > ptMax.x)
		g_swap(ptMin.x,ptMax.x,ptMin.x,ptMax.x);
	if(ptMin.y > ptMax.y)
		g_swap(ptMin.y,ptMax.y,ptMin.y,ptMax.y);
	while(pDraw)
	{
		if((pDraw->IsVisible() == TRUE) && (pDraw->GetShapeTypeBits() & item) 
			/*&& (pDraw->GetShapeTypeBits() & pitemmask)*/ && (pDraw->IsTrimEntity() == FALSE))
		{
			if(pDraw->DetectRectIn(ptMin,ptMax))
			{
				pDraw->SetTrimEntity(TRUE);
				pArr->AddTail(pDraw);
				cnt++;
			}
			else if((nFlags & MK_CONTROL) > 0)
			{
				if(pView == NULL)
				{
					if(pDraw->IsIntersectRect(ptMin,ptMax,ele))
					{
							pDraw->SetTrimEntity(TRUE);
							pArr->AddTail(pDraw);
							cnt++;
					 }
				}
				else
				{
					if(pDraw->isInViewableArea(pView))
					{
						if(pDraw->IsIntersectRect(ptMin,ptMax,ele))
						{
							pDraw->SetTrimEntity(TRUE);
							pArr->AddTail(pDraw);
							cnt++;
						}
					}
				}
			}
		}
		pDraw = pDraw->m_pNext;
	}	// while
	return cnt;
}

CDraw * CDrawLinkGroup::FindNear(CDPoint ptNear,CDPoint & ptInt,double & tol)
{
	CDraw * pSel,* pDraw;
	pDraw = m_pHead;
	double lng=tol;
	CDPoint ptGrp;
	pSel = NULL;
	while(pDraw)
	{
		if(pDraw->IsVisible() == TRUE)
		{
			if(pDraw->GetPerpendicular(ptNear,ptGrp,lng))
			{
				if(lng < tol)
				{
					pSel = pDraw;
					tol = lng;
					ptInt = ptGrp;
				}
			}
		}
		pDraw = pDraw->m_pNext;
	}
	return pSel;
}

CDraw * CDrawLinkGroup::FindNearAbs(UINT ItemM,CDPoint ptNear,CDPoint & ptInt,double & tol,BOOL & rt)
{
	BOOL rt1;
	CDraw * pSel,* pDraw, * pTemp;
	double templg,lng;
	templg = lng =tol;
	CDPoint ptGrp,tempPt;
	pTemp = pSel = NULL;
	pDraw = m_pHead;
	rt = TRUE;
	while(pDraw)
	{
		if((pDraw->IsVisible() == TRUE) && ((pDraw->GetShapeTypeBits() & ItemM) > 0))
		{
			rt1 = pDraw->GetPerpendicular(ptNear,ptGrp,lng);
			if(lng < tol)
			{
				pSel = pDraw;
				tol = lng;
				ptInt = ptGrp;
			}
		}
		pDraw = pDraw->m_pNext;
	}
	return pSel;
}

CDraw * CDrawLinkGroup::FindItem(int SnapM, UINT ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol,CPtrArray * pList,int nMaxGap,CDPoint * ptBase)
{
	CDraw * pEle,* pDraw;
	unsigned int count;
	double mintol;
	pEle = NULL;
	count = 0;
	pDraw = m_pHead;
	mintol = tol = 1e5;
	CDPoint ptpick = point;
	ptaround = point;
	int mask;
	while(pDraw)
	{
		mask = pDraw->GetShapeTypeBits() & ItemM;
		if((mask > 0) && (pDraw->IsVisible()))
		{
			if(pDraw->isInViewableArea(pView))
			{
				mintol = pDraw->FindItem(SnapM,pView,FIND_RADIUS,point,ptpick,nMaxGap,ptBase);
				if(mintol == 1)
				{
					pEle = pDraw;
					ptaround = ptpick;
					tol = 1;
					if(pList)
						pList->Add(pDraw);
				}
				else if((mintol > 1) && (mintol < tol))
				{
					pEle = pDraw;
					tol = mintol;
					ptaround = ptpick;
				}
			}
		}
		pDraw = pDraw->m_pNext;
		count++;
	}  // while
	return pEle;
}

CDraw * CDrawLinkGroup::FindItemAll(int SnapM, UINT ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol)
{
	CDraw * pEle,* pDraw;
	int count;
	double mintol;
	pEle = NULL;
	count = 0;
	pDraw = m_pHead;
	mintol = 1e5;
	CDPoint ptpick = point;
	ptaround = point;
	while(pDraw)
	{
		if(((pDraw->GetShapeTypeBits() & ItemM) > 0) && (pDraw->IsVisible() == TRUE))
		{
			tol = pDraw->FindItem(SnapM,pView,FIND_RADIUS,point,ptpick,g_Get_Select_Length(),NULL);
			if(tol == 1)
			{
				pEle = pDraw;
				ptaround = ptpick;
				mintol = 1;
				break;
			}
			else if((tol > 1) && (tol < mintol))
			{
				pEle = pDraw;
				mintol = tol;
				ptaround = ptpick;
			}
		}
		pDraw = pDraw->m_pNext;
		count++;
	}  // while
	if(pEle)
	{
		if((pEle->GetShapeTypeBits() & ItemM) > 0)
			tol = mintol;
		else
		{
			tol = 1e5;
			pEle = NULL;
		}
	}
	return pEle;
}

void CDrawLinkGroup::Reset()
{
	CDraw * pDraw;
	pDraw = m_pHead;
	while(pDraw)
	{
		pDraw->SetSelected(false);
		pDraw = pDraw->m_pNext;
	}
}

CDraw * CDrawLinkGroup::ExtractAndNext(CDraw * pEle)
{
	CDraw * pPre,* pNext;
	pPre = pEle->m_pPre;

	if(pPre == NULL)
	{
		m_pHead = m_pHead->m_pNext;
		if(m_pHead)
			m_pHead->m_pPre = NULL;
		pNext = m_pHead;
	}
	else
	{
		pNext = pEle->m_pNext;
		pPre->m_pNext = pEle->m_pNext ;
		if(pEle->m_pNext)
			pEle->m_pNext->m_pPre = pPre;
		else
			m_pTail = pPre;
	}
	
	pEle->m_pNext = NULL;
	pEle->m_pPre = NULL;
	return pNext;
}

void CDrawLinkGroup::Extract(CDraw * pEle)
{
	CDraw * pPre;
	pPre = pEle->m_pPre;

	if(!pPre && !pEle->m_pNext)
	{  // ??Ұ�??ϳ??϶?
		m_pHead = m_pTail = NULL;
	}
	else if(!pPre)
	{  // ?? ?????
		pPre = pEle->m_pNext;
		m_pHead = pPre;
		m_pHead->m_pPre = NULL;
	}
	else if(!pEle->m_pNext)
	{ // ?? ?????
		pPre->m_pNext = NULL;
		m_pTail = pPre;
	}
	else
	{  // ??????
		pPre->m_pNext = pEle->m_pNext;
		pPre->m_pNext->m_pPre = pPre;
	}
	pEle->m_pNext = NULL;
	pEle->m_pPre = NULL;

/*
	if(pPre == NULL)
	{
		m_pHead = m_pHead->m_pNext;
		if(m_pHead)
			m_pHead->m_pPre = NULL;
	}
	else
	{
		pPre->m_pNext = pEle->m_pNext ;
		if(pEle->m_pNext)
			pEle->m_pNext->m_pPre = pPre;
		else
			m_pTail = pPre;
	}
	
	pEle->m_pNext = NULL;
	pEle->m_pPre = NULL;
*/
}

BOOL CDrawLinkGroup::RemoveAt(unsigned int cnt)
{
	CDraw * pG = GetAt(cnt);
	return RemoveAt(pG);
}

BOOL CDrawLinkGroup::RemoveAt(CDraw * pCl)
{
	Extract(pCl);
	delete pCl;
	pCl = NULL;
	return TRUE;
}

BOOL CDrawLinkGroup::RemoveSelectedAll(CDrawLinkGroup * pUndo)
{
	BOOL bDel = FALSE;
	CDraw * pSel;
	CDraw * pDraw = m_pHead;
	while(pDraw)
	{
		if(pDraw->GetSelected())
		{
			pSel = ExtractAndNext(pDraw);
			pUndo->AddUndoDelete(pDraw);
			pDraw = pSel;
			bDel = TRUE;
		}
		else
			pDraw = pDraw->m_pNext;
	}
	return bDel;
}

void CDrawLinkGroup::RemoveAll()
{
	delete m_pHead;
	m_pHead = NULL;
	m_pTail = NULL;
	m_pArr->RemoveAll();
	m_pArrDelete->RemoveAll();
}
void  CDrawLinkGroup::SetVisible()
{
	CDraw* pDraw;
	pDraw = m_pHead;
	while(pDraw)
	{
		if((pDraw->GetVisible() & 2) > 0)
			pDraw->SetVisible(0);
		pDraw = pDraw->m_pNext;
	} //  while
}

BOOL CDrawLinkGroup::ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2)
{
	CDraw* pDraw;
	BOOL bExe = FALSE;

	pDraw = m_pHead;
	if(pDraw)
	{
		bExe = TRUE;
		while(pDraw)
		{
			if(pDraw->IsVisible())
			{
				if(pDraw->ZoomExtend(pView,pt1,pt2) == TRUE)
					bExe = TRUE;
			}
			pDraw = pDraw->m_pNext;
		} //  while
		m_Rect.left = __min(pt1.x,pt2.x);
		m_Rect.bottom = __min(pt1.y,pt2.y);
		m_Rect.right = __max(pt1.x,pt2.x);
		m_Rect.top = __max(pt1.y,pt2.y);
	}

/*	if(bExe)
	{
		double midx,midy;
		midx = (eleExtend.Strp.x + eleExtend.Endp.x) / 2;
		midy = (eleExtend.Strp.y + eleExtend.Endp.y) / 2;
		eleExtend.Strp.x = ((eleExtend.Strp.x - midx) * 1.05) + midx;
		eleExtend.Endp.x = ((eleExtend.Endp.x - midx) * 1.05) + midx;
		eleExtend.Strp.y = ((eleExtend.Strp.y - midy) * 1.05) + midy;
		eleExtend.Endp.y = ((eleExtend.Endp.y - midy) * 1.05) + midy;
		pele = eleExtend;
	}
*/	return bExe;
}

void CDrawLinkGroup::GetElementCenter(BOOL bLayIgnore, double &cx, double &cy, double &ratio,ELEMENT & eleExtend)
{ //  1?? ?׷??? ????�??߽????? ã?Ƴ???.
/*	CDPoint ptS,ptE,ptCen,ptAng;
	double rr,ii,angEnd;
	CDraw* pDraw;
	BOOL bExe = FALSE;
	ELEMENT eleExtend;
	pDraw = GetHead();
	while(pDraw)
	{
		if(pDraw->GetShapeType() == MY_LINE)  ///////// ?????? ??????.   ////////////////
		{ 
			ptS = pDraw->GetOriginPoint();  
	  	ptE = pDraw->GetLinePoint();
			GetMinMax(eleExtend.Strp,eleExtend.Endp,ptS,eleExtend);
			GetMinMax(eleExtend.Strp,eleExtend.Endp,ptE,eleExtend);
			bExe = TRUE;
		}  
		else if(pDraw->GetShapeType() == MY_CIRCLE)  ////////////    ???? ??????.   ///////
		{ 
   		ptS = pDraw->GetOriginPoint();  
	  	double rr = pDraw->GetRadius();
			GetMinMax(eleExtend.Strp,eleExtend.Endp,CDPoint(ptS.x+rr,ptS.y),eleExtend);
			GetMinMax(eleExtend.Strp,eleExtend.Endp,CDPoint(ptS.x-rr,ptS.y),eleExtend);
			GetMinMax(eleExtend.Strp,eleExtend.Endp,CDPoint(ptS.x,ptS.y+rr),eleExtend);
			GetMinMax(eleExtend.Strp,eleExtend.Endp,CDPoint(ptS.x,ptS.y-rr),eleExtend);
			bExe = TRUE;
		} 
		else if(pDraw->GetShapeType() == MY_ARC)  /////////////    ????? ??????.   ///////
		{
   		ptCen = pDraw->GetOriginPoint();  
	  	rr = pDraw->GetRadius();
			ptAng = ((CArc*)pDraw)->GetAngle();
			ii = ptAng.x;
			angEnd = ptAng.y - ptAng.x;
			if(angEnd < 0)
				 angEnd = PI + PI + angEnd;
			angEnd = ptAng.x + angEnd;
			ptS = ptCen.Rotate(ptAng.x,rr);
			GetMinMax(eleExtend.Strp,eleExtend.Endp,ptS,eleExtend);
			while(ii <= angEnd)
			{
     		ptE = ptCen.Rotate(ii,rr);
				GetMinMax(eleExtend.Strp,eleExtend.Endp,ptE,eleExtend);
				ii += 0.3;
			}
   		ptE = ptCen.Rotate(ptAng.y,rr);
			GetMinMax(eleExtend.Strp,eleExtend.Endp,ptE,eleExtend);
			bExe = TRUE;
		}
		pDraw = pDraw->m_pNext;
	} //  while

	if(bExe)
	{
		cx = (eleExtend.Strp.x + eleExtend.Endp.x) / 2;
		cy = (eleExtend.Strp.y + eleExtend.Endp.y) / 2;
		ratio = pFrame->m_pDoc->m_pUsual->DefCenterPt(eleExtend.Strp,eleExtend.Endp);
	}
	else
	{
		cx = 0;
		cy = 0;
		ratio = G_Scale;
	}
*/
	return;
}

CDPoint CDrawLinkGroup::JoinNextElement(int color,CCl_Group * pCl,CDPoint ptStart,CDPoint & ptEnd,CDPoint & ptFar,CDraw * pStart,CDraw * pEnd,bool & bReversePline,bool bStart)
{
	CDPoint ptOld;
	CCl_Ele* pDrawAdd;
	int Gtype;
	if(bStart)
	{ // ó?? ??�?
		switch(pStart->GetShapeType())
		{
			case ENT_LINE:
			case ENT_ARC:
			{
				pDrawAdd = new CCl_Ele(pStart);
				pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
				pDrawAdd->SetColor(color);
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptStart,Gtype);
				pCl->Add(pDrawAdd);
			}break;
//			case ENT_LWPOLYLINE:
			case ENT_POLYLINE:
			{
				double lngs,lnge;
				lngs = ptFar.Length(pEnd->GetPoint(TRUE));
				lnge = ptFar.Length(pEnd->GetPoint(FALSE));
				if(lngs < lnge)
				{
					pDrawAdd = new CCl_Ele(pEnd,ptStart,false);
					pDrawAdd->GetElement()->SwapData();
				}
				else
					pDrawAdd = new CCl_Ele(pEnd,ptStart);
				if(pCl->GetSize() == 0)
					pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
				pDrawAdd->SetColor(color);
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptStart,Gtype);
				pCl->Add(pDrawAdd);
				if(lngs < lnge)
				{  // ?????? ????????
					CDraw * pEll;
					pEll = pEnd->m_pPre;
					while(pEll)
					{
						pDrawAdd = new CCl_Ele(pEll);
						pDrawAdd->GetElement()->SwapData();
						pDrawAdd->SetMoveType();
						ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
						pDrawAdd->SetColor(color);
						pCl->Add(pDrawAdd);
						pEll = pEll->m_pPre;
					}
					ptEnd = pStart->GetPoint(FALSE);
					pEnd = ((CPolyLine*)pStart)->GetTail();
					bReversePline = true;
				}
				else
				{  // ??????? ??????
					CDraw * pEll;
					pEll = pEnd->m_pNext;
					while(pEll)
					{
						pDrawAdd = new CCl_Ele(pEll);
						pDrawAdd->SetMoveType();
						ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
						pDrawAdd->SetColor(color);
						pCl->Add(pDrawAdd);
						pEll = pEll->m_pNext;
					}
					ptEnd = pStart->GetPoint();
					pEnd = ((CPolyLine*)pStart)->GetHead();
					bReversePline = false;
				}
			}break;
		}
	}
	else
	{ // ?߰? ??�?
		switch(pStart->GetShapeType())
		{
			case ENT_LINE:
			case ENT_ARC:
			{
				pDrawAdd = new CCl_Ele(pStart,ptStart);
				pDrawAdd->SetColor(color);
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptStart,Gtype);
				pCl->Add(pDrawAdd);
			}break;
			case ENT_SPLINE:
			{
				double lngs,lnge;
				lngs = ptStart.Length(pStart->GetPoint(TRUE));
				lnge = ptStart.Length(pStart->GetPoint(FALSE));
				if(lngs < lnge)
				{
					CDraw * pForward;
					pForward = ((CSpline_NURBS*)pStart)->GetPolyLine()->GetAtDraw(0);
					ptOld = ptStart;
					while(pForward)
					{
						pDrawAdd = new CCl_Ele(pForward,ptOld);
						pDrawAdd->SetColor(color);
						pDrawAdd->SetMoveType();
						ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
						pCl->Add(pDrawAdd);
						pForward = pForward->m_pNext;
					}
				}
				else
				{
					CDraw * pBackward;
					pBackward = ((CSpline_NURBS*)pStart)->GetPolyLine()->GetAtDraw(0);
					ptOld = ptStart;
					while(pBackward)
					{
						pDrawAdd = new CCl_Ele(pBackward,ptOld);
						pDrawAdd->SetColor(color);
						pDrawAdd->SetMoveType();
						ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
						pCl->Add(pDrawAdd);
						pBackward = pBackward->m_pPre;
					}
				}
			}break;
		}
	}
	return ptOld;
}

int CDrawLinkGroup::ChainSelectAll(int no,int mask,double lngJoin,BOOL bReverse,CDPoint * ptStart, CDPoint * ptEnd, CDraw* pDrawStart, CDraw* pDrawEnd,CPtrList * pArr,BOOL & bSum)
{
	CDraw * pEle;
	CDPoint pt,ptOld;
	int type,size;
	double lng;
	size = 0;
	if(bReverse == TRUE)
		ptOld = pDrawStart->GetPoint();
	else
		ptOld = pDrawStart->GetPoint(FALSE);

	AGAIN:
	pEle = GetAt(0);
	while(pEle)
	{
		if((pEle->GetSelected() == FALSE) && ((pEle->GetShapeTypeBits() & mask) > 0))
		{
			pt = pEle->NearPoint(&ptOld,type);
			lng = ptOld.Length(pt);
			if(lng < lngJoin)
			{
				pEle->SetSelected();
				bSum = TRUE;
				if(type == 1)
				{
					switch(pEle->GetShapeTypeBits())
					{
						case MY_ELLIPSE:
						case MY_SPLINE:
						case MY_POLYLINE:
							pEle->Reverse();break;
					}
				}
				if(bReverse == FALSE)
					pArr->AddTail(pEle);
				else
					pArr->AddHead(pEle);

				size++;

				if(pEle == pDrawEnd)
				{
					break;
				}
				else
				{
					ptOld = pEle->FarPoint(&ptOld,type);
					goto AGAIN;
				}
			}
		}
		pEle = pEle->m_pNext;
	} //  while
	return size;
}

BOOL CDrawLinkGroup::ChainElement(int color,CCl_Group * pCl,CDPoint ptStart,CDPoint ptFar, CDPoint ptEnd,
									CDraw * pStart,CDraw * pEnd,CDraw * pSel,CPtrArray * pArrSel,bool bStart)
{
	BOOL rt = TRUE;
	CCl_Ele* pDrawAdd;
	CDraw * pEle;
	static CDPoint ptOld;
	double lngJoin = GetLengthWireChaiin();
	double minlng;
	BOOL bIsChain = FALSE;  // ??????? ??????�� ???????.

	ptOld = ptStart;
	int ipath	= pCl->GetCondition()->GetTurnType();
	int Gtype;
	CDPoint ptNear,pt;
	bool bReversePline = true;	
	CDraw * pJoin;
	CDraw * pTail;

	pTail = pEnd;
AGAIN:
	pEle = GetAt(0);
	while(pEle)
	{
		if(!pEle->GetSelected())
		{
			switch(pEle->GetShapeType())
			{
				case ENT_SPLINE:
				{
					if(((CSpline_NURBS*)pEle)->GetPolyLine() != (CLWPolyLine*)pStart)
					{
						if(((CSpline_NURBS*)pEle)->IsClosed() == FALSE)
						{
							pt = pEle->NearPoint(&ptOld,Gtype);
							double lng = ptOld.Length(pt);
							if(lng < lngJoin)
							{
								pEle->SetSelected(true);
								bIsChain = TRUE;
								pArrSel->Add(pEle);
								minlng = lng;
							}
							else if(lng < minlng)
							{
								minlng = lng;
								pJoin = pEle;
							}
						}
					}
				}break;
				case ENT_ELLIPSE:
				{
					if(((CEllipse*)pEle)->GetPolyLine() != (CPolyLine*)pStart)
					{
						if(((CEllipse*)pEle)->IsClosed() == FALSE)
						{
							pt = pEle->NearPoint(&ptOld,Gtype);
							double lng = ptOld.Length(pt);
							if(lng < lngJoin)
							{
								pEle->SetSelected(true);
								bIsChain = TRUE;
								pArrSel->Add(pEle);
								minlng = lng;
							}
							else if(lng < minlng)
							{
								minlng = lng;
								pJoin = pEle;
							}
						}
					}
				}break;
				case ENT_POLYLINE:
				case ENT_LWPOLYLINE:
				{
					if(((CPolyLine*)pEle)->IsClosed() == FALSE)
					{
						pt = pEle->NearPoint(&ptOld,Gtype);
						double lng = ptOld.Length(pt);
						if(lng < lngJoin)
						{
							pEle->SetSelected(true);
							bIsChain = TRUE;
							pArrSel->Add(pEle);
							minlng = lng;
						}
						else if(lng < minlng)
						{
							minlng = lng;
							pJoin = pEle;
						}
					}
				}break;
				case ENT_LINE:
				case ENT_ARC:
				{
					pt = pEle->NearPoint(&ptOld,Gtype);
					double lng = ptOld.Length(pt);
					if(lng < lngJoin)
					{
						pEle->SetSelected(true);
						bIsChain = TRUE;
						pArrSel->Add(pEle);
						minlng = lng;
					}
					else if(lng < minlng)
					{
						minlng = lng;
						pJoin = pEle;
					}
				}break;
			}
		}
		pEle = pEle->m_pNext;
	}  //  while
//FINISH:
	if(bIsChain)
	{
		int size = pArrSel->GetSize();
		if(size == 1)
		{  // ?ϳ??? ??Ҹ�????? 
			pEle = (CDraw*)pArrSel->GetAt(0);
			switch(pEle->GetShapeType())
			{
				case ENT_POLYLINE:
				case ENT_LWPOLYLINE:
				{
					((CPolyLine*)pEle)->CL_Add(color,pCl,ptOld);
					pArrSel->Add(pEle);
				}break;
				case ENT_ELLIPSE:
				{
					CPolyLine * pPloy = ((CEllipse*)pEle)->GetPolyLine();
					pPloy->CL_Add(color,pCl,ptOld);
					pArrSel->Add(pEle);
				}break;
				case ENT_SPLINE:
				{
					CLWPolyLine * pPloy = ((CSpline_NURBS*)pEle)->GetPolyLine();
					pPloy->CL_Add(color,pCl,ptOld);
					pArrSel->Add(pEle);
				}break;
				case ENT_LINE:
				case ENT_ARC:
				{
					pDrawAdd = new CCl_Ele(pEle);
					if(pDrawAdd->GetXYPoint(FALSE).Length(ptOld) > ZERO)
						pDrawAdd->GetElement()->SwapData();
					pDrawAdd->SetMoveType();
					ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
					pDrawAdd->SetColor(color);
					pCl->Add(pDrawAdd);
				}break;
			}

			if(ptOld.Length(ptEnd) <= lngJoin)
			{  // ?????? ??ҿ�???ġ?? ??�?
				if((pStart->GetShapeType() == ENT_POLYLINE) ||
					(pStart->GetShapeType() == ENT_LWPOLYLINE))
				{
					CDraw * pEll;
					if(bReversePline == true)
					{
						pEll = ((CPolyLine*)pStart)->GetTail();
						while(pEll != pTail)
						{
							pDrawAdd = new CCl_Ele(pEll);
							((CArc*)pDrawAdd->GetElement())->SwapData();
							pDrawAdd->SetMoveType();
							ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
							pDrawAdd->SetColor(color);
							pCl->Add(pDrawAdd);
							pEll = pEll->m_pPre;
						}
						pEnd = pEll;
					}
					else
					{
						pEll = ((CPolyLine*)pStart)->GetAt(0);;
						while(pEll != pTail)
						{
							pDrawAdd = new CCl_Ele(pEll);
							pDrawAdd->SetMoveType();
							ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
							pDrawAdd->SetColor(color);
							pCl->Add(pDrawAdd);
							pEll = pEll->m_pNext;
						}
					}
					pDrawAdd = new CCl_Ele(pTail,ptStart,bReversePline);
					if(bReversePline)
						((CArc*)pDrawAdd->GetElement())->SwapData();
					pDrawAdd->SetMoveType();
					ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
					pDrawAdd->SetColor(color);
					pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
					pCl->Add(pDrawAdd);
				} // polyline
				else
				{  // line or arc
					pDrawAdd = new CCl_Ele(pEnd,ptOld);
					pDrawAdd->SetColor(color);
					pDrawAdd->SetMoveType();
					ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
					pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
					pCl->Add(pDrawAdd);
				}
				return TRUE;
			}
			else
			{  // ?????? ??Ұ�??ƴ? ??�?
        bIsChain = FALSE;
				pArrSel->RemoveAll();
				goto AGAIN;
			}
		}
		else if(size > 1)
		{ // ??Ұ�??ϳ? ?̻? ???? ?Ǿ?????
			return CL_JOIN_TWO_MORE;
		}
		else
		{
			if(ptOld.Length(ptEnd) <= lngJoin)
			{  // ?????? ??ҿ�???ġ?? ??�?
				pDrawAdd = new CCl_Ele(pEnd,ptOld);
				pDrawAdd->SetColor(color);
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
				pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
				pCl->Add(pDrawAdd);
				return TRUE;
			}
		}
	}
	else
	{  // ??Ұ�????? ?ȵ? ??�?
		TRACE(_T("short Length %0.3f\n"),minlng);
		if(minlng < GetLengthWireJoin())
		{
			bool rt;
			rt = IsJoinElement(color,pCl,pCl->GetTail()->GetElement(),pJoin,ptOld);
			if(rt == true)
			{
        bIsChain = FALSE;
				pArrSel->RemoveAll();
				goto AGAIN;
			}
			else 
				return FALSE;
		}
		return FALSE;
	}
	return TRUE;
}

bool CDrawLinkGroup::IsJoinElement(int color,CCl_Group * pCl,CDraw * pLast,CDraw * pNext,CDPoint & pt)
{
	bool rt=true;
	int noInt;
	double slng;
	CDPoint ptExt;
	if((pLast == NULL) || (pNext == NULL))
		return false;
	ptExt = pLast->Intersect(pNext,pt,noInt,slng);
	if(slng < GetLengthWireJoin()*2)
	{
		int Gtype;
		CCl_Ele * pDrawAdd;
		pDrawAdd = new CCl_Ele(pNext);
		if(pDrawAdd->GetXYPoint().Length(ptExt) < pDrawAdd->GetXYPoint(FALSE).Length(ptExt))
		{
			pDrawAdd->SetXYPoint(ptExt);
			pDrawAdd->GetElement()->SwapData();
		}
		else
			pDrawAdd->SetXYPoint(ptExt,FALSE);

		pLast->SetPoint(ptExt,FALSE);
		pDrawAdd->SetColor(color);
		pDrawAdd->SetMoveType();
		pt = pDrawAdd->FarPoint(&pt,Gtype);
		pCl->Add(pDrawAdd);
		pNext->SetSelected(true);
	}
	else
		rt = false;
	return rt;
}

CString CMyText::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_TEXT);
	strinfo.Format(str,GetColorNo(),GetLayer(),GetTextPoint().x-ptOrg.x,GetTextPoint().y-ptOrg.y,
		GetHeight(),GetRotationAngle(),GetJustification(),GetText());
	return strinfo;
}