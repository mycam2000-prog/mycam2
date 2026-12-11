// Cl_Ele.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "global_draw.h"

#include "circle.h"
#include "insert.h"
#include "..\Interface\VC\messagedef.h"

#include "mymtext.h"
#include "lwpolyline.h"
#include "Spline_NURBS.h"
#include "Cl_Ele.h"
// CCl_Ele

IMPLEMENT_SERIAL(CCl_Ele,CObject,1)
CCl_Ele::CCl_Ele()
{
	m_Property = new CLSTYLE();
	Init_CLProperty();
	SetApproachType(0);
	m_pEle = m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
	m_bSel = false;
}

CCl_Ele::CCl_Ele(CDPoint pt)
{
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = new CLinePoint(pt);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	SetApproachType(FALSE);
	m_pNext = m_pReverse = NULL;
	m_bSel = false;
}

CCl_Ele::CCl_Ele(CArc * pArc)//lwpolyline에서만 사용
{
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = pArc;
	SetMoveType();
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	SetApproachType(FALSE);
	m_pNext = m_pReverse = NULL;
	m_bSel = false;
}
CCl_Ele::CCl_Ele(CLine * pLine)//lwpolyline에서만 사용
{
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = pLine;
	SetMoveType();
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	SetApproachType(FALSE);
	m_pNext = m_pReverse = NULL;
	m_bSel = false;
}
CCl_Ele::CCl_Ele(CDraw * pDraw,bool bReverse)
{
	ASSERT(pDraw);
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = pDraw->Create_ClEle();
	if(bReverse)
		m_pEle->SwapData();
	SetMoveType();
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	SetApproachType(FALSE);
	m_pNext = m_pReverse = NULL;
	m_bSel = false;
}

CCl_Ele::CCl_Ele(CCl_Ele * pEle)
{
	ASSERT(pEle);
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pEle = pEle->GetElement()->CreateEle();
	if(pEle->GetElement4())
	{
		m_pEle4Axis = pEle->GetElement4()->CreateEle();
	}
	if(pEle->m_pEleXY)
	{
		m_pEleXY = pEle->m_pEleXY->CreateEle();
	}
	if(pEle->m_pEleUV)
	{
		m_pEleUV = pEle->m_pEleUV->CreateEle();
	}
	CopyProperty(pEle);
	m_pNext = m_pReverse = NULL;
	m_bSel = false;
}

CCl_Ele::CCl_Ele(CCl_Ele * pEle,CDPoint pt1,CDPoint pt2)
{
	ASSERT(pEle);
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = new CLine(pt1,pt2);
//	m_pEle = pEle->GetElement()->CreateEle();
	m_pEle->SetColorOrigin(pEle->GetColorOrigin());
	CopyProperty(pEle);
//	SetProperty(pEle);
	SetMoveType(MOVE_LINE);
	SetPause(STR_STOP_NONE);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
	m_bSel = false;
}

CCl_Ele::CCl_Ele(CCl_Ele * pEle,double lng,bool bStart)
{
	ASSERT(pEle);
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = pEle->GetElement()->CreateEle();
	CopyProperty(pEle);


	CDPoint pt	= m_pEle->GetPointLength(lng,bStart);
	m_pEle->SetPoint(pt,bStart);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
	m_bSel = false;
}

CCl_Ele::CCl_Ele(CDraw * pDraw,CDPoint pt1,CDPoint pt2)
{
	ASSERT(pDraw);
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_bSel = false;
	m_pEle = pDraw;
	m_pEle->SetPoint(pt1);
	m_pEle->SetPoint(pt2,FALSE);
	SetMoveType();
/*	if(movetype == MOVE_ARC_CW)
	{
		m_pEle->SetDir(0);
	}
	else
	{
		m_pEle->SetPoint(pt1);
		m_pEle->SetPoint(pt2,FALSE);
	}
*/
	m_pEle->SetLineType(LINETYPE_CONTINUOS);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
}

CCl_Ele::CCl_Ele(short gcode,int col, CDPoint ptCen, double radius, double sa,double ea)
{
/////////////////////////////////////////////
  // (CW/CCW,끝점,중심점,IJ값,반지름)
//	이 함수는 clelement객체를 원하는 값으로//
//	셋팅시키면서 생성하는 생성자이다.	   //
/////////////////////////////////////////////
	CDPoint pts,pte;
	pts.x = ptCen.x + cos(sa) * radius;
	pts.y = ptCen.y + sin(sa) * radius;
	pte.x = ptCen.x + cos(ea) * radius;
	pte.y = ptCen.y + sin(ea) * radius;

	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_bSel = false;
	if(gcode == MOVE_ARC_CCW)
	{
		m_pEle = new CArc(col,1,ptCen,radius,pts,pte);
	}
	else 	if(gcode == MOVE_ARC_CW)
	{
		m_pEle = new CArc(col,1,ptCen,radius,pts,pte,0);
	}
	else
		m_pEle = NULL;

	SetMoveType(gcode);
	m_pEle->SetLineType(LINETYPE_CONTINUOS);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
}


CCl_Ele::CCl_Ele(int gcode,int col,CDPoint ptCen,double rad,CDPoint pts,CDPoint pte)
{
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_bSel = false;
	if(gcode == MOVE_ARC_CCW)
	{
		m_pEle = new CArc(col,1,ptCen,rad,pts,pte,1);
	}
	else 	if(gcode == MOVE_ARC_CW)
	{
		m_pEle = new CArc(col,1,ptCen,rad,pts,pte,0);
	}
	else
		m_pEle = NULL;

	SetMoveType(gcode);
	m_pEle->SetLineType(LINETYPE_CONTINUOS);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
}

CCl_Ele::CCl_Ele(CCl_Ele * pSrc,int col,CDPoint ptCen,double rad,CDPoint pts,CDPoint pte)
{
	ASSERT(pSrc);
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_bSel = false;
	int gcode = pSrc->GetMoveType();
	if((gcode == MOVE_ARC_CCW) || (gcode == MOVE_LINE) || (gcode == MOVE_LINE_RAPID))
	{
		m_pEle = new CArc(col,1,ptCen,rad,pts,pte);
	}
	else 	if(gcode == MOVE_ARC_CW)
	{
		m_pEle = new CArc(col,1,ptCen,rad,pts,pte,0);
	}
	else
		m_pEle = NULL;

	CopyProperty(pSrc);
	SetMoveType(gcode);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
}

CCl_Ele::CCl_Ele(REALPOINT * pt1,REALPOINT * pt2)
{
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = new CLine(pt1,pt2);
	m_bSel = false;
	SetMoveType(MOVE_LINE);
	m_pEle->SetLineType(LINETYPE_CONTINUOS);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
}

CCl_Ele::CCl_Ele(CDPoint pt1,CDPoint pt2)
{
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = new CLine(pt1,pt2);
	m_bSel = false;
	SetMoveType(MOVE_LINE);
	m_pEle->SetLineType(LINETYPE_CONTINUOS);
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	m_pNext = m_pReverse = NULL;
}

CCl_Ele::CCl_Ele(CDraw * pDraw,CDPoint pt,bool bstart)
{
	ASSERT(pDraw);
	m_bSel = false;
	m_Property = new CLSTYLE();
	Init_CLProperty();
	m_pEle = pDraw->Create_ClEle(pt,bstart);
	SetMoveType();
	m_pEle4Axis = m_pEleXY = m_pEleUV = NULL;
	SetApproachType(FALSE);
	m_pEle->SetLineType(LINETYPE_CONTINUOS);
	m_pNext = m_pReverse = NULL;
}

CCl_Ele::~CCl_Ele()
{
	if(m_pEle)
		delete m_pEle;
	if(m_pEle4Axis)
		delete m_pEle4Axis;

	if(m_pEleXY)
		delete m_pEleXY;
	if(m_pEleUV)
		delete m_pEleUV;
	delete m_Property;
	m_pEleXY = NULL;
	m_pEleUV = NULL;
	m_Property = NULL;
	if(m_pNext)
		delete m_pNext;
}

int CCl_Ele::GetDir()
{
	return m_pEle->GetDir();
}

void CCl_Ele::SetColorOrigin(int col)
{
	m_pEle->SetColorOrigin(col);
}
void CCl_Ele::SetColor(int col)
{
	m_pEle->SetColor(col);
}


void CCl_Ele::SetCLType(int type)
{
	m_Property->Type &= 0xffffff00;
	m_Property->Type |= type;
}
int CCl_Ele::GetCLType()
{
	UINT rt = m_Property->Type &= 0xff;
	return rt;
}
void CCl_Ele::ClearCLType()
{
	m_Property->Type &= 0xffffff00;
}

void CCl_Ele::SetDisAbled(int val)
{
	m_Property->Type &= 0xfffff0ff;
	val <<= 8;
	m_Property->Type |= val;
}

BOOL CCl_Ele::IsDisAbled()
{
	int val;
	val = m_Property->Type & 0x00000f00;
	return (val > 0) ? TRUE : FALSE;
}

void CCl_Ele::SetBridgeSequence(int val)
{
	m_Property->Type &= 0xfff00fff;
	val <<= 12;
	m_Property->Type |= val;
}

int CCl_Ele::GetBridgeSequence()
{
	UINT val;
	val = m_Property->Type & 0x000ff000;
	val >>= 12;
	return (int)val;
}

void CCl_Ele::SetBridgeStartType(BOOL val)
{
	m_Property->Type &= 0xffefffff;
	val <<= 20;
	m_Property->Type |= val;
}

BOOL CCl_Ele::GetBridgeStartType()
{
	UINT val;
	val = m_Property->Type & 0x00100000;
	return (val > 0) ? TRUE : FALSE;
}

double CCl_Ele::GetLengthToBridge(CCl_Ele * pBrg)
{
	double lng;
	CDPoint ptEndBrg,ptRct;
	if(pBrg->GetBridgeStartType() == FALSE)
	{
		while(pBrg)
		{
			if(pBrg->IsApproachType() == TRUE)
				break;
			pBrg = pBrg->GetNext();
		}
		ptEndBrg = pBrg->GetXYPoint();
	}
	else
	{
		while(pBrg)
		{
			if(pBrg->IsRetractType() == TRUE)
				break;
			pBrg = pBrg->GetNext();
		}
		ptEndBrg = pBrg->GetXYPoint(FALSE);
	}
	CCl_Ele * pRetract;
	pRetract = this->GetRetract();
	ptRct = pRetract->GetXYPoint(FALSE);
	lng = ptRct.Length(ptEndBrg);
	return lng;
}

void CCl_Ele::Init_CLProperty(PCLSTYLE pPro)
{
	if(pPro == NULL)
	{
		memset(m_Property,0,sizeof(CLSTYLE));
//		m_Property->dir=1;
	}
	else
	{
		memset(pPro,0,sizeof(CLSTYLE));
//		pPro->dir=1;
	}
}

void CCl_Ele::SetShareData(int no,int mode,CWireData  * pData)
{
//	int cnt = pData->GetCutNoGrid();
	switch(mode)
	{
		case POS_3RD_ELE:
		case POS_2ND_ELE:
		{
			CString str,str1;
			if(no == 0)
			{
				for(int i=0; i < MAX_MACHINE_NO; i++)
				{
//					if(_tcslen(pData->m_pGrid_ch[0][POS_2ND_ELE][i]) > 0)
					{
						str = pData->m_pGrid_ch[0][POS_2ND_ELE][i];
						SetCommendString(&str,i);
					}
				}
			}
			else
			{
				for(int i=0; i < MAX_MACHINE_NO; i++)
				{
//					if(_tcslen(pData->m_pGrid_ch[0][POS_3RD_ELE][i]) > 0)
					{
						str = pData->m_pGrid_ch[0][POS_3RD_ELE][i];
						SetCommendString(&str,i);
					}
				}
			}
		}break;
		case POS_APP_INI_CODE:
		{
			if(pData->IsApproachCodeUnused() == FALSE)
			{
				CString str;
				for(int i=0; i < MAX_MACHINE_NO; i++)
				{
					str = pData->m_pGrid_ch[no][mode][i];
					SetMiscString(&str,i);
				}
			}
		}break;
		case POS_RCT_CODE:
		{
			if(pData->IsRetractCodeUnused() == FALSE)
			{
				CString str;
				for(int i=0; i < MAX_MACHINE_NO; i++)
				{
					str = pData->m_pGrid_ch[no][mode][i];
					SetMiscString(&str,i);
				}
			}
		}break;
		case POS_PAUSE_ELE:
		{
			CString str;
			for(int i=0; i < MAX_MACHINE_NO; i++)
			{
				str = pData->m_pGrid_ch[no][mode][i];
				SetMiscString(&str,i);
			}
		}break;
	}
}

void CCl_Ele::StoreNCString(CString * pstr)
{
	int len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	int size = pstr->GetLength();
//#define 	SIZE_DOUBLE_CHAR 10
	if(size < SIZE_DOUBLE_CHAR-1)
	{
		ZeroMemory(m_Property->strMisc[0],len);
		_tcscpy(m_Property->strMisc[0], pstr->GetBuffer());
	}
	else
	{
		CString str,strem,strorg;
		strorg = *pstr;
		int no=0;
		do
		{
			str = strorg.Left(SIZE_DOUBLE_CHAR-1);
			ZeroMemory(m_Property->strMisc[no],len);
			_tcscpy(m_Property->strMisc[no], str.GetBuffer());
			strorg = strorg.Mid(SIZE_DOUBLE_CHAR-1);
			size = strorg.GetLength();
			no++;
		}while(size > SIZE_DOUBLE_CHAR-1);
		ZeroMemory(m_Property->strMisc[no],len);
		_tcscpy(m_Property->strMisc[no], strorg.GetBuffer());
	}
}

CString CCl_Ele::GetNCString() 
{
	CString str;
	str.Empty();
	for(int i=0; i < MAX_MACHINE_NO; i++)
		str += m_Property->strMisc[i];
	return str;
}
void CCl_Ele::SetMiscString(PVOID pd,int no)
{
	CString * str;
	str = (CString*)pd;
	int len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
//	for(int i=0;i< MAX_MACHINE_NO; i++)
//	{
		ZeroMemory(m_Property->strMisc[no],len);
		_tcscpy(m_Property->strMisc[no], str->GetBuffer());
//	}
}

BOOL CCl_Ele::IsMiscStringEmpty()
{
	BOOL rt = TRUE;
	for(int i=0;i< MAX_MACHINE_NO; i++)
	{
		if(_tcslen(m_Property->strMisc[i]) > 0)
			return FALSE;
	}
	return rt;
}

CString CCl_Ele::GetMiscString(int no) 
{
	CString str;
	str = m_Property->strMisc[no];
	return str;
}
CString CCl_Ele::GetMiscFrontString(int no) 
{
/*	CString str,strtemp;
	strtemp = m_Property->strMisc[no];
	AfxExtractSubString( str, strtemp , 0, '/' );
	return str;
*/
	CString str,strtemp;
	strtemp = m_Property->strMisc[no];
	int lng = strtemp.Find('/');
	if(lng >= 0)
		str = strtemp.Left(lng);
	else
		str.Empty();
	return str;
}
CString CCl_Ele::GetMiscBackString(int no) 
{
/*
	CString str,strtemp;
	strtemp = m_Property->strMisc[no];
	AfxExtractSubString( str, strtemp , 1, '/' );
	return str;
*/
	CString str,strtemp;
	strtemp = m_Property->strMisc[no];
	int lng = strtemp.Find('/');
	if(lng >= 0)
		str = strtemp.Mid(lng+1);
	else
		str =strtemp;
	return str;

}
/*
void CCl_Ele::SetCommendString(PVOID pd,int no,bool bAll)
{
	CString * str;
	str = (CString*)pd;
	int len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	if(bAll == true)
	{
		for(int i=0;i< MAX_MACHINE_NO; i++)
		{
			ZeroMemory(m_Property->strCommend[i],len);
			_tcscpy(m_Property->strCommend[i], str->GetBuffer());
		}
	}
	else
	{
		ZeroMemory(m_Property->strCommend[no],len);
		_tcscpy(m_Property->strCommend[no], str->GetBuffer());
	}
}
CString CCl_Ele::GetCommendString(int no)
{
	CString str;
	str = m_Property->strCommand[no];
	return str;
}
*/

void CCl_Ele::SetCommendString(PVOID pd,int no,bool bAll)
{
	CString * str;
	str = (CString*)pd;
	int len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	if(bAll == true)
	{
		for(int i=0;i< MAX_MACHINE_NO; i++)
		{
			ZeroMemory(m_Property->strMisc[i],len);
			_tcscpy(m_Property->strMisc[i], str->GetBuffer());
		}
	}
	else
	{
		ZeroMemory(m_Property->strMisc[no],len);
		_tcscpy(m_Property->strMisc[no], str->GetBuffer());
	}
}
CString CCl_Ele::GetCommendString(int no)
{
	CString str;
	str = m_Property->strCommand[no];
	return str;
}
void CCl_Ele::SetElement(CDraw * pDraw)
{
	if(pDraw == NULL)
	{
		m_pEle = NULL;
		return;
	}
	if(m_pEle)
	{
		pDraw->m_Header.Color = m_pEle->m_Header.Color;
		delete m_pEle;
		m_pEle = NULL;
	}
	m_pEle = pDraw;
	if(pDraw)
	{
		int type = pDraw->GetShapeType();
		switch(type)
		{
			case ENT_LINE:
					SetMoveType(MOVE_LINE);break;
			case ENT_ARC:
			{
				if(pDraw->GetDir() == 1)
					SetMoveType(MOVE_ARC_CCW);
				else
					SetMoveType(MOVE_ARC_CW);
			} break;
			case ENT_POLYLINE:
				SetMoveType(MOVE_PLINE);break;
			case ENT_LWPOLYLINE:
				SetMoveType(MOVE_LWPLINE);break;
		}
	}
}

void CCl_Ele::SetElement4(CDraw * pDraw)
{
	if(pDraw == NULL)
	{
		m_pEle4Axis = NULL;
		return;
	}
	if(m_pEle4Axis)
	{
		pDraw->m_Header.Color = m_pEle4Axis->m_Header.Color;
		delete m_pEle4Axis;
		m_pEle4Axis = NULL;
	}
	m_pEle4Axis = pDraw;
/*	if(pDraw)
	{
		int type = pDraw->GetShapeType();
		if(type == ENT_LINE)
			SetMoveType(MOVE_LINE);
		else if(type == ENT_ARC)
		{
			if(pDraw->GetDir() == 1)
				SetMoveType(MOVE_ARC_CCW);
			else
				SetMoveType(MOVE_ARC_CW);
		}
	}
*/
}
void	CCl_Ele::ResetCondition()
{
	SetDiaCompensation(CODE_DIR_COM_CANCEL);
	SetDirTaper(CODE_DIR_TAPER_OFF);
	SetTaperAngle(0);
//	SetEDMCondition(-1);
//	SetFeedrates(-1);
//	SetDiaAddress(-1);
}



void	CCl_Ele::ResetData(int gcode,int col,CDPoint ptCen,double rad,CDPoint pts,CDPoint pte)
{
	SetColor(col);
	((CArc*)GetElement())->SetRadius(rad);
	GetElement()->SetOriginPoint(ptCen);
	((CArc*)GetElement())->SetAngle(pts,pte);
}

void CCl_Ele::SetGcodeArr(int i,int no)
{
	m_Property->G_Code[i] = no;
}

CDPoint CCl_Ele::GetExtendPoint(double dlng, CDPoint ptLast,BOOL bForward)
{
	CDPoint pt1;
	double angExt;
	double lng = GetLength();
	if(bForward)
	{
		if(GetMoveType() == MOVE_LINE)
		{
//			angExt = GetElement()->GetPoint(FALSE).Angle(ptLast);
			angExt = GetElement()->GetAngle(bForward);
			pt1 = ptLast.Rotate(angExt,dlng);
		}
		else if(GetMoveType() == MOVE_ARC_CW)
		{ // 시계 방향 일때
			if(lng < 0.1e-5)
				lng = 2 * PI * GetRadius();
			angExt = dlng / GetRadius();
			double angStart = GetCenterPoint().Angle(ptLast);
			angExt = angStart - angExt;
			pt1 = GetElement()->GetCenterPoint().Rotate(angExt,GetRadius());
		}
		else if(GetMoveType() == MOVE_ARC_CCW)
		{
			if(lng < 0.1e-5)
				lng = 2 * PI * GetRadius();
			angExt = dlng / GetRadius();
			double angStart = GetCenterPoint().Angle(ptLast);
			angExt = angStart + angExt;
			pt1 = GetElement()->GetCenterPoint().Rotate(angExt,GetRadius());
		}
		else
		{
			pt1 = ((CLWPolyLine*)GetElement())->GetPointLength(dlng,TRUE);
		}
	}
	else
	{
		if(GetMoveType() == MOVE_LINE)
		{
			angExt = GetElement()->GetAngle(bForward);
//			angExt = ptLast.Angle(GetXYPoint());
			pt1 = ptLast.Rotate(angExt,dlng);
		}
		else if(GetMoveType() == MOVE_ARC_CW)
		{ // 시계 방향 일때
			if(lng < 0.1e-5)
				lng = 2 * PI * GetRadius();
			angExt = dlng / GetRadius();
			double angStart = GetCenterPoint().Angle(ptLast);
			angExt = angStart + angExt;
			pt1 = GetElement()->GetCenterPoint().Rotate(angExt,GetRadius());
		}
		else if(GetMoveType() == MOVE_ARC_CCW)
		{
			if(lng < 0.1e-5)
				lng = 2 * PI * GetRadius();
			angExt = dlng / GetRadius();
			double angStart = GetCenterPoint().Angle(ptLast);
			angExt = angStart - angExt;
			pt1 = GetElement()->GetCenterPoint().Rotate(angExt,GetRadius());
		}
		else
		{
			pt1 = ((CLWPolyLine*)GetElement())->GetPointLength(dlng,FALSE);
		}
	}
	return pt1;
}

double CCl_Ele::GetLengthZero(CDPoint ptLast,int nAxis)
{
	double lng;
	if(nAxis == AXIS_2)
	{
		if(GetMoveType() == MOVE_ARC_CW)
		{ // 시계 방향 일때
			lng = GetLengthOn(ptLast);
		}
		else if(GetMoveType() == MOVE_ARC_CCW)
		{
			lng = GetLengthOn(ptLast);
		}
		else 
			lng = GetLengthOn(ptLast);
	}
	else
	{
		lng = GetLengthUV(ptLast);
/*		if(m_G4code == MOVE_ARC_CW)
		{ // 시계 방향 일때
			CArcCenRad arc(m_pt4Cen,m_pt4XY,ptLast,m_4Rad,FALSE);
			lng = arc.GetLength();
		}
		else if(m_G4code == MOVE_ARC_CCW)
		{
			CArcCenRad arc(m_pt4Cen,ptLast,m_pt4XY,m_4Rad,FALSE);
			lng = arc.GetLength();
		}
		else 
			lng = m_pt4XY.Length(ptLast);
*/
	}
	return lng;
}


/*void CCl_Ele::Add(CCl_Ele * pEle)
{
	m_pTail->m_pNext = pEle;
	pEle->m_pReverse = m_pTail;
	m_pTail = pEle;
}*/

unsigned short CCl_Ele::IsPause()
{
	unsigned short rt = m_Property->G_Code[NO_ARR_PAUSE];
	return rt & 0xff;
}
void CCl_Ele::SetPause(unsigned short i)
{
	m_Property->G_Code[NO_ARR_PAUSE] &= 0xffffff00;
	m_Property->G_Code[NO_ARR_PAUSE] |= i;
}

bool CCl_Ele::IsPauseFront()
{
	unsigned short rt = m_Property->G_Code[NO_ARR_PAUSE];

	return (rt & 0x8000) ? true : false;
}
void CCl_Ele::SetPauseFront(bool frt)
{
	if(frt == true)
		m_Property->G_Code[NO_ARR_PAUSE] |= 0x8000;
	else
		m_Property->G_Code[NO_ARR_PAUSE] &= 0x7fff;
}
void CCl_Ele::SetDiaComCancelOnly(int no)
{
	m_Property->G_Code[NO_ARR_DIA_COM] = no;
}

void CCl_Ele::SetDiaComCancel(int no,BOOL bStart)
{
	m_Property->G_Code[NO_ARR_DIA_COM] = no;
	SetApproachType(bStart);
}
void CCl_Ele::SetDiaCompensation(int no,BOOL bStart)
{
	m_Property->G_Code[NO_ARR_DIA_COM] = no;
	if(no == CODE_DIR_COM_CANCEL)
		SetDirTaper(CODE_DIR_TAPER_OFF);
	SetApproachType(bStart);
}

void CCl_Ele::SetDirTaper(int no)
{
	m_Property->G_Code[NO_ARR_DIR_TAP] = no;
}

unsigned short CCl_Ele::GetMoveType()
{
	unsigned short code;
	switch(GetElement()->GetShapeType())
	{
		case ENT_ARC:
		{
			code = (GetElement()->GetDir() == DIR_CCW) ? MOVE_ARC_CCW : MOVE_ARC_CW;
		}break;
		default:
		{
			code = m_Property->G_Code[NO_ARR_MOVE];
			code &= 0xf;
		}break;
	}

//	code = m_Property->G_Code[NO_ARR_MOVE];
//	code &= 0xf;
	return code;
}

unsigned short CCl_Ele::GetMoveType4()
{
	unsigned short code;
	if(GetElement4()->GetShapeType() == ENT_ARC)
	{
		code = (GetElement4()->GetDir() == DIR_CCW) ? MOVE_ARC_CCW : MOVE_ARC_CW;
	}
	else
	{
		code = m_Property->G_Code[NO_ARR_MOVE];
		code = code >> 4;
		code &= 0xf;
	}
	return code;
}

void  CCl_Ele::SetLine2RapidType(unsigned short gmove)
{
	if(m_pEle->GetShapeType() == ENT_LINE)
		m_Property->G_Code[NO_ARR_MOVE] = gmove;
}

void  CCl_Ele::SetMoveType4(unsigned short gmove)
{
	gmove = gmove << 4;
	m_Property->G_Code[NO_ARR_MOVE] |= gmove;
	m_Property->G_Code[NO_ARR_4AXIS] = 1;
}


void  CCl_Ele::SetMoveRapidType()
{
	if(m_pEle->GetShapeType() == ENT_LINE)
	{
			m_Property->G_Code[NO_ARR_MOVE] = MOVE_LINE_RAPID;
			GetElement()->SetLineType(LINETYPE_HIDDEN);
	}
}

void  CCl_Ele::SetMoveType(unsigned short gmove,BOOL bApp)
{
	if(m_pEle == NULL) return;
	switch(m_pEle->GetShapeType())
	{
		case ENT_POINT:
		{
			if(gmove == MOVE_LINE)
				m_Property->G_Code[NO_ARR_MOVE] = MOVE_LINE;
			else
				m_Property->G_Code[NO_ARR_MOVE] = MOVE_LINE_RAPID;
		}break;
		case ENT_LINE:
			m_Property->G_Code[NO_ARR_MOVE] = MOVE_LINE;break;
		case ENT_ARC:
		{
			if(((CArc*)m_pEle)->GetDir() == DIR_CCW)
				m_Property->G_Code[NO_ARR_MOVE] = MOVE_ARC_CCW;
			else
				m_Property->G_Code[NO_ARR_MOVE] = MOVE_ARC_CW;
		}break;
		case ENT_POLYLINE:
				m_Property->G_Code[NO_ARR_MOVE] = MOVE_PLINE;
				break;
		case ENT_LWPOLYLINE:
				m_Property->G_Code[NO_ARR_MOVE] = MOVE_LWPLINE;
				break;
	}

//	m_Property->G_Code[NO_ARR_MOVE] = gmove;
	if(bApp != 0)
		SetApproachType(bApp);
}

void  CCl_Ele::SetMoveCode(unsigned short gmove)
{
	m_Property->G_Code[NO_ARR_MOVE] = gmove;
	if(gmove == MOVE_LINE_RAPID)
		GetElement()->SetLineType(LINETYPE_HIDDEN);
	else
		GetElement()->SetLineType(LINETYPE_CONTINUOS);
	if(GetElement4())
	{
		if((gmove == MOVE_LINE) || (gmove == MOVE_LINE_RAPID))
			SetMoveType4(gmove);
		else
			SetMoveType4(GetMoveType4());
	}
}

CCl_Ele * CCl_Ele::Add(CCl_Ele * pNext)
{
	ASSERT(pNext);
	CCl_Ele * pEle;
	pEle = this;
	while(pEle->m_pNext)
	{
		pEle = pEle->m_pNext;
	}
	pEle->m_pNext = pNext;
	pNext->m_pReverse = pEle;
	return pNext;
}

BOOL CCl_Ele::ReverseAll()
{
	Reverse();
	ExchangePathProperty();
	ReverseProperty();
	return TRUE;
}

BOOL CCl_Ele::Reverse()
{
	if(m_pNext != NULL)
	{
		m_pNext->m_pReverse = this;	
	
		return TRUE;
	}
	else
		return FALSE;
}


void CCl_Ele::ExchangePathProperty()
{
	switch(GetMoveType())
	{
		case MOVE_LINE_RAPID:
		case MOVE_LINE:
		{
			((CLine*)GetElement())->SwapPoint();
		}break;
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
			SetMoveType(GetMoveType() ^ 1);
			((CArc*)GetElement())->SwapAngle();
		}break;
		case MOVE_LWPLINE:
		{
			((CLWPolyLine*)GetElement())->Reverse();
		}break;
		case MOVE_PLINE:
		{
			((CPolyLine*)GetElement())->Reverse();
		}break;
	}
	if(GetElement4() != NULL)
	{
		switch(GetMoveType())
		{
			case MOVE_LINE_RAPID:
			case MOVE_LINE:
			{
				((CLine*)GetElement4())->SwapPoint();
			}break;
			case MOVE_ARC_CW:
			case MOVE_ARC_CCW:
			{
				SetMoveType(GetMoveType() ^ 1);
				((CArc*)GetElement4())->SwapAngle();
			}break;
			case MOVE_LWPLINE:
			{
				((CLWPolyLine*)GetElement())->Reverse();
			}break;
			case MOVE_PLINE:
			{
				((CPolyLine*)GetElement())->Reverse();
			}break;
		}
	}
}

void CCl_Ele::ReverseProperty()
{
	int dir;
	dir = GetDiaCompensation();
	dir ^= 3;
	if(dir == 43) dir = CODE_DIR_COM_CANCEL;
		m_Property->G_Code[NO_ARR_DIA_COM] = dir;
	if(GetDirTaper() != CODE_DIR_TAPER_OFF)
	{
		double angle;
		angle = GetTaperAngle();
		angle = -angle;
		SetTaperAngle(angle);
	}
}

bool CCl_Ele::Extract(bool brepos)
{
	CCl_Ele * pCl;
	pCl = this;
	bool rt = true;
	CCl_Ele * pPre,*pNext;
	pPre = pCl->m_pReverse;
	pNext = pCl->m_pNext;

	while(pPre->GetCLType() != 0)
		pPre = pPre->m_pReverse;
	while(pNext->GetCLType() != 0)
		pNext = pNext->m_pNext;

	if(brepos == true)
	{
		CDPoint ptst;
		ptst = pPre->GetXYPoint();
		pNext->SetXYPoint(ptst,FALSE);
	}
	if(pNext)
		pNext->m_pReverse->m_pNext = NULL;
	pPre->m_pNext->m_pReverse = NULL;
	if(pPre == NULL)
		rt = false;
	else
	{
		pPre->m_pNext = pNext ;
		if(pNext)
			pNext->m_pReverse = pPre;
	}
	return rt;
}


void CCl_Ele::RemoveString()
{
	memset(m_Property->strMisc,0,sizeof(m_Property->strMisc));
	memset(m_Property->strCommand,0,sizeof(m_Property->strCommand));
}

CCl_Ele * CCl_Ele::RemovePause()
{
	BOOL rt = FALSE;
	CCl_Ele * pPre,*pNext;
	CDPoint pt;
	pt = GetXYPoint(FALSE);
	pPre = m_pReverse;
	pNext = m_pNext;
	if((pPre != NULL) && (pNext != NULL))
	{
		if(this->GetMoveType() == pNext->GetMoveType())
		{
			switch(this->GetMoveType())
			{
				case MOVE_LINE:
				{
					double a1,a2;
					a1 = this->GetAngle();
					a2 = pNext->GetAngle();
					if(fabs(a1-a2) < ZERO)
						rt = TRUE;
				}break;
				case MOVE_ARC_CW:
				case MOVE_ARC_CCW:
				{
					BOOL rt1,rt2;
					double r1,r2;
					CDPoint ptcen,ptcen2;
					r1 = this->GetRadius();
					r2 = pNext->GetRadius();
					if(fabs(r1-r2) < ZERO)
						rt1 = TRUE;
					ptcen = this->GetCenterPoint();
					ptcen2 = pNext->GetCenterPoint();
					if(ptcen.Length(ptcen2) < ZERO)
						rt2 = TRUE;
					rt = rt1 && rt2;
				}break;
			}
		}
		if(rt == TRUE)
		{
			pNext->SetXYPoint(pt,FALSE);
			if(GetElement4())
			{
				pt = GetXYPoint4(FALSE);
				pNext->SetXYPoint4(pt,FALSE);
			}
			pPre->m_pNext = m_pNext;
			pNext->m_pReverse = pPre;
			m_pReverse = NULL;
			m_pNext = NULL;
			delete this;
		}
		else
		{
			this->ClearMiscString(FALSE);
		}
	}
	return pNext;
}

void CCl_Ele::InsertPre(CCl_Ele * pPre,bool bEmpty)
{
	ASSERT(pPre);
	CDPoint ptst,ptend;
	ptend = pPre->GetXYPoint();
	ptst = pPre->GetXYPoint(FALSE);
	SetXYPoint(ptend,FALSE);
	this->m_pReverse->SetXYPoint(ptst,TRUE);
	if(m_pNext)
		m_pNext->SetXYPoint(ptend,FALSE);

	pPre->m_pNext = this;
	pPre->m_pReverse = this->m_pReverse;
	this->m_pReverse->m_pNext = pPre;
	this->m_pReverse = pPre;
}

void CCl_Ele::Insert(CCl_Ele * pNext,bool bEmpty)
{
	ASSERT(pNext);
	if(pNext->GetElement() == NULL)
	{
		pNext->m_pEle = new CLine();
		pNext->SetXYPoint(GetXYPoint(),FALSE);
		if(m_pNext)
			pNext->SetXYPoint(m_pNext->GetXYPoint(FALSE));
	}
	else
	{
		BOOL b4axis = FALSE;
		CDPoint ptst,ptend;
	  ptend = pNext->GetXYPoint();
		ptst = pNext->GetXYPoint(FALSE);
		SetXYPoint(ptst);
		if((GetElement4() != NULL) && (pNext->GetElement4() != NULL))
		{
			ptst = pNext->GetXYPoint4(FALSE);
			SetXYPoint4(ptst);
			b4axis = TRUE;
		}
		if(m_pNext)
		{
			m_pNext->SetXYPoint(ptend,FALSE);
			if((b4axis == TRUE) && (m_pNext->GetElement4() != NULL))
			{
				ptend = pNext->GetXYPoint4();
				m_pNext->SetXYPoint4(ptend,FALSE);
			}
		}
	}

	if(m_pNext == NULL)
	{
		m_pNext = pNext;
		pNext->m_pReverse = this;
	}
	else
	{
		pNext->m_pNext = m_pNext;
		m_pNext->m_pReverse = pNext;
		m_pNext = pNext;
		pNext->m_pReverse = this;
	}
}

CCl_Ele * CCl_Ele::InsertAt(CCl_Ele * pNext,int no)
{
	ASSERT(pNext);
/*
	else
	{
		CDPoint ptst,ptend;
	  ptend = pNext->GetXYPoint();
		ptst = pNext->GetXYPoint(FALSE);
		SetXYPoint(ptst);
		if(m_pNext)
			m_pNext->SetXYPoint(ptend,FALSE);
	}
*/

	if(m_pNext == NULL)
	{
		m_pNext = pNext;
		pNext->m_pReverse = this;
	}
	else
	{
		pNext->m_pNext = m_pNext;
		m_pNext->m_pReverse = pNext;
		m_pNext = pNext;
		pNext->m_pReverse = this;
	}
	return pNext;
}

double CCl_Ele::GetAngleArc(BOOL bForward)
{
	double ang;
	if(GetMoveType() == MOVE_ARC_CCW)
	{
		if(bForward)
			ang = GetElement()->GetAngle();
		else
			ang = GetElement()->GetAngle(TRUE);
	}
	else
	{
		if(bForward)
			ang = GetElement()->GetAngle(TRUE);
		else
			ang = GetElement()->GetAngle(FALSE);
	}
	return ang;
}

double CCl_Ele::GetAngle(BOOL bForward)
{
	double ang;
	ang = GetElement()->GetAngle(bForward);
	return ang;
}
double CCl_Ele::GetAngle4(BOOL bForward)
{
	double ang;
	ang = GetElement4()->GetAngle(bForward);
	return ang;
}
double CCl_Ele::GetAngle(BOOL bStart, CDPoint ptLast)
{
	double angPvs=0;
	if(bStart)
	{ 
		if(GetMoveType() == MOVE_LINE)
			angPvs = ptLast.Angle(GetXYPoint());
		else if(GetMoveType() == MOVE_ARC_CW)
		{
			angPvs = GetCenterPoint().Angle(ptLast);
			angPvs -= (PI / 2);
		}
		else if(GetMoveType() == MOVE_ARC_CCW)
		{
			angPvs = GetCenterPoint().Angle(ptLast);
			angPvs += (PI / 2);
		}
	}
	else
	{  // 끝점 각도
		if(GetMoveType() == MOVE_LINE)
			angPvs = GetXYPoint().Angle(ptLast);
		else if(GetMoveType() == MOVE_ARC_CW)
		{
			angPvs = GetCenterPoint().Angle(GetXYPoint());
			angPvs += (PI / 2);
		}
		else if(GetMoveType() == MOVE_ARC_CCW)
		{
			angPvs = GetCenterPoint().Angle(GetXYPoint());
			angPvs -= (PI / 2);
		}
	}

  if(angPvs < 0) 
		angPvs += ( 2 * PI);
  else if(angPvs > (PI+PI)) 
		angPvs -= ( 2 * PI);
	return angPvs;
}

double CCl_Ele::GetPreviouseEleAngle(CDPoint ptLast)
{
	double angPvs=0;
	if(GetMoveType() == MOVE_LINE)
		angPvs = GetAngle();
//		angPvs = ptLast.Angle(GetXYPoint());
	else if(GetMoveType() == MOVE_ARC_CW)
	{
		angPvs = GetCenterPoint().Angle(ptLast);
		angPvs -= (PI / 2);
	}
	else if(GetMoveType() == MOVE_ARC_CCW)
	{
		angPvs = GetCenterPoint().Angle(ptLast);
		angPvs += (PI / 2);
	}
  if(angPvs < 0) 
		angPvs += ( 2 * PI);
  else if(angPvs > (PI+PI)) 
		angPvs -= ( 2 * PI);
	return angPvs;
}

double CCl_Ele::GetArcAngle(CDPoint ptLast,int nAxis)
{
	double a1,a2,ang;
	if(nAxis == AXIS_2)
	{
		a1 = GetCenterPoint().Angle(ptLast);
		a2 = GetCenterPoint().Angle(GetXYPoint());
	}
	else
	{
		a1 = GetCenterPoint4().Angle(ptLast);
		a2 = GetCenterPoint4().Angle(GetXYPoint4());
	}

	if(GetMoveType() == MOVE_ARC_CCW)
		ang	= a2 - a1;
	else
		ang	= a1 - a2;

  if(ang < 0.0)
		ang = ang + PI + PI;

	return ang;
}



double CCl_Ele::GetBetweenAngle(CCl_Ele * pElenext)
{
	double angPre,angNext;
	switch(GetMoveType())
	{
		case MOVE_LINE: 
			angPre = GetAngle(TRUE);
			break;
		case MOVE_ARC_CW:
		{
			angPre = GetAngle(FALSE);
			angPre -= PI_HARF;
		}break;
		case MOVE_ARC_CCW:
		{
			angPre = GetAngle(FALSE);
			angPre += PI_HARF;
		}break;
		case MOVE_LWPLINE:
		{
			angPre = GetAngle(FALSE);
		}break;
	}
	if(fabs(angPre - (PI + PI)) < 1.e-10)
		angPre = 0;

	switch(pElenext->GetMoveType())
	{
		case MOVE_LINE: 
			angNext = pElenext->GetAngle(TRUE);
			break;
		case MOVE_ARC_CW:
		{
			angNext = pElenext->GetAngle(TRUE);
			angNext -= PI_HARF;
		}break;
		case MOVE_ARC_CCW:
		{
			angNext = pElenext->GetAngle(TRUE);
			angNext += PI_HARF;
		}break;
		case MOVE_LWPLINE:
		{
			angNext = pElenext->GetAngle(TRUE);
		}break;
	}
	if(fabs(angNext - (PI + PI)) < 1.e-10)
		angNext = 0;

//	angPre = GetPreviouseEleAngle(GetXYPoint());
//	angNext = pElenext->GetPreviouseEleAngle(GetXYPoint());

	double ang = BetweenAngWire(angPre,angNext);
	return ang;
}

bool CCl_Ele::IsStartPoint(CDPoint pt)
{
	bool rt = true;
	CDPoint pts,pte;
	pts = GetPoint(TRUE);
	pte = GetPoint(FALSE);
	if(pt.Length(pte) < pt.Length(pts))
		rt = false;
	return rt;
}

CDPoint CCl_Ele::GetNearPoint(CDPoint pt)
{
	CDPoint pts,pte;
	pts = GetPoint(TRUE);
	pte = GetPoint(FALSE);
	if(pt.Length(pte) < pt.Length(pts))
		return pte;
	return pts;
}

CDPoint CCl_Ele::GetPoint(BOOL bStart)
{
	return GetElement()->GetPoint(bStart);
}

bool CCl_Ele::IsGetPoint(BOOL bDirForward,CDPoint ptLast,double & lng, CDPoint & ptOn)
{
	double tlng;
	tlng = GetLength(ptLast,bDirForward^1);
	
	if(lng < tlng)
	{
		ptOn = GetPoint(ptLast,lng,bDirForward);
		return true;
	}
	lng -=  tlng;
	if(bDirForward == TRUE)
		ptOn = GetXYPoint();
	else
		ptOn = GetXYPoint(FALSE);
	return false;
}

BOOL CCl_Ele::GetSearchPoint(CDPoint ptLast,double lng, BOOL bDirForward)
{
	BOOL rt=TRUE;
	return rt;
}

CDPoint CCl_Ele::GetPoint4(CDPoint ptLast,double lng, BOOL bDirForward)
{
	CDPoint pt;
	if(m_pEle4Axis)
		pt = GetPoint(m_pEle4Axis,ptLast,lng,bDirForward);
	return pt;
}

CDPoint CCl_Ele::GetPoint(CDPoint ptLast,double lng, BOOL bDirForward)
{
	return GetPoint(m_pEle,ptLast,lng,bDirForward);
}

CDPoint CCl_Ele::GetPoint(CDraw * pEle,CDPoint ptLast,double lng, BOOL bDirForward)
{
	CDPoint pt;
	double ang;
	if(bDirForward == TRUE)
	{ 
		switch(GetMoveType())
		{
			case MOVE_LINE:
			case MOVE_LINE_RAPID:
			{  // 직선으로 이동한다.
				ang = pEle->GetAngle(TRUE);
				pt.x = ptLast.x + cos(ang) * lng;
				pt.y = ptLast.y + sin(ang) * lng;
			}break;
			case MOVE_ARC_CCW:
			{  // 반 시계 방향으로 이동한다.
				double vec;
				vec = GetCenterPoint().Angle(ptLast);
				ang = (fabs(lng) / GetRadius()) + vec;
				pt = GetCenterPoint().Rotate(ang,GetRadius());
			}break;
			case MOVE_ARC_CW:
			{  // 시계 방향으로 이동한다.
				double vec;
				vec = GetCenterPoint().Angle(ptLast);
				ang = vec - (fabs(lng) / GetRadius());
				pt = GetCenterPoint().Rotate(ang,GetRadius());
			}break;
			case MOVE_LWPLINE:
			{
					pt = ((CLWPolyLine*)pEle)->GetPointLength(lng,bDirForward);
			}break;
		}
	}
	else
	{
		switch(GetMoveType())
		{
			case MOVE_LINE:
			case MOVE_LINE_RAPID:
			{  // 직선으로 이동한다.
				ang = pEle->GetAngle(FALSE);
				pt.x = ptLast.x + cos(ang) * lng;
				pt.y = ptLast.y + sin(ang) * lng;
			}break;
			case MOVE_ARC_CCW:
			{  // 반 시계 방향으로 이동한다.
				double vec;
				vec = GetCenterPoint().Angle(ptLast);
				ang = vec - (lng / GetRadius());
				pt = GetCenterPoint().Rotate(ang,GetRadius());
			}break;
			case MOVE_ARC_CW:
			{  // 시계 방향으로 이동한다.
				double vec;
				vec = GetCenterPoint().Angle(ptLast);
				ang = vec + (fabs(lng) / GetRadius());
				pt = GetCenterPoint().Rotate(ang,GetRadius());
			}break;
			case MOVE_LWPLINE:
			{
				pt = ((CLWPolyLine*)pEle)->GetPointLength(lng,bDirForward);
			}break;
		}
	}
#ifdef _DEBUG
pt.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
	return pt;
}

double CCl_Ele::GetLengthOn(CDPoint pt)
{
	return m_pEle->GetLength(pt);
}

double CCl_Ele::GetLength(CDPoint pt,BOOL bStart)
{
	double lng;
	if((GetMoveType() == MOVE_ARC_CW) || (GetMoveType() == MOVE_ARC_CCW))
	{
//		bStart ^= bStart;
		lng = m_pEle->GetPoint(bStart).Length(pt);
		lng = ((CArc*)m_pEle)->GetLength(bStart,pt);
	}
	else
		lng = m_pEle->GetPoint(bStart).Length(pt);
	return lng;
}

double CCl_Ele::GetLength4(CDPoint pt,BOOL bStart)
{
	double lng;
	if((GetMoveType4() == MOVE_ARC_CW) || (GetMoveType4() == MOVE_ARC_CCW))
	{
//		bStart ^= bStart;
		lng = m_pEle4Axis->GetPoint(bStart).Length(pt);
		lng = ((CArc*)m_pEle4Axis)->GetLength(bStart,pt);
	}
	else
		lng = m_pEle4Axis->GetPoint(bStart).Length(pt);
	return lng;
}

BOOL CCl_Ele::Str2Condition(LPTSTR strWrite)
{
	BOOL rt = TRUE;
/*
	int mode = 0;  // 0=문자 1=숫자 2=숫자진행중 3=space
	CString strData,strTemp;
	strData.Empty();
	if(strWrite != NULL)
		strTemp = strWrite;
	else
		strTemp = m_Property->strMisc[0];
	TCHAR * token;
	int cnt;
	token = _tcschr( m_Property->strMisc[0], 'S'); 

	for (int i = 0; i < strTemp.GetLength() ; i++) 
	{
    CString sChar =strTemp.Mid(0, 1);
		switch(mode)
		{
			case 0:
			{
		    if(sChar.FindOneOf(_T("/")) == 0)
					strData += sChar;
				else if(sChar.FindOneOf(_T("(")) == 0)
				{
					mode = 3;
					strData += sChar;
				}
				else if(sChar.FindOneOf(_T("N")) == 0)
				{
					mode = 1;
					strData += sChar;
				}
		    else if(sChar.FindOneOf(_T("-+1234567890. ")) < 0)
				{
					mode = 1;
					strData += sChar;
				}
			}break;
			case 1:
			{
		    if(sChar.FindOneOf(_T("-+1234567890")) >= 0)
				{
					mode = 2;
				}
				strData += sChar;
			}break;
			case 2:
			{
		    if(sChar.FindOneOf(_T(".1234567890")) >= 0)
				{
					mode = 2;
					strData += sChar;
				}
				else if(sChar.FindOneOf(_T(" ")) >= 0)
				{
					mode = 0;
					strData += sChar;
				}
				else
				{//명령어
					strData = strData + _T(" ") + sChar;
					mode = 1;
				}
			}break;
			case 3:
			{
				strData += sChar;
		    if(sChar.FindOneOf(_T(")")) >= 0)
					mode = 0;
			}break;
		}
	}
*/
	return rt;
}

void CCl_Ele::PrintMessageTrace_Alone(HWND hwnd,CDPoint * ptOrg,BOOL bEntity)
{
	CString str;
	double x1,y1,x2,y2,x3,y3;
	x1 = y1 = x2 = y2 = x3 = y3 = 0.;
/*	if(GetPre())
	{
		x1 = GetPre()->GetXYPoint().x;
		y1 = GetPre()->GetXYPoint().y;
	}
*/
	x1 = GetElement()->GetPoint().x;
	y1 = GetElement()->GetPoint().y;
	x2 = GetXYPoint().x;
	y2 = GetXYPoint().y;
	str.Format(_T("G%d X%0.3f Y%0.3f dx = %0.3f dy = %0.3f"),GetMoveType(),x2,y2,x2-x1,y2-y1);
	::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
	str.ReleaseBuffer();
}

void CCl_Ele::PrintMessageTrace(HWND hwnd,CDPoint * ptOrg,BOOL bEntity)
{
	CString str;
	double x1,y1,x2,y2,x3,y3;
	x1 = y1 = x2 = y2 = x3 = y3 = 0.;
	if(GetPre())
	{
		x1 = GetPre()->GetXYPoint().x;
		y1 = GetPre()->GetXYPoint().y;
		str.Format(_T("\r\nG%d X%0.3f Y%0.3f"),GetPre()->GetMoveType(),x1,y1);
		::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
		str.ReleaseBuffer();
	}
	x2 = GetXYPoint().x;
	y2 = GetXYPoint().y;
	str.Format(_T("G%d X%0.3f Y%0.3f dx = %0.3f dy = %0.3f"),GetMoveType(),x2,y2,x2-x1,y2-y1);
	::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
	str.ReleaseBuffer();
	if(GetNext())
	{
		x3 = GetNext()->GetXYPoint().x;
		y3 = GetNext()->GetXYPoint().y;
		str.Format(_T("G%d X%0.3f Y%0.3f dx = %0.3f dy = %0.3f"),GetNext()->GetMoveType(),x3,y3,x3-x2,y3-y2);
		::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
		str.ReleaseBuffer();
	}
}

void CCl_Ele::GetInforPrintMessage(HWND hwnd,CDPoint * ptOrg,BOOL bEntity)
{
	CString str,str1,strTemp;
	str.Format(_T("<== Information of element ==>"));
//	::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
	str1 = str;
	str.Format(_T("G%d G0%d Taper=%d Angle=%0.3f Type = %d Misc = %s"),GetDiaCompensation(),GetMoveType(),
		GetDirTaper(),GetTaperAngle(),GetCLType(),GetMiscString(0));
	str1 += _T("\r\n")+str;
	::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
	double off = GetOffClearance(0);
	strTemp = GetCommendString(0);
	if(strTemp.GetLength() > 0)
		str.Format(_T("Off(%d)=%0.3f Ele=%0.3f Feed=%0.3f <%s>"),(int)GetDiaAddress(0),off,GetEDMCondition(0),GetFeedrate(0),GetCommendString(0));
	else
		str.Format(_T("Off(%d)=%0.3f Ele=%0.3f Feed=%0.3f"),(int)GetDiaAddress(0),off,GetEDMCondition(0),GetFeedrate(0));
	::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
	str.ReleaseBuffer();
//	str1 += _T("\r\n")+str;
	if(bEntity)
		str = GetElement()->PrintMessage(hwnd,ptOrg);
//	str1 += _T("\r\n")+str;
//	str.Format(_T("From(X%0.3f Y%0.3f)>>To(X%0.3f Y%0.3f)"),GetPoint().x,GetPoint().y,
//					GetPoint(FALSE).x,GetPoint(FALSE).y);
//	::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str1.GetBuffer());
}

CString CCl_Ele::PrintMessage(HWND hwnd,bool bshow)
{
	CString str,strShare,strAdd;
	strShare.Format(_T("G%d H%0.3f E%0.3f F%.3f G0%d G%d T%0.3f "),
		GetDiaCompensation(),GetDiaAddress(0),GetEDMCondition(0),GetFeedrate(0),
		GetMoveType(),GetDirTaper(),GetTaperAngle());
	switch(m_pEle->GetShapeType())
	{
/*		case ENT_POINT:
		case ENT_LINE:
		{
			str.Format(_T("X%0.3f Y%0.3f<Ele Sp(X%0.3f Y%0.3f)->Ep(X%0.3f Y%0.3f)>")
				,GetXYPoint().x,GetXYPoint().y,GetXYPoint(FALSE).x,GetXYPoint(FALSE).y,
				GetXYPoint().x,GetXYPoint().y);
		}break;
*/
		case ENT_ARC:
		{
			strAdd.Format(_T(" Arc = R%0.3f CX%0.3f CY%0.3f"),
			GetRadius(),
			m_pEle->GetCenterPoint().x,m_pEle->GetCenterPoint().y);
		}break;
	}
	str.Format(_T("X%0.3f Y%0.3f<Ele Sp(X%0.3f Y%0.3f)->Ep(X%0.3f Y%0.3f) Misc=%s> cmd=%s")
		,GetXYPoint().x,GetXYPoint().y,GetXYPoint(FALSE).x,GetXYPoint(FALSE).y,
		GetXYPoint().x,GetXYPoint().y,GetMiscString(),GetCommendString());

	str = strShare  + str + strAdd;
	CString szTemp;
	if((IsPause() & STR_STOP_PAUSE) > 0)
	{
		szTemp = _T("PS");
		str += szTemp;
	}
	else if((IsPause() & STR_STOP_RETRACT) > 0)
	{
		szTemp = _T("STP");
		str += szTemp;
	}

	if((IsPause() & STR_WIRE_THREAD) > 0)
	{
		szTemp = _T("THD");
		str += szTemp;
	}
	else if((IsPause() & STR_WIRE_BREAK) > 0)
	{
		szTemp = _T("BRK");
		str += szTemp;
	}

	if(GetApproachType())
		str += _T("<<<<DiaCom>>>>");
	if(bshow)
		::SendMessage(hwnd,WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)str.GetBuffer());
	return str;
}

double CCl_Ele::GetRadius(int nAxis)
{
	double rad;
	if(nAxis == AXIS_2)
		rad = GetElement()->GetRadius();
	else
		rad = GetElement4()->GetRadius();
	return rad;
}

double CCl_Ele::GetRadius4()
{
	return GetRadius(AXIS_4);
}

void CCl_Ele::SetRadius(double rad,int nAxis)
{
	if(nAxis == AXIS_2)
	{
		if(GetElement()->GetShapeType() == ENT_ARC)
			((CArc*)GetElement())->SetRadius(rad);
	}
	else
	{
		if(GetElement4()->GetShapeType() == ENT_ARC)
			((CArc*)GetElement4())->SetRadius(rad);
	}
}

double CCl_Ele::GetTolerance(int b2axis,double tol)
{
	double lng;
	if(b2axis == AXIS_2)
		lng = g_GetTolerance(GetElement()->GetRadius(),tol);
	else
		lng = g_GetTolerance(GetElement4()->GetRadius(),tol);
	return lng;
}

void CCl_Ele::Add4Axis(CDPoint pt1,CDPoint pt2)
{
	m_pEle4Axis = new CLine(pt1,pt2);
	SetMoveType4(MOVE_LINE);
}

void CCl_Ele::Add4Axis(CDPoint pt1)
{
	m_pEle4Axis = new CLinePoint(pt1);
	SetMoveType4(MOVE_LINE_RAPID);
}

void CCl_Ele::Add4Axis(CCl_Ele * pEle,double tol)
{
/*
	if(GetElement()->GetShapeType() == pEle->GetElement()->GetShapeType())
		m_pEle4Axis = pEle->GetElement();
	else
	{
		double step,lng,rad,ang;
		if(GetElement()->GetShapeType() == ENT_ARC)
		{
			rad = GetElement()->GetRadius();
			lng = GetElement()->GetLength();
			ang = g_GetTolerance(rad,tol);
			step = rad * ang;
		}
		else
		{
			rad = pEle->GetElement()->GetRadius();
			lng = pEle->GetElement()->GetLength();
			ang = g_GetTolerance(rad,tol);
			step = rad * ang;
		}
		m_pEle4Axis = pEle->GetElement();
	}
*/
	m_pEle4Axis = pEle->GetElement();
	SetMoveType4(pEle->GetMoveType());
	pEle->SetElement(NULL);
}

void CCl_Ele::SetCenterPoint(CDPoint pts,CDPoint pte)
{
	if(m_pEle->GetShapeType() == ENT_ARC)
	{
		int i;
		CDPoint pt1,pt2,ptCen;
		ptCen = GetCenterPoint();
		i=GetElement()->IntSC2C(pts,GetRadius(),pt2,GetRadius(),pt1,pt2);
		if(ptCen.Length(pt1) < ptCen.Length(pt2))
			m_pEle->SetOriginPoint(pt1);
		else
			m_pEle->SetOriginPoint(pt2);
	}
}

void CCl_Ele::Set_Z_Position(double z)
{
	GetElement()->Set_Z_Position(z);
}

void CCl_Ele::SetXYPoint(CDPoint pt,BOOL bTail)
{
	if(bTail)
	 m_pEle->SetPoint(pt,FALSE);
	else
	 m_pEle->SetPoint(pt);
}

void CCl_Ele::SetXYPoint(REALPOINT * pt,BOOL bTail)
{
	CDPoint pt1;
	pt1.x = pt->x;
	pt1.y = pt->y;
	pt1.z = pt->z;
	if(bTail)
	 m_pEle->SetPoint(pt1,FALSE);
	else
	 m_pEle->SetPoint(pt1);
}

void CCl_Ele::SetXYPoint4(CDPoint pt,BOOL bTail)
{
	if(bTail)
		 m_pEle4Axis->SetPoint(pt,FALSE);
	else
		 m_pEle4Axis->SetPoint(pt);
}

void CCl_Ele::SetXYPoint4(REALPOINT * pt,BOOL bTail)
{
	CDPoint pt1;
	pt1.x = pt->x;
	pt1.y = pt->y;
	pt1.z = pt->z;
	if(bTail)
		 m_pEle4Axis->SetPoint(pt1,FALSE);
	else
		 m_pEle4Axis->SetPoint(pt1);
}


void CCl_Ele::ClearMiscString(BOOL bAll)
{
	memset(m_Property->strMisc,0,sizeof(TCHAR) * MAX_MACHINE_NO * SIZE_DOUBLE_CHAR);
	if(bAll)
		memset(m_Property->strCommand,0,sizeof(TCHAR) * MAX_MACHINE_NO * SIZE_DOUBLE_CHAR);
}

UINT CCl_Ele::GetSize()
{
	int cnt = 0;
	CCl_Ele * pEle;
	pEle = this;
	while(pEle)
	{
		cnt++;
		pEle = pEle->GetNext();
	}
	return cnt;
}

CCl_Ele * CCl_Ele::AddCircle(double rad,double ang,bool bFront)
{
	if(rad == 0) return NULL;
	if(ang == -1)
	{
		ang = GetAngle();
	}
	if(bFront)
		this->SetCLType(INSERT_FRONT_HOLE);
	else
		this->SetCLType(INSERT_BACK_HOLE);

	CCl_Ele * pEle,* pAdd;
	CDraw * pDraw;
	CDPoint pt;
	pt = GetXYPoint().Rotate(ang,rad);
	pDraw = new CLine(GetXYPoint(),pt);
//	pDrawuv = new CLine(GetXYPoint(),pt);
	pEle = new CCl_Ele();
	pEle->SetElement(pDraw);
	pEle->SetProperty(this,MODE_PROPERTY_BOTH_CLEAR_STR);
	if(bFront)
	{
		pEle->SetCLType(INSERT_FRONT_HOLE);
//		pEle->SetPause(STR_WIRE_THREAD);
	}
	else
		pEle->SetCLType(INSERT_BACK_HOLE);
	pEle->SetMoveCode(MOVE_LINE);
	pAdd = pEle;
	this->Insert(pEle);

	pDraw = new CArc(GetXYPoint(),rad,ang,ang+PI);
	pEle = new CCl_Ele();
	pEle->SetElement(pDraw);
	pEle->SetProperty(this,MODE_PROPERTY_BOTH_CLEAR_STR);
	if(bFront)
		pEle->SetCLType(INSERT_FRONT_HOLE);
	else
		pEle->SetCLType(INSERT_BACK_HOLE);
	pAdd->Insert(pEle);
	pAdd = pEle;

	pDraw = new CArc(GetXYPoint(),rad,ang+PI,ang);
	pEle = new CCl_Ele();
	pEle->SetElement(pDraw);
	pEle->SetProperty(this,MODE_PROPERTY_BOTH_CLEAR_STR);
	if(bFront)
		pEle->SetCLType(INSERT_FRONT_HOLE);
	else
		pEle->SetCLType(INSERT_BACK_HOLE);
	pAdd->Insert(pEle);
	pAdd = pEle;

	pDraw = new CLine(pt,GetXYPoint());
	pEle = new CCl_Ele();
	pEle->SetElement(pDraw);
	pEle->SetProperty(this,MODE_PROPERTY_BOTH_CLEAR_STR);
	if(bFront)
		pEle->SetCLType(INSERT_FRONT_HOLE);
	else
		pEle->SetCLType(INSERT_BACK_HOLE);
	pEle->SetMoveCode(MOVE_LINE);
	pAdd->Insert(pEle);
	pAdd = pEle;

	return pAdd;
}

CCl_Ele * CCl_Ele::AddCircle4(double rad,double ang,bool bFront)
{
	if(rad == 0) return NULL;
	if(ang == -1)
	{
		ang = GetAngle();
	}
	if(bFront)
		this->SetCLType(INSERT_FRONT_HOLE);
	else
		this->SetCLType(INSERT_BACK_HOLE);

	CCl_Ele * pEle,* pAdd;
	CDraw * pDraw,* pDrawuv;
	CDPoint pt;
	pt = GetXYPoint().Rotate(ang,rad);
	pDraw = new CLine(GetXYPoint(),pt);
//	pDrawuv = new CLine(GetXYPoint(),pt);
	pDrawuv = pDraw->CreateEle();
	pEle = new CCl_Ele();
	pEle->SetElement(pDraw);
	pEle->SetElement4(pDrawuv);
	pEle->SetProperty(this,MODE_PROPERTY_BOTH_CLEAR_STR);
	if(bFront)
	{
		pEle->SetCLType(INSERT_FRONT_HOLE);
//		pEle->SetPause(STR_WIRE_THREAD);
	}
	else
		pEle->SetCLType(INSERT_BACK_HOLE);
	pEle->SetMoveCode(MOVE_LINE);
	pAdd = pEle;
	this->Insert(pEle);

	pDraw = new CArc(GetXYPoint(),rad,ang,ang+PI);
	pDrawuv = pDraw->CreateEle();
	pEle = new CCl_Ele();
	pEle->SetElement(pDraw);
	pEle->SetElement4(pDrawuv);
	pEle->SetProperty(this,MODE_PROPERTY_BOTH_CLEAR_STR);
	if(bFront)
		pEle->SetCLType(INSERT_FRONT_HOLE);
	else
		pEle->SetCLType(INSERT_BACK_HOLE);
	pAdd->Insert(pEle);
	pAdd = pEle;

	pDraw = new CArc(GetXYPoint(),rad,ang+PI,ang);
	pDrawuv = pDraw->CreateEle();
	pEle = new CCl_Ele();
	pEle->SetElement(pDraw);
	pEle->SetElement4(pDrawuv);
	pEle->SetProperty(this,MODE_PROPERTY_BOTH_CLEAR_STR);
	if(bFront)
		pEle->SetCLType(INSERT_FRONT_HOLE);
	else
		pEle->SetCLType(INSERT_BACK_HOLE);
	pAdd->Insert(pEle);
	pAdd = pEle;

	pDraw = new CLine(pt,GetXYPoint());
	pDrawuv = pDraw->CreateEle();
	pEle = new CCl_Ele();
	pEle->SetElement(pDraw);
	pEle->SetElement4(pDrawuv);
	pEle->SetProperty(this,MODE_PROPERTY_BOTH_CLEAR_STR);
	if(bFront)
		pEle->SetCLType(INSERT_FRONT_HOLE);
	else
		pEle->SetCLType(INSERT_BACK_HOLE);
	pEle->SetMoveCode(MOVE_LINE);
	pAdd->Insert(pEle);
	pAdd = pEle;

	return pAdd;
}

CCl_Ele * CCl_Ele::GetTail()
{
	CCl_Ele * pLast;
	pLast = this;
	while(pLast->m_pNext)
	{
		pLast = pLast->m_pNext;
	}
	return pLast;
}

CCl_Ele * CCl_Ele::GetRetract()
{
	CCl_Ele * pLast;
	pLast = this;
	while(pLast)
	{
		if(pLast->IsRetractType() == TRUE)
			break;
		pLast = pLast->m_pNext;
	}
	return pLast;
}

CCl_Ele * CCl_Ele::FindByLength(double lng,CDPoint & pt,BOOL bForward)
{
	CCl_Ele * pFind;
	pFind = this;
	double lnginc = 0;
	if(bForward)
	{
		while(pFind)
		{
			lnginc =  pFind->GetLength();
			if(lnginc >= lng)
			{
				pt = pFind->GetExtendPoint(lng,pFind->GetXYPoint(FALSE),TRUE);
				break;
			}
			lng -= lnginc;
			pFind = pFind->m_pNext;
		}
	}
	else
	{
		while(pFind)
		{
			lnginc =  pFind->GetLength();
			if(lnginc >= lng)
			{
				pt = pFind->GetExtendPoint(lng,pFind->GetXYPoint(),FALSE);
				break;
			}
			lng -= lnginc;
			pFind = pFind->m_pReverse;
		}
	}
	return pFind;
}

BOOL CCl_Ele::IsElement_4Axis()
{
	BOOL rt = FALSE;
	if(m_pEle4Axis)
		rt = TRUE;
	return rt;
}

CDPoint CCl_Ele::GetXYPoint4(BOOL bTail)
{
	CDPoint pt;
	if(m_pEle4Axis)
	{
		if(bTail)
				pt = m_pEle4Axis->GetPoint(FALSE);
		else
				pt = m_pEle4Axis->GetPoint(TRUE);
	}
	return pt;
}

CDPoint CCl_Ele::GetXYPoint(BOOL bTail)
{
	CDPoint pt;
	if(bTail)
			pt = m_pEle->GetPoint(FALSE);
	else
			pt = m_pEle->GetPoint(TRUE);
	return pt;
}

CDPoint CCl_Ele::GetPointLength(double lng,BOOL bstart,int axis)
{
	CDPoint pt;
	if(axis == AXIS_2)
	{
		switch(GetMoveType())
		{
			case MOVE_ARC_CW:
			case MOVE_ARC_CCW:
			case MOVE_LINE:
			case MOVE_LINE_RAPID:
			{
				pt = m_pEle->GetPointLength(lng,bstart);
			}break;
			default:
				pt.x = 0;
				pt.y = 0;
		}
	}
	else
	{
		switch(GetMoveType4())
		{
			case MOVE_ARC_CW:
			case MOVE_ARC_CCW:
			case MOVE_LINE:
			case MOVE_LINE_RAPID:
			{
				pt = m_pEle4Axis->GetPointLength(lng,bstart);
			}break;
			default:
				pt.x = 0;
				pt.y = 0;
		}
	}
	return pt;
}

bool CCl_Ele::Is4Axis()
{
	return m_Property->G_Code[NO_ARR_4AXIS] == 1 ? true : false;
//	return m_pEle4Axis == NULL ? false : true;
}
void CCl_Ele::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{  // storing code
		ar.Write(m_Property,sizeof(CLSTYLE));
//		ar << m_strComment;
//		ar << m_strMisc;
		ar << m_pEle->GetShapeType();
		m_pEle->Serialize(ar);
		if(Is4Axis() == true)
		{
			ar << m_pEle4Axis->GetShapeType();
			m_pEle4Axis->Serialize(ar);
		}
/*		if(m_pEleXY)
		{
			ar << m_pEleXY->m_type;
			m_pEleXY->Serialize(ar);
		}
		else
			ar << ENT_NONE;
		if(m_pEleUV)
		{
			ar << m_pEleUV->m_type;
			m_pEleUV->Serialize(ar);
		}
		else
			ar << ENT_NONE;
*/
	}
	else
	{
		// TODO: add loading code here
		ar.Read(m_Property,sizeof(CLSTYLE));
//		ar >> m_strComment;
//		ar >> m_strMisc;

		int type;
		ar >> type;
		switch(type)
		{
			case ENT_LINE:
			{
				m_pEle = new CLine();;
				m_pEle->Serialize(ar);
			}	break;
			case ENT_POINT:
			{
				m_pEle = new CLinePoint();
				m_pEle->Serialize(ar);
			}	break;
			case ENT_ARC:
			{
				m_pEle = new CArc();;
				m_pEle->Serialize(ar);
			}break;
			case ENT_POLYLINE:
			{
				m_pEle = new CPolyLine();
				m_pEle->Serialize(ar);
			}break;
			case ENT_LWPOLYLINE:
			{
				m_pEle = new CLWPolyLine();
				m_pEle->Serialize(ar);
			}break;
		}
		if(Is4Axis() == true)
		{
			ar >> type;
			switch(type)
			{
				case ENT_LINE:
				{
					m_pEle4Axis = new CLine();;
					m_pEle4Axis->Serialize(ar);
				}	break;
				case ENT_POINT:
				{
					m_pEle4Axis = new CLinePoint();
					m_pEle4Axis->Serialize(ar);
				}	break;
				case ENT_ARC:
				{
					m_pEle4Axis = new CArc();;
					m_pEle4Axis->Serialize(ar);
				}break;
				case ENT_POLYLINE:
				{
					m_pEle4Axis = new CPolyLine();
					m_pEle4Axis->Serialize(ar);
				}break;
				case ENT_LWPOLYLINE:
				{
					m_pEle4Axis = new CLWPolyLine();
					m_pEle4Axis->Serialize(ar);
				}break;
			}
		}
	}
}

void CCl_Ele::PlotArrow(VIEW * pView, HDC hdc,COLORREF col,CDPoint * pts,CDPoint * pte)
{
	CDPoint pt = GetElement()->GetPoint(FALSE);
	double ang;
	switch(GetMoveType())
	{
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
 			ang = ((CArc*)GetElement())->GetAngleEnd();
			if(GetMoveType() == MOVE_ARC_CCW)
				ang += PI_HARF;
			else
				ang -= PI_HARF;
			glPushMatrix();
				glTranslated(pt.x,pt.y,pt.z);
				glRotated(ang*PI_DEG,0,0,1);		//haven,t yet found out any other method
				glScaled(1/pView->ArrowSize,1/pView->ArrowSize,1.0f);
//				glScaled(2/pView->ZoomLevel,2/pView->ZoomLevel,1.0f);

			glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(-0.5,0.12,0);
				glVertex3d(0,0,0);
				glVertex3d(-0.5,-0.12,0);
			glEnd();

			glPopMatrix();
		}break;
		case MOVE_LINE:
			ang = ((CLine*)GetElement())->GetAngle(TRUE);
			glPushMatrix();
				glTranslated(pt.x,pt.y,pt.z);
				glRotated(ang*PI_DEG,0,0,1);		//haven,t yet found out any other method
				glScaled(1/pView->ArrowSize,1/pView->ArrowSize,1.0f);

			glBegin(GL_LINE_STRIP);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(-0.5,0.12,0);
				glVertex3d(0,0,0);
				glVertex3d(-0.5,-0.12,0);
			glEnd();

			glPopMatrix();
		break; 
	}
}

void CCl_Ele::PlotUVLine(VIEW * pView, HDC hdc,COLORREF col,CDPoint * pts,CDPoint * pte)
{
	CDPoint ptCen = pte->Real2Screen(pView);
	CDPoint pt11,pt12;
	pt11.x = pView->WindowRight-MARGIN_CLIPPER;
	pt11.y = MARGIN_CLIPPER;
	pt12.x = MARGIN_CLIPPER;
	pt12.y = pView->WindowBottom-MARGIN_CLIPPER;
	if(m_pEle->RectIn(pt11,pt12,ptCen))
	{
		CDPoint pt1 = pts->Real2Screen(pView);
		CDPoint pt2 = pte->Real2Screen(pView);
		HPEN hpen,hOldPen;
		CPen pen = CPen(PS_SOLID, 1, col);
		hpen = (HPEN)pen;
		hOldPen = (HPEN)SelectObject(hdc,hpen);
		SetROP2(hdc,R2_COPYPEN);
		MoveToEx(hdc,(int)floor(pt1.x),(int)floor(pt1.y),NULL);
		LineTo(hdc,(int)floor(pt2.x),(int)floor(pt2.y));
		SelectObject(hdc,hOldPen);
		DeleteObject(hpen);
	}
}

CCl_Ele * CCl_Ele::Put(CDPoint pt,CDPoint pt4,BOOL bStart,BOOL bLine,int axis)
{
	CCl_Ele * pIns = new CCl_Ele(this);
	if(bLine)
	{
		if((pIns->GetMoveType() == MOVE_ARC_CW) ||(pIns->GetMoveType() == MOVE_ARC_CCW))
		{

			CDraw * pDraw;
			if(bStart == TRUE)
			{
				CDPoint pte = pIns->GetXYPoint(FALSE);
				pDraw = new CLine(pte,pt);
				SetElement(pDraw);
				pIns->SetXYPoint(pt,FALSE);
//			SetXYPoint(pt,FALSE);
			}
			else
			{
				CDPoint pte = pIns->GetXYPoint();
				pDraw = new CLine(pt,pte);
				pIns->SetElement(pDraw);
				SetXYPoint(pte,TRUE);
			}
			Insert(pIns);
			return pIns;
		}
	}
	pIns->SetXYPoint(pt,FALSE);
	if(axis == AXIS_4)
		pIns->SetXYPoint4(pt4,FALSE);
	Insert(pIns);
	return pIns;
}


CCl_Ele * CCl_Ele::Put(double lng,BOOL bStart,BOOL bLine,int axis)
{
	if(lng == 0) return NULL;
	CDPoint pt,pt4;
	if(bStart)
		pt = GetPoint(GetXYPoint(FALSE),lng,TRUE);
	else
		pt = GetPoint(GetXYPoint(),lng,FALSE);
	if(axis == AXIS_4)
	{
		if(bStart)
			pt4 = GetPoint4(GetXYPoint4(FALSE),lng,TRUE);
		else
			pt4 = GetPoint4(GetXYPoint4(),lng,FALSE);
	}
	return Put(pt,pt4,bStart,bLine,axis);
}

void CCl_Ele::Repleace(CDPoint pt,BOOL bStart,int axis)
{
	if(axis == AXIS_2)
	{
		if(bStart)
		{
			SetXYPoint(pt,FALSE);
			if(m_pReverse)
				m_pReverse->SetXYPoint(pt);
		}
		else
		{
			SetXYPoint(pt);
			if(m_pNext)
				m_pNext->SetXYPoint(pt,FALSE);
		}
	}
	else if(axis == AXIS_4)
	{
		if(bStart)
		{
			SetXYPoint4(pt,FALSE);
			if(m_pReverse)
				m_pReverse->SetXYPoint4(pt);
		}
		else
		{
			SetXYPoint4(pt);
			if(m_pNext)
				m_pNext->SetXYPoint4(pt,FALSE);
		}
	}
}

void CCl_Ele::RepleaceOne(CDPoint pt,BOOL bStart,int axis)
{
	if(axis == AXIS_2)
	{
		if(bStart)
			SetXYPoint(pt,FALSE);
		else
			SetXYPoint(pt);
	}
	else if(axis == AXIS_4)
	{
		if(bStart)
			SetXYPoint4(pt,FALSE);
		else
			SetXYPoint4(pt);
	}
}

bool CCl_Ele::Offset(double lng,CDPoint & pts,CDPoint & pte)
{
	bool rt = true;
	if(lng == 0) return false;
	switch(GetMoveType())
	{
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
		}break;
		case MOVE_LINE:
		case MOVE_LINE_RAPID:
		{
			CLine off;
			double ang = GetAngle();
			CDPoint pt;
			if(GetDiaCompensation() == CODE_DIR_COM_LEFT)
				pt = GetXYPoint().Rotate(ang+(PI/2),lng);
			else if(GetDiaCompensation() == CODE_DIR_COM_RIGHT)
				pt = GetXYPoint().Rotate(ang-(PI/2),lng);
			else
				rt = false;
		((CLine*)GetElement())->Offset(pt,lng,off);
		pts = off.GetPoint();
		pte = off.GetPoint(FALSE);
		}break;
	}
	return rt;
}


bool CCl_Ele::Offset4(double lng,CDPoint & pts,CDPoint & pte)
{
	bool rt = true;
	if(lng == 0) return false;
	switch(GetMoveType4())
	{
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
		}break;
		case MOVE_LINE:
		case MOVE_LINE_RAPID:
		{
			CLine off;
			double ang = GetAngle();
			CDPoint pt;
			if(GetDiaCompensation() == CODE_DIR_COM_LEFT)
				pt = GetXYPoint4().Rotate(ang+(PI/2),lng);
			else if(GetDiaCompensation() == CODE_DIR_COM_RIGHT)
				pt = GetXYPoint4().Rotate(ang-(PI/2),lng);
			else
				rt = false;
		((CLine*)GetElement4())->Offset(pt,lng,off);
		pts = off.GetPoint();
		pte = off.GetPoint(FALSE);
		}break;
	}
	return rt;
}

CDraw * CCl_Ele::OffsetAbs(double lng)
{
	CDraw * pOff;
	switch(GetMoveType())
	{
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
			pOff = ((CArc*)GetElement())->Offset(lng);
		}break;
		case MOVE_LINE:
		case MOVE_LINE_RAPID:
		{
				pOff = ((CLine*)GetElement())->Offset(lng);
		}break;
	}
	return pOff;
}

CDraw * CCl_Ele::Offset(double lng)
{
	CDraw * pOff;
	int dia = GetDiaCompensation();
	switch(GetMoveType())
	{
/*		case MOVE_ARC_CW:
		{
			if(dia == CODE_DIR_COM_LEFT)
				pOff = ((CArc*)GetElement())->Offset(lng);
			else if(dia == CODE_DIR_COM_RIGHT)
				pOff = ((CArc*)GetElement())->Offset(-lng);
			else
				pOff = GetElement()->CreateEle();
		}break;
*/
		case MOVE_LINE:
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
			if(dia == CODE_DIR_COM_LEFT)
				pOff = GetElement()->Offset(lng);
			else if(dia == CODE_DIR_COM_RIGHT)
				pOff = GetElement()->Offset(-lng);
			else
				pOff = GetElement()->CreateEle();
		}break;
		case MOVE_LINE_RAPID:
		{
			if(GetElement()->GetShapeType() == ENT_LINE)
			{
				pOff = ((CLine*)GetElement())->Offset(lng);
			}
			else
			{
				pOff = GetElement()->CreateEle();
			}
		}break;
		case MOVE_PLINE:
		{
		}break;
		case MOVE_LWPLINE:
		{
			if(dia == CODE_DIR_COM_LEFT)
				pOff = ((CLWPolyLine*)GetElement())->Offset(lng);
			else if(dia == CODE_DIR_COM_RIGHT)
				pOff = ((CLWPolyLine*)GetElement())->Offset(-lng);
			else
				pOff = GetElement()->CreateEle();
		}break;
	}
	return pOff;
}

CDraw * CCl_Ele::OffsetTaper(double lng)
{
	CDraw * pOff;
	switch(GetMoveType())
	{
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
			int dia = GetDirTaper();
			if(dia == CODE_DIR_TAP_LEFT)
				pOff = ((CArc*)GetElement())->Offset(lng);
			else if(dia == CODE_DIR_TAP_RIGHT)
				pOff = ((CArc*)GetElement())->Offset(-lng);
			else
				pOff = GetElement()->CreateEle();
		}break;
		case MOVE_LINE:
		{
			int dia = GetDirTaper();
			if(dia == CODE_DIR_TAP_LEFT)
				pOff = ((CLine*)GetElement())->Offset(lng);
			else if(dia == CODE_DIR_TAP_RIGHT)
				pOff = ((CLine*)GetElement())->Offset(-lng);
			else
				pOff = GetElement()->CreateEle();
		}break;
		case MOVE_LINE_RAPID:
		{
			if(GetElement()->GetShapeType() == ENT_LINE)
			{
				pOff = ((CLine*)GetElement())->Offset(lng);
			}
			else
			{
				pOff = GetElement()->CreateEle();
			}
		}break;
	}
	return pOff;
}

void CCl_Ele::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	Display(pView,rgbcolor,GetElement()->GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CCl_Ele::glBlinking(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	GetElement()->Display(pView,rgbcolor);

	glFlush();
	wglMakeCurrent(oldhDC, oldhglRC);
	Sleep(100);
	// restore all the drawing modes
	wglMakeCurrent(hdc, hRC);
	GetElement()->Display(pView,GetElement()->GetColorRGB());

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

UINT CCl_Ele::AddVertex(int type,UINT size,CPtrArray * parr)
{
	CDPoint pt;
	UINT cnt;
	if(type == 1)
	{
		if(GetElementUV()->GetShapeType() == ENT_LINE)
			cnt = ((CLine*)GetElementUV())->AddVertex(size,parr);
		else
			cnt = ((CArc*)GetElementUV())->AddVertex(size,parr);
	}
	else
	{
		if(GetElementXY()->GetShapeType() == ENT_LINE)
			cnt = ((CLine*)GetElementXY())->AddVertex(size,parr);
		else
			cnt = ((CArc*)GetElementXY())->AddVertex(size,parr);
	}
	return cnt;
}

// Collect boundary vertices from the ruled-surface contours (m_pEle / m_pEle4Axis)
// instead of the XY/UV helpers, so the filled caps match the drawn 3D surface.
UINT CCl_Ele::AddVertex4(int type,UINT size,CPtrArray * parr)
{
	CDraw * p = (type == 1) ? GetElement4() : GetElement();
	if(p == NULL) return 0;
	if(p->GetShapeType() == ENT_LINE)
		return ((CLine*)p)->AddVertex(1,parr);
	return ((CArc*)p)->AddVertex(size,parr);
}

void CCl_Ele::DisplayText(int ntype,int no,VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if((GetApproachType() == TRUE) && (GetDiaCompensation() == CODE_DIR_COM_CANCEL))
		return;

	const double ht = 0.2;
	CString str;
	CDPoint pt,pt1;

	if(GetColorText() != 0)
	{
		rgbcolor = CadColor[GetColorText()];
	}
	if(ntype == 0)
	{
		str = GetMiscFrontString();
		pt = GetXYPoint(FALSE);
	}
	else
	{
		str = GetCommendString();
		pt = GetXYPoint();
	}
	if(str.GetLength() > 0)
	{
		pt.y -= ((ht + 0.02) * 3/pView->ArrowSize * no);

		CMyText text;
		text.SetHeight(ht);
		text.SetOriginPoint(pt);
		text.SetSecondAlignmentPoint(pt);
		text.SetRotationAngle(0);
		text.SetWidthFactor(0.6);
		text.SetJustification(TJ_TOPLEFT);
		text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
		text.Scale(pt,3/pView->ArrowSize,3/pView->ArrowSize);
		text.DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
	}
	if(ntype == 0)
	{
		str = GetMiscBackString(no);
		if(str.GetLength() > 0)
		{
			CDPoint pt,pt1;
			pt = GetXYPoint();
			pt.y -= ((ht + 0.02) * 3/pView->ArrowSize /** no*/);

			CMyText text;
			text.SetHeight(ht);
			text.SetOriginPoint(pt);
			text.SetSecondAlignmentPoint(pt);
			text.SetRotationAngle(0);
			text.SetWidthFactor(0.6);
			text.SetJustification(TJ_TOPLEFT);
			text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
			text.Scale(pt,3/pView->ArrowSize,3/pView->ArrowSize);
			text.DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
		}
	}
}

void CCl_Ele::DisplayString(int ntype,int no,VIEW * pView, COLORREF rgbcolor,int cnt, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if((GetApproachType() == TRUE) && (GetDiaCompensation() == CODE_DIR_COM_CANCEL))
		return;

	const double ht = 0.2;
	CString str;
	CDPoint pt,pt1;

	if(GetColorText() != 0)
	{
		rgbcolor = CadColor[GetColorText()];
	}
	if(ntype == 0)
	{
		str = GetMiscFrontString();
		pt = GetXYPoint(FALSE);
	}
	else
	{
		str = GetCommendString();
		pt = GetXYPoint();
	}
	if(str.GetLength() > 0)
	{
		pt.y -= ((ht + 0.02) * 3/pView->ArrowSize * no) * (cnt+1);

		CMyText text;
		text.SetHeight(ht);
		text.SetOriginPoint(pt);
		text.SetSecondAlignmentPoint(pt);
		text.SetRotationAngle(0);
		text.SetWidthFactor(0.6);
		text.SetJustification(TJ_TOPLEFT);
		text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
		text.Scale(pt,3/pView->ArrowSize,3/pView->ArrowSize);
		text.DisplaySub(pView,rgbcolor,LINETYPE_CONTINUOS,x,y,xScale,yScale,Rotation,cx,cy);
	}
	if(ntype == 0)
	{
		str = GetMiscBackString(no);
		if(str.GetLength() > 0)
		{
			CDPoint pt,pt1;
			pt = GetXYPoint();
			pt.y -= ((ht + 0.02) * 3/pView->ArrowSize  * (cnt+1) /** no*/);

			CMyText text;
			text.SetHeight(ht);
			text.SetOriginPoint(pt);
			text.SetSecondAlignmentPoint(pt);
			text.SetRotationAngle(0);
			text.SetWidthFactor(0.6);
			text.SetJustification(TJ_TOPLEFT);
			text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
			text.Scale(pt,3/pView->ArrowSize,3/pView->ArrowSize);
			text.DisplaySub(pView,rgbcolor,LINETYPE_CONTINUOS,x,y,xScale,yScale,Rotation,cx,cy);
		}
	}
}

void CCl_Ele::DisplayPause(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint pt1;
	if((IsPause() & (STR_STOP_RETRACT + STR_STOP_PAUSE)) > 0)
	{
		CDPoint pt;
		pt = GetXYPoint();
		CString str = _T("PS");
		double ang = GetAngle() + 1.22/*70도*/;
		CInsert ins;

		CDrawLinkProperty * pBlock;
		pBlock = g_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		ASSERT(pBlock);
		ins.SetBlockHeader(pBlock->GetBlockHeader());

		ins.SetBlockHandle(NO_BLOCK_ARROW);
		ins.SetBlock(pBlock);
		ins.SetMovePoint(pt.x,pt.y,pt.z,1/pView->ArrowSize,1/pView->ArrowSize,1,ang/*-(PI/2.2)*/,true);

		CDPoint ptMove = ins.GetMovePoint();
		CDPoint ptScale = ins.GetScaleXYZ();
		CDPoint ptBase =  ins.GetBasePoint();
		ins.DisplaySub(pView,GetColorRGB(),1,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(ang+Rotation),(ptBase.x+cx),(ptBase.y+cy));

		pt1 = pt.Rotate(ang+PI,2/pView->ArrowSize);
		glBegin(GL_LINES);		//UV와 XY를 연결한다
			glVertex3d(pt.x,pt.y,pt.z);
			glVertex3d(pt1.x,pt1.y,pt1.z);
		glEnd();

		CMyText text;
		text.SetHeight(0.2);
		text.SetOriginPoint(pt1);
		text.SetSecondAlignmentPoint(pt);
		text.SetRotationAngle(0);
		text.SetWidthFactor(0.8);
		text.SetJustification(TJ_TOPLEFT);
		text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
		text.Scale(pt1,3/pView->ArrowSize,3/pView->ArrowSize);
		text.DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if((IsPause() & STR_WIRE_BREAK) > 0)
	{
		CDPoint pt;
		pt = GetXYPoint();
		if(IsPauseFront() == true)
			pt = GetXYPoint(FALSE);
		else
			pt = GetXYPoint();

		CString str = _T("BK");
		double ang = GetAngle() + 1.22/*70도*/;
		CInsert ins;
		CDrawLinkProperty * pBlock;
		pBlock = g_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		ins.SetBlockHeader(pBlock->GetBlockHeader());
		ins.SetBlockHandle(1);
		ins.SetBlock(pBlock);
		ins.SetMovePoint(pt.x,pt.y,pt.z,1/pView->ArrowSize,1/pView->ArrowSize,1,ang,true);

		CDPoint ptMove = ins.GetMovePoint();
		CDPoint ptScale = ins.GetScaleXYZ();
		CDPoint ptBase =  ins.GetBasePoint();
		ins.DisplaySub(pView,GetColorRGB(),1,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(ang+Rotation),(ptBase.x+cx),(ptBase.y+cy));

		pt1 = pt.Rotate(ang+PI,2/pView->ArrowSize);
		glBegin(GL_LINES);		//UV와 XY를 연결한다
			glVertex3d(pt.x,pt.y,pt.z);
			glVertex3d(pt1.x,pt1.y,pt1.z);
		glEnd();

		CMyText text;
		text.SetHeight(0.2);
		text.SetOriginPoint(pt1);
		text.SetSecondAlignmentPoint(pt);
		text.SetRotationAngle(0);
		text.SetWidthFactor(0.6);
		text.SetJustification(TJ_TOPLEFT);
		text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
		text.Scale(pt1,3/pView->ArrowSize,3/pView->ArrowSize);
		text.DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if((IsPause() & STR_WIRE_THREAD) > 0)
	{
		CDPoint pt;
		pt = GetXYPoint();
		if(IsPauseFront() == true)
			pt = GetXYPoint(FALSE);
		else
			pt = GetXYPoint();

		CString str = _T("TH");
		double ang = GetAngle() + 1.22/*70도*/;
		CInsert ins;
		CDrawLinkProperty * pBlock;
		pBlock = g_pDArray->FindBlockHandle(NO_BLOCK_ARROW);
		ins.SetBlockHeader(pBlock->GetBlockHeader());
		ins.SetBlockHandle(1);
		ins.SetBlock(pBlock);
		ins.SetMovePoint(pt.x,pt.y,pt.z,1/pView->ArrowSize,1/pView->ArrowSize,1,ang,true);

		CDPoint ptMove = ins.GetMovePoint();
		CDPoint ptScale = ins.GetScaleXYZ();
		CDPoint ptBase =  ins.GetBasePoint();
		ins.DisplaySub(pView,GetColorRGB(),1,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(ang+Rotation),(ptBase.x+cx),(ptBase.y+cy));

		pt1 = pt.Rotate(ang+PI,2/pView->ArrowSize);
		glBegin(GL_LINES);		//UV와 XY를 연결한다
			glVertex3d(pt.x,pt.y,pt.z);
			glVertex3d(pt1.x,pt1.y,pt1.z);
		glEnd();

		CMyText text;
		text.SetHeight(0.2);
		text.SetOriginPoint(pt1);
		text.SetSecondAlignmentPoint(pt);
		text.SetRotationAngle(0);
		text.SetWidthFactor(0.6);
		text.SetJustification(TJ_TOPLEFT);
		text.SetText(g_hdcDrawView,pView,(LPTSTR)(LPCTSTR)str);
		text.Scale(pt1,3/pView->ArrowSize,3/pView->ArrowSize);
		text.DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
	}
}

void CCl_Ele::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(GetElement()->GetShapeType() != ENT_POINT)
	{
		if((GetMoveType() == MOVE_LINE_RAPID) && (IsSelected() == FALSE))
		{
			rgbcolor = RGB(128,128,128);
			ltype = LINETYPE_HIDDEN;
		}

		GetElement()->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);

		if(g_IsDraw_CL_Arrow() == TRUE)
		{
			CDPoint pt = GetXYPoint();
			PlotArrow(pView,NULL,rgbcolor,&pt,&GetElement()->GetPoint(FALSE));
		}
//		DisplayText(0,0,pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);
/*		if(GetMiscString().IsEmpty() == FALSE)
		{
			CDPoint pt = GetXYPoint();
			glRasterPos2f(pt.x, pt.y);
			glPushAttrib(GL_LIST_BIT); //<1>
			glListBase(1 - 32); //<2>
			int size = GetMiscString().GetLength();
			glCallLists(size+size, GL_UNSIGNED_BYTE, GetMiscString().GetBuffer()); //<3>
			glPopAttrib(); //<4>
		}
*/
/*
		if(GetMiscString().IsEmpty() == FALSE)
		{
			GLuint noList;
			CMyText text;
			CDPoint pt = GetXYPoint();
			text.makeStringFont(GetMiscString().GetBuffer(),12,noList);
			glRasterPos2f(pt.x, pt.y);
			glCallList(noList);
			glPopMatrix();
			glDeleteLists(noList,1);
		}
*/
/*
		if(Is4Axis())
		{

			CDPoint ptxy,ptuv;
			GetElement4()->Display(pView,RGB(128,128,128));
			ptxy = GetXYPoint();
			ptuv = GetXYPoint4();
			PlotUVLine(pView,hdc,RGB(153,76,0),ptxy,ptuv);
		}
		if(!GetMiscString().IsEmpty())
		{
			int mode = SetBkMode(hdc,TRANSPARENT);
			SetTextColor(hdc,rgbcolor);
			CPoint pt = GetXYPoint().Real2Screen(pView);
			TextOut(hdc,pt.x,pt.y,GetMiscString(),GetMiscString().GetLength());
			SetBkMode(hdc,mode);
		}
*/
/*		if(g_bClArror)
		{
			switch(GetMoveType())
			{
				case MOVE_ARC_CCW:
				{
					CDPoint pt = ((CArc*)GetElement())->GetPointAngle(((CArc*)GetElement())->GetAngleEnd()-0.05);
					PlotArrow(pView,hdc,rgbcolor,pt,GetElement()->GetPoint(FALSE));
				}break;
				case MOVE_ARC_CW:
				{
					CDPoint pt = ((CArc*)GetElement())->GetPointAngle(((CArc*)GetElement())->GetAngleStart()+0.05);
					PlotArrow(pView,hdc,rgbcolor,pt,GetElement()->GetPoint());
				}break;
				default :PlotArrow(pView,hdc,rgbcolor,GetElement()->GetPoint(),GetElement()->GetPoint(FALSE));break; 
			}
		}
*/
	}
}

int CCl_Ele::SplitArcAndArc(CArc * pArcxy,CArc * pArcuv,double dTol,double & ang1,double & ang2)
{
	int no=0;
	double angxy,anguv,abx,abu;
	angxy	= g_GetTolerance(pArcxy->GetRadius(),dTol);
	anguv = g_GetTolerance(pArcuv->GetRadius(),dTol);
	abx = pArcxy->GetBetweenAng();
	abx /= angxy;
	abu = pArcuv->GetBetweenAng();
	abu /= anguv;
	if(abx > abu)
		no = int(abx) + 1;
	else
		no = int(abu) + 1;
	ang1 = pArcxy->GetBetweenAng() / no;
	ang2 = pArcuv->GetBetweenAng() / no;
	return no;
}
int CCl_Ele::SplitLineAndArc(CLine * pLine,CArc * pArc,double dTol,double & lng,double & ang)
{
	int no=0;
	double ang2 = g_GetTolerance(pArc->GetRadius(),dTol);
	double ang3 = pArc->GetBetweenAng();
	double angst = pArc->GetAngle();
	no = int(ang3 / ang2) + 1;

	ang = ang3 / no;
	double di2 = pLine->GetLength();
	lng = di2 / no; // ==== length of one step to base ===
	return no;
}

static bool s_bFill4Axis = false;	// fill ruled surface only during NC trace
void CCl_Ele::SetFill4Axis(bool b){ s_bFill4Axis = b; }
bool CCl_Ele::IsFill4Axis(){ return s_bFill4Axis; }
static bool s_bShade4Axis = true;	// F3: shading + hidden-surface removal
void CCl_Ele::SetShade4Axis(bool b){ s_bShade4Axis = b; }
bool CCl_Ele::IsShade4Axis(){ return s_bShade4Axis; }

void CCl_Ele::Draw4Axis(COLORREF colorxy,COLORREF coloruv,CDPoint ptxy,CDPoint ptxyold,CDPoint ptuv,CDPoint ptuvold)
{
	if(s_bFill4Axis)
	{
		double e1x=ptxy.x-ptxyold.x, e1y=ptxy.y-ptxyold.y, e1z=ptxy.z-ptxyold.z;
		double e2x=ptuvold.x-ptxyold.x, e2y=ptuvold.y-ptxyold.y, e2z=ptuvold.z-ptxyold.z;
		if(s_bShade4Axis) glEnable(GL_LIGHTING);
		glColor3ub(150,154,162);		// metallic surface color
		glBegin(GL_QUADS);		// shaded ruled-surface patch (XY base <-> UV upper)
			glNormal3d(e1y*e2z-e1z*e2y, e1z*e2x-e1x*e2z, e1x*e2y-e1y*e2x);
			glVertex3d(ptxyold.x,ptxyold.y,ptxyold.z);
			glVertex3d(ptxy.x,ptxy.y,ptxy.z);
			glVertex3d(ptuv.x,ptuv.y,ptuv.z);
			glVertex3d(ptuvold.x,ptuvold.y,ptuvold.z);
		glEnd();
		if(s_bShade4Axis) glDisable(GL_LIGHTING);
	}
	glBegin(GL_LINES);		//UV와 XY를 연결한다
		glColor3ub(GetRValue(colorxy), GetGValue(colorxy), GetBValue(colorxy));
		glVertex3d(ptxyold.x,ptxyold.y,ptxyold.z);
		glVertex3d(ptxy.x,ptxy.y,ptxy.z);

		glColor3ub(GetRValue(coloruv), GetGValue(coloruv), GetBValue(coloruv));
		glVertex3d(ptuvold.x,ptuvold.y,ptuvold.z);
		glVertex3d(ptuv.x,ptuv.y,ptuv.z);

		glColor3ub(GetRValue(coloruv), GetGValue(coloruv), GetBValue(coloruv));
		glVertex3d(ptxy.x,ptxy.y,ptxy.z);
		glVertex3d(ptuv.x,ptuv.y,ptuv.z);
	glEnd();
}

void CCl_Ele::Draw4Axis(COLORREF colorxy,COLORREF coloruv,REALPOINT * ptxy,REALPOINT * ptxyold,REALPOINT * ptuv,REALPOINT * ptuvold)
{
	if(s_bFill4Axis)
	{
		double e1x=ptxy->x-ptxyold->x, e1y=ptxy->y-ptxyold->y, e1z=ptxy->z-ptxyold->z;
		double e2x=ptuvold->x-ptxyold->x, e2y=ptuvold->y-ptxyold->y, e2z=ptuvold->z-ptxyold->z;
		if(s_bShade4Axis) glEnable(GL_LIGHTING);
		glColor3ub(150,154,162);		// metallic surface color
		glBegin(GL_QUADS);		// shaded ruled-surface patch (XY base <-> UV upper)
			glNormal3d(e1y*e2z-e1z*e2y, e1z*e2x-e1x*e2z, e1x*e2y-e1y*e2x);
			glVertex3d(ptxyold->x,ptxyold->y,ptxyold->z);
			glVertex3d(ptxy->x,ptxy->y,ptxy->z);
			glVertex3d(ptuv->x,ptuv->y,ptuv->z);
			glVertex3d(ptuvold->x,ptuvold->y,ptuvold->z);
		glEnd();
		if(s_bShade4Axis) glDisable(GL_LIGHTING);
	}
	glBegin(GL_LINES);		//UV와 XY를 연결한다
		glColor3ub(GetRValue(colorxy), GetGValue(colorxy), GetBValue(colorxy));
		glVertex3d(ptxyold->x,ptxyold->y,ptxyold->z);
		glVertex3d(ptxy->x,ptxy->y,ptxy->z);

		glColor3ub(GetRValue(coloruv), GetGValue(coloruv), GetBValue(coloruv));
		glVertex3d(ptuvold->x,ptuvold->y,ptuvold->z);
		glVertex3d(ptuv->x,ptuv->y,ptuv->z);

		glColor3ub(GetRValue(coloruv), GetGValue(coloruv), GetBValue(coloruv));
		glVertex3d(ptxy->x,ptxy->y,ptxy->z);
		glVertex3d(ptuv->x,ptuv->y,ptuv->z);
	glEnd();
}

void CCl_Ele::GetSplitPoint_4Axis_Arc_Line(int size,double tol,double ang2,double di2,CArc * pXY,CLine * pUV,
	std::vector<CDPoint>& v_ptxy, std::vector<CDPoint>& v_ptuv)
{
	v_ptxy.resize(size);
	v_ptuv.resize(size);
	int i;
	CDPoint ptxy, ptuv, ptxyold, ptuvold;
	double angInc = 0;
	double lngInc = 0;
	double temp;
	ptxy = pXY->GetPoint();
	ptuv = pUV->GetPoint();
	v_ptxy[0] = ptxy;
	v_ptuv[0] = ptuv;
	for (i = 1; i < size -1; i++)
	{
		angInc += ang2;
		lngInc += di2;
		ptxy = pXY->GetPointAngleInc(angInc, temp);
		ptuv = pUV->GetPointLength(lngInc);
		v_ptxy[i] = ptxy;
		v_ptuv[i] = ptuv;
	}
//	TRACE(_T("ptxy= %0.3f,%0.3f -> ptxyold= %0.3f,%0.3f\n"), ptxy.x, ptxy.y, ptxyold.x, ptxyold.y);
	ptxy = pXY->GetPoint(FALSE);
	ptuv = pUV->GetPoint(FALSE);
//	TRACE(_T("ptxy= %0.3f,%0.3f -> ptxyold= %0.3f,%0.3f\n"), ptxy.x, ptxy.y, ptxyold.x, ptxyold.y);
	v_ptxy[i] = ptxy;
	v_ptuv[i] = ptuv;
}
void CCl_Ele::GetSplitPoint_4Axis_Line_Arc(int size, double tol, double di2, double ang2 ,CLine* pXY, CArc*  pUV,
	std::vector<CDPoint>& v_ptxy, std::vector<CDPoint>& v_ptuv)
{
	v_ptxy.resize(size);
	v_ptuv.resize(size);
	int i;
	CDPoint ptxy, ptuv, ptxyold, ptuvold;
	double angInc = 0;
	double lngInc = 0;
	double temp;
	ptxy = pXY->GetPoint();
	ptuv = pUV->GetPoint();
	v_ptxy[0] = ptxy;
	v_ptuv[0] = ptuv;
	for (i = 1; i < size - 1; i++)
	{
		angInc += ang2;
		lngInc += di2;
		ptxy = pXY->GetPointLength(lngInc);
		ptuv = pUV->GetPointAngleInc(angInc, temp);
		v_ptxy[i] = ptxy;
		v_ptuv[i] = ptuv;
	}
	TRACE(_T("ptxy= %0.3f,%0.3f -> ptxyold= %0.3f,%0.3f\n"), ptxy.x, ptxy.y, ptxyold.x, ptxyold.y);
	ptxy = pXY->GetPoint(FALSE);
	ptuv = pUV->GetPoint(FALSE);
	TRACE(_T("ptxy= %0.3f,%0.3f -> ptxyold= %0.3f,%0.3f\n"), ptxy.x, ptxy.y, ptxyold.x, ptxyold.y);
	v_ptxy[i] = ptxy;
	v_ptuv[i] = ptuv;
}

void CCl_Ele::GetSplitPoint_4Axis_Arc_Arc(int size, double tol, double ang1, double ang2, CArc* pXY, CArc* pUV,
	std::vector<CDPoint>& v_ptxy, std::vector<CDPoint>& v_ptuv)
{
	v_ptxy.resize(size);
	v_ptuv.resize(size);
	int i;
	CDPoint ptxy, ptuv, ptxyold, ptuvold;
	double angInc = 0.;
	double angInc2 = 0.;
	double temp;
	ptxy = pXY->GetPoint();
	ptuv = pUV->GetPoint();
	v_ptxy[0] = ptxy;
	v_ptuv[0] = ptuv;
	for (i = 1; i < size - 1; i++)
	{
		angInc += ang1;
		angInc2 += ang2;
		ptxy = pXY->GetPointAngleInc(angInc, temp);
		ptuv = pUV->GetPointAngleInc(angInc2, temp);
		v_ptxy[i] = ptxy;
		v_ptuv[i] = ptuv;
	}
	TRACE(_T("ptxy= %0.3f,%0.3f -> ptxyold= %0.3f,%0.3f\n"), ptxy.x, ptxy.y, ptxyold.x, ptxyold.y);
	ptxy = pXY->GetPoint(FALSE);
	ptuv = pUV->GetPoint(FALSE);
	TRACE(_T("ptxy= %0.3f,%0.3f -> ptxyold= %0.3f,%0.3f\n"), ptxy.x, ptxy.y, ptxyold.x, ptxyold.y);
	v_ptxy[i] = ptxy;
	v_ptuv[i] = ptuv;
}

void CCl_Ele::Display4Axis(int no,double dtol,VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	int kk;
	double di2,ang1,ang2;
	std::vector<CDPoint> v_ptxy;
	std::vector<CDPoint> v_ptuv;

	if(GetElement()->GetShapeType() != ENT_POINT)
	{
		if((GetMoveType() == MOVE_LINE_RAPID) && (IsSelected() == FALSE))
			rgbcolor = RGB(255,255,255);

		COLORREF coloruv = CadColor[COLOR_4AXIS];
		// shaded / hidden-surface state for the ruled surface (NC trace only)
		if(s_bFill4Axis)
		{
		glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT);
		if(s_bShade4Axis) glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LEQUAL);
		glEnable(GL_COLOR_MATERIAL);
		glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
		{
			GLfloat mspec[4] = {0.9f,0.9f,0.95f,1.0f};
			glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mspec);
			glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 64);
		}
		glEnable(GL_NORMALIZE);
		glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, 1);
		glEnable(GL_LIGHT0);
		{
			GLfloat lamb[4] = {0.35f,0.35f,0.35f,1.0f};
			GLfloat ldif[4] = {0.85f,0.85f,0.85f,1.0f};
			GLfloat lpos[4] = {0.3f,0.4f,1.0f,0.0f};
			glLightfv(GL_LIGHT0, GL_AMBIENT, lamb);
			glLightfv(GL_LIGHT0, GL_DIFFUSE, ldif);
			GLfloat lspc[4] = {1.0f,1.0f,1.0f,1.0f};
			glLightfv(GL_LIGHT0, GL_SPECULAR, lspc);
			glMatrixMode(GL_MODELVIEW);
			glPushMatrix();
			glLoadIdentity();
			glLightfv(GL_LIGHT0, GL_POSITION, lpos);
			glPopMatrix();
		}
		glDisable(GL_LIGHTING);
		}
		switch(GetElement()->GetShapeType())
		{
			case ENT_LINE:
			{
				switch(GetElement4()->GetShapeType())
				{
					case ENT_LINE:
					{
						GetElement()->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
						GetElement4()->DisplaySub(pView,coloruv,ltype,x,y,xScale,yScale,Rotation,cx,cy);
						if(s_bFill4Axis)
						{
							CDPoint q1=GetElement()->GetPoint();
							CDPoint q2=GetElement()->GetPoint(FALSE);
							CDPoint q3=GetElement4()->GetPoint(FALSE);
							CDPoint q4=GetElement4()->GetPoint();
							double e1x=q2.x-q1.x, e1y=q2.y-q1.y, e1z=q2.z-q1.z;
							double e2x=q4.x-q1.x, e2y=q4.y-q1.y, e2z=q4.z-q1.z;
							if(s_bShade4Axis) glEnable(GL_LIGHTING);
							glColor3ub(150,154,162);		// metallic surface color
							glBegin(GL_QUADS);		// shaded straight ruled-surface patch
								glNormal3d(e1y*e2z-e1z*e2y, e1z*e2x-e1x*e2z, e1x*e2y-e1y*e2x);
								glVertex3d(q1.x,q1.y,q1.z);
								glVertex3d(q2.x,q2.y,q2.z);
								glVertex3d(q3.x,q3.y,q3.z);
								glVertex3d(q4.x,q4.y,q4.z);
							glEnd();
							if(s_bShade4Axis) glDisable(GL_LIGHTING);
						}
						{	// wireframe: connect XY <-> UV ends with rungs
							CDPoint r1=GetElement()->GetPoint();
							CDPoint r2=GetElement()->GetPoint(FALSE);
							CDPoint r3=GetElement4()->GetPoint(FALSE);
							CDPoint r4=GetElement4()->GetPoint();
							glBegin(GL_LINES);
								glColor3ub(GetRValue(coloruv), GetGValue(coloruv), GetBValue(coloruv));
								glVertex3d(r1.x,r1.y,r1.z); glVertex3d(r4.x,r4.y,r4.z);
								glVertex3d(r2.x,r2.y,r2.z); glVertex3d(r3.x,r3.y,r3.z);
							glEnd();
						}
					}break;
					case ENT_ARC:
					{
						kk = SplitLineAndArc((CLine*)GetElement(),(CArc*)GetElement4(),dtol,di2,ang2);
						kk++;
						GetSplitPoint_4Axis_Line_Arc(kk, dtol, di2, ang2, ((CLine*)GetElement()), ((CArc*)GetElement4()), v_ptxy, v_ptuv);
						CDPoint ptxy, ptuv, ptxyold, ptuvold;
						ptxyold = v_ptxy[0];
						ptuvold = v_ptuv[0];
						for (int i = 1; i < kk; i++)
						{
							ptxy = v_ptxy[i];
							ptuv = v_ptuv[i];
							Draw4Axis(rgbcolor, coloruv, ptxy, ptxyold, ptuv, ptuvold);
							ptxyold = ptxy;
							ptuvold = ptuv;
						}
					}break;
				}
			}break;
			case ENT_ARC:
			{
				switch(GetElement4()->GetShapeType())
				{
					case ENT_LINE:
					{
						kk = SplitLineAndArc((CLine*)GetElement4(),(CArc*)GetElement(),dtol,di2,ang2);
						kk++;
						GetSplitPoint_4Axis_Arc_Line(kk, dtol, ang2, di2, ((CArc*)GetElement()), ((CLine*)GetElement4()), v_ptxy, v_ptuv);
						CDPoint ptxy,ptuv,ptxyold,ptuvold;
						ptxyold = v_ptxy[0];
						ptuvold = v_ptuv[0];
						for(int i=1; i< kk; i++)
						{
							ptxy = v_ptxy[i];
							ptuv = v_ptuv[i];
							Draw4Axis(rgbcolor,coloruv,ptxy,ptxyold,ptuv,ptuvold);
							ptxyold = ptxy;
							ptuvold = ptuv;
						}
					}break;
					case ENT_ARC:
					{
						kk = SplitArcAndArc((CArc*)GetElement(),(CArc*)GetElement4(),dtol,ang1,ang2);
						kk++;
						GetSplitPoint_4Axis_Arc_Arc(kk, dtol, ang1, ang2, ((CArc*)GetElement()), ((CArc*)GetElement4()), v_ptxy, v_ptuv);
						CDPoint ptxy, ptuv, ptxyold, ptuvold;
						ptxyold = v_ptxy[0];
						ptuvold = v_ptuv[0];
						for (int i = 1; i < kk; i++)
						{
							ptxy = v_ptxy[i];
							ptuv = v_ptuv[i];
							Draw4Axis(rgbcolor, coloruv, ptxy, ptxyold, ptuv, ptuvold);
							ptxyold = ptxy;
							ptuvold = ptuv;
						}
					}break;
				}
			}break;
			default:
			{
				CPtrList lstxy,lstuv;
	/*			((CLWPolyLine*)GetElement())->GetVertexPoint(&lstxy);
				((CLWPolyLine*)GetElement4())->GetVertexPoint(&lstuv);
				if(lstxy.GetCount() > 0)
					((CLWPolyLine*)GetElement4())->InsertVertex(&lstxy);
				if(lstuv.GetCount() > 0)
					((CLWPolyLine*)GetElement())->InsertVertex(&lstuv);
	*/
	//			GetElement4()->DisplaySub(pView,coloruv,ltype,x,y,xScale,yScale,Rotation,cx,cy);
	//			GetElement()->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
				((CLWPolyLine*)GetElement())->Split2Point(dtol,GetElement4(),&lstxy,&lstuv);
				REALPOINT *ptxy,*ptuv,*ptxyold,*ptuvold;
				ASSERT(lstxy.GetCount() == lstuv.GetCount());
				POSITION posxy,posuv;
				posxy = lstxy.GetHeadPosition();
				posuv = lstuv.GetHeadPosition();
				ptxyold = (REALPOINT*)lstxy.GetNext(posxy);
				ptuvold = (REALPOINT*)lstuv.GetNext(posuv);

				while (posxy != NULL)
				{
					ptxy = (REALPOINT*)lstxy.GetNext(posxy);
					ptuv = (REALPOINT*)lstuv.GetNext(posuv);
					Draw4Axis(rgbcolor,coloruv,ptxy,ptxyold,ptuv,ptuvold);
					ptxyold = ptxy;
					ptuvold = ptuv;
				}
				posxy = lstxy.GetHeadPosition();
				posuv = lstuv.GetHeadPosition();
				while (posxy != NULL)
				{
					ptxy = (REALPOINT*)lstxy.GetNext(posxy);
					ptuv = (REALPOINT*)lstuv.GetNext(posuv);
					delete ptxy;
					delete ptuv;
				}
			}break;
		}

		if(g_IsDraw_CL_Arrow() == TRUE)
		{
			CDPoint pt = GetXYPoint();
			PlotArrow(pView,NULL,rgbcolor,&pt,&GetElement()->GetPoint(FALSE));
		}
/*		if(GetMiscString().IsEmpty() == FALSE)
		{
			CDPoint pt = GetXYPoint();
			glRasterPos2f(pt.x, pt.y);
			glPushAttrib(GL_LIST_BIT); //<1>
			glListBase(1 - 32); //<2>
			int size = GetMiscString().GetLength();
			glCallLists(size+size, GL_UNSIGNED_BYTE, GetMiscString().GetBuffer()); //<3>
			glPopAttrib(); //<4>
		}
*/
/*
		if(GetMiscString().IsEmpty() == FALSE)
		{
			GLuint noList;
			CMyText text;
			CDPoint pt = GetXYPoint();
			text.makeStringFont(GetMiscString().GetBuffer(),12,noList);
			glRasterPos2f(pt.x, pt.y);
			glCallList(noList);
			glPopMatrix();
			glDeleteLists(noList,1);
		}
*/
/*
		if(Is4Axis())
		{

			CDPoint ptxy,ptuv;
			GetElement4()->Display(pView,RGB(128,128,128));
			ptxy = GetXYPoint();
			ptuv = GetXYPoint4();
			PlotUVLine(pView,hdc,RGB(153,76,0),ptxy,ptuv);
		}
		if(!GetMiscString().IsEmpty())
		{
			int mode = SetBkMode(hdc,TRANSPARENT);
			SetTextColor(hdc,rgbcolor);
			CPoint pt = GetXYPoint().Real2Screen(pView);
			TextOut(hdc,pt.x,pt.y,GetMiscString(),GetMiscString().GetLength());
			SetBkMode(hdc,mode);
		}
*/
/*		if(g_bClArror)
		{
			switch(GetMoveType())
			{
				case MOVE_ARC_CCW:
				{
					CDPoint pt = ((CArc*)GetElement())->GetPointAngle(((CArc*)GetElement())->GetAngleEnd()-0.05);
					PlotArrow(pView,hdc,rgbcolor,pt,GetElement()->GetPoint(FALSE));
				}break;
				case MOVE_ARC_CW:
				{
					CDPoint pt = ((CArc*)GetElement())->GetPointAngle(((CArc*)GetElement())->GetAngleStart()+0.05);
					PlotArrow(pView,hdc,rgbcolor,pt,GetElement()->GetPoint());
				}break;
				default :PlotArrow(pView,hdc,rgbcolor,GetElement()->GetPoint(),GetElement()->GetPoint(FALSE));break; 
			}
		}
*/
		if(s_bFill4Axis)
			glPopAttrib();
	}
}

void CCl_Ele::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(GetElement()->GetShapeType() != ENT_POINT)
	{
		if((GetMoveType() == MOVE_LINE_RAPID) && (IsSelected() == FALSE))
			rgbcolor = RGB(255,255,255);
		GetElement()->PlotEntity(pView,hdc,rgbcolor);
		if(Is4Axis())
		{

			CDPoint ptxy,ptuv;
			GetElement4()->PlotEntity(pView,hdc,RGB(128,128,128));
			ptxy = GetXYPoint();
			ptuv = GetXYPoint4();
			PlotUVLine(pView,hdc,RGB(153,76,0),&ptxy,&ptuv);
		}
		if(!GetMiscString().IsEmpty())
		{
			int mode = SetBkMode(hdc,TRANSPARENT);
			SetTextColor(hdc,rgbcolor);
			CPoint pt = GetXYPoint().Real2Screen(pView);
			TextOut(hdc,pt.x,pt.y,GetMiscString(),GetMiscString().GetLength());
			SetBkMode(hdc,mode);
		}
		if(g_IsDraw_CL_Arrow())
		{
			switch(GetMoveType())
			{
				case MOVE_ARC_CCW:
				{
					CDPoint pt = ((CArc*)GetElement())->GetPointAngle(((CArc*)GetElement())->GetAngleEnd()-0.05);
					PlotArrow(pView,hdc,rgbcolor,&pt,&GetElement()->GetPoint(FALSE));
				}break;
				case MOVE_ARC_CW:
				{
					CDPoint pt = ((CArc*)GetElement())->GetPointAngle(((CArc*)GetElement())->GetAngleStart()+0.05);
					PlotArrow(pView,hdc,rgbcolor,&pt,&GetElement()->GetPoint());
				}break;
				default :PlotArrow(pView,hdc,rgbcolor,&GetElement()->GetPoint(),&GetElement()->GetPoint(FALSE));break; 
			}
		}
	}
	else
	{
	}
}

void  CCl_Ele::SetSelect(bool bsel)
{
	m_bSel = bsel;
}

void CCl_Ele::SetProperty(int mode,CString str)
{
	double val;
	val = _ttof(str);
	switch(mode)
	{
		case 0:SetTaperAngle(val);break;
		case 1:SetEDMCondition(val);break;
		case 2:SetDiaAddress(val);break;
		case 3:SetFeedrates(val);break;
		case 4:
		{
			for(int i=0;i< MAX_MACHINE_NO; i++)
			{
				SetMiscString(&str,i);
			}
		}break;
	}
}
void CCl_Ele::SetTaperAngle(double ang,BOOL abs)
{
	if((GetDirTaper() == CODE_DIR_TAPER_OFF) && (abs == FALSE))
		m_Property->TaperAngle = 0;
	else
		m_Property->TaperAngle = ang;
}

void CCl_Ele::SetFeedrates(double feed)
{
	for(int i =0; i < MAX_MACHINE_NO; i++)
		m_Property->Feedrate[i] = feed;
}
void CCl_Ele::SetDiaAddress(double add)
{
	for(int i =0; i < MAX_MACHINE_NO; i++)
		m_Property->Address[i] = add;
}
void CCl_Ele::SetEDMCondition(double edm)
{
	for(int i =0; i < MAX_MACHINE_NO; i++)
		m_Property->EDMCond[i] = edm;
}
void CCl_Ele::SetEDMConditionSingle(int nomach,double edm)
{
	m_Property->EDMCond[nomach] = edm;
}
void CCl_Ele::SetOffClearance(double cle)
{
	for(int i =0; i < MAX_MACHINE_NO; i++)
	{
		m_Property->OffClearance[i] = cle;
	}
}
double CCl_Ele::GetOffClearance(int no)
{
	double val = m_Property->OffClearance[no];
		if(fabs(val) > 1)
			val /= 1000.;
	return val;
}

void CCl_Ele::SetChangeConditionAfter(double base,double edm,double feed,double add,double ang)
{
	CCl_Ele * pEle = this;
	while(pEle)
	{
		if(edm != base)
			pEle->SetEDMCondition(edm);
		if(feed != base)
			pEle->SetFeedrates(feed);
		if(add != base)
			pEle->SetDiaAddress(add);
		if(ang != base)
			pEle->SetDiaAddress(ang);
		pEle = pEle->m_pNext;
	}
}

void CCl_Ele::SetProperty(CCl_Ele * pEle,int mode)
{
//	memcpy(m_Property,pEle->m_Property,sizeof(CLSTYLE));
	//SetProperty(0,pEle->GetDiaCompensation(),pEle->GetMoveType(),pEle->GetDirTaper(),pEle->GetDiaAddress()
//		,pEle->GetFeedrate(),pEle->GetEDMCondition(),pEle->GetTaperAngle());
	switch(mode)
	{
		case MODE_PROPERTY_ONLY:
			memcpy(m_Property,pEle->m_Property,sizeof(CLSTYLE));break;
		case MODE_PROPERTY_BOTH_CLEAR_STR:
		case MODE_PROPERTY_BOTH:
		{
			memcpy(m_Property,pEle->m_Property,sizeof(CLSTYLE));
			SetDiaCompensation(pEle->GetDiaCompensation());
			SetDirTaper(pEle->GetDirTaper());
			SetTaperAngle(pEle->GetTaperAngle());
			SetColor(pEle->GetColorNo());
			SetApproachType(FALSE);
			if(mode == MODE_PROPERTY_BOTH_CLEAR_STR)
			{
				ClearMiscString(TRUE);
			}
		}break;
		case MODE_PROPERTY_BOTH_NOTCOLOR:
		{
			memcpy(m_Property,pEle->m_Property,sizeof(CLSTYLE));
			SetDiaCompensation(pEle->GetDiaCompensation());
			SetDirTaper(pEle->GetDirTaper());
			SetTaperAngle(pEle->GetTaperAngle());
			SetApproachType(FALSE);
		}break;
		case MODE_PROPERTY_NONE:
		{
			SetDiaCompensation(pEle->GetDiaCompensation());
			SetDirTaper(pEle->GetDirTaper());
			SetTaperAngle(pEle->GetTaperAngle());
			SetColor(pEle->GetColorNo());
			SetApproachType(FALSE);
		}break;
		case MODE_PROPERTY_EDM:
		{
			memcpy(&m_Property->Type,&pEle->m_Property->Type,sizeof(m_Property->Type));
			memcpy(m_Property->strMisc,pEle->m_Property->strMisc,sizeof(m_Property->strMisc));
			memcpy(m_Property->strCommand,pEle->m_Property->strCommand,sizeof(m_Property->strCommand));
			memcpy(&m_Property->TaperAngle,&pEle->m_Property->TaperAngle,sizeof(m_Property->TaperAngle));
			memcpy(m_Property->Feedrate,pEle->m_Property->Feedrate,sizeof(m_Property->Feedrate));
			memcpy(m_Property->EDMCond,pEle->m_Property->EDMCond,sizeof(m_Property->EDMCond));
			memcpy(m_Property->Address,pEle->m_Property->Address,sizeof(m_Property->Address));
			memcpy(m_Property->OffClearance,pEle->m_Property->OffClearance,sizeof(m_Property->OffClearance));
			SetDiaCompensation(pEle->GetDiaCompensation());
			SetDirTaper(pEle->GetDirTaper());
			SetTaperAngle(pEle->GetTaperAngle());
			SetColor(pEle->GetColorNo());
			SetApproachType(FALSE);
		}break;
	}
	SetMoveType();
}

void CCl_Ele::SetProperty(int no,int diacom,int movetype,int dirtap,double offadd,double feed,double edm,double ang,CWireData * pWinfor)
{
	SetDiaCompensation(diacom);
	SetMoveType(movetype);
	SetDirTaper(dirtap);
	SetTaperAngle(ang);
	if(pWinfor)
	{
			memcpy(&m_Property->Feedrate,pWinfor->m_pGridDouble[no][WIRE_ARR_FEED],sizeof(double)*MAX_MACHINE_NO);
			memcpy(&m_Property->EDMCond,pWinfor->m_pGridDouble[no][WIRE_ARR_ELEC],sizeof(double)*MAX_MACHINE_NO);
			memcpy(&m_Property->Address,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFADD],sizeof(double)*MAX_MACHINE_NO);
			memcpy(&m_Property->OffClearance,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFVAL],sizeof(double)*MAX_MACHINE_NO);
	}
}


void CCl_Ele::FirstProperty(int no,CWireData * pWinfor,BOOL bOrigin)
{
	if(pWinfor->IsAppCode_to_MainCnd() == TRUE)
	{
		memcpy(&m_Property->Feedrate,pWinfor->m_pGridDouble[no][WIRE_ARR_FEED],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->EDMCond,pWinfor->m_pGridDouble[no][WIRE_ARR_ELEC],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->Address,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFADD],sizeof(double)*MAX_MACHINE_NO);
	}
	else
	{
		memcpy(&m_Property->Feedrate,pWinfor->m_cndFst_EFH[NO_TEMP_FEED],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->EDMCond,pWinfor->m_cndFst_EFH[NO_TEMP_EDM],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->Address,pWinfor->m_cndFst_EFH[NO_TEMP_DIAADD],sizeof(double)*MAX_MACHINE_NO);
	}
}

void CCl_Ele::SetProperty(int no,CWireData * pWinfor,int col)
{
	ASSERT(m_pEle);
	SetDiaCompensation(pWinfor->GetOffsetDir(no)+CODE_DIR_COM_CANCEL);
	SetMoveType(MOVE_LINE_RAPID);
	SetDirTaper(pWinfor->GetTaperDir(no)+CODE_DIR_TAPER_OFF);
	SetTaperAngle(pWinfor->GetTaperAngle(no,FALSE));
	if(pWinfor->IsAppCode_to_MainCnd() == TRUE)
	{
		memcpy(&m_Property->Feedrate,pWinfor->m_cndFst_EFH[NO_TEMP_FEED],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->EDMCond,pWinfor->m_cndFst_EFH[NO_TEMP_EDM],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->Address,pWinfor->m_cndFst_EFH[NO_TEMP_DIAADD],sizeof(double)*MAX_MACHINE_NO);
	}
	else
	{
		memcpy(&m_Property->Feedrate,pWinfor->m_pGridDouble[no][WIRE_ARR_FEED],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->EDMCond,pWinfor->m_pGridDouble[no][WIRE_ARR_ELEC],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->Address,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFADD],sizeof(double)*MAX_MACHINE_NO);
	}
	memcpy(&m_Property->OffClearance,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFVAL],sizeof(double)*MAX_MACHINE_NO);
//	SetMiscString
	if(col == -1)
		SetColor(pWinfor->GetColor());
	else
		SetColor(col);
	SetApproachType(FALSE);
}

void CCl_Ele::SetApproachCondition(int no,int col,CWireData * pWinfor,BOOL bCode)
{
	SetProperty(no,pWinfor,col);
	if(bCode == TRUE)
		SetShareData(no,POS_APP_INI_CODE,pWinfor);
	SetApproachType(TYPE_APPROACH);
}
void CCl_Ele::SetRetractCondition(int no,int col,CWireData * pWinfor,BOOL bCode)
{
	SetProperty(no,pWinfor,col);
	SetDiaComCancelOnly(CODE_DIR_COM_CANCEL);
	if(bCode == TRUE)
		SetShareData(no,POS_RCT_CODE,pWinfor);
	SetApproachType(TYPE_RETRACT);
}

void CCl_Ele::SetProperty_PauseStr(CWireData * pWinfor,CCl_Ele * pLast)
{
	CString szMsc;
	double ele,feed,add,ang;
	CCl_Ele * pEle;
	for(int i=0; i < MAX_MACHINE_NO; i++)
	{
		ele = feed = add = ang = -999.;
		szMsc = this->GetMiscString(i);
		pWinfor->SetStr2Condition(szMsc,ele,feed,add,ang);
		pEle = this->m_pNext;
		if(pLast == NULL)
		{
			while(pEle)
			{
				if(ele > -999) pEle->SetEDMConditionSingle(i,ele);
				if(feed > -999) pEle->SetFeedratesSingle(i,feed);
				if(add > -999) pEle->SetDiaAddressSingle(i,add);
				pEle = pEle->GetNext();
			}
		}
		else
		{
			while(pEle->GetPre() != pLast)
			{
				if(ele > -999) pEle->SetEDMConditionSingle(i,ele);
				if(feed > -999) pEle->SetFeedratesSingle(i,feed);
				if(add > -999) pEle->SetDiaAddressSingle(i,add);
				pEle = pEle->GetNext();
			}
		}
	}
}

void CCl_Ele::RepleaceDiaCompensation(UINT col,unsigned short dcom,CCl_Ele * pLast)
{
	CCl_Ele * pEle;
	for(int i=0; i < MAX_MACHINE_NO; i++)
	{
		pEle = this;
		if(pLast == NULL)
		{
			while(pEle)
			{
				if(col != pEle->GetColorOrigin())
					pEle->SetDiaComCancelOnly(dcom);
				pEle = pEle->GetNext();
			}
		}
		else
		{
			while(pEle->GetPre() != pLast)
			{
				if(col != pEle->GetColorOrigin())
					pEle->SetDiaComCancelOnly(dcom);
				pEle = pEle->GetNext();
			}
		}
	}
}

void CCl_Ele::SetProperty_Until_End(int no,CWireData * pWinfor,int col)
{ // 퇴각 조건이 있을때 조건을 끝까지 바꾼다.
	ASSERT(m_pEle);
	if(pWinfor->IsAppCode_to_MainCnd() == TRUE)
	{
		memcpy(&m_Property->Feedrate,pWinfor->m_cndFst_EFH[NO_TEMP_FEED],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->EDMCond,pWinfor->m_cndFst_EFH[NO_TEMP_EDM],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->Address,pWinfor->m_cndFst_EFH[NO_TEMP_DIAADD],sizeof(double)*MAX_MACHINE_NO);
	}
	else
	{
		memcpy(&m_Property->Feedrate,pWinfor->m_pGridDouble[no][WIRE_ARR_FEED],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->EDMCond,pWinfor->m_pGridDouble[no][WIRE_ARR_ELEC],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->Address,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFADD],sizeof(double)*MAX_MACHINE_NO);
	}
	memcpy(&m_Property->OffClearance,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFVAL],sizeof(double)*MAX_MACHINE_NO);
	if(this->m_pNext != NULL)
		this->m_pNext->SetProperty_Until_End(no,pWinfor,col);
//	SetMiscString
//	if(col == -1)
//		SetColor(pWinfor->GetColor());
//	else
//		SetColor(col);
//	SetApproachType(FALSE);
}

void CCl_Ele::SetPropertyCutInfo(int no,CWireData * pWinfor)
{
//	memcpy(&m_Property->Feedrate,pWinfor->m_pGridDouble[no][WIRE_ARR_FEED],sizeof(double)*MAX_MACHINE_NO);
//	memcpy(&m_Property->EDMCond,pWinfor->m_pGridDouble[no][WIRE_ARR_ELEC],sizeof(double)*MAX_MACHINE_NO);
//	memcpy(&m_Property->Address,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFADD],sizeof(double)*MAX_MACHINE_NO);
//	memcpy(&m_Property->OffClearance,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFVAL],sizeof(double)*MAX_MACHINE_NO);
	if(pWinfor->IsAppCode_to_MainCnd() == TRUE)
	{
		memcpy(&m_Property->Feedrate,pWinfor->m_cndFst_EFH[NO_TEMP_FEED],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->EDMCond,pWinfor->m_cndFst_EFH[NO_TEMP_EDM],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->Address,pWinfor->m_cndFst_EFH[NO_TEMP_DIAADD],sizeof(double)*MAX_MACHINE_NO);
	}
	else
	{
		memcpy(&m_Property->Feedrate,pWinfor->m_pGridDouble[no][WIRE_ARR_FEED],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->EDMCond,pWinfor->m_pGridDouble[no][WIRE_ARR_ELEC],sizeof(double)*MAX_MACHINE_NO);
		memcpy(&m_Property->Address,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFADD],sizeof(double)*MAX_MACHINE_NO);
	}
	memcpy(&m_Property->OffClearance,pWinfor->m_pGridDouble[no][WIRE_ARR_OFFVAL],sizeof(double)*MAX_MACHINE_NO);
}


double CCl_Ele::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	return GetElement()->FindItem(snap,pView,gap,pt,ptPick,nMaxGap,ptBase);
}

void CCl_Ele::CopyStyle(CLSTYLE * pStyle)
{
	memcpy(m_Property,pStyle,sizeof(CLSTYLE));
}
void CCl_Ele::CopyProperty(CCl_Ele * pCl)
{
	CopyStyle(pCl->m_Property);
//	GetElement()->SetLineType(LINETYPE_CONTINUOS);
//	SetColor(pCl->GetElement()->GetColorNo());
	SetApproachType(FALSE);
}
void CCl_Ele::Duplicate(CCl_Ele * pCl)
{
	pCl->m_pEle = GetElement()->CreateEle();
	pCl->CopyProperty(this);
	pCl->SetProperty(this);
}

/*
void CCl_Ele::operator=(CDraw * pDraw)
{
	Init_CLProperty(m_Property);
	if(pDraw->GetShapeType() == ENT_LINE)
		m_pEle = new CLine();
	else if(pDraw->GetShapeType() == ENT_POINT)
		m_pEle = new CLinePoint();
	else if(pDraw->GetShapeType() == ENT_ARC)
		m_pEle = new CArc();

	m_pEle = pDraw;
}
*/
//g_RateAppHole/100
BOOL CCl_Ele::EdgeUnderCut_Type_Line(CCl_Ele * pNext,double rad,double lngin,CDPoint & ptCen,CDPoint & pt1,CDPoint & pt2)
{
	BOOL rt;
	ELEMENT ele;
	switch(pNext->GetMoveType())
	{
		case MOVE_LINE:
		{
			CLine off1,off2;
			ELEMENT ele;
			pt1 = this->GetPoint(FALSE);
			pt2 = pNext->GetPoint(TRUE);
			pt1 = this->GetPoint(pt1,rad,FALSE);
			pt2 = pNext->GetPoint(pt2,rad,TRUE);
			((CLine*)this->GetElement())->Offset(pt2,rad*lngin,off1);
			((CLine*)pNext->GetElement())->Offset(pt1,rad*lngin,off2);
			rt = off1.Intersection(&off2,pt1,ptCen,ele);
		}break;
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
			CLine offLine;
			CArc offArc;
			ELEMENT ele;
			pt1 = this->GetPoint(FALSE);
			pt2 = pNext->GetPoint(TRUE);
			pt1 = this->GetPoint(pt1,rad,FALSE);
			pt2 = pNext->GetPoint(pt2,rad,TRUE);
			((CLine*)this->GetElement())->Offset(pt2,rad*lngin,offLine);
			((CArc*)pNext->GetElement())->Offset(pt1,rad*lngin,offArc);
			rt = offLine.Intersection(&offArc,pt2,ptCen,ele);
		}break;
		case MOVE_LWPLINE:
		{
			CDraw  * pLine;
			CLine off2;
			pt1 = this->GetPoint(FALSE);
			pt2 = pNext->GetPoint(TRUE);
			pt1 = this->GetPoint(pt1,rad,FALSE);
			pt2 = pNext->GetPoint(pt2,rad,TRUE);
			((CLine*)this->GetElement())->Offset(pt2,rad*lngin,off2);
			pLine = ((CLWPolyLine*)pNext->GetElement())->Offset(pt1,rad*lngin);

			rt = pLine->Intersection(&off2,pt2,ptCen,ele);
#ifdef _DEBUG
off2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
pLine->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
			delete pLine;
		}break;
	}
	return rt;
}

BOOL CCl_Ele::EdgeUnderCut_Type_Arc(CCl_Ele * pNext,double rad,double lngin,CDPoint & ptCen,CDPoint & pt1,CDPoint & pt2,bool bptpick)
{
	BOOL rt;
	ELEMENT ele;
	switch(pNext->GetMoveType())
	{
		case MOVE_LINE:
		{
			CLine offLine;
			CArc offArc;
			ELEMENT ele;
			pt1 = this->GetPoint(FALSE);
			pt2 = pNext->GetPoint(TRUE);
			pt1 = this->GetPoint(pt1,rad,FALSE);
			pt2 = pNext->GetPoint(pt2,rad,TRUE);
			((CArc*)this->GetElement())->Offset(pt2,rad*lngin,offArc);
			((CLine*)pNext->GetElement())->Offset(pt1,rad*lngin,offLine);
			rt = offArc.Intersection(&offLine,pt2,ptCen,ele);
#ifdef _DEBUG
offLine.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
offArc.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
		}break;
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
			CArc offArc,offArc2;
			CDPoint ptend;
			ELEMENT ele;
			pt1 = this->GetPoint(FALSE);
			ptend = pt1;
			pt2 = pNext->GetPoint(TRUE);
			pt1 = this->GetPoint(pt1,0.1,FALSE);
			pt2 = pNext->GetPoint(pt2,0.1,TRUE);
			((CArc*)this->GetElement())->Offset(pt2,rad*lngin,offArc);
			((CArc*)pNext->GetElement())->Offset(pt1,rad*lngin,offArc2);
			rt = offArc.Intersection(&offArc2,pt2,ptCen,ele);
#ifdef _DEBUG
offArc.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
offArc2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
#endif
		}break;
		case MOVE_LWPLINE:
		{
			CArc offArc;
			CDraw  * pLine;

			ELEMENT ele;
			pt1 = this->GetPoint(FALSE);
			pt2 = pNext->GetPoint(TRUE);
			pt1 = this->GetPoint(pt1,rad,FALSE);
			pt2 = pNext->GetPoint(pt2,rad,TRUE);
			((CArc*)this->GetElement())->Offset(pt2,rad*lngin,offArc);
			pLine = ((CLWPolyLine*)pNext->GetElement())->Offset(pt1,rad*lngin);
			rt = pLine->Intersection(&offArc,pt2,ptCen,ele);
			delete pLine;
		}break;
	}
	return rt;
}
BOOL CCl_Ele::EdgeUnderCut_Type_PLine(CCl_Ele * pNext,double rad,double lngin,CDPoint & ptCen,CDPoint & pt1,CDPoint & pt2)
{
	BOOL rt;
	ELEMENT ele;
	switch(pNext->GetMoveType())
	{
		case MOVE_LINE:
		{
			CDraw  * pLine;
			CLine off2;
			pt1 = this->GetPoint(FALSE);
			pt2 = pNext->GetPoint(TRUE);
			pt1 = this->GetPoint(pt1,rad,FALSE);
			pt2 = pNext->GetPoint(pt2,rad,TRUE);
			pLine = ((CLWPolyLine*)this->GetElement())->Offset(pt2,rad*lngin);
			((CLine*)pNext->GetElement())->Offset(pt1,rad*lngin,off2);

			rt = pLine->Intersection(&off2,pt2,ptCen,ele);
#ifdef _DEBUG
pLine->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
off2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
			delete pLine;
		}break;
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{
			CDraw * pLine;
			CArc offArc;
			pt1 = this->GetPoint(FALSE);
			pt2 = pNext->GetPoint(TRUE);
			pt1 = this->GetPoint(pt1,rad,FALSE);
			pt2 = pNext->GetPoint(pt2,rad,TRUE);
			pLine = ((CLWPolyLine*)this->GetElement())->Offset(pt2,rad*lngin);
			((CArc*)pNext->GetElement())->Offset(pt1,rad*lngin,offArc);
			rt = pLine->Intersection(&offArc,pt2,ptCen,ele);
			delete pLine;
		}break;
		case MOVE_LWPLINE:
		{
			rt = FALSE;
		}break;
	}
	return rt;
}

CCl_Ele * CCl_Ele::EdgeUnderCut_Hole(CCl_Ele * pNext,int color,double rad,int nDir,double angMin,double angMax,double lngIn,BOOL bCheck)
{
	if(fabs(rad) < ZERO) return NULL;
	ELEMENT ele;
	double ang = GetBetweenAngle(pNext);
	double angReal;
	short int gcode;
	int rt;
	CDPoint pt1,pt2,ptCen,ptInt1,ptInt2;
	angReal = (nDir == OFFSET_RIGHT) ? -ang : ang;
	CCl_Ele *	pNewEle = NULL;

	if((angReal >= angMin) && (angReal <= angMax))
	{
		switch(this->GetMoveType())
		{
			case MOVE_LINE:
			{
				rt = EdgeUnderCut_Type_Line(pNext,rad,lngIn,ptCen,pt1,pt2);
			}break;
			case MOVE_ARC_CW:
			case MOVE_ARC_CCW:
			{
				rt = EdgeUnderCut_Type_Arc(pNext,rad,lngIn,ptCen,pt1,pt2);
			}break;
			case MOVE_LWPLINE:
			{
				rt = EdgeUnderCut_Type_PLine(pNext,rad,lngIn,ptCen,pt1,pt2);
			}break;
	  }
		if(rt > 0)
		{
			int noInt;
			double lngInt;
			gcode = (ang > 0.) ? MOVE_ARC_CCW : MOVE_ARC_CW;
			CCircle cir(ptCen,rad);
#ifdef _DEBUG
cir.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
#endif
			ptInt1 = this->GetElement()->Intersect(&cir,pt1,noInt,lngInt);
 			ptInt2 = pNext->GetElement()->Intersect(&cir,pt2,noInt,lngInt);
#ifdef _DEBUG
ptInt1.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
ptInt2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
#endif
			pNewEle = new CCl_Ele(gcode,COLOR_UNDEL_OMOK,ptCen,rad,ptInt1,ptInt2);
			pNewEle->SetProperty(this);
			pNewEle->SetCLType(INSERT_OMOK_AIRHOLE);
			pNewEle->SetColor(COLOR_UNDEL_OMOK);
			if(this->GetMoveType() == MOVE_LWPLINE)
				((CLWPolyLine*)this->GetElement())->RemovePoint(&ptInt1,FALSE);
			if(pNext->GetMoveType() == MOVE_LWPLINE)
				((CLWPolyLine*)pNext->GetElement())->RemovePoint(&ptInt2,TRUE);
		}

	}
	return pNewEle;
}

CCl_Ele * CCl_Ele::Triangle(CCl_Ele * pNext,int color,int nDir,double dWidth,double lngExt,double angMin,double angMax,CCl_Ele ** pNewEle)
{
	CCl_Ele * pEle1st,* pNewEle2;
	CDPoint pt1,pt2;
	pNewEle2 = NULL;

	double ang = GetBetweenAngle(pNext);
	double angReal;
	angReal = (nDir == OFFSET_RIGHT) ? -ang : ang;
	if((angReal >= angMin) && (angReal <= angMax))
	{  // 사이각안에 포함되어 있을때
//이등분 각도의 주어진 길이 점을 얻어 낸다.
		pEle1st = CreateBetweenAng(lngExt,pNext,TRUE); 
		pEle1st->SetCLType(INSERT_OMOK_AIRHOLE);
		pEle1st->SetColor(COLOR_UNDEL_OMOK);

		*pNewEle = pEle1st;
		pt1 = GetExtendPoint(dWidth,GetXYPoint(),FALSE);
		pEle1st->SetXYPoint(pt1,FALSE);
//		pEle1st->SetCenterPoint(GetXYPoint(),GetXYPoint(FALSE));

		pt2 = pNext->GetExtendPoint(dWidth,GetXYPoint(),TRUE);
		pNewEle2 = new CCl_Ele(pEle1st->GetXYPoint(),pt2);
		pNewEle2->SetProperty(this);
		pNewEle2->SetCLType(INSERT_OMOK_AIRHOLE);
		pNewEle2->SetColor(COLOR_UNDEL_OMOK);

#ifdef _DEBUG
		pt1.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
		pt2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
		pNewEle2->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
	}

	return pNewEle2;
}

void CCl_Ele::DeleteElement()
{
	delete m_pEle;
}

void CCl_Ele::RemoveElement()
{
	m_pEle = NULL;
}

void CCl_Ele::ReplaceElement(CDraw * pEle)
{
	delete m_pEle;
	m_pEle = pEle;
}

void CCl_Ele::Rotate(double cx,double cy,double ang)
{
	GetElement()->Rotate(CDPoint(cx,cy),ang);
	GetElement()->SetRect();
	if(GetElement4())
	{
		GetElement4()->Rotate(CDPoint(cx,cy),ang);
		GetElement4()->SetRect();
	}
	if(m_pEleXY != NULL)
	{
		m_pEleXY->Rotate(CDPoint(cx,cy),ang);
		m_pEleXY->SetRect();
	}
	if(m_pEleUV != NULL)
	{
		m_pEleUV->Rotate(CDPoint(cx,cy),ang);
		m_pEleUV->SetRect();
	}
}

void CCl_Ele::Move(double mx,double my,double mz)
{
	GetElement()->Move(mx,my,mz);
	GetElement()->MoveRect(mx,my,mz);
	if(GetElement4())
	{
		GetElement4()->Move(mx,my,mz);
		GetElement4()->MoveRect(mx,my,mz);
	}
	if(m_pEleXY != NULL)
	{
		m_pEleXY->Move(mx,my,mz);
		m_pEleXY->MoveRect(mx,my,mz);
	}
	if(m_pEleUV != NULL)
	{
		m_pEleUV->Move(mx,my,mz);
		m_pEleUV->MoveRect(mx,my,mz);
	}
}

void CCl_Ele::MoveXY(double mx,double my,double mz)
{
	GetElement()->Move(mx,my,mz);
	GetElement()->MoveRect(mx,my,mz);
}

void CCl_Ele::MoveUV(double mx,double my,double mz)
{
	GetElement4()->Move(mx,my,mz);
	GetElement4()->MoveRect(mx,my,mz);
}

void CCl_Ele::MoveAbs(CDPoint pt)
{
	CDPoint ptinc = pt - GetElement()->GetOriginPoint();
	GetElement()->Move(ptinc);
	GetElement()->MoveRect(ptinc.x,ptinc.y,ptinc.z);
}

CDPoint CCl_Ele::Intersect(CCl_Ele * pEle ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
	return GetElement()->Intersect(pEle->GetElement(),ptPick,iNo,lngInt);
}

CDPoint CCl_Ele::Intersect(CDraw * pEle ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
	return GetElement()->Intersect(pEle,ptPick,iNo,lngInt);
}

CDPoint CCl_Ele::Intersect(CCl_Ele * pEle ,CDPoint ptPick,BOOL bNear)
{
	int iNo;
	double lngInt;
	CDPoint ptInt = GetElement()->Intersect(pEle->GetElement(),ptPick,iNo,lngInt);
	return ptInt;
}



CCl_Ele * CCl_Ele::Rectangle(CCl_Ele * pNext,int color,int nDir,double dWidth,double lngExt,double angMin,double angMax,CCl_Ele ** pNewArr)
{
	CCl_Ele * pNewEle, * pNewEle2;
	pNewEle = NULL;
	CDPoint pt1,pt2,ptint,ptnew1,ptnew2,ptnew3;
	double lngint;;
	int noInt;
	ELEMENT ele;
	CDPoint ptcur = GetXYPoint();
	BOOL bShort1st;
	bShort1st = FALSE;
	double ang = GetBetweenAngle(pNext);
	double angReal;
	angReal = (nDir == OFFSET_RIGHT) ? -ang : ang;
	if((angReal >= angMin) && (angReal <= angMax))
	{  // 사이각안에 포함되어 있을때
//이등분 각도의 주어진 길이 점을 얻어 낸다.
	if(GetLength() < pNext->GetLength())
			bShort1st = TRUE;

		CDraw * pDraw1st,* pDraw2nd;

		if(bShort1st)
		{
			pt2 = GetElement()->GetPointLength(-lngExt,FALSE);
			pt1 = pNext->GetElement()->GetPointLength(dWidth,TRUE);
//			pt1 = pNext->GetExtendPoint(dWidth,pNext->GetXYPoint(FALSE),TRUE);
//			pt2 = GetExtendPoint(lngExt,GetXYPoint(),TRUE);

			pDraw1st = pNext->GetElement()->Offset(pt2,lngExt);
			pDraw2nd = GetElement()->Offset(pt1,dWidth);
		}
		else
		{
//			pt1 = GetPoint(FALSE);
//			pt2 = pNext->GetPoint(TRUE);
//			pt1 = GetPoint(pt1,dWidth,FALSE);
//			pt2 = pNext->GetPoint(pt2,lngExt,TRUE);

			pt1 = pNext->GetExtendPoint(lngExt,pNext->GetXYPoint(FALSE),FALSE);
			pt2 = GetExtendPoint(dWidth,GetXYPoint(),FALSE);
			pDraw1st = pNext->GetElement()->Offset(pt2,dWidth);
			pDraw2nd = GetElement()->Offset(pt1,lngExt);
		}

#ifdef _DEBUG
pt1.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,255));
pt2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,0,255));
pDraw1st->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
pDraw2nd->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
#endif
		ptnew1 = pDraw1st->Intersect(GetElement(),pt2,noInt,lngint);
		ptnew2 = pDraw1st->Intersect(pDraw2nd,pt2,noInt,lngint);
		ptnew3 = pNext->GetElement()->Intersect(pDraw2nd,pt1,noInt,lngint);
#ifdef _DEBUG
ptnew1.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
ptnew2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
ptnew3.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif

		if(bShort1st == TRUE)
		{
			if(pDraw1st->GetShapeType() == ENT_LWPOLYLINE)
			{
				((CLWPolyLine*)pDraw1st)->Extend(&ptnew1);
#ifdef _DEBUG
	pDraw1st->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
				((CLWPolyLine*)pDraw1st)->RemovePoint(&ptnew1,TRUE);
			}
			if(pDraw2nd->GetShapeType() == ENT_LWPOLYLINE)
			{
				((CLWPolyLine*)pDraw2nd)->Extend(&ptnew2);
				((CLWPolyLine*)pDraw2nd)->RemovePoint(&ptnew3,TRUE);
#ifdef _DEBUG
	pDraw2nd->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif
			}
			pNewEle = new CCl_Ele(pDraw1st,ptnew1,ptnew2);
			pNewEle->SetProperty(pNext);
			pNewEle2 = new CCl_Ele(pDraw2nd,ptnew3,ptnew2);
			pNewEle2->GetElement()->SwapData();
			pNewEle2->SetProperty(this);
		}
		else
		{
			pNewEle = new CCl_Ele(pDraw1st,ptnew2,ptnew1);
			pNewEle->GetElement()->SwapData();
			pNewEle->SetProperty(pNext);
			pNewEle2 = new CCl_Ele(pDraw2nd,ptnew2,ptnew3);
			pNewEle2->SetProperty(this);
		}
		pNewEle->SetColor(color);
		pNewEle2->SetColor(color);
		pNewEle->SetCLType(INSERT_APP_ROUND);
		pNewEle2->SetCLType(INSERT_APP_ROUND);
		*pNewArr = pNewEle;
		pDraw1st = NULL;
		pDraw2nd = NULL;
/*		pNewEle->SetDiaCompensation(pElecur->GetDiaCompensation(),FALSE);
		pNewEle2->SetDiaCompensation(pElecur->GetDiaCompensation(),FALSE);
		pNewEle->m_pNext = pNewEle2;
		pNewEle2->m_pNext = pElecur->m_pNext;
		pElecur->m_pNext = pNewEle;
*/
		
		///
	}
	else
		pNewEle2 = NULL;
#ifdef _DEBUG
if(pNewEle)
pNewEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
if(pNewEle2)
	pNewEle2->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,255,0));
#endif

return pNewEle2;
}

CCl_Ele * CCl_Ele::RectanglePick(CCl_Ele * pNext,int color,int nDir,double dWidth,double lngExt,double angMin,double angMax,CCl_Ele ** pNewArr,BOOL bFirst)
{
	CCl_Ele * pNewEle, * pNewEle2;
	pNewEle = NULL;
	CDPoint pt1,pt2,ptint,ptnew1,ptnew2,ptnew3;
	double lngint;;
	int noInt;
	ELEMENT ele;
	CDPoint ptcur = GetXYPoint();
	BOOL bShort1st;
	bShort1st = FALSE;
	double ang = GetBetweenAngle(pNext);
	double angReal;
	angReal = (nDir == OFFSET_RIGHT) ? -ang : ang;
	if((angReal >= angMin) && (angReal < angMax))
	{  // 사이각안에 포함되어 있을때
//이등분 각도의 주어진 길이 점을 얻어 낸다.
		CDraw * pDraw1st,* pDraw2nd;

		pt1 = pNext->GetXYPoint(FALSE);
		pt2 = GetXYPoint();
		if(bFirst)
		{
			pt1 = pNext->GetExtendPoint(dWidth,pNext->GetXYPoint(FALSE),TRUE);
			pt2 = GetExtendPoint(lngExt,GetXYPoint(),TRUE);
			pDraw1st = pNext->GetElement()->Offset(pt2,lngExt);
			pDraw2nd = GetElement()->Offset(pt1,dWidth);
		}
		else
		{
			pt1 = pNext->GetExtendPoint(lngExt,pNext->GetXYPoint(FALSE),FALSE);
			pt2 = GetExtendPoint(dWidth,GetXYPoint(),FALSE);
			pDraw1st = pNext->GetElement()->Offset(pt2,dWidth);
			pDraw2nd = GetElement()->Offset(pt1,lngExt);
		}

		ptnew1 = pDraw1st->Intersect(GetElement(),pt2,noInt,lngint);
		ptnew2 = pDraw1st->Intersect(pDraw2nd,pt2,noInt,lngint);
		ptnew3 = pNext->GetElement()->Intersect(pDraw2nd,pt1,noInt,lngint);

		if(bFirst)
		{
			pNewEle = new CCl_Ele(pDraw1st,ptnew1,ptnew2);
			pNewEle->SetProperty(pNext);
			pNewEle2 = new CCl_Ele(pDraw2nd,ptnew3,ptnew2);
			pNewEle2->SetProperty(this);
			pNewEle2->GetElement()->SwapData();
		}
		else
		{
			pNewEle2 = new CCl_Ele(pDraw2nd,ptnew2,ptnew3);
			pNewEle2->SetProperty(this);
			pNewEle = new CCl_Ele(pDraw1st,ptnew2,ptnew1);
			pNewEle->SetProperty(pNext);
			pNewEle2->GetElement()->SwapData();
		}
		pNewEle->SetColor(color);
		pNewEle2->SetColor(color);
		pNewEle->SetCLType(INSERT_APP_ROUND);
		pNewEle2->SetCLType(INSERT_APP_ROUND);
		*pNewArr = pNewEle;
		pDraw1st = NULL;
		pDraw2nd = NULL;
/*		pNewEle->SetDiaCompensation(pElecur->GetDiaCompensation(),FALSE);
		pNewEle2->SetDiaCompensation(pElecur->GetDiaCompensation(),FALSE);
		pNewEle->m_pNext = pNewEle2;
		pNewEle2->m_pNext = pElecur->m_pNext;
		pElecur->m_pNext = pNewEle;
*/
		
		///
	}
	else
		pNewEle2 = NULL;
	return pNewEle2;
}


CCl_Ele * CCl_Ele::Rectangle45(CCl_Ele * pNext,int color,int nDir,double dWidth,double lngExt,double angMin,double angMax,CCl_Ele ** pNewArr)
{
	CCl_Ele * pNewEle, * pNewEle2;
	pNewEle = NULL;
	CDPoint pt1,pt2,ptnew4,ptnew1,ptnew2,ptnew3,ptnewCen;;
	double lngint;;
	int noInt;
	ELEMENT ele;
	CDPoint ptcur = GetXYPoint();
	BOOL bLarge1st;
	bLarge1st = FALSE;
	double ang = GetBetweenAngle(pNext);
	double angReal;
	angReal = (nDir == OFFSET_RIGHT) ? -ang : ang;
	if((angReal >= angMin) && (angReal < angMax))
	{  // 사이각안에 포함되어 있을때
//이등분 각도의 주어진 길이 점을 얻어 낸다.
		if(GetLength() >= pNext->GetLength())
			bLarge1st = TRUE;

		CDraw * pDraw1st,* pDraw2nd,* pDraw3rd;

		ptnewCen = GetBetweenPoint(lngExt,pNext,TRUE); 
		pt1 = GetExtendPoint(lngExt,GetXYPoint(),FALSE);
		pt2 = pNext->GetExtendPoint(lngExt,GetXYPoint(),TRUE);

		CLine lineBase(GetXYPoint(),ptnewCen);
		pDraw1st = lineBase.Offset(pt1,lngExt);
		pDraw3rd = lineBase.Offset(pt2,lngExt);

		ptnew1 = pDraw1st->Intersect(GetElement(),pt1,noInt,lngint);
		ptnew4 = pDraw3rd->Intersect(pNext->GetElement(),pt2,noInt,lngint);
		lineBase.Rotate(ptnewCen,PI/2);
		ptnew2 = pDraw1st->Intersect(&lineBase,pt1,noInt,lngint);
		ptnew3 = pDraw3rd->Intersect(&lineBase,pt1,noInt,lngint);

		pDraw2nd = new CLine(ptnew2,ptnew3);

		pNewArr[0] = new CCl_Ele(pDraw1st,ptnew1,ptnew2);
		pNewArr[0]->SetProperty(this);
		pNewArr[0]->SetColor(color);
		pNewArr[0]->SetCLType(INSERT_OMOK_AIRHOLE);

		pNewArr[1] = new CCl_Ele(pDraw2nd,ptnew2,ptnew3);
		pNewArr[1]->SetProperty(pNewArr[0]);

		pNewEle2 = new CCl_Ele(pDraw3rd,ptnew3,ptnew4);
		pNewEle2->SetProperty(pNewArr[0]);

		pDraw1st = NULL;
		pDraw2nd = NULL;
		pDraw3rd = NULL;
	}
	else
		pNewEle2 = NULL;
	return pNewEle2;
}

void CCl_Ele::SetApproachType(int bApp)
{
	m_Property->G_Code[NO_ARR_IS_APP]=bApp;
	if(bApp != 0)
		m_Property->TaperAngle = 0.;
}

BOOL CCl_Ele::IsApproach()
{
	return (BOOL)m_Property->G_Code[NO_ARR_IS_APP];
}  
BOOL CCl_Ele::IsRetract()
{
	int rt = m_Property->G_Code[NO_ARR_IS_APP];
	int ap = rt & TYPE_APPROACH;
	int re = rt & TYPE_RETRACT;
	if((ap == 0) && (re == 1)) 
		rt = TRUE;
	else 
		rt = FALSE;
	return rt;
}  

int CCl_Ele::GetApproachType()
{
	return m_Property->G_Code[NO_ARR_IS_APP];
//	return ((m_Property->G_Code[NO_ARR_IS_APP] & TYPE_APPROACH) > 0) ? TRUE : FALSE;
}  
BOOL CCl_Ele::IsApproachType()
{
	return ((m_Property->G_Code[NO_ARR_IS_APP] & TYPE_APPROACH) > 0) ? TRUE : FALSE;
}

BOOL CCl_Ele::IsRetractType()
{
	return ((m_Property->G_Code[NO_ARR_IS_APP] & TYPE_RETRACT) > 0) ? TRUE : FALSE;
/*	int rt = m_Property->G_Code[NO_ARR_IS_APP];
	int ap = rt & 2;
	int re = rt & 1;
	if((ap == 0) && (re == 1)) 
		rt = TRUE;
	else 
		rt = FALSE;
	return rt;
*/
}  

BOOL CCl_Ele::IsPtOn(CDPoint v)
{
	return GetElement()->IsPtOn(v);
}

BOOL CCl_Ele::IsPtOnLine(CDPoint v,CDPoint & ip,double & lng)
{
	BOOL rt = FALSE;
	if(GetMoveType() == MOVE_LINE)
	{
			rt = ((CLine*)GetElement())->IsPtOnLine(v,ip,lng);
	}
	else
	{
			rt = ((CArc*)GetElement())->IsPtOnLine(v,ip,lng);
	}
	return rt;
}

CCl_Ele * CCl_Ele::CreateBetweenAng(double lng,CCl_Ele * p2nd,CCl_Ele * p3rd,BOOL bRevers)
{
	double a1,angNor;
	CCl_Ele * pVet;
	a1 = p2nd->GetBetweenAngle(p3rd);
	a1 = a1 /2.;
	if(bRevers)
		a1 += PI;


	pVet = new CCl_Ele(p2nd);
	pVet->SetMoveType(MOVE_LINE);
	angNor = p2nd->GetAngle(TRUE,GetXYPoint());

	if(p3rd->GetMoveType() == MOVE_LINE)
	{
		angNor = p2nd->GetXYPoint().Angle(p3rd->GetXYPoint());
		pVet->SetXYPoint(p2nd->GetXYPoint().Rotate(angNor+a1,lng));
	}
	else
	{ // 원호일때
			angNor = p3rd->GetAngle(TRUE,p2nd->GetXYPoint());
			pVet->SetXYPoint(p2nd->GetXYPoint().Rotate(angNor+a1,lng));
	}
	return pVet;
}


CCl_Ele * CCl_Ele::CreateBetweenAng(double lng,CCl_Ele * p2nd,BOOL bRevers)
{
	CDPoint ptCen;
	ptCen = GetBetweenPoint(lng,p2nd,bRevers);
#ifdef _DEBUG
	ptCen.PlotEntity(g_pDrawView,g_hdcDrawView,RGB(255,0,0));
#endif
	CCl_Ele * pVet;
	pVet = new CCl_Ele(ptCen,ptCen);
	pVet->SetProperty(this);
	return pVet;
}

CDPoint CCl_Ele::GetBetweenPoint(double lng,CCl_Ele * p2nd,BOOL bRevers)
{
	double a1,angNor;
	CDPoint ptCen;
	a1 = GetBetweenAngle(p2nd);
	a1 = a1 * PI_RAD;
	a1 = a1 /2.;
	if(bRevers)
		a1 += PI;
	switch(p2nd->GetMoveType())
	{
		case MOVE_LINE:
		{
			angNor = GetXYPoint().Angle(p2nd->GetXYPoint());
			ptCen = GetXYPoint().Rotate(angNor+a1,lng);
		}break;
		case MOVE_ARC_CW:
		case MOVE_ARC_CCW:
		{ // 원호일때
				angNor = p2nd->GetAngle(TRUE,GetXYPoint());
				ptCen = GetXYPoint().Rotate(angNor+a1,lng);
		}break;
		case MOVE_LWPLINE:
		{
			angNor = GetXYPoint().Angle(p2nd->GetXYPoint());
			ptCen = GetXYPoint().Rotate(angNor+a1,lng);
		}break;
	}
	return ptCen;
}

BOOL CCl_Ele::Fillet_Replace(CCl_Ele * pNext,CCl_Ele * pReplace,int color,double rad,int mode)
{
	CCl_Ele * pCur = this;
	ASSERT(pNext);
	int rt;
	CDPoint pt1,pt2,ptCen,ptInt1,ptInt2,ptBase;
	CDraw *pDrawCur,*pDrawRpc,*pDrawNext;
	if(mode == 0)
	{
		pDrawCur = pCur->GetElement();
		pDrawRpc = pReplace->GetElement();
		pDrawNext = pNext->GetElement();
	}
	else
	{
		pDrawCur = pCur->GetElementUV();
		pDrawRpc = pReplace->GetElementUV();
		pDrawNext = pNext->GetElementUV();
	}
	ptBase = pDrawRpc->GetOriginPoint();
//	if(pReplace->GetRadius() < rad)
//		rad = -rad;
	double lng;
	if((pCur->GetMoveType() == MOVE_LINE) && (pNext->GetMoveType() == MOVE_LINE))
	{
		CDraw *  off1,* off2;
		ELEMENT ele;
		pt1 = pDrawCur->GetPoint(FALSE);
		off1 = pDrawCur->Offset(ptBase,rad);
		off2 = pDrawNext->Offset(ptBase,rad);
		rt = off1->Intersection(off2,pt1,ptCen,ele);
		delete off1;
		delete off2;
		if(rt > 0)
		{
			((CLine*)pDrawCur)->IsPtOnLine(ptCen,ptInt1,lng);
			((CLine*)pDrawNext)->IsPtOnLine(ptCen,ptInt2,lng);
		}
		else 
			return FALSE;
	}
	else if((pCur->GetMoveType() == MOVE_LINE) && (pNext->GetMoveType() != MOVE_LINE))
	{
		CDraw * offLine;
		CDraw * offArc;
		ELEMENT ele;
		pt1 = pDrawCur->GetPoint(FALSE);
		offLine = pDrawCur->Offset(ptBase,rad);
		offArc = pDrawNext->Offset(ptBase,rad);
		rt = offLine->Intersection(offArc,pt1,ptCen,ele);
		delete offLine;
		delete offArc;
		if(rt > 1)
		{
			((CLine*)pDrawCur)->IsPtOnLine(ptCen,ptInt1,lng);
			((CArc*)pDrawNext)->IsPtOnLine(ptCen,ptInt2,lng);
		}
		else
		{
//			return FALSE;
			pt2 = pDrawNext->GetPoint(TRUE);
			pt2 = pNext->GetExtendPoint(rad,pt2,TRUE);
			if(pt2.Length(ele.Strp) < pt2.Length(ele.Endp))
				ptCen = ele.Strp;
			else
				ptCen = ele.Endp;
			((CLine*)pDrawCur)->IsPtOnLine(ptCen,ptInt1,lng);
			((CArc*)pDrawNext)->IsPtOnLine(ptCen,ptInt2,lng);
		}
	}
	else if((pCur->GetMoveType() != MOVE_LINE) && (pNext->GetMoveType() == MOVE_LINE))
	{
		CDraw * offLine,*offArc;
		ELEMENT ele;
		pt1 = pDrawCur->GetPoint(FALSE);
		offArc = pDrawCur->Offset(ptBase,rad);
	  offLine = pDrawNext->Offset(ptBase,rad);
		rt = offLine->Intersection(offArc,pt1,ptCen,ele);
		delete offLine;
		delete offArc;
		if(rt > 1)
		{
			((CLine*)pDrawNext)->IsPtOnLine(ptCen,ptInt2,lng);
			((CArc*)pDrawCur)->IsPtOnLine(ptCen,ptInt1,lng);
		}
		else
		{
//			return FALSE;
			pt2 = pCur->GetXYPoint();
			pt2 = pCur->GetPoint(pt2,rad,FALSE);
			if(pt2.Length(ele.Strp) < pt2.Length(ele.Endp))
				ptCen = ele.Strp;
			else
				ptCen = ele.Endp;
			((CLine*)pDrawNext)->IsPtOnLine(ptCen,ptInt2,lng);
			((CArc*)pDrawCur)->IsPtOnLine(ptCen,ptInt1,lng);
		}
	}
	else if((pCur->GetMoveType() != MOVE_LINE) && (pNext->GetMoveType() != MOVE_LINE))
	{
		CDraw * offArc,*offArc2;
		ELEMENT ele;
		pt1 = pDrawCur->GetPoint(FALSE);
		offArc = pDrawCur->Offset(ptBase,rad);
		offArc2 = pDrawNext->Offset(ptBase,rad);
		rt = offArc->Intersection(offArc2,pt1,ptCen,ele);
		delete offArc;
		delete offArc2;
		if(rt > 1)
		{
			((CArc*)pDrawCur)->IsPtOnLine(ptCen,ptInt1,lng);
			((CArc*)pDrawNext)->IsPtOnLine(ptCen,ptInt2,lng);
		}
		else
			return FALSE;
	}
	double lngcen = ((CArc*)pDrawRpc)->GetCenterPoint().Length(ptCen);
	if(lngcen < fabs(rad))
	{
		double sa,ea,ba,ra,nba;
		int col;
		CDPoint ptcen_old	;
		sa = ((CArc*)pDrawRpc)->GetAngleStart();
		ea = ((CArc*)pDrawRpc)->GetAngleEnd();
		ra = ((CArc*)pDrawRpc)->GetRadius();
		ptcen_old = ((CArc*)pDrawRpc)->GetCenterPoint();
		col = pDrawRpc->GetColorNo();

		ba = ((CArc*)pDrawRpc)->GetBetweenAng();
		pDrawRpc->SetColor(color);
		((CArc*)pDrawRpc)->SetRadius(rad);
		pDrawRpc->SetOriginPoint(ptCen);
		((CArc*)pDrawRpc)->SetAngle(ptInt1,ptInt2);

//		pReplace->ResetData(pReplace->GetMoveType(),color,ptCen,fabs(rad),ptInt1,ptInt2);
		nba = ((CArc*)pDrawRpc)->GetBetweenAng();
		ba -= nba;
		if(fabs(ba) < 0.5)
		{
			pDrawCur->SetPoint(ptInt1,FALSE);
			pDrawNext->SetPoint(ptInt2);
			return TRUE;
		}
		else
		{
			((CArc*)pDrawRpc)->SetAngle(sa,ea);
			((CArc*)pDrawRpc)->SetRadius(ra);
			((CArc*)pDrawRpc)->SetOriginPoint(ptcen_old);
			pReplace->SetColor(col);
			return FALSE;
		}
	}
	else
		return FALSE;
	return TRUE;
}

CCl_Ele * CCl_Ele::CircleQuart(CCl_Ele * pNext,int color,double rad ,int nDir,double angMin,double angMax,BOOL bCheck)
{
	CCl_Ele *	pNewEle = NULL;
	CCl_Ele * pCur = this;
	ASSERT(pNext);
	double ang = GetBetweenAngle(pNext);
	double angReal;
	angReal = (nDir == OFFSET_RIGHT) ? -ang : ang;
	if((angReal >= angMin) && (angReal < angMax))
	{  // 사이각안에 포함되어 있을때
		short int gcode;
		int rt;
		CDPoint pt1,pt2,ptCen,ptInt1,ptInt2;
		ptCen = pCur->GetXYPoint();
		pt1 = pCur->GetPoint(ptCen,rad,TRUE);
		pt2 = pNext->GetPoint(ptCen,rad,FALSE);
		CCircle cir(ptCen,rad);
		ELEMENT ele;
		if((pCur->GetMoveType() == MOVE_LINE) && (pNext->GetMoveType() == MOVE_LINE))
		{
			rt = ((CLine*)pCur->GetElement())->Intersection(&cir,pt1,ptInt1,ele);
			rt = ((CLine*)pNext->GetElement())->Intersection(&cir,pt2,ptInt2,ele);
		}
		else if((pCur->GetMoveType() == MOVE_LINE) && (pNext->GetMoveType() != MOVE_LINE))
		{
			rt = ((CLine*)pCur->GetElement())->Intersection(&cir,pt1,ptInt1,ele);
			rt = ((CArc*)pNext->GetElement())->Intersection(&cir,pt2,ptInt2,ele);
		}
		else if((pCur->GetMoveType() != MOVE_LINE) && (pNext->GetMoveType() == MOVE_LINE))
		{
			rt = ((CArc*)pCur->GetElement())->Intersection(&cir,pt1,ptInt1,ele);
			rt = ((CLine*)pNext->GetElement())->Intersection(&cir,pt2,ptInt2,ele);
		}
		else if((pCur->GetMoveType() != MOVE_LINE) && (pNext->GetMoveType() != MOVE_LINE))
		{
			rt = ((CArc*)pCur->GetElement())->Intersection(&cir,pt1,ptInt1,ele);
			rt = ((CArc*)pNext->GetElement())->Intersection(&cir,pt2,ptInt2,ele);
		}
		gcode = (ang > 0.) ? MOVE_ARC_CW : MOVE_ARC_CCW;
		pNewEle = new CCl_Ele(gcode,color,ptCen,rad,ptInt1,ptInt2);
		pNewEle->SetProperty(pCur);
		pNewEle->SetCLType(INSERT_APP_AIRHOLE);
		pNewEle->SetColor(COLOR_UNDEL_OMOK);
	}
	return pNewEle;
}

CCl_Ele * CCl_Ele::CircleQuadrant_3(CCl_Ele * pNext,int color,double rad ,int nDir,double angMin,double angMax,BOOL bCheck)
{
	CCl_Ele *	pNewEle = NULL;
	CCl_Ele * pCur = this;
	ASSERT(pNext);
	double ang = GetBetweenAngle(pNext);
	double angReal,lng,offrad;
	angReal = (nDir == OFFSET_RIGHT) ? -ang : ang;
	offrad = (nDir == OFFSET_RIGHT) ? -rad : rad;

	if((angReal >= angMin) && (angReal < angMax))
	{  // 사이각안에 포함되어 있을때
		short int gcode;
		int rt;
		CDPoint pt1,pt2,ptCen,ptInt1,ptInt2;
		if((pCur->GetMoveType() == MOVE_LINE) && (pNext->GetMoveType() == MOVE_LINE))
		{
			CDraw * off1,* off2;
			ELEMENT ele;
			pt1 = pCur->GetXYPoint(FALSE);
			off1 = ((CLine*)pCur->GetElement())->Offset(offrad);
			off2 = ((CLine*)pNext->GetElement())->Offset(offrad);
			rt = off1->Intersection(off2,pt1,ptCen,ele);
			delete off1;
			delete off2;
			if(rt > 0)
			{
				((CLine*)pCur->GetElement())->IsPtOnLine(ptCen,ptInt1,lng);
				((CLine*)pNext->GetElement())->IsPtOnLine(ptCen,ptInt2,lng);
			}
			else
				return NULL;
		}
		else if((pCur->GetMoveType() == MOVE_LINE) && (pNext->GetMoveType() != MOVE_LINE))
		{
			CDraw * offLine;
			CDraw * offArc;
			ELEMENT ele;
			pt2 = pNext->GetXYPoint(FALSE);
			pt2 = pNext->GetExtendPoint(rad,pt2,TRUE);
			offLine = ((CLine*)pCur->GetElement())->Offset(offrad);
			offArc = ((CArc*)pNext->GetElement())->Offset(offrad);
			rt = offLine->Intersection(offArc,pt2,ptCen,ele);
			delete offLine;
			delete offArc;
			if(rt > 0)
			{
				((CLine*)pCur->GetElement())->IsPtOnLine(ptCen,ptInt1,lng);
				((CArc*)pNext->GetElement())->IsPtOnLine(ptCen,ptInt2,lng);
			}
			else
				return NULL;
		}
		else if((pCur->GetMoveType() != MOVE_LINE) && (pNext->GetMoveType() == MOVE_LINE))
		{
			CDraw * offLine;
			CDraw * offArc;
			ELEMENT ele;
			pt2 = pCur->GetXYPoint();
			pt2 = pCur->GetPoint(pt2,rad,FALSE);
			offLine = ((CLine*)pNext->GetElement())->Offset(offrad);
			offArc = ((CArc*)pCur->GetElement())->Offset(offrad);
			rt = offLine->Intersection(offArc,pt2,ptCen,ele);
			delete offLine;
			delete offArc;
			if(rt > 0)
			{
				((CLine*)pNext->GetElement())->IsPtOnLine(ptCen,ptInt2,lng);
				((CArc*)pCur->GetElement())->IsPtOnLine(ptCen,ptInt1,lng);
			}
			else
				return NULL;
		}
		else if((pCur->GetMoveType() != MOVE_LINE) && (pNext->GetMoveType() != MOVE_LINE))
		{
			CDraw * offArc,* offArc2;
			ELEMENT ele;
			pt2 = pCur->GetXYPoint();
			pt2 = pCur->GetPoint(pt2,rad,FALSE);
			offArc = ((CArc*)pCur->GetElement())->Offset(offrad);
			offArc2 = ((CArc*)pNext->GetElement())->Offset(offrad);
			rt = offArc->Intersection(offArc2,pt2,ptCen,ele);
			delete offArc;
			delete offArc2;
			if(rt > 0)
			{
				((CArc*)pCur->GetElement())->IsPtOnLine(ptCen,ptInt1,lng);
				((CArc*)pNext->GetElement())->IsPtOnLine(ptCen,ptInt2,lng);
			}
			else
				return NULL;
		}

		gcode = (ang > 0.) ? MOVE_ARC_CW : MOVE_ARC_CCW;
		pNewEle = new CCl_Ele(gcode,color,ptCen,rad,ptInt1,ptInt2);
		pNewEle->SetProperty(pCur);
		pNewEle->SetCLType(INSERT_APP_AIRHOLE);
		pNewEle->SetColor(COLOR_UNDEL_OMOK);
	}
	return pNewEle;
}

CCl_Ele * CCl_Ele::Fillet(CCl_Ele * pNext,int color,double rad ,int nDir,double angMin,double angMax,BOOL bCheck)
{
	CCl_Ele *	pNewEle = NULL;
	CCl_Ele * pCur = this;
	ASSERT(pNext);
	double ang = GetBetweenAngle(pNext);
	double angReal,lng;
	angReal = (nDir == OFFSET_RIGHT) ? -ang : ang;

	if(fabs(angReal) < ZERO)
		return NULL;
	if((angReal >= angMin) && (angReal < angMax))
	{  // 사이각안에 포함되어 있을때
		short int gcode;
		int rt;
		CDPoint pt1,pt2,ptCen,ptInt1,ptInt2;
		switch(this->GetMoveType())
		{
			case MOVE_LINE:
			{
				rt = EdgeUnderCut_Type_Line(pNext,rad,1.,ptCen,pt1,pt2);
			}break;
			case MOVE_ARC_CW:
			case MOVE_ARC_CCW:
			{
				rt = EdgeUnderCut_Type_Arc(pNext,rad,1.,ptCen,pt1,pt2);
			}break;
			case MOVE_LWPLINE:
			{
				rt = EdgeUnderCut_Type_PLine(pNext,rad,1.,ptCen,pt1,pt2);
			}break;
		}

		if(rt > 0)
		{
			int noInt;
			double lngInt;
			gcode = (ang > 0.) ? MOVE_ARC_CCW : MOVE_ARC_CW;
			CCircle cir(ptCen,rad);
#ifdef _DEBUG
cir.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
#endif
			ptInt1 = this->GetElement()->Intersect(&cir,pt1,noInt,lngInt);
 			ptInt2 = pNext->GetElement()->Intersect(&cir,pt2,noInt,lngInt);
#ifdef _DEBUG
ptInt1.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
ptInt2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
#endif
			pNewEle = new CCl_Ele(gcode,COLOR_UNDEL_OMOK,ptCen,rad,ptInt1,ptInt2);
			pNewEle->SetProperty(this);
			pNewEle->SetCLType(INSERT_OMOK_AIRHOLE);
			pNewEle->SetColor(COLOR_UNDEL_OMOK);
			if(this->GetMoveType() == MOVE_LWPLINE)
				((CLWPolyLine*)this->GetElement())->RemovePoint(&ptInt1,FALSE);
			if(pNext->GetMoveType() == MOVE_LWPLINE)
				((CLWPolyLine*)pNext->GetElement())->RemovePoint(&ptInt2,TRUE);
/*

		gcode = (ang > 0.) ? MOVE_ARC_CCW : MOVE_ARC_CW;
		pNewEle = new CCl_Ele(gcode,color,ptCen,rad,ptInt1,ptInt2);
		pNewEle->SetProperty(pCur);
		pNewEle->SetCLType(INSERT_APP_AIRHOLE);
		pNewEle->SetColor(COLOR_UNDEL_OMOK);
*/
		lng = pNewEle->GetElement()->GetLength();
		if(lng > (pNewEle->GetElement()->GetRadius() * PI))
		{
			pNewEle->SwapArcElement();
		}
#ifdef _DEBUG
ptInt1.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
ptInt2.glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(0,255,0));
pNewEle->glPlotEntity(g_hdcDrawView,g_gl_hRC,g_pDrawView,RGB(255,0,0));
#endif
		}
		else return NULL;
	}
	return pNewEle;
}
// CCl_Ele 멤버 함수
void CCl_Ele::SwapArcElement()
{
//	((CArc*)GetElement())->SwapAngleOnly();
	((CArc*)GetElement())->ReverseDir();
	
//	int dir = GetMoveType();
//	dir ^= 1;
//	SetMoveType(dir);
}

double CCl_Ele::BetweenAngWire(double a1, double a2)
{
	if(a1 < 0.)
		a1 = a1 + PI + PI;
	else if(a1 > (PI + PI))
		a1 = a1 - PI - PI;

	if(a2 < 0.)
		a2 = a2 + PI + PI;
	else if(a2 > (PI + PI))
		a2 = a2 - PI - PI;

	double a3,a4;
  a3 = a2 - a1;
  if(a3 < 0.)
		a3 += (PI * 2.);
  a3 = PI - a3;
  if((fabs(a2-a1) < 0.0001) || (fabs(a2+a1) < 0.0001))
		a3 = 0.;
	a4 = a3 * PI_DEG;
	return a4;
}


