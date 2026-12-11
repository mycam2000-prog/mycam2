#include "StdAfx.h"
#include "CreateDim.h"
#include "../mydraw/insert.h"
#include "../mydraw/dimension.h"
#include "../mydraw/DrawPattern.h"
#include "../mydraw/mytext.h"

#include "../mydraw/GlobalSet_Draw.h"
#include "resource.h"

CCreateDim::CCreateDim(void)
{
	CString str= _T("**CCreateDim-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SetItemMask(SELECT_MASK_DIM);
	m_pProperty = NULL;
}


CCreateDim::~CCreateDim(void)
{
	CString str = _T("**CCreateDim-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateDim::OnLButtonDown(UINT nFlags, CPoint point)
{
}
void CCreateDim::OnMouseMove(UINT nFlags, CPoint point)
{
}

void CCreateDim::PreSet()
{
	m_pProperty = m_pDArray->GetAt(m_pView->layer);
	SetTextHeight(m_pProperty->GetDimTextHeight());
	SetDimScale(m_pProperty->GetDimScaleSize());
	SetDimArrowSize(GetTextHeight() / 4.);
	SetLengthOffset(GetTextHeight() / 6.);
}

BOOL CCreateDim::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	return TRUE;
}
bool CCreateDim::Escape(int mode)
{
	bool rt = false;
	if(mode != RT_ESC)
		rt = true;
	return rt;
}

/////////////////////////////////////////////////////////
// 선형 수평 수직 
///////////////////////////////////////////////////////

CCreateDimLiner::CCreateDimLiner(void)
{
		CString str = _T("**CCreateDimLiner Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_2);
		SetCreateMessage(1,IDS_MESSAGE_4);
		SetCreateMessage(2,IDS_MESSAGE_0);
		SetCreateMessage(3,IDS_MESSAGE_1);
}

CCreateDimLiner::CCreateDimLiner(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	CString str = _T("**CCreateDimLiner Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	PreSet();
	InitSet();
	Initial();
	FindThreadStart();
}

CCreateDimLiner::~CCreateDimLiner(void)
{
	CString str = _T("**CCreateDimLiner End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateDimLiner::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	m_bUserInput = false;
	SetCreateMessage(0,IDS_MESSAGE_81);
	SetCreateMessage(1,IDS_MESSAGE_53);
	SetCreateMessage(2,IDS_MESSAGE_101);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CCreateDimLiner::OnLButtonDown(UINT nFlags, CPoint point)
{
	int snap;
	pEntPick = NULL;
	snap = 0;
//	int cnt;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;
			m_pt1st.CopyFrom(ptPick);
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;
			m_pt2nd.CopyFrom(ptPick);
			m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));

			m_lng_x = fabs(m_pt1st.x - m_pt2nd.x);
			m_lng_y = fabs(m_pt1st.y - m_pt2nd.y);
			double lng;
			if(m_lng_x > m_lng_y) lng = m_lng_x; else lng = m_lng_y;
			g_DoubleToStr(3,lng,&m_szDim);
			DrawRuler(m_pt2nd,point,TRUE);
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&lng);
			m_iLBtnCount++;
			ThreadSuspend();
		}break;
		case 2:
		{
			ptPick = point;
			ptPick = ptPick.Screen2Real(m_pView);
			m_pt3rd = ptPick;
			m_iLBtnCount = 0;
			Add();
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
	m_ArrSnap.RemoveAll();
}

void CCreateDimLiner::Add()
{
	CDraw * pDim ,* pText= NULL;
	CDimension ;
	pDim = new CDimension();
	pDim->SetProperty(m_pView);
	((CDimension*)pDim)->SetSizeArrow(g_GetDimArrowSize());
	((CDimension*)pDim)->SetLengthOffset(g_GetDimGap());
	
	((CDimension*)pDim)->SetDefPoint(m_pt1st,m_pt2nd,m_pt3rd);
	DWORD hdl;
	hdl = m_pDArray->GetBlockLastHandle();
	hdl++;
	((CDimension*)pDim)->SetBaseProperty(hdl,0);
	wsprintf(((CDimension*)pDim)->m_BlockHeader.Name, _T("_D%d"),hdl);
	((CDimension*)pDim)->m_BlockHeader.BasePoint.x = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.y = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.z = 0;
	((CDimension*)pDim)->SetSizeArrow(GetDimArrowSize());
	((CDimension*)pDim)->SetLengthOffset(GetLengthOffset());
	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty(((CDimension*)pDim)->GetBlockHeader());
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = m_pDArray->GetLayerHandle(1);
	pLt = m_pDArray->GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);

	CDraw * pLine;
	if(m_bxDir == true)
	{  // 수평
		if(m_pt1st.x > m_pt2nd.x)
		{
			CDPoint ptTemp = m_pt1st;
			m_pt1st = m_pt2nd;
			m_pt2nd = ptTemp;
		}
		if(m_bUserInput == false)
			g_DoubleToStr(3,m_lng_x/GetDimScale(),&m_szDim);
		pText = new CMyText(m_pView->color,m_pView->layer);
		CDPoint ptText;
		ptText.x = (m_pt2nd.x + m_pt1st.x)/2;
		ptText.y = m_pt3rd.y;
		pText->SetOriginPoint(ptText);
		((CMyText*)pText)->SetSecondAlignmentPoint(ptText);
//		((CMyText*)pText)->SetHeight(GetHeight());
		((CMyText*)pText)->SetHeight(g_GetHeightDim());
		((CMyText*)pText)->SetRotationAngle(0);
		((CMyText*)pText)->SetWidthFactor(1);
		((CMyText*)pText)->SetJustification(TJ_CENTER);
//		CString str;
//		g_DoubleToStr(3,m_lng_x,&str);
		((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)m_szDim);
		pText->SetRect();

		double dimexo;
		if(m_pt1st.y > m_pt3rd.y)
			dimexo = - ((CDimension*)pDim)->GetLengthOffset();
		else
			dimexo = ((CDimension*)pDim)->GetLengthOffset();

		pLine = new CLine(m_pt1st,CDPoint(m_pt1st.x,m_pt3rd.y));
		pLine->Move(0,dimexo);
		pGroup->GetHead()->Add(pLine);
		((CDimension*)pDim)->m_pEnt = pGroup;
		pLine = new CLine(m_pt2nd,CDPoint(m_pt2nd.x,m_pt3rd.y));
		pLine->Move(0,dimexo);
		pGroup->GetHead()->Add(pLine);

		double lng = ((CMyText*)pText)->GetLngRect_X();
		if((m_lng_x - lng) < 1)
		{
			CDraw * pIns;
			pIns = new CInsert();
			CDrawLinkProperty * pBlock;
			pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
			((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlock(pBlock);
			((CInsert*)pIns)->SetMovePoint(m_pt1st.x,m_pt3rd.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,0);
			pIns->SetRect();
			pGroup->GetHead()->Add(pIns);

			pIns = new CInsert();
			pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
			((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlock(pBlock);
			((CInsert*)pIns)->SetMovePoint(m_pt2nd.x,m_pt3rd.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,180);
			pIns->SetRect();
			pGroup->GetHead()->Add(pIns);
			CDPoint ptMove = m_pt3rd;
			if(m_pt3rd.x < m_pt1st.x)
			{
				ptMove.x = m_pt1st.x - g_GetHeightDim();
				pText->SetOriginPoint(ptMove);
				((CMyText*)pText)->SetJustification(TJ_RIGHT);
				((CMyText*)pText)->SetText(GetViewHDC(),m_pView);
				pText->SetRect();
				pLine = new CLine(CDPoint(m_pt3rd.x-lng-1,m_pt3rd.y),CDPoint(m_pt1st.x,m_pt3rd.y));
				pGroup->GetHead()->Add(pLine);
				pLine = new CLine(CDPoint(m_pt2nd.x,m_pt3rd.y),CDPoint(m_pt2nd.x+3,m_pt3rd.y));
				pGroup->GetHead()->Add(pLine);
			}
			else
			{
				ptMove.x = m_pt2nd.x + g_GetHeightDim();
				pText->SetOriginPoint(ptMove);
				((CMyText*)pText)->SetJustification(TJ_LEFT);
				((CMyText*)pText)->SetText(GetViewHDC(),m_pView);
				pText->SetRect();
				pLine = new CLine(CDPoint(m_pt3rd.x+lng+1,m_pt3rd.y),CDPoint(m_pt2nd.x,m_pt3rd.y));
				pGroup->GetHead()->Add(pLine);
				pLine = new CLine(CDPoint(m_pt1st.x,m_pt3rd.y),CDPoint(m_pt1st.x-3,m_pt3rd.y));
				pGroup->GetHead()->Add(pLine);
			}
		}
		else
		{
			pLine = new CLine(CDPoint(m_pt1st.x,m_pt3rd.y),CDPoint(m_pt2nd.x,m_pt3rd.y));
			pGroup->GetHead()->Add(pLine);

			CDraw * pIns;
			pIns = new CInsert();
			CDrawLinkProperty * pBlock;
			pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
			((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlock(pBlock);
			((CInsert*)pIns)->SetMovePoint(m_pt1st.x,m_pt3rd.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,180);
			pIns->SetRect();
			pGroup->GetHead()->Add(pIns);

			pIns = new CInsert();
			pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
			((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlock(pBlock);
			((CInsert*)pIns)->SetMovePoint(m_pt2nd.x,m_pt3rd.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,0);
			pIns->SetRect();
			pGroup->GetHead()->Add(pIns);
		}
	}
	else
	{ // 수직
		if(m_pt1st.y > m_pt2nd.y)
		{
			CDPoint ptTemp = m_pt1st;
			m_pt1st = m_pt2nd;
			m_pt2nd = ptTemp;
		}
		if(m_bUserInput == false)
			g_DoubleToStr(3,m_lng_y/GetDimScale(),&m_szDim);

		double dimexo;
		if(m_pt1st.x > m_pt3rd.x)
			dimexo = -((CDimension*)pDim)->GetLengthOffset();
		else
			dimexo = ((CDimension*)pDim)->GetLengthOffset();


		pText = new CMyText(m_pView->color,m_pView->layer);
		CDPoint ptText;
		ptText.y = (m_pt2nd.y + m_pt1st.y)/2;
		ptText.x = m_pt3rd.x;
		if(dimexo < 0)
			((CMyText*)pText)->SetRotationAngle(-90);
		else
			((CMyText*)pText)->SetRotationAngle(90);
		pText->SetOriginPoint(ptText);
//		((CMyText*)pText)->SetHeight(GetTextHeight());
		((CMyText*)pText)->SetHeight(g_GetHeightDim());
		((CMyText*)pText)->SetSecondAlignmentPoint(ptText);
		((CMyText*)pText)->SetWidthFactor(1);
		((CMyText*)pText)->SetJustification(TJ_CENTER);
//		CString str;
//		g_DoubleToStr(3,m_lng_y,&str);
		((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)m_szDim);

		((CDimension*)pDim)->SetBaseProperty(hdl,0);
		pLine = new CLine(m_pt1st,CDPoint(m_pt3rd.x,m_pt1st.y));
		pLine->Move(dimexo,0);
		pGroup->GetHead()->Add(pLine);
		((CDimension*)pDim)->m_pEnt = pGroup;
		pLine = new CLine(m_pt2nd,CDPoint(m_pt3rd.x,m_pt2nd.y));
		pLine->Move(dimexo,0);
		pGroup->GetHead()->Add(pLine);

		double lng = ((CMyText*)pText)->GetLngRect_X();
		if((m_lng_y - lng) < 1)
		{
			CDraw * pIns;
			pIns = new CInsert();
			CDrawLinkProperty * pBlock;
			pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
			((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlock(pBlock);
			((CInsert*)pIns)->SetMovePoint(m_pt3rd.x,m_pt1st.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,90);
			pIns->SetRect();
			pGroup->GetHead()->Add(pIns);

			pIns = new CInsert();
			pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
			((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlock(pBlock);
			((CInsert*)pIns)->SetMovePoint(m_pt3rd.x,m_pt2nd.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,-90);
			pIns->SetRect();
			pGroup->GetHead()->Add(pIns);
			if(m_pt3rd.y < m_pt1st.y)
			{
				pText->SetOriginPoint(m_pt3rd);
				if(dimexo < 0)
					((CMyText*)pText)->SetJustification(TJ_LEFT);
				else
					((CMyText*)pText)->SetJustification(TJ_RIGHT);
				((CMyText*)pText)->SetText(GetViewHDC(),m_pView);
				pText->SetRect();
				pLine = new CLine(CDPoint(m_pt3rd.x,m_pt1st.y),CDPoint(m_pt3rd.x,m_pt3rd.y-lng-1));
				pGroup->GetHead()->Add(pLine);
				pLine = new CLine(CDPoint(m_pt3rd.x,m_pt2nd.y),CDPoint(m_pt3rd.x,m_pt2nd.y+3));
				pGroup->GetHead()->Add(pLine);
			}
			else
			{
				pText->SetOriginPoint(m_pt3rd);
				if(dimexo < 0)
					((CMyText*)pText)->SetJustification(TJ_RIGHT);
				else
					((CMyText*)pText)->SetJustification(TJ_LEFT);

				((CMyText*)pText)->SetText(GetViewHDC(),m_pView,NULL);
				pLine = new CLine(CDPoint(m_pt3rd.x,m_pt2nd.y),CDPoint(m_pt3rd.x,m_pt3rd.y+lng+1));
				pGroup->GetHead()->Add(pLine);
				pLine = new CLine(CDPoint(m_pt3rd.x,m_pt1st.y),CDPoint(m_pt3rd.x,m_pt1st.y-3));
				pGroup->GetHead()->Add(pLine);
			}
		}
		else
		{
			pLine = new CLine(CDPoint(m_pt3rd.x,m_pt1st.y),CDPoint(m_pt3rd.x,m_pt2nd.y));
			pGroup->GetHead()->Add(pLine);

			CDraw * pIns;
			pIns = new CInsert();
			CDrawLinkProperty * pBlock;
			pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
			((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlock(pBlock);
			((CInsert*)pIns)->SetMovePoint(m_pt3rd.x,m_pt1st.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,-90);
			pIns->SetRect();
			pGroup->GetHead()->Add(pIns);

			pIns = new CInsert();
			pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
			((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
			((CInsert*)pIns)->SetBlock(pBlock);
			((CInsert*)pIns)->SetMovePoint(m_pt3rd.x,m_pt2nd.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,90);
			pIns->SetRect();
			pGroup->GetHead()->Add(pIns);
		}
	}
	pGroup->GetHead()->Add(pText);
	pGroup->SetRect();
	pText->SetRect();
	pDim->SetRect();
	m_pDArray->AddBlock(pGroup);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDim);
//	hdl = ((CDimension*)pDraw)->GetBlockHandle();
//	pGroup = m_pDArray->FindBlockHandle(hdl);
	m_pDArray->m_pUndo->SaveUndo(pDim);
	pDim->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDim->GetColorRGB());
	m_szDim.Empty();
	ThreadResume();
}

void CCreateDimLiner::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 2)
		DrawRuler(m_pt2nd,point);
}

void CCreateDimLiner::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
{
//TRACE(_T("CCreateLine::DrawRuler\n"));

	static CDPoint lastPivot(pivot);
	static CPoint last(tail);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}
//  CRect rectClient;
//  m_pMainWnd->GetClientRect(&rectClient);

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	CDPoint ptlast = last;
	glColor3ub(128, 128, 128);
	ptlast = ptlast.Screen2Real(m_pView);
	double lng_x = fabs(ptlast.x - m_pt1st.x) + fabs(ptlast.x - m_pt2nd.x);
	double lng_y = fabs(ptlast.y - m_pt1st.y) + fabs(ptlast.y - m_pt2nd.y);
	if(fabs(m_lng_x - lng_x) < ZERO)
		m_bxDir = true;
	else if(fabs(m_lng_y - lng_y) < ZERO)
		m_bxDir = false;

	if(m_bxDir == true)
	{
		glBegin(GL_LINES);
			glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
			glVertex3d(m_pt1st.x, ptlast.y, 0.0f);

			glVertex3d(m_pt2nd.x, m_pt2nd.y, 0.0f);
			glVertex3d(m_pt2nd.x, ptlast.y, 0.0f);
		glEnd();
	}
	else
	{
		glBegin(GL_LINES);
			glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
			glVertex3d(ptlast.x, m_pt1st.y, 0.0f);

			glVertex3d(m_pt2nd.x, m_pt2nd.y, 0.0f);
			glVertex3d(ptlast.x, m_pt2nd.y, 0.0f);
		glEnd();
	}

  if(!reset)
	{
		ptlast = tail;
		ptlast = ptlast.Screen2Real(m_pView);
		if(m_bxDir == true)
		{
			glBegin(GL_LINES);
				glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
				glVertex3d(m_pt1st.x, ptlast.y, 0.0f);

				glVertex3d(m_pt2nd.x, m_pt2nd.y, 0.0f);
				glVertex3d(m_pt2nd.x, ptlast.y, 0.0f);
			glEnd();
		}
		else
		{
			glBegin(GL_LINES);
				glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
				glVertex3d(ptlast.x, m_pt1st.y, 0.0f);

				glVertex3d(m_pt2nd.x, m_pt2nd.y, 0.0f);
				glVertex3d(ptlast.x, m_pt2nd.y, 0.0f);
			glEnd();
		}
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	lastPivot = pivot;
	last = tail;
}


BOOL CCreateDimLiner::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 2)
	{
		m_bUserInput = true;
		m_szDim = str;
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&m_szDim);
	}
	return TRUE;
}
bool CCreateDimLiner::Escape(int mode)
{
	bool rt = true;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount > 0)
		{
			if(m_iLBtnCount == 2)
			{
				ThreadResume();
				DrawRuler(m_pt2nd,m_ptCurrentCursor,TRUE);
			}
			m_iLBtnCount--;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
			rt = false;
	}
	return rt;
}


/////////////////////////////////////////////////////////
// 지름
///////////////////////////////////////////////////////

CCreateDimDiameter::CCreateDimDiameter(void)
{
		CString str = _T("**CCreateDimDiameter Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_2);
		SetCreateMessage(1,IDS_MESSAGE_4);
		SetCreateMessage(2,IDS_MESSAGE_0);
		SetCreateMessage(3,IDS_MESSAGE_1);
}

CCreateDimDiameter::CCreateDimDiameter(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	PreSet();
}

CCreateDimDiameter::~CCreateDimDiameter(void)
{
	CString str = _T("**CCreateDimDiameter End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateDimDiameter::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	m_bCircle = 0;
	m_bBend = false;
	SetCreateMessage(0,IDS_MESSAGE_81);
	SetCreateMessage(1,IDS_MESSAGE_102);
	SetCreateMessage(2,IDS_MESSAGE_101);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	FindThreadStart(MY_ARC|MY_CIRCLE);
}


void CCreateDimDiameter::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int cnt;
	CDPoint ptPick;
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pFind1st = FindItem(FIND_NEAR,pt,ptPick,cnt,MY_ARC|MY_CIRCLE|MY_POLYLINE|MY_PATTERN);
			if(m_pFind1st)
			{
				if(m_pFind1st->GetShapeTypeBits() == MY_POLYLINE)
				{
					CDraw * pSub;
					double lng;
					pSub = ((CPolyLine*)m_pFind1st)->FindElement(ptPick,ptPick,lng);
					if((pSub->GetShapeTypeBits() & (MY_ARC|MY_CIRCLE)) > 0)
						m_pFind1st = pSub;
					else
					{
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_GROUP);
						return;
					}
				}
				else if(m_pFind1st->GetShapeTypeBits() == MY_PATTERN)
				{
					CDraw * pSub;
					CPolyLine * pLine;
					pLine = ((CDrawPattern*)m_pFind1st)->GetData();
					double lng;
					pSub = pLine->FindElement(ptPick,ptPick,lng);
					if((pSub->GetShapeTypeBits() & (MY_ARC|MY_CIRCLE)) > 0)
						m_pFind1st = pSub;
					else
					{
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_GROUP);
						return;
					}
				}
				m_ptPoint = ptPick;
				m_pt1st = ptPick;
				m_ptCen = m_pFind1st->GetCenterPoint();
				m_ang = m_ptCen.Angle(m_pt1st);
				m_rad = m_pFind1st->GetRadius();
				m_pt2nd = pt;
				m_pt2nd = m_pt2nd.Screen2Real(m_pView);
				m_ang = m_ptCen.Angle(m_pt2nd);
				m_pt1st = m_ptCen.Rotate(m_ang,m_rad);
				DrawRuler(m_pt1st,m_pt2nd,TRUE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
		}break;
		case 1:
		{
			m_pt3rd = pt;
			m_pt3rd = m_pt3rd.Screen2Real(m_pView);
			if((nFlags & MK_SHIFT) >= 1)
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				DrawRuler(m_pt3rd,m_pt2nd,TRUE);
				m_bBend = true;
			}
			else
			{
				m_iLBtnCount = 0;
				Add();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_bBend = false;
				m_pFind1st = NULL;
			}
		}break;
		case 2:
		{
			ptPick = pt;
			ptPick = ptPick.Screen2Real(m_pView);
			m_ptBend = ptPick;
			m_ptBend.y = m_pt3rd.y;
			m_ang = m_pt3rd.Angle(m_ptBend);
			Add();
			DrawRuler(m_pt3rd,m_ptBend,TRUE);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_bBend = false;
			m_pFind1st = NULL;
			m_iLBtnCount = 0;
		}break;
	}
}
void CCreateDimDiameter::Add()
{
	CDraw * pDim = NULL;
	CDimension ;
	pDim = new CDimension();
	pDim->SetProperty(m_pView);
	((CDimension*)pDim)->SetSizeArrow(g_GetDimArrowSize());
	((CDimension*)pDim)->SetLengthOffset(g_GetDimGap());
	((CDimension*)pDim)->SetDefPoint(m_pt1st,m_pt2nd,m_pt3rd);
	DWORD hdl;
	hdl = m_pDArray->GetBlockLastHandle();
	hdl++;
	((CDimension*)pDim)->m_BlockHeader.Objhandle = hdl;
	wsprintf(((CDimension*)pDim)->m_BlockHeader.Name, _T("_D%d"),hdl);
	((CDimension*)pDim)->m_BlockHeader.BasePoint.x = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.y = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.z = 0;
	((CDimension*)pDim)->SetSizeArrow(GetDimArrowSize());

	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty(&((CDimension*)pDim)->m_BlockHeader);
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = m_pDArray->GetLayerHandle(1);
	pLt = m_pDArray->GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);

	CDraw * pLine;

	((CDimension*)pDim)->SetBaseProperty(hdl,0);

	CDraw * pText;
	pText = new CMyText(m_pView->color,m_pView->layer);
	((CMyText*)pText)->SetJustification(TJ_LEFT);
	double tang = m_ang;
	if((m_ang > PI/2) && (m_ang < ((PI/2)+PI)))
	{
		tang += PI;
	}
	else
	{
		((CMyText*)pText)->SetJustification(TJ_RIGHT);
	}
	pText->SetOriginPoint(m_pt3rd);
	((CMyText*)pText)->SetSecondAlignmentPoint(m_pt3rd);
	((CMyText*)pText)->SetHeight(g_GetHeightDim());
//	((CMyText*)pText)->SetHeight(GetTextHeight());
	((CMyText*)pText)->SetRotationAngle(tang*PI_DEG);
	((CMyText*)pText)->SetWidthFactor(0.8);
	CString str;
	m_rad /= GetDimScale();
	if(IsCircleMode() == 0)
	{
		m_rad *= 2;
		g_DoubleToStr(3,m_rad,&str);
		TCHAR aaa = 0x00D8;//0x00f8; // 파이 0x00f8; // 파이 // 도 0x02da
		str = aaa + str;
	}
	else if(IsCircleMode() == 1)
	{
		g_DoubleToStr(3,m_rad,&str);
		str = 'R' + str;
	}
	else if(IsCircleMode() == 2)
	{
		CString s1,s2;
		g_DoubleToStr(3,m_ptPoint.x,&s1);
		g_DoubleToStr(3,m_ptPoint.y,&s2);
		str.Format(_T("%s,%s"),s1,s2);
	}

	double lng = ((CMyText*)pText)->GetLngRect_X() + m_pt2nd.Length(m_pt3rd);
	CDPoint ptext;
	if(m_bBend == true)
	{
		pText->SetOriginPoint(m_ptBend);
		((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		pLine = new CLine(m_pt2nd,m_pt3rd);
		pGroup->GetHead()->Add(pLine);
		((CDimension*)pDim)->m_pEnt = pGroup;
//		m_ptBend = m_ptBend.Rotate(m_ang,((CMyText*)pText)->GetLngRect_X());
		pLine = new CLine(m_pt3rd,m_ptBend);
		pGroup->GetHead()->Add(pLine);
	}
	else
	{
		((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
//		m_pt3rd = m_pt3rd.Rotate(m_ang,((CMyText*)pText)->GetLngRect_X());
		pLine = new CLine(m_pt2nd,m_pt3rd);
		pGroup->GetHead()->Add(pLine);
		((CDimension*)pDim)->m_pEnt = pGroup;
	}

	CDrawLinkProperty * pBlock;
	CDraw * pIns;
	m_ang = m_ptCen.Angle(m_pt2nd);
	if(IsCircleMode() == 0)
	{
		ptext = m_pt1st.Rotate(m_ang+PI,3);
		pLine = new CLine(m_pt1st,ptext);
		pGroup->GetHead()->Add(pLine);

		pIns = new CInsert();
		pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
		((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlock(pBlock);
		((CInsert*)pIns)->SetMovePoint(m_pt1st.x,m_pt1st.y,1,1,1,1,m_ang*PI_DEG);
		pIns->SetRect();
		pGroup->GetHead()->Add(pIns);
	}
	pIns = new CInsert();
	pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
	((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
	((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
	((CInsert*)pIns)->SetBlock(pBlock);
	((CInsert*)pIns)->SetMovePoint(m_pt2nd.x,m_pt2nd.y,1,1,1,1,(m_ang+PI)*PI_DEG);
	pGroup->GetHead()->Add(pIns);

	pGroup->GetHead()->Add(pText);
	pGroup->SetRect();
	pText->SetRect();
	pDim->SetRect();
	pGroup->SetRect();
	pIns->SetRect();


	m_pDArray->AddBlock(pGroup);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDim);
	hdl = ((CDimension*)pDim)->GetBlockHandle();
	pGroup = m_pDArray->FindBlockHandle(hdl);
	m_pDArray->m_pUndo->SaveUndo(pDim);
	pDim->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDim->GetColorRGB());
}

void CCreateDimDiameter::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 1)
	{
		m_pt3rd = m_ptCurrentCursor;
		m_pt3rd = m_pt3rd.Screen2Real(m_pView);
		m_ang = m_ptCen.Angle(m_pt3rd);
		m_pt2nd = m_ptCen.Rotate(m_ang,m_rad);
		m_pt1st = m_ptCen.Rotate(m_ang+PI,m_rad);
		m_lngMouse = m_ptCen.Length(m_pt3rd);
		DrawRuler(m_pt3rd,m_pt2nd);
	}
	else if(m_iLBtnCount == 2)
	{
		m_ptBend = m_ptCurrentCursor;
		m_ptBend = m_ptBend.Screen2Real(m_pView);
		m_lngX = m_ptBend.x - m_pt3rd.x;
		m_lngY = m_ptBend.y - m_pt3rd.y;
		if(m_bBend == true)
		{
			if(fabs(m_lngX) > fabs(m_lngY))
			{
				m_bLeft = true;
				m_ptBend.y = m_pt3rd.y;
			}
			else
			{
				m_bLeft = false;
				m_ptBend.x = m_pt3rd.x;
			}
		}
		DrawRuler(m_ptBend,m_pt3rd);
	}
}

void CCreateDimDiameter::DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset)
{
//TRACE(_T("CCreateLine::DrawRuler\n"));

	static CDPoint lastPivot(pivot);
	static CDPoint last(tail);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}
//  CRect rectClient;
//  m_pMainWnd->GetClientRect(&rectClient);
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	glColor3ub(128, 128, 128);
	if(m_bBend == true)
	{
		glBegin(GL_LINES);
			glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);
			glVertex3d(m_pt3rd.x, m_pt3rd.y, 0.0f);

			glVertex3d(pivot.x, pivot.y, 0.0f);
			glVertex3d(tail.x, tail.y, 0.0f);
		glEnd();

		if(!reset)
		{
				glBegin(GL_LINES);
				glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);
				glVertex3d(m_pt3rd.x, m_pt3rd.y, 0.0f);

				glVertex3d(lastPivot.x, lastPivot.y, 0.0f);
				glVertex3d(last.x, last.y, 0.0f);
				glEnd();
		}
	}
	else
	{
		glBegin(GL_LINES);
			glVertex3d(pivot.x, pivot.y, 0.0f);
			glVertex3d(tail.x, tail.y, 0.0f);
		glEnd();

		if(!reset)
		{
				glBegin(GL_LINES);
					glVertex3d(lastPivot.x, lastPivot.y, 0.0f);
					glVertex3d(last.x, last.y, 0.0f);
				glEnd();
		}
	}

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastPivot = pivot;
	last = tail;
}


BOOL CCreateDimDiameter::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	return TRUE;
}
bool CCreateDimDiameter::Escape(int mode)
{
	bool rt = true;
	switch(mode)
	{
		case  RT_ESC:
		{
			if(m_iLBtnCount > 0)
			{
				if(m_iLBtnCount == 2)
				{
					DrawRuler(m_pt2nd,m_ptBend,TRUE);
					m_bBend = false;
				}
				else if(m_iLBtnCount == 1)
				{
					DrawRuler(m_pt1st,m_pt3rd,TRUE);
				}
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				rt = false;
		}break;
		case RT_MOVE:
		case RT_WHILL:
		case RT_ZOOM:
		{
			if(m_iLBtnCount > 0)
			{
				if(m_iLBtnCount == 2)
				{
					DrawRuler(m_pt3rd,m_ptBend,TRUE);
				}
				else if(m_iLBtnCount == 1)
				{
					DrawRuler(m_pt2nd,m_pt3rd,TRUE);
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
	}
	return rt;
}


/////////////////////////////////////////////////////////
// 수평
///////////////////////////////////////////////////////

CCreateDimHori::CCreateDimHori(void)
{
		CString str = _T("**CCreateDimHori Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_2);
		SetCreateMessage(1,IDS_MESSAGE_4);
		SetCreateMessage(2,IDS_MESSAGE_0);
		SetCreateMessage(3,IDS_MESSAGE_1);
}

CCreateDimHori::CCreateDimHori(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	PreSet();
	m_szDim.Empty();
	FindThreadStart();
}

CCreateDimHori::~CCreateDimHori(void)
{
	CString str = _T("**CCreateDimHori End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	if(m_iLBtnCount == 1)
		DrawRuler(m_pt1st,m_pt2nd,TRUE);
}

void CCreateDimHori::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	m_bBend = false;
	SetCreateMessage(0,IDS_MESSAGE_81);
	SetCreateMessage(1,IDS_MESSAGE_102);
	SetCreateMessage(2,IDS_MESSAGE_101);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

BOOL CCreateDimHori::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if((m_iLBtnCount == 1) || (m_iLBtnCount == 2))
	{
		m_szDim = str;
/*		m_iLBtnCount = 0;
		m_pt3rd.x =  m_ptLast.x;
		m_pt3rd.y =  m_pt2nd.y;
		m_pt2nd.x =  m_ptLast.x;
		Add();
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_pFind1st = NULL;
*/
	}
	return TRUE;
}
void CCreateDimHori::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount >= 1)
	{
			m_iLBtnCount = 0;
			if(m_bLeft == true)
			{
				m_pt3rd.x =  m_ptLast.x;
				m_pt3rd.y =  m_pt2nd.y;
				m_pt2nd.x =  m_ptLast.x;
			}
			else
			{
				m_pt3rd.x =  m_pt2nd.x;
				m_pt3rd.y =  m_ptLast.y;
				m_pt2nd.y =  m_ptLast.y;
			}
			Add();
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pFind1st = NULL;
	}
}
void CCreateDimHori::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			rt = AcquirePoint(nFlags, point, m_pt1st, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			SetPointSnap(FALSE);

			DrawRuler(m_pt1st,m_pt1st,TRUE);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			ThreadSuspend();
 		}break;
		case 1:
		{
			if((nFlags & MK_SHIFT) >= 1)
			{
				m_bBend = true;
				m_ptBend = point;
				m_ptBend = m_ptBend.Screen2Real(m_pView);
				if(m_bLeft)
				{
					m_ptBend.y = m_pt1st.y;
					if(m_ptBend.x < m_pt1st.x)
						lngBend = -3;
					else
						lngBend = 3;
				}
				else
				{
					m_ptBend.x = m_pt1st.x;
					if(m_ptBend.y < m_pt1st.y)
						lngBend = -3;
					else
						lngBend = 3;
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
			else
			{
				m_pt3rd = m_pt2nd;
				m_ptLast =  m_pt2nd;
				Add();
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_pFind1st = NULL;
			}
		}break;
		case 2:
		{
			m_iLBtnCount = 0;
			m_pt3rd = m_pt2nd;
			m_ptLast =  m_pt2nd;
			Add();
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pFind1st = NULL;
		}break;
	}
}
void CCreateDimHori::Add()
{
	CDraw * pDim = NULL;
	CDimension ;
	pDim = new CDimension();
	((CDimension*)pDim)->SetSizeArrow(g_GetDimArrowSize());
	((CDimension*)pDim)->SetLengthOffset(g_GetDimGap());
	pDim->SetProperty(m_pView);
	((CDimension*)pDim)->SetDefPoint(m_pt1st,m_pt2nd,m_pt3rd);
	DWORD hdl;
	hdl = m_pDArray->GetBlockLastHandle();
	hdl++;
	((CDimension*)pDim)->m_BlockHeader.Objhandle = hdl;
	wsprintf(((CDimension*)pDim)->m_BlockHeader.Name, _T("_D%d"),hdl);
	((CDimension*)pDim)->m_BlockHeader.BasePoint.x = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.y = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.z = 0;
	((CDimension*)pDim)->SetSizeArrow(GetDimArrowSize());

	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty(((CDimension*)pDim)->GetBlockHeader());
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = m_pDArray->GetLayerHandle(1);
	pLt = m_pDArray->GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);

	CDraw * pLine;

	((CDimension*)pDim)->SetBaseProperty(hdl,0);

	CDraw * pText;
	pText = new CMyText(m_pView->color,m_pView->layer);
	if(m_bLeft == true)
	{//수평좌표
		m_LngPosi = fabs(m_pt1st.y-m_pView->Origin_Y);
		m_ang = 0;
		if(m_lngX < 0)
		{ //수평좌표 왼쪽
			((CMyText*)pText)->SetJustification(TJ_RIGHT);
		}
		else
		{//수평좌표 오른쪽
			((CMyText*)pText)->SetJustification(TJ_LEFT);
		}
	}
	else
	{ //수직
		m_LngPosi = fabs(m_pt1st.x-m_pView->Origin_X);
		m_ang = 90;
		if(m_lngY < 0)
		{ //수평좌표 왼쪽
			((CMyText*)pText)->SetJustification(TJ_RIGHT);
		}
		else
		{//수평좌표 오른쪽
			((CMyText*)pText)->SetJustification(TJ_LEFT);
		}
	}
	pText->SetOriginPoint(m_pt3rd);
	((CMyText*)pText)->SetSecondAlignmentPoint(m_pt3rd);
	((CMyText*)pText)->SetHeight(g_GetHeightDim());
	((CMyText*)pText)->SetRotationAngle(m_ang);
	((CMyText*)pText)->SetWidthFactor(1);
	CString str;
	if(m_szDim.IsEmpty() == TRUE)
	{
		m_LngPosi /= GetDimScale();
		g_DoubleToStr(3,m_LngPosi,&str);
	}
	else
		str = m_szDim;
	((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);

	if(m_bBend == true)
	{
		pLine = new CLine(m_pt1st,m_ptBend);
		pGroup->GetHead()->Add(pLine);
		((CDimension*)pDim)->m_pEnt = pGroup;
		if(m_bLeft == true)
		{
			pLine = new CLine(m_ptBend,CDPoint(m_ptBend.x+lngBend,m_pt2nd.y));
			pGroup->GetHead()->Add(pLine);
			pLine = new CLine(m_pt2nd,CDPoint(m_ptBend.x + lngBend,m_pt2nd.y));
			pGroup->GetHead()->Add(pLine);
		}
		else
		{
			pLine = new CLine(m_ptBend,CDPoint(m_pt2nd.x,m_ptBend.y + lngBend));
			pGroup->GetHead()->Add(pLine);
			pLine = new CLine(m_pt2nd,CDPoint(m_pt2nd.x,m_ptBend.y + lngBend));
			pGroup->GetHead()->Add(pLine);
		}
	}
	else
	{
		pLine = new CLine(m_pt1st,m_pt2nd);
		pGroup->GetHead()->Add(pLine);
		((CDimension*)pDim)->m_pEnt = pGroup;
	}
	pGroup->GetHead()->Add(pText);
	pGroup->SetRect();

	pText->SetRect();
	pDim->SetRect();
	m_pDArray->AddBlock(pGroup);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDim);
	hdl = ((CDimension*)pDim)->GetBlockHandle();
	pGroup = m_pDArray->FindBlockHandle(hdl);
	m_pDArray->m_pUndo->SaveUndo(pDim);
	pDim->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDim->GetColorRGB());
	m_bBend = m_bLeft = false;
	m_szDim.Empty();
	ThreadResume();
}

void CCreateDimHori::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount >= 1)
	{
		m_pt2nd = point;
		m_pt2nd = m_pt2nd.Screen2Real(m_pView);
		m_lngX = m_pt1st.x - m_pt2nd.x;
		m_lngY = m_pt1st.y - m_pt2nd.y;
		if(m_bBend == false)
		{
			if(fabs(m_lngX) > fabs(m_lngY))
			{
				m_bLeft = true;
				m_pt2nd.y = m_pt1st.y;
			}
			else
			{
				m_bLeft = false;
				m_pt2nd.x = m_pt1st.x;
			}
		}
			DrawRuler(m_pt1st,m_pt2nd);
	}
}

void CCreateDimHori::DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset)
{
//TRACE(_T("CCreateLine::DrawRuler\n"));

	static CDPoint lastPivot(pivot);
	static CDPoint last(tail);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	glColor3ub(128, 128, 128);
	if(m_bBend == true)
	{
		glBegin(GL_LINES);
		if(m_bLeft == true)
		{
			glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
			glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);

			glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);
			glVertex3d(m_ptBend.x + lngBend, last.y, 0.0f);

			glVertex3d(m_ptBend.x + lngBend, last.y, 0.0f);
			glVertex3d(last.x, last.y, 0.0f);
		}
		else
		{
			glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
			glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);

			glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);
			glVertex3d(last.x, m_ptBend.y + lngBend, 0.0f);

			glVertex3d(last.x, m_ptBend.y + lngBend, 0.0f);
			glVertex3d(last.x, last.y, 0.0f);
		}
		glEnd();

		if(!reset)
		{
				glBegin(GL_LINES);
				if(m_bLeft == true)
				{
					glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
					glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);

					glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);
					glVertex3d(m_ptBend.x + lngBend, tail.y, 0.0f);

					glVertex3d(m_ptBend.x + lngBend, tail.y, 0.0f);
					glVertex3d(tail.x, tail.y, 0.0f);
				}
				else
				{
					glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
					glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);

					glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);
					glVertex3d(tail.x, m_ptBend.y + lngBend, 0.0f);

					glVertex3d(tail.x, m_ptBend.y + lngBend, 0.0f);
					glVertex3d(tail.x, tail.y, 0.0f);
				}
				glEnd();
		}
	}
	else
	{
		glBegin(GL_LINES);
			glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
			glVertex3d(last.x, last.y, 0.0f);
		glEnd();

		if(!reset)
		{
				glBegin(GL_LINES);
					glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
					glVertex3d(tail.x, tail.y, 0.0f);
				glEnd();
		}
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastPivot = pivot;
	last = tail;
}

bool CCreateDimHori::Escape(int mode)
{
	bool rt = true;
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount > 0)
			{
				if(m_iLBtnCount == 1)
				{
					DrawRuler(m_pt1st,m_pt2nd,TRUE);
					m_bBend = m_bLeft = false;
				}
				else
				{
					DrawRuler(m_pt1st,m_pt2nd,TRUE);
					m_bBend = m_bLeft = false;
					DrawRuler(m_pt1st,m_pt2nd,TRUE);
				}
				ThreadResume();
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				rt = false;
		}break;
		case RT_MOVE:
		case RT_WHILL:
		case RT_ZOOM:
		{
			if(m_iLBtnCount > 0)
			{
				DrawRuler(m_pt1st,m_pt2nd,TRUE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
	}
	return rt;
}
/////////////////////////////////////////////////////////
// 정형 두점 거리
///////////////////////////////////////////////////////

CCreateDimAligned::CCreateDimAligned(void)
{
		CString str = _T("**CCreateDimAligned Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_2);
		SetCreateMessage(1,IDS_MESSAGE_4);
		SetCreateMessage(2,IDS_MESSAGE_0);
		SetCreateMessage(3,IDS_MESSAGE_1);
}

CCreateDimAligned::CCreateDimAligned(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	CString str = _T("**CCreateDimAligned Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	PreSet();
	FindThreadStart();
}

CCreateDimAligned::~CCreateDimAligned(void)
{
	CString str = _T("**CCreateDimAligned End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateDimAligned::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	SetCreateMessage(0,IDS_MESSAGE_81);
	SetCreateMessage(1,IDS_MESSAGE_53);
	SetCreateMessage(2,IDS_MESSAGE_101);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CCreateDimAligned::OnLButtonDown(UINT nFlags, CPoint point)
{
	int snap;
/*	if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) >= 1))
		snap = FIND_NONE;
	else if(m_pView->snap == 0)
		snap = FIND_END;
	else 
		snap = m_pView->snap;
*/
	snap = 0;
	CDPoint ptPick;
	pEntPick = NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			m_pThreadEle = NULL;   // ★
			m_bDrawSnap  = FALSE;  // ★

			m_pt1st.CopyFrom(ptPick);
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			m_pThreadEle = NULL;   // ★
			m_bDrawSnap  = FALSE;  // ★

			m_pt2nd.CopyFrom(ptPick);
			m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 2:
		{
			ptPick = point;
			ptPick = ptPick.Screen2Real(m_pView);
			m_pt3rd = ptPick;
			m_iLBtnCount = 0;
			Add();
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}
void CCreateDimAligned::Add()
{
	CDraw * pDim ,* pText= NULL;
	CDimension ;
	pDim = new CDimension();
	pDim->SetProperty(m_pView);
	((CDimension*)pDim)->SetSizeArrow(g_GetDimArrowSize());
	((CDimension*)pDim)->SetLengthOffset(g_GetDimGap());
	((CDimension*)pDim)->SetDefPoint(m_pt1st,m_pt2nd,m_pt3rd);
	DWORD hdl;
	hdl = m_pDArray->GetBlockLastHandle();
	hdl++;
	((CDimension*)pDim)->m_BlockHeader.Objhandle = hdl;
	wsprintf(((CDimension*)pDim)->m_BlockHeader.Name, _T("_D%d"),hdl);
	((CDimension*)pDim)->m_BlockHeader.BasePoint.x = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.y = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.z = 0;
	((CDimension*)pDim)->SetSizeArrow(GetDimArrowSize());
	((CDimension*)pDim)->SetLengthOffset(GetLengthOffset());

	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty(((CDimension*)pDim)->GetBlockHeader());
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = m_pDArray->GetLayerHandle(1);
	pLt = m_pDArray->GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);

	CDraw * pLine;
	if(m_pt1st.x > m_pt2nd.x)
	{
		CDPoint ptTemp = m_pt1st;
		m_pt1st = m_pt2nd;
		m_pt2nd = ptTemp;
	}
	double lng,ang;
	CDPoint pt1,pt2,ptMove,ip;
	g_GetNearPoint(m_pt1st.x,m_pt1st.y,m_pt2nd.x,m_pt2nd.y,m_pt3rd.x,m_pt3rd.y,ip.x,ip.y);
	lng = ip.Length(m_pt3rd);
	ang = ip.Angle(m_pt3rd);
	pt1 = m_pt1st.Rotate(ang,lng);
	pt2 = m_pt2nd.Rotate(ang,lng);
	ptMove = pt1.RotateUnit(ang,((CDimension*)pDim)->GetLengthOffset());

	pText = new CMyText(m_pView->color,m_pView->layer);
	CDPoint ptText;
	ptText.x = (pt2.x + pt1.x)/2;
	ptText.y = (pt2.y + pt1.y)/2;
	pText->SetOriginPoint(ptText);
	((CMyText*)pText)->SetSecondAlignmentPoint(ptText);
	((CMyText*)pText)->SetHeight(g_GetHeightDim());
	((CMyText*)pText)->SetRotationAngle(0);
	((CMyText*)pText)->SetWidthFactor(1);
	((CMyText*)pText)->SetJustification(TJ_CENTER);
	CString str;
	m_lng = m_pt1st.Length(m_pt2nd);
	g_DoubleToStr(3,m_lng/GetDimScale(),&str);
	((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);


	((CDimension*)pDim)->SetBaseProperty(hdl,0);
	pLine = new CLine(m_pt1st,pt1);
	pLine->Move(ptMove.x,ptMove.y);
	pGroup->GetHead()->Add(pLine);
	((CDimension*)pDim)->m_pEnt = pGroup;
	pLine = new CLine(m_pt2nd,pt2);
	pLine->Move(ptMove.x,ptMove.y);
	pGroup->GetHead()->Add(pLine);

	lng = ((CMyText*)pText)->GetLngRect_X();
	if((m_lng - lng) < 1)
	{ // 두 점 거리가 치수 길이보다 작을때
		double angIns;
		if(ang <= PI)
		{ 
			angIns = (ang * PI_DEG) - 90;
			((CMyText*)pText)->Rotate(ptText,ang-(PI/2));
		}
		else
		{
			angIns = (ang * PI_DEG) + 90;
			((CMyText*)pText)->Rotate(ptText,ang+(PI/2));
		}
		CDraw * pIns;
		pIns = new CInsert();
		CDrawLinkProperty * pBlock;
		pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
		((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlock(pBlock);
		((CInsert*)pIns)->SetMovePoint(pt1.x,pt1.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,angIns);
		pIns->SetRect();
		pGroup->GetHead()->Add(pIns);

		angIns += 180;
		pIns = new CInsert();
		pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
		((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlock(pBlock);
		((CInsert*)pIns)->SetMovePoint(pt2.x,pt2.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,angIns);
		pIns->SetRect();
		pGroup->GetHead()->Add(pIns);
		if(m_pt3rd.Length(m_pt1st) < m_pt3rd.Length(m_pt2nd))
		{
			pText->SetOriginPoint(m_pt3rd);
			((CMyText*)pText)->SetJustification(TJ_RIGHT);
			((CMyText*)pText)->SetText(GetViewHDC(),m_pView);
			pLine = new CLine(pt2,pt2.Rotate(ang-(PI/2),3));
			pGroup->GetHead()->Add(pLine);
			double lng_x = ((CMyText*)pText)->GetLngRect_X() + pt1.Length(m_pt3rd);
			pLine = new CLine(pt1,pt1.Rotate(ang+(PI/2),lng_x));
			pGroup->GetHead()->Add(pLine);
		}
		else
		{
			pText->SetOriginPoint(m_pt3rd);
			((CMyText*)pText)->SetJustification(TJ_LEFT);
			((CMyText*)pText)->SetText(GetViewHDC(),m_pView);
			pText->SetRect();
			pLine = new CLine(pt1,pt1.Rotate(ang+(PI/2),3));
			pGroup->GetHead()->Add(pLine);
			double lng_x = ((CMyText*)pText)->GetLngRect_X() + pt2.Length(m_pt3rd);
			pLine = new CLine(pt2,pt2.Rotate(ang-(PI/2),lng_x));
			pGroup->GetHead()->Add(pLine);
		}
	}
	else
	{
		double angIns;
		if(ang <= PI)
		{ 
			angIns = (ang * PI_DEG) + 90;
			((CMyText*)pText)->Rotate(ptText,ang-(PI/2));
		}
		else
		{
			angIns = (ang * PI_DEG) - 90;
			((CMyText*)pText)->Rotate(ptText,ang+(PI/2));
		}
		pLine = new CLine(pt1,pt2);
		pGroup->GetHead()->Add(pLine);
		CDraw * pIns;
		pIns = new CInsert();
		CDrawLinkProperty * pBlock;
		pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
		((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlock(pBlock);
		((CInsert*)pIns)->SetMovePoint(pt1.x,pt1.y,1,1,1,1,angIns);
		pIns->SetRect();
		pGroup->GetHead()->Add(pIns);

		angIns += 180;
		pIns = new CInsert();
		pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
		((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
		((CInsert*)pIns)->SetBlock(pBlock);
		((CInsert*)pIns)->SetMovePoint(pt2.x,pt2.y,1,((CDimension*)pDim)->GetSizeArrow(),((CDimension*)pDim)->GetSizeArrow(),1,angIns);
		pIns->SetRect();
		pGroup->GetHead()->Add(pIns);
	}
	pGroup->GetHead()->Add(pText);
	pText->SetRect();
	pGroup->SetRect();

	pDim->SetRect();
	m_pDArray->AddBlock(pGroup);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDim);
	hdl = ((CDimension*)pDim)->GetBlockHandle();
	pGroup = m_pDArray->FindBlockHandle(hdl);
	m_pDArray->m_pUndo->SaveUndo(pDim);
	pDim->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDim->GetColorRGB());
	ThreadResume();
}

void CCreateDimAligned::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 2)
	{
			DrawRuler(m_pt2nd,point);
	}
}

void CCreateDimAligned::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
{
//TRACE(_T("CCreateLine::DrawRuler\n"));

	static CDPoint lastPivot(pivot);
	static CPoint last(tail);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}
//  CRect rectClient;
//  m_pMainWnd->GetClientRect(&rectClient);

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	CDPoint ptlast = last;
	glColor3ub(128, 128, 128);
	ptlast = ptlast.Screen2Real(m_pView);
	double lng_x = fabs(ptlast.x - m_pt1st.x) + fabs(ptlast.x - m_pt2nd.x);
	double lng_y = fabs(ptlast.y - m_pt1st.y) + fabs(ptlast.y - m_pt2nd.y);
	CDPoint ip;
	double lng,ang;
	CDPoint pt1,pt2;

	g_GetNearPoint(m_pt1st.x,m_pt1st.y,m_pt2nd.x,m_pt2nd.y,ptlast.x,ptlast.y,ip.x,ip.y);
	lng = ip.Length(ptlast);
	ang = ip.Angle(ptlast);
	pt1 = m_pt1st.Rotate(ang,lng);
	pt2 = m_pt2nd.Rotate(ang,lng);
	glBegin(GL_LINES);
		glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
		glVertex3d(pt1.x, pt1.y, 0.0f);

		glVertex3d(m_pt2nd.x, m_pt2nd.y, 0.0f);
		glVertex3d(pt2.x, pt2.y, 0.0f);
	glEnd();

  if(!reset)
	{
		ptlast = tail;
		ptlast = ptlast.Screen2Real(m_pView);
		g_GetNearPoint(m_pt1st.x,m_pt1st.y,m_pt2nd.x,m_pt2nd.y,ptlast.x,ptlast.y,ip.x,ip.y);
		lng = ip.Length(ptlast);
		ang = ip.Angle(ptlast);
		pt1 = m_pt1st.Rotate(ang,lng);
		pt2 = m_pt2nd.Rotate(ang,lng);
		glBegin(GL_LINES);
			glVertex3d(m_pt1st.x, m_pt1st.y, 0.0f);
			glVertex3d(pt1.x, pt1.y, 0.0f);

			glVertex3d(m_pt2nd.x, m_pt2nd.y, 0.0f);
			glVertex3d(pt2.x, pt2.y, 0.0f);
		glEnd();
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	lastPivot = pivot;
	last = tail;
}


BOOL CCreateDimAligned::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	return TRUE;
}
bool CCreateDimAligned::Escape(int mode)
{
	bool rt = true;
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount > 0)
			{
				if(m_iLBtnCount == 2)
				{
					DrawRuler(m_pt2nd,m_ptCurrentCursor,TRUE);
					ThreadResume();
				}
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				rt = false;
		}break;
		case RT_MOVE:
		case RT_WHILL:
		case RT_ZOOM:
		{
			if(m_iLBtnCount > 0)
			{
				if(m_iLBtnCount == 2)
					DrawRuler(m_pt2nd,m_ptCurrentCursor,TRUE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
	}
	return rt;
}


/////////////////////////////////////////////////////////
// 점좌표
///////////////////////////////////////////////////////

CCreateDimPosition::CCreateDimPosition(void)
{
		CString str = _T("**CCreateDimPosition Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_2);
		SetCreateMessage(1,IDS_MESSAGE_4);
		SetCreateMessage(2,IDS_MESSAGE_0);
		SetCreateMessage(3,IDS_MESSAGE_1);
}

CCreateDimPosition::CCreateDimPosition(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	CString str = _T("**CCreateDimPosition Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	FindThreadStart();
}

CCreateDimPosition::~CCreateDimPosition(void)
{
	ReDraw();
	CString str = _T("**CCreateDimPosition End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateDimPosition::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	m_szDim.Empty();
	m_bCircle = 0;
	m_bBend = false;
	SetCreateMessage(0,IDS_MESSAGE_81);
	SetCreateMessage(1,IDS_MESSAGE_102);
	SetCreateMessage(2,IDS_MESSAGE_101);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateDimPosition::OnLButtonDown(UINT nFlags, CPoint point)
{
	int snap;
	snap = 0;
	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지

			m_pt1st.CopyFrom(ptPick);
			m_szDim = g_PositionToStr(m_pt1st,3);
			m_iLBtnCount++;
//			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_szDim);
			SetPointSnap(FALSE);
//			ThreadSuspend();
			m_pt3rd = point;
			m_pt3rd = m_pt3rd.Screen2Real(m_pView);
			m_angArr = m_ang = m_pt1st.Angle(m_pt3rd);
			DrawRuler(m_pt3rd,m_pt1st,TRUE);
		}break;
		case 1:
		{
			m_pt3rd = point;
			m_pt3rd = m_pt3rd.Screen2Real(m_pView);
			m_angArr = m_ang = m_pt1st.Angle(m_pt3rd);
			if((nFlags & MK_SHIFT) >= 1)
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				DrawRuler(m_pt3rd,m_pt1st,TRUE);
				m_bBend = true;
			}
			else
			{
				m_iLBtnCount = 0;
				Add();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_bBend = false;
				m_pFind1st = NULL;
				ThreadResume();
			}
		}break;
		case 2:
		{
			ptPick = point;
			ptPick = ptPick.Screen2Real(m_pView);
			m_ptBend = ptPick;
			m_ptBend.y = m_pt3rd.y;
			m_ang = m_pt3rd.Angle(m_ptBend);
			m_iLBtnCount = 0;
			Add();
			DrawRuler(m_pt3rd,m_ptBend,TRUE);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_bBend = false;
			m_pFind1st = NULL;
			ThreadResume();
		}break;
	}
}

void CCreateDimPosition::SetAngle()
{
	m_angArr = m_pt1st.Angle(m_pt3rd);
	m_ang = m_pt3rd.Angle(m_ptBend);
}

void CCreateDimPosition::AddText(CString txt)
{
	CDraw * pDim = NULL;
	CDimension ;
	pDim = new CDimension();
	pDim->SetProperty(m_pView);
	((CDimension*)pDim)->SetDefPoint(m_pt1st,m_pt2nd,m_pt3rd);
	DWORD hdl;
	hdl = m_pDArray->GetBlockLastHandle();
	hdl++;
	((CDimension*)pDim)->m_BlockHeader.Objhandle = hdl;
	wsprintf(((CDimension*)pDim)->m_BlockHeader.Name, _T("_D%d"),hdl);
	((CDimension*)pDim)->m_BlockHeader.BasePoint.x = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.y = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.z = 0;

	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty(((CDimension*)pDim)->GetBlockHeader());
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = m_pDArray->GetLayerHandle(1);
	pLt = m_pDArray->GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);

	CDraw * pLine;

	((CDimension*)pDim)->SetBaseProperty(hdl,0);

	CDraw * pText;
	pText = new CMyText(m_pView->color,m_pView->layer);
	((CMyText*)pText)->SetJustification(TJ_LEFT);
	double tang = m_ang;
	if((m_ang > PI/2) && (m_ang < ((PI/2)+PI)))
	{
		tang += PI;
		((CMyText*)pText)->SetJustification(TJ_RIGHT);
	}
	pText->SetOriginPoint(m_pt3rd);
	((CMyText*)pText)->SetSecondAlignmentPoint(m_pt3rd);
//	((CMyText*)pText)->SetHeight(GetTextHeight());
	((CMyText*)pText)->SetHeight(g_GetHeightDim());
	((CMyText*)pText)->SetRotationAngle(tang*PI_DEG);
	((CMyText*)pText)->SetWidthFactor(1);
	pText->SetOriginPoint(m_ptBend);
	((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)txt);
	pLine = new CLine(m_pt1st,m_pt3rd);
	pGroup->GetHead()->Add(pLine);
	((CDimension*)pDim)->m_pEnt = pGroup;
	m_ptBend = m_ptBend.Rotate(m_ang,((CMyText*)pText)->GetLngRect_X());
	pLine = new CLine(m_pt3rd,m_ptBend);
	pGroup->GetHead()->Add(pLine);

	CDrawLinkProperty * pBlock;
	CDraw * pIns;

	pIns = new CInsert();
	pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
	((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
	((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
	((CInsert*)pIns)->SetBlock(pBlock);
	((CInsert*)pIns)->SetMovePoint(m_pt1st.x,m_pt1st.y,1,1,1,1,(m_angArr+PI),true);
	pIns->SetRect();
	pGroup->GetHead()->Add(pIns);

	pGroup->GetHead()->Add(pText);

	pText->SetRect();
	pGroup->SetRect();
	pDim->SetRect();
	m_pDArray->AddBlock(pGroup);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDim);
/*
((CDimension*)pDraw)->SetBaseProperty(delhdl,((CDimension*)pDraw)->GetTextAngle());

	CDrawLinkProperty * pBlockAdd;
	pBlockAdd = pGroup->CreateEle(((CDimension*)pDraw)->GetBlockHeader());
	pBlockAdd->GetHead()->Copy(pGroup->GetHead());
	hdl = ((CDimension*)pDraw)->GetBlockHandle();
	pGroup = m_pDArray->FindBlockHandle(hdl);
*/
	m_pDArray->m_pUndo->SaveUndo(pDim);
	pDim->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDim->GetColorRGB());

}

CString CCreateDimPosition::DefaultString(CDPoint pt)
{
	CString str,strx,stry;
	double x = pt.x;
	double y = pt.y;
	x = ROUNDING(x,3);
	y = ROUNDING(y,3);
	strx = g_DoubleToStr(x,3);
	stry = g_DoubleToStr(y,3);
	str = 'X'+strx +','+'Y'+stry;
	return str;
}

void CCreateDimPosition::Add()
{
	CDraw * pDim = NULL;
	CDimension ;
	pDim = new CDimension();
	((CDimension*)pDim)->SetSizeArrow(g_GetDimArrowSize());
	((CDimension*)pDim)->SetLengthOffset(g_GetDimGap());
	pDim->SetProperty(m_pView);
	((CDimension*)pDim)->SetDefPoint(m_pt1st,m_pt2nd,m_pt3rd);
	DWORD hdl;
	hdl = m_pDArray->GetBlockLastHandle();
	hdl++;
	((CDimension*)pDim)->m_BlockHeader.Objhandle = hdl;
	wsprintf(((CDimension*)pDim)->m_BlockHeader.Name, _T("_D%d"),hdl);
	((CDimension*)pDim)->m_BlockHeader.BasePoint.x = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.y = 0;
	((CDimension*)pDim)->m_BlockHeader.BasePoint.z = 0;
	((CDimension*)pDim)->SetSizeArrow(GetDimArrowSize());

	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty(((CDimension*)pDim)->GetBlockHeader());
	LAYER * pLa;
	LTYPE  * pLt;
	pLa = m_pDArray->GetLayerHandle(1);
	pLt = m_pDArray->GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);

	CDraw * pLine;

	((CDimension*)pDim)->SetBaseProperty(hdl,0);

	CDraw * pText;
	pText = new CMyText(m_pView->color,m_pView->layer);
	((CMyText*)pText)->SetJustification(TJ_LEFT);
	double tang = m_ang;
	if((m_ang > PI/2) && (m_ang < ((PI/2)+PI)))
	{
		tang += PI;
		((CMyText*)pText)->SetJustification(TJ_RIGHT);
	}
	pText->SetOriginPoint(m_pt3rd);
	((CMyText*)pText)->SetSecondAlignmentPoint(m_pt3rd);
	double ht = GetTextHeight();
//	((CMyText*)pText)->SetHeight(ht);
	((CMyText*)pText)->SetHeight(g_GetHeightDim());
	((CMyText*)pText)->SetRotationAngle(tang*PI_DEG);
	((CMyText*)pText)->SetWidthFactor(1);
	CString str,strx,stry;
	str = DefaultString(m_pt1st);
/*	double x = m_pt1st.x;
	double y = m_pt1st.y;
	x = ROUNDING(x,3);
	y = ROUNDING(y,3);
	strx.Format(_T("X%0.3f"),x);
	strx = ((CMyText*)pText)->Delete_Zero(strx);
	stry.Format(_T("Y%0.3f"),y);
	stry = ((CMyText*)pText)->Delete_Zero(stry);
	str = strx +','+stry;
*/
	if(m_szDim.IsEmpty() == FALSE)
		str = m_szDim;
	double lng = ((CMyText*)pText)->GetLngRect_X() + m_pt2nd.Length(m_pt3rd);
	CDPoint ptext;
	if(m_bBend == true)
	{
		pText->SetOriginPoint(m_ptBend);
		((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		pLine = new CLine(m_pt1st,m_pt3rd);
		pGroup->GetHead()->Add(pLine);
		((CDimension*)pDim)->m_pEnt = pGroup;
		m_ptBend = m_ptBend.Rotate(m_ang,((CMyText*)pText)->GetLngRect_X());
		pLine = new CLine(m_pt3rd,m_ptBend);
		pGroup->GetHead()->Add(pLine);
	}
	else
	{
		((CMyText*)pText)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		m_pt3rd = m_pt3rd.Rotate(m_ang,((CMyText*)pText)->GetLngRect_X());
		pLine = new CLine(m_pt1st,m_pt3rd);
		pGroup->GetHead()->Add(pLine);
		((CDimension*)pDim)->m_pEnt = pGroup;
	}

	CDrawLinkProperty * pBlock;
	CDraw * pIns;

	pIns = new CInsert();
	pBlock = m_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
	((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
	((CInsert*)pIns)->SetBlockHandle(NO_BLOCK_ARROW);
	((CInsert*)pIns)->SetBlock(pBlock);
	((CInsert*)pIns)->SetMovePoint(m_pt1st.x,m_pt1st.y,1,1,1,1,(m_angArr+PI),true);
	pIns->SetRect();
	pGroup->GetHead()->Add(pIns);

	pGroup->GetHead()->Add(pText);

	pText->SetRect();
	pGroup->SetRect();
	pDim->SetRect();
	m_pDArray->AddBlock(pGroup);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDim);
/*
((CDimension*)pDraw)->SetBaseProperty(delhdl,((CDimension*)pDraw)->GetTextAngle());

	CDrawLinkProperty * pBlockAdd;
	pBlockAdd = pGroup->CreateEle(((CDimension*)pDraw)->GetBlockHeader());
	pBlockAdd->GetHead()->Copy(pGroup->GetHead());
	hdl = ((CDimension*)pDraw)->GetBlockHandle();
	pGroup = m_pDArray->FindBlockHandle(hdl);
*/
	m_pDArray->m_pUndo->SaveUndo(pDim);
	pDim->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDim->GetColorRGB());
	m_szDim.Empty();
	ThreadResume();
}

bool CCreateDimPosition::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount >= 1)
	{
		m_pt3rd = m_ptCurrentCursor;
		m_pt3rd = m_pt3rd.Screen2Real(m_pView);
		m_ang = m_pt1st.Angle(m_pt3rd);
		DrawRuler(m_pt3rd,m_pt1st,TRUE);
		rt = true;
	}
	return rt;
}

void CCreateDimPosition::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 1)
	{
		m_pt3rd = m_ptCurrentCursor;
		m_pt3rd = m_pt3rd.Screen2Real(m_pView);
		m_ang = m_pt1st.Angle(m_pt3rd);
		DrawRuler(m_pt3rd,m_pt1st);
	}
	else if(m_iLBtnCount == 2)
	{
		m_ptBend = m_ptCurrentCursor;
		m_ptBend = m_ptBend.Screen2Real(m_pView);
		m_lngX = m_ptBend.x - m_pt3rd.x;
		m_lngY = m_ptBend.y - m_pt3rd.y;
		if(m_bBend == true)
		{
			if(fabs(m_lngX) > fabs(m_lngY))
			{
				m_bLeft = true;
				m_ptBend.y = m_pt3rd.y;
			}
			else
			{
				m_bLeft = false;
				m_ptBend.x = m_pt3rd.x;
			}
		}
		DrawRuler(m_ptBend,m_pt3rd);
	}
	m_ptLastCursor = point;
}

void CCreateDimPosition::DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset)
{
//TRACE(_T("CCreateLine::DrawRuler\n"));

	static CDPoint lastPivot(pivot);
	static CDPoint last(tail);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}
//  CRect rectClient;
//  m_pMainWnd->GetClientRect(&rectClient);
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glColor3ub(128, 128, 128);
	if(m_bBend == true)
	{
		glBegin(GL_LINES);
			glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);
			glVertex3d(m_pt3rd.x, m_pt3rd.y, 0.0f);

			glVertex3d(pivot.x, pivot.y, 0.0f);
			glVertex3d(tail.x, tail.y, 0.0f);
		glEnd();

		if(!reset)
		{
				glBegin(GL_LINES);
				glVertex3d(m_ptBend.x, m_ptBend.y, 0.0f);
				glVertex3d(m_pt3rd.x, m_pt3rd.y, 0.0f);

				glVertex3d(lastPivot.x, lastPivot.y, 0.0f);
				glVertex3d(last.x, last.y, 0.0f);
				glEnd();
		}
	}
	else
	{
		glBegin(GL_LINES);
			glVertex3d(pivot.x, pivot.y, 0.0f);
			glVertex3d(tail.x, tail.y, 0.0f);
		glEnd();

		if(!reset)
		{
				glBegin(GL_LINES);
					glVertex3d(lastPivot.x, lastPivot.y, 0.0f);
					glVertex3d(last.x, last.y, 0.0f);
				glEnd();
		}
	}

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastPivot = pivot;
	last = tail;
}


BOOL CCreateDimPosition::SetInput(UINT nChar,LPCTSTR str)
{
	if(m_iLBtnCount == 1)
	{
		if(str != NULL)
		{
			m_szDim = str;
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&m_szDim);
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_szDim);
		}
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);

	return TRUE;
}
bool CCreateDimPosition::Escape(int mode)
{
	bool rt = true;
	switch(mode)
	{
		case  RT_ESC:
		{
			if(m_iLBtnCount > 0)
			{
				if(m_iLBtnCount == 2)
				{
					DrawRuler(m_pt2nd,m_ptBend,TRUE);
					m_bBend = false;
				}
				else if(m_iLBtnCount == 1)
				{
					DrawRuler(m_pt1st,m_pt3rd,TRUE);
				}
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadResume();
			}
			else
				rt = false;
		}break;
		case RT_MOVE:
		case RT_WHILL:
		case RT_ZOOM:
		{
			if(m_iLBtnCount > 0)
			{
				if(m_iLBtnCount == 2)
				{
					DrawRuler(m_pt2nd,m_ptBend,TRUE);
				}
				else if(m_iLBtnCount == 1)
				{
					DrawRuler(m_pt1st,m_pt3rd,TRUE);
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
	}
	return rt;
}

