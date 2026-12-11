#include "StdAfx.h"
#include "DrawLinkProperty.h"
#include "cllinklist.h"

IMPLEMENT_SERIAL(CDrawLinkProperty,CObject,1)

CDrawLinkProperty::CDrawLinkProperty(void)
{
	Initial();
}


CDrawLinkProperty::CDrawLinkProperty(LAYER * player,LTYPE * pLType)
{
	Initial();
	m_pLayer = player;
	m_pLType = pLType;
//	memcpy(m_pLType,pLType,sizeof(LTYPE));
//	memcpy(m_pLayer,player,sizeof(LAYER));
	if((m_pLayer->StandardFlags & 1) != 0)
	{
		m_bIsDraw = FALSE;
	}
	if((m_pLayer->StandardFlags & 4) != 0)

	{
		m_bIsSelected = FALSE;
	}
	//	m_pLayer->Color = COLOR_WHITE;
}

CDrawLinkProperty::CDrawLinkProperty(BLOCKHEADER * blockheader)
{
	Initial();
	memcpy(&m_Blocks,blockheader,sizeof(BLOCKHEADER));
}

double CDrawLinkProperty::GetDimScaleSize()
{
	return GetLineType()->Elements[NO_DIM_SCALE_SZIE];
}

double CDrawLinkProperty::GetDimTextHeight()
{
	return GetLineType()->Elements[NO_DIM_TEXT_HEIGHT];
}

int CDrawLinkProperty::GetColor()
{
	return m_pLayer->Color;
}
void CDrawLinkProperty::Initial()
{
	m_pHead = new CDrawLinkGroup();
	m_pHeadCL = new CClLinkList();
	m_bIsDraw = TRUE;
	m_bIsSelected = TRUE;
	m_dPcbCircle = m_dPcbPinSize = 0;
	m_iSymbol = m_iDrillCutNo = 0;
	m_pNext =  NULL;
/*	m_pLayer = (LAYER*)malloc(sizeof(LAYER));
	m_pLType = (LTYPE*)malloc(sizeof(LTYPE));
	ZeroMemory(m_pLayer->Name,sizeof(m_pLayer->Name));
	ZeroMemory(m_pLType->Name,sizeof(m_pLType->Name));
*/
	ZeroMemory(&m_Blocks,sizeof(BLOCKHEADER));
	m_layer = 0;
	m_ptOrigin.x = m_ptOrigin.y = m_ptOrigin.z = 0;
	m_pLayer = NULL;
	m_pLType = NULL;
	m_pReverse = NULL;
	m_pTail = NULL;
}

CDrawLinkProperty::~CDrawLinkProperty(void)
{
	delete m_pHead;
	delete m_pHeadCL;
//  free(m_pLayer);
//  free(m_pLType);
	if(m_pNext)
		delete m_pNext;
}


/*
void CDrawLinkProperty::SetTable(TABLES * pTable)
{
	m_pTable = pTable;
	m_pHead->SetTable(m_pTable);
}
*/

LTYPE * CDrawLinkProperty::GetLineType(unsigned int no)
{
	return m_pLType;
}

void CDrawLinkProperty::SetProperty(LTYPE * pType,LAYER * pLayer,PENTITYHEADER pHeader)
{
	SetPropertyLType(pType);
	SetPropertyLayer(pLayer);
//	m_pLType = pType;
//	m_pLayer = pLayer;
//	memcpy(m_pLType,pType,sizeof(LTYPE));
//	memcpy(m_pLayer,pLayer,sizeof(LAYER));
}
void CDrawLinkProperty::WriteBitmap(VIEW * pView,CDC * pDC, HDC hdc, COLORREF rgbcolor, int ltype,double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	GetHead()->WriteBitmap(pView,pDC,hdc,0);
	CClLinkList * pList;
	pList = GetHeadCL();
	while(pList)
	{
		pList->WriteBitmap(pView,pDC,hdc,0);
		pList = pList->m_pNext;
	}
}

int CDrawLinkProperty::GetSizeArrange()
{
	int i = 0;
	CClLinkList * pLink = GetHeadCL()->m_pNext;
	while(pLink)
	{
		i++;
		pLink = pLink->m_pNext;
	}
	return i;
}


COLORREF CDrawLinkProperty::GetColorRGB()
{
	return CadColor[m_pLayer->Color];
}
void CDrawLinkProperty::SetPropertyLType(LTYPE * pType)
{
	ASSERT(pType);
	m_pLType = pType;
	if(GetDimScaleSize() == 0)
		SetDimScaleSize(1.);
	if(GetDimTextHeight() == 0)
		SetDimTextHeight(10.);
//	memcpy(m_pLType,pType,sizeof(LTYPE));
}

void CDrawLinkProperty::SetPropertyLayer(LAYER * pLayer)
{
	m_pLayer = pLayer;
//	memcpy(m_pLayer,pLayer,sizeof(LAYER));
}

void CDrawLinkProperty::SetBlock(BLOCKHEADER * pHeader)
{
	memcpy(&m_Blocks,pHeader,sizeof(BLOCKHEADER));
}

void CDrawLinkProperty::SetBlockHandle(DWORD hdl)
{
	m_Blocks.Objhandle = hdl;
	wsprintf(m_Blocks.Name, _T("_D%d"),hdl);
}

BOOL CDrawLinkProperty::IsDrawCL()
{
	return (m_pHeadCL) ? m_pHeadCL->IsDraw() : FALSE;
}

void CDrawLinkProperty::SetDrawCL(BOOL b)
{
	m_pHeadCL->SetDraw(b);
}

void CDrawLinkProperty::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << m_sRemark;
		ar << m_dPcbCircle;
		ar << m_dPcbPinSize;
		ar << m_iDrillCutNo;
		ar << m_bIsDraw;
		ar << m_bIsSelected;

		ar.Write(&m_Blocks,sizeof(BLOCKHEADER));
		
		ar << GetOriginPoint().x << GetOriginPoint().y  << GetOriginPoint().z;
		ar << m_pLayer->Objhandle << m_pLType->Objhandle;

		m_pHead->Serialize(ar);
		m_pHeadCL->Serialize(ar);
	}
	else
	{	// loading code
		ar >> m_sRemark;
		ar >> m_dPcbCircle;
		ar >> m_dPcbPinSize;
		ar >> m_iDrillCutNo;
		ar >> m_bIsDraw;
		ar >> m_bIsSelected;

		ar.Read(&m_Blocks,sizeof(BLOCKHEADER));

		ar >> m_ptOrigin.x >> m_ptOrigin.y  >> m_ptOrigin.z;
		ar >> m_noLayerType >> m_noLineType;

		m_pHead->Serialize(ar);
		m_pHeadCL->Serialize(ar);
	}
}

BOOL CDrawLinkProperty::Add(CDrawLinkGroup * pDraw)
{
	if(pDraw == NULL)
			return FALSE;

	//ele를 새로 하나 메모리에 생성한다.
	if(m_pHead)
		delete m_pHead;
	m_pHead = pDraw;
	return TRUE;
}

void CDrawLinkProperty::SetName(LPCTSTR pst)
{
	ASSERT(m_pLayer);
	_tcscpy(m_pLayer->Name, pst);
}

CString CDrawLinkProperty::GetName()
{
	CString str;
	ASSERT(m_pLayer);
	str = m_pLayer->Name;
	return str;
}

CString CDrawLinkProperty::GetNameArrange()
{
	return m_sRemark;
}

LPCTSTR CDrawLinkProperty::GetBlockName()
{
//	CString str;
	ASSERT(&m_Blocks);
//	str = m_Blocks.Name;
	return m_Blocks.Name;
}

BOOL CDrawLinkProperty::IsSelected()
{
	return m_bIsSelected;
}
void CDrawLinkProperty::SetSeleted(BOOL b)
{
	m_bIsSelected = b;
}

void CDrawLinkProperty::SetOriginPoint(double x,double y,double z)
{
	m_ptOrigin.x = x;
	m_ptOrigin.y = y;
	m_ptOrigin.z = z;
	m_Blocks.BasePoint.x = x;
	m_Blocks.BasePoint.y = y;
	m_Blocks.BasePoint.z = z;
}

CDrawLinkProperty * CDrawLinkProperty::CreateEle(BLOCKHEADER * pHeader)
{
	CDrawLinkProperty * pGrp;
	pGrp = new CDrawLinkProperty();
	if(pHeader)
		pGrp->SetBlock(pHeader);
	else
		pGrp->SetBlock(GetBlockHeader());
	pGrp->GetHead()->Copy(GetHead());
	return pGrp;
}

void CDrawLinkProperty::Rotate(CDPoint ptCen,double ang)
{
	if(GetHead() != NULL)
		GetHead()->Rotate(ptCen,ang);
}

void CDrawLinkProperty::Move(double x,double y,double z)
{
	if(GetHead() != NULL)
		GetHead()->Move(x,y,z);
}

void CDrawLinkProperty::SetRect(int mode)
{
	if((mode == SET_DRAW) || (mode == SET_BOTH))
		m_pHead->SetRect();
	if((mode == SET_CL) || (mode == SET_BOTH))
		m_pHeadCL->SetRect();
}

REALRECT * CDrawLinkProperty::GetRect()
{
	if((GetHead()->GetRect() == NULL) && 
		(GetHeadCL()->GetRect() == NULL)) return NULL;
	REALRECT rect,* pRect;
	rect.left = DBL_MAX;
	rect.top = -DBL_MAX;
	rect.right = -DBL_MAX;
	rect.bottom = DBL_MAX;

	pRect = GetHead()->GetRect();
	if(pRect)
	{
		rect.top = __max(pRect->top, rect.top);
		rect.left = __min(pRect->left, rect.left);
		rect.bottom = __min(pRect->bottom, rect.bottom);
		rect.right = __max(pRect->right, rect.right);
	}
	pRect = GetHeadCL()->GetRect();
	if(pRect)
	{
		rect.top = __max(pRect->top, rect.top);
		rect.left = __min(pRect->left, rect.left);
		rect.bottom = __min(pRect->bottom, rect.bottom);
		rect.right = __max(pRect->right, rect.right);
	}
	return &rect;
}


BOOL CDrawLinkProperty::ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2)
{
//	pt1.x = __min(pt1.x,GetHead()->m_Rect.left);
//	pt1.y = __min(pt1.y,GetHead()->m_Rect.bottom);
//	pt2.x = __max(pt2.x,GetHead()->m_Rect.right);
//	pt2.y = __max(pt2.y,GetHead()->m_Rect.top);

//	pt1.x = __min(pt1.x,GetHeadCL()->m_Rect.left);
//	pt1.y = __min(pt1.y,GetHeadCL()->m_Rect.bottom);
//	pt2.x = __max(pt2.x,GetHeadCL()->m_Rect.right);
//	pt2.y = __max(pt2.y,GetHeadCL()->m_Rect.top);

BOOL rt,rt1;
	rt = GetHead()->ZoomExtend(pView,pt1,pt2);
	rt1 = GetHeadCL()->ZoomExtend(pView,pt1,pt2);
	if((rt||rt1) == TRUE)
	{
		GetHead()->m_Rect.left = pt1.x;
		GetHead()->m_Rect.right = pt2.x;
		GetHead()->m_Rect.bottom = pt1.y;
		GetHead()->m_Rect.top = pt2.y;
	}
//	CDPoint pt11 = CDPoint(DBL_MAX,DBL_MAX);
//	CDPoint pt12 = CDPoint(-DBL_MAX,-DBL_MAX);
	return rt||rt1;
}

////////////////////////////////////////////////////
CClLinkList * CDrawLinkProperty::GetAtArrangeLink(int no)
{
	CClLinkList	* pLink;
	pLink = m_pHeadCL->m_pNext;
	int cnt = 0;
	while(pLink)
	{
		if(cnt == no)
		{
			return pLink;
		}
		cnt++;
		pLink = pLink->m_pNext;
	}
	return pLink;
}

