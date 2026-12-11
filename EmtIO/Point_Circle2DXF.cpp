#include "StdAfx.h"
#include "Point_Circle2DXF.h"
#include "resource.h"

#include "../mydraw/cad_io.h"
#include "../mydraw/circle.h"
#include "createdim.h"

#define MODE_POINT_ARC 1
#define MODE_ALL_ENTITY 2
#define MODE_WIRE_PATH 3


CPoint_Circle2DXF::CPoint_Circle2DXF(void)
{
}

CPoint_Circle2DXF::CPoint_Circle2DXF(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str = _T("**CPoint_Circle2DXF-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
}


CPoint_Circle2DXF::~CPoint_Circle2DXF(void)
{
	RemoveAll_Group();
	CString str = _T("**CPoint_Circle2DXF-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CPoint_Circle2DXF::Initial()
{
	g_pCreateDraw = this;
	m_pList = NULL;
	m_itemmask = MY_POINT|MY_CIRCLE;

	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_23);
	SetCreateMessage(2,IDS_MESSAGE_66);
	SetCreateMessage(3,IDS_MESSAGE_149);
//	m_bRbutton_tool = BAR_SELECT;
	m_iLBtnCount = 0;
}


void CPoint_Circle2DXF::RemovePoint_In_Circle()
{
	double lng,rad;
	CDraw * pDraw,* pDrawBase;
	POSITION pos,posbase,posDel;
	posbase = m_Arr.GetHeadPosition();
	while(posbase != NULL)
	{
		pos = m_Arr.GetHeadPosition();
		posDel = posbase;
		pDrawBase = (CDraw*)m_Arr.GetNext(posbase);
		if(pDrawBase->GetShapeType() == ENT_POINT)
		{
			while(pos != NULL)
			{
				pDraw = (CDraw*)m_Arr.GetNext(pos);
				if(pDrawBase != pDraw)
				{
					if(pDraw->GetShapeType() == ENT_POINT)
					{
						lng = pDrawBase->GetOriginPoint().Length(pDraw->GetOriginPoint());
						if(lng < rad)
						{
							m_Arr.RemoveAt(posDel);
							pDrawBase->SetSelected(false);
							break;
						}
					}
				}
			}
		}
		else if(pDrawBase->GetShapeType() == ENT_CIRCLE)
		{
			rad = ((CCircle*)pDrawBase)->GetRadius();
			while(pos != NULL)
			{
				pDraw = (CDraw*)m_Arr.GetNext(pos);
				if(pDrawBase != pDraw)
				{
					if(pDraw->GetShapeType() == ENT_POINT)
					{
						lng = pDrawBase->GetOriginPoint().Length(pDraw->GetOriginPoint());
						if(lng < rad)
						{
							m_Arr.RemoveAt(posDel);
							pDrawBase->SetSelected(false);
							break;
						}
					}
					else	if(pDraw->GetShapeType() == ENT_CIRCLE)
					{
						lng = pDrawBase->GetOriginPoint().Length(pDraw->GetOriginPoint());
						if(lng < rad)
						{
							m_Arr.RemoveAt(posDel);
							pDrawBase->SetSelected(false);
							break;
						}
					}
				}
			}
		}
	}
}

void CPoint_Circle2DXF::MoveData(double x,double y)
{
	CDPoint ptZero;
	ptZero.x = ptZero.y = ptZero.z = 0;
	if(ptZero.Length(CDPoint(x,y,0)) > ZERO)
	{
		CDraw * pDraw;
		POSITION pos;
		pos = m_Arr.GetHeadPosition();
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->Move(x,y);
		}
	}
}

void CPoint_Circle2DXF::MoveData_CL(double x,double y)
{
	CDPoint ptZero;
	ptZero.x = ptZero.y = ptZero.z = 0;
	if(ptZero.Length(CDPoint(x,y,0)) > ZERO)
	{
		CCl_Group * pGrp;
		POSITION pos;
		pos = m_ListGroup.GetHeadPosition();
		while(pos != NULL)
		{
			pGrp = (CCl_Group*)m_ListGroup.GetNext(pos);
			pGrp->Move(x,y,TRUE);
		}
	}
}

void CPoint_Circle2DXF::SetFileName()
{

	CString str =_T("원,점(*.dxf)|*.dxf|\
									도형형상(*.dxf)|*.dxf|\
									가공경로 시작점(*.dxf)|*.dxf|\
									가공경로(*.dxf)|*.dxf||");
	CString ext = _T(".dxf");
	CString strfile;
	strfile = ::AfxGetApp()->GetProfileString(_T("DIRECTORY"), _T("DIR_SUPER"), _T(""));
	CFileDialog dlg(FALSE, ext, strfile,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
	dlg.m_ofn.nFilterIndex = 		::AfxGetApp()->GetProfileInt(_T("DIRECTORY"), _T("MODE_SPUER"), 1);
	if(dlg.DoModal() == IDOK)
	{
		m_mode = dlg.m_ofn.nFilterIndex;
		m_filename = dlg.GetPathName();
		::AfxGetApp()->WriteProfileString(_T("DIRECTORY"), _T("DIR_SUPER"),m_filename);
		::AfxGetApp()->WriteProfileInt(_T("DIRECTORY"), _T("MODE_SPUER"),m_mode);
		if((m_mode == 1) || (m_mode == 2))
			m_iLBtnCount = 0;
		else
			m_iLBtnCount = 2;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);}

void CPoint_Circle2DXF::MakeDim()
{
	CCreateDimPosition dim(m_pMainWnd,m_pDArray,m_pView);
	CDPoint pt3rd,ptBend;
	CString txt;
	int cnt = m_filename.ReverseFind('\\');
	txt = m_filename.Mid(cnt+1);
	pt3rd.x = m_ptBase.x + 5;
	pt3rd.y = m_ptBase.y + 15;
	ptBend = pt3rd;
	ptBend.x +=  1;
	dim.SetPoint1st(m_ptBase);
	dim.SetPoint3rd(pt3rd);
	dim.SetPointBend(ptBend);
	dim.SetAngle();
	dim.AddText(txt);
}

BOOL CPoint_Circle2DXF::DoSaveCL2DXF(int mode)
{
	BOOL rt  = FALSE;
	CCAD_IO cadio;
	MoveData_CL(-m_ptBase.x,-m_ptBase.y);
	rt = cadio.SaveDXFList_CL(m_filename,&m_ListGroup,m_pDArray,m_ptBase,(mode&1));
	MoveData_CL(m_ptBase.x,m_ptBase.y);
	MakeDim();
	SendMessageCommand(MSG_DONE,IDS_MESSAGE_SAVE,&m_filename);
	RemoveAll_Group();
	g_SendMessageGL_VIEW(EMT_REDRAW);
	g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	return rt;
}

BOOL CPoint_Circle2DXF::DoSaveDXF()
{
	BOOL rt  = FALSE;

	CCAD_IO cadio;
	MoveData(-m_ptBase.x,-m_ptBase.y);
	rt = cadio.SaveDXFList(m_filename,&m_Arr,m_pDArray,m_ptBase);
	MoveData(m_ptBase.x,m_ptBase.y);
	MakeDim();
//	RemoveNoneSel();
	SendMessageCommand(MSG_DONE,IDS_MESSAGE_SAVE,&m_filename);
	RemoveAll_Arr(NULL);
	g_SendMessageGL_VIEW(EMT_REDRAW);
	g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	return rt;
}

bool CPoint_Circle2DXF::Escape(int mode)
{
	bool rt = CCreateDraw::Escape(mode);
	if(m_ZoomCnt == 1)
	{
		rt = true;
		SetZoonCnt(0);
	}
	else if(m_iLBtnCount == 3)
	{
		rt = true;
		m_iLBtnCount = 2;
		DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
	return rt;
}

BOOL CPoint_Circle2DXF::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL rt = TRUE;
	double x,y;
	rt = IsNumeric_XY(str,x,y,TRUE);
	if(rt == TRUE)
	{
		m_ptBase.x = x;
		m_ptBase.y = y;
		m_iLBtnCount = 0;
		m_ptBase.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		if((m_mode == 1) || (m_mode == 2))
		{
			if(IsFinishSelect() == TRUE)
				DoSaveDXF();
		}
		else if((m_mode == 3) || (m_mode == 4))
				DoSaveCL2DXF(m_mode);
	}
	return rt;
}

void CPoint_Circle2DXF::OnMouseMove(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 3)
	{
			g_SendMessageGL_VIEW(RULER_OFF,NULL);
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd);
	}
	else
		CCreateSelect::OnMouseMove(nFlags,point);
}

void CPoint_Circle2DXF::OnRButtonDown(UINT nFlags, CPoint point)
{
	switch(m_mode)
	{
		case 1:
		case 2:
		{
			if(IsFinishSelect() == FALSE)
			{
				CCreateSelect::OnRButtonDown(nFlags,point);
				if(IsFinishSelect() == TRUE)
				{
					m_iLBtnCount = 1;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
			else
			{
				m_ptBase.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				DoSaveDXF();
			}
		}break;
		case 3:
		case 4:
		{
			if(m_iLBtnCount == 2)
			{
				m_iLBtnCount = 1;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
	}
}

void CPoint_Circle2DXF::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	switch(m_mode)
	{
		case 1:
		case 2:
		{
			if(m_mode == 1)
				m_itemmask = MY_POINT|MY_CIRCLE;
			else
				m_itemmask = g_GetDrawItemMask();
			if(IsFinishSelect() == FALSE)
				CCreateSelect::OnLButtonDown(nFlags,point);
			else
			{
				if(PickBasePoint(nFlags,point) == TRUE)
					DoSaveDXF();
			}
		}break;
		case 3:
		case 4:
		{
			if((m_iLBtnCount == 2) || (m_iLBtnCount == 3))
				Select(nFlags,point);
			else
			{
				if(PickBasePoint(nFlags,point) == TRUE)
					DoSaveCL2DXF(m_mode);
			}
		}break;
	}
}

BOOL CPoint_Circle2DXF::PickBasePoint(UINT nFlags, CPoint point)
{
	BOOL rt = FALSE;
	int snap = GetSnapMode(nFlags);
	m_pFind1st =	FindItem(snap,point,m_ptBase,m_cnt,g_GetDrawItemMask());
	if(m_cnt >= 0)
	{
		m_ptBase.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		rt = TRUE;
	}
	return rt;
}

void CPoint_Circle2DXF::Remove_List(CPtrList * pList,CCl_Group * pDel)
{
	CCl_Group * pGroup;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	POSITION pos,posdel;
	pos = pList->GetHeadPosition();
	while(pos != NULL)
	{
		posdel = pos;
		pGroup = (CCl_Group*)pList->GetNext(pos);
		if(pDel == pGroup)
		{
			pList->RemoveAt(posdel);
			pGroup->ClearSelect();
			pGroup->DefineDisplay();
		}
	}
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CPoint_Circle2DXF::RemoveArray()
{
	m_noFind = 0;
	for(int i =0; i < NO_SEL_MAX; i++)
		m_pGroupSel[i] = NULL;
	for(int i =0; i < NO_SEL_MAX; i++)
		m_pEleSel[i] = NULL;
}

void CPoint_Circle2DXF::Remove_Group(CPtrList * pSrc,CPtrList * pList)
{
	CCl_Group * pGroup;
	POSITION pos,posdel;
	pos = pSrc->GetHeadPosition();
	int i=0;
	while(pos != NULL)
	{
		posdel = pos;
		pGroup = (CCl_Group*)pSrc->GetNext(pos);
		if(pGroup->GetSelected() == TRUE)
		{
			Remove_List(pList,pGroup);
			i++;
		}
	}
	CString str,str1;
	str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_126);
	str.Format(str1,i,pList->GetSize());
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}


bool CPoint_Circle2DXF::Select(UINT nFlags, CPoint point)
{ 
	bool rt = true;
	CDPoint ptPick,ptReal;
	CClLinkList * pList;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 2:
		{
			pList = m_pDArray->FindItemCL(FIND_NONE,0,m_pView,ptReal,ptPick,m_pGroupSel,m_pEleSel,m_noFind);
			if(pList)
			{
				rt = true;
				if((nFlags & MK_SHIFT) > 0)
				{
					if(m_pGroupSel[0]->GetSelected() == true)
					{
						Remove_List(&m_ListGroup,m_pGroupSel[0]);
						RemoveArray();
						CString str,str1;
						str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_126);
						str.Format(str1,1,m_ListGroup.GetSize());
						SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
					}
				}
				else
				{
					if(m_pGroupSel[0]->GetSelected() == false)
					{
						m_ListGroup.AddTail(m_pGroupSel[0]);
						CString str,str1;
						str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_121);
						str.Format(str1,1,m_ListGroup.GetSize());
						SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
						m_pGroupSel[0]->SetSelected(true);
						m_pGroupSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
						RemoveArray();
					}
				}
			}
			else
			{
					rt = false;
					m_pt1st = ptReal;
					DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
					::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
//					g_SendMessageGL_VIEW(RULER_OFF,NULL);
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_22);
			}

		}break;
		case 3:
		{
			rt = true;
			m_pt2nd = ptReal;
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			m_iLBtnCount = 2;
			if((nFlags & MK_SHIFT) > 0)
			{
				int cnt;
				CPtrList list;
				cnt = m_pDArray->FindItemRectCL(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,&list);
				CString str,str1;
				str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_121);
				str.Format(str1,cnt,list.GetSize());
				SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
				if(cnt > 0)
					Remove_Group(&list,&m_ListGroup);
			}
			else
			{
				int cnt;
				cnt = m_pDArray->FindItemRectCL(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,&m_ListGroup);
				if(cnt > 0)
					DrawSel(&m_ListGroup);
			}
//			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_149);
		}break;
	}
	return rt;
}


void CPoint_Circle2DXF::DrawSel(CPtrList	* pListGroup)
{
	POSITION pos;
	pos = pListGroup->GetHeadPosition();
	CCl_Group * pDraw;
 	int cnt = 1;
	while (pos != NULL)
	{
		pDraw = (CCl_Group*)pListGroup->GetNext(pos);
		if(pDraw->GetSelected() == FALSE)
		{
			pDraw->SetSelected(true);
			pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		}
	}
}

void CPoint_Circle2DXF::RemoveAll_Group()
{
	CCl_Group * pGroup;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	POSITION pos = m_ListGroup.GetHeadPosition();
	while(pos != NULL)
	{
		pGroup = (CCl_Group*)m_ListGroup.GetNext(pos);
		pGroup->ClearSelect();
		pGroup->DefineDisplay();
	}
	m_ListGroup.RemoveAll();

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

