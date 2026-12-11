#include "StdAfx.h"
#include <math.h>
#include "WireData.h"

#include "Wiresetinfor.h"

#include "global_draw.h"
#include "GlobalSet_Draw.h"

//#define NO_PUNCH_JOIN_DIST 6
//#define NO_PUNCH_JOIN_DIST 7
//#define NO_PUNCH_JOIN_DIST 8



CWireData::CWireData(void)
{
	m_pGridDouble = NULL;
	m_pGrid_ch = NULL;
	SetHeader = NULL;
	m_dMiscArray = NULL;
	m_sNameMhc.Empty();
	m_sFileName.Empty();
	m_strComment.Empty();
	m_sLng2nd.Empty();
	m_sLng3rd.Empty();
}


CWireData::~CWireData(void)
{
	RemoveWire_Condition();
}

void CWireData::Initial()
{
	int i,j,k,len;
	int size;
	int cnt = 1;

	SetHeader = new double [SETTING_PAGE_DATA_MAX_ARRAY];
	len = _msize(SetHeader);
	memset(SetHeader,0,len);

	m_dMiscArray = new double [MAX_DOUBLE_ARR];
	len = _msize(m_dMiscArray);
	memset(m_dMiscArray,0,len);

	m_pGridDouble = new double **[cnt];
	for (i = 0; i < cnt; i++)
	{
		m_pGridDouble[i] = new double *[MAX_ROW_GRID_2]; 
		for (k = 0; k < MAX_ROW_GRID_2; k++)
		{
			m_pGridDouble[i][k] = new double [MAX_MACHINE_NO]; 
			size = _msize(m_pGridDouble[i][k]);
			memset(m_pGridDouble[i][k],0,size);
		}
	}

	size = sizeof(TCHAR)*SIZE_DOUBLE_CHAR;
	m_pGrid_ch = new TCHAR ***[cnt]; 
	for (j = 0; j < cnt; j++)
	{
		m_pGrid_ch[j] = new TCHAR **[MAX_ROW_GRID_2]; 
		for (k = 0; k < MAX_ROW_GRID_2; k++)
		{
			m_pGrid_ch[j][k] = new TCHAR *[MAX_MACHINE_NO]; 
			for (i = 0; i < MAX_MACHINE_NO; i++)
			{
				m_pGrid_ch[j][k][i] = new TCHAR [SIZE_DOUBLE_CHAR]; 
				memset(m_pGrid_ch[j][k][i],0,size);
			}
		}
	}
	SetEjectMode(IsEjectPin_CutMode());
	m_sLng2nd = _T("");
	m_sLng3rd = _T("");
/*	SetLengthPunchJoinDist(pinfo->GetLengthPunchJoinDist());
	SetLengthPunchOffsetDist(pinfo->GetLengthPunchOffsetDist());
	SetCoreTotalLength(pinfo->GetCoreTotalLength());
	SetCoreTolerance(pinfo->GetCoreTolerance());
	SetCoreStep(pinfo->GetCoreStepLength());
	SetPauseLength(pinfo->GetPauseLength());
	SetColor(pinfo->GetColor());
*/
    SetComment(_T(""));
    SetMachineName(_T(""));
    SetFileName(_T(""));
}

void CWireData::RemoveWire_Condition()
{
	if(SetHeader == NULL) return;
	int cnt = GetCutNoGrid();

	int i,j,k;
	for (j = 0; j < cnt; j++)
	{
		for (i = 0; i < MAX_ROW_GRID_2; i++)
		{
				delete [] m_pGridDouble[j][i];
		}
			delete [] m_pGridDouble[j];
	}
	delete [] m_pGridDouble;

  for (j = 0; j < cnt; j++)
	{
		for (k = 0; k < MAX_ROW_GRID_2; k++)
		{
				for (i = 0; i < MAX_MACHINE_NO; i++)
				{
					delete [] m_pGrid_ch[j][k][i];
				}
				delete [] m_pGrid_ch[j][k];
			}
			delete [] m_pGrid_ch[j];
	}
	delete [] m_pGrid_ch;

	delete [] SetHeader;
	delete [] m_dMiscArray;
}

void CWireData::CopyData(CWireData * pinfo)
{
	int i,j,k,len;
	int size;
	int cnt = pinfo->GetCutNoGrid();
	SetHeader = new double [SETTING_PAGE_DATA_MAX_ARRAY];
	len = _msize(SetHeader);
	memcpy(SetHeader,pinfo->SetHeader,len);

	m_dMiscArray = new double [MAX_DOUBLE_ARR];
	len = _msize(m_dMiscArray);
	memcpy(m_dMiscArray,pinfo->m_dMiscArray,len);

	m_pGridDouble = new double **[cnt];
	for (i = 0; i < cnt; i++)
	{
		m_pGridDouble[i] = new double *[MAX_ROW_GRID_2]; 
		for (k = 0; k < MAX_ROW_GRID_2; k++)
		{
			m_pGridDouble[i][k] = new double [MAX_MACHINE_NO]; 
			size = _msize(m_pGridDouble[i][k]);
			memcpy(m_pGridDouble[i][k],pinfo->m_pGridDouble[i][k],size);
		}
	}

	size = sizeof(TCHAR)*SIZE_DOUBLE_CHAR;
	m_pGrid_ch = new TCHAR ***[cnt]; 
	for (j = 0; j < cnt; j++)
	{
		m_pGrid_ch[j] = new TCHAR **[MAX_ROW_GRID_2]; 
		for (k = 0; k < MAX_ROW_GRID_2; k++)
		{
			m_pGrid_ch[j][k] = new TCHAR *[MAX_MACHINE_NO]; 
			for (i = 0; i < MAX_MACHINE_NO; i++)
			{
				m_pGrid_ch[j][k][i] = new TCHAR [SIZE_DOUBLE_CHAR]; 
				memcpy(m_pGrid_ch[j][k][i],pinfo->m_pGrid_ch[j][k][i],size);
			}
		}
	}
	SetEjectMode(IsEjectPin_CutMode());
	m_sLng2nd = pinfo->m_sLng2nd;
	m_sLng3rd = pinfo->m_sLng3rd;
/*	SetLengthPunchJoinDist(pinfo->GetLengthPunchJoinDist());
	SetLengthPunchOffsetDist(pinfo->GetLengthPunchOffsetDist());
	SetCoreTotalLength(pinfo->GetCoreTotalLength());
	SetCoreTolerance(pinfo->GetCoreTolerance());
	SetCoreStep(pinfo->GetCoreStepLength());
	SetPauseLength(pinfo->GetPauseLength());
	SetColor(pinfo->GetColor());
*/

    SetComment(pinfo->GetComment());
    SetMachineName(pinfo->GetMachineName());
    SetFileName(pinfo->GetFileName());
}

void CWireData::SetData(CWireSetInfor * pinfo)
{
	ASSERT(pinfo);
	int i,j,k,l,len,size;
	int no_cut,no_mat,no_thk,no_Repeat;
	no_Repeat = pinfo->GetCutNo();
	no_Repeat++;
//	no_mach = g_pWireSetInfor->GetMachineNo(WIRE_LOAD_MACH);
	no_cut = pinfo->GetCutNoGrid();
	no_mat = pinfo->GetMatrialNo();
	no_thk = pinfo->GetThickNo();

	SetHeader = new double [SETTING_PAGE_DATA_MAX_ARRAY];
	len = _msize(SetHeader);
	memcpy(SetHeader,pinfo->GetHeader(),len);

	SetHeader[NO_CL_COLOR] = pinfo->GetShareData(COL_POS_COLOR);
//	UINT org = SetHeader[NO_CL_COLOR];

	m_dMiscArray = new double [MAX_DOUBLE_ARR];
	len = _msize(m_dMiscArray);
	memcpy(m_dMiscArray,pinfo->m_dMiscArray,len);

	m_pGridDouble = new double **[no_cut];
	for (k = 0; k < no_cut; k++)
	{
		m_pGridDouble[k] = new double *[MAX_ROW_GRID_2]; 
		for (l = 0; l < MAX_ROW_GRID_2; l++)
		{
			m_pGridDouble[k][l] = new double [MAX_MACHINE_NO]; 
			size = _msize(m_pGridDouble[k][l]);
			memcpy(m_pGridDouble[k][l],pinfo->m_pGridDouble[no_Repeat-1][no_mat][no_thk][k][l],size);
		}
	}

	size = sizeof(TCHAR)*SIZE_DOUBLE_CHAR;
	m_pGrid_ch = new TCHAR ***[no_cut]; 
	for (i = 0; i < no_cut; i++)
	{
		m_pGrid_ch[i] = new TCHAR **[MAX_ROW_GRID_2]; 
		for (j = 0; j < MAX_ROW_GRID_2; j++)
		{
			m_pGrid_ch[i][j] = new TCHAR *[MAX_MACHINE_NO]; 
			for (k = 0; k < MAX_MACHINE_NO; k++)
			{
				m_pGrid_ch[i][j][k] = new TCHAR [SIZE_DOUBLE_CHAR]; 
				memcpy(m_pGrid_ch[i][j][k],pinfo->m_pGrid_ch[no_Repeat-1][no_mat][no_thk][i][j][k],size);
			}
		}
	}
	SetEjectMode(IsEjectPin_CutMode());
	m_sLng2nd = pinfo->GetLength2ndCondition();
	m_sLng3rd = pinfo->GetLength3rdCondition();
	SetLengthPunchJoinDist(pinfo->GetLengthPunchJoinDist());
	SetLengthPunchOffsetDist(pinfo->GetLengthPunchOffsetDist());
	SetCoreTotalLength(pinfo->GetCoreTotalLength());
	SetCoreTolerance(pinfo->GetCoreTolerance());
	SetCoreStep(pinfo->GetCoreStepLength());
	SetPauseLength(pinfo->GetPauseLength());
	SetColor(pinfo->GetColor());
	SetFileName(pinfo->GetFileName());
	SetMachineName(pinfo->GetMachineName());
	SetComment(pinfo->GetComment());
#ifdef _DEBUG
	for (k = 0; k < no_cut; k++)
	{
			for (l = 0; l < MAX_ROW_GRID_2; l++)
			TRACE(_T("double grid %0.3f,%0.3f,%0.3f,%0.3f,%0.3f\n"),m_pGridDouble[k][l][0],m_pGridDouble[k][l][1],m_pGridDouble[k][l][2],
				m_pGridDouble[k][l][3],m_pGridDouble[k][l][4]);
	}
#endif
//	str.Format(_T("**Err SetData cnt %d"),no_cut);
//	g_SendMessageLog(MSG_COMMAND_STR,0,(PVOID)&str);
}

int CWireData::GetWaterPiercing()
{
	int rt = GetSequenceMode();
	return rt;
}

void CWireData::SetWaterPiercing(int n)
{
	SetSequenceMode(n);
}

void CWireData::ReverseCondition()
{
	int no = GetCuttingNo();
	int dir;
	dir = GetTurnType();
	dir ^= 1;
	SetTurnType(dir);
	for(int i =0; i < no; i++)
	{
		dir = GetOffsetDir(i) ^ 3;
		SetOffsetDir(i,dir);
		if((GetGridTaperDir(i) == 1) || (GetGridTaperDir(i) == 2))
		{
			double ang = 0 - GetGridTaperAngle(i);
			SetGridTaperAngle(i,ang);
		}

	}
}

CString CWireData::GetFileName()
{
	return m_sFileName;
}
void CWireData::SetFileName(CString str)
{
	m_sFileName = str;
}
void CWireData::SetMachineName(CString str)
{
	m_sNameMhc = str;
}

 CString CWireData::GetMachineName()
 {
	 return m_sNameMhc;
 }

void CWireData::ReleaceData(CWireSetInfor * pinfo)
{
	int i,j,k,len,size;
	int no_mach,no_cut,no_mat,no_thk,no_Repeat;

		pinfo->SetMachineNo(GetMachineNo());
		pinfo->SetMatrialNo(GetMatrialNo());
		pinfo->SetThickNo(GetThickNo());
		pinfo->SetCuttingNo(GetCutNo()+1);


	no_Repeat = pinfo->GetCutNo();
	no_Repeat++;
	no_mach = GetMachineNo();
	no_cut = GetCutNoGrid();
	no_mat = GetMatrialNo();
	no_thk = GetThickNo();
	len = _msize(SetHeader);
//	CString str;
//	str.Format(_T("**Err ReleaceData cnt %d"),no_cut);
//	g_SendMessageLog(MSG_LOG,0,(PVOID)&str);
	memcpy(pinfo->GetHeader(),SetHeader,len);

	pinfo->SetShareData(COL_POS_COLOR,SetHeader[NO_CL_COLOR]);
//	UINT org = pinfo->GetShareData(COL_POS_COLOR);

	len = _msize(m_dMiscArray);
//	ZeroMemory(pinfo->SetHeader,len);
	memcpy(pinfo->m_dMiscArray,m_dMiscArray,len);

	for (i = 0; i < no_cut; i++)
		for (k = 0; k < MAX_ROW_GRID_2; k++)
		{
			size = _msize(m_pGridDouble[i][k]);
			memcpy(pinfo->m_pGridDouble[no_Repeat-1][no_mat][no_thk][i][k],m_pGridDouble[i][k],size);
		}

	for (i = 0; i < no_cut; i++)
		for (j = 0; j < MAX_ROW_GRID_2; j++)
			for (k = 0; k < MAX_MACHINE_NO; k++)
			{
				size = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
				ZeroMemory(pinfo->m_pGrid_ch[no_Repeat-1][no_mat][no_thk][i][j][k],size);
				size = _msize(m_pGrid_ch[i][j][k]);
				memcpy(pinfo->m_pGrid_ch[no_Repeat-1][no_mat][no_thk][i][j][k],m_pGrid_ch[i][j][k],size);
			}

	return;
/*
	pinfo->SetElec2ndCondition(GetElec2ndCondition());
	pinfo->SetElec3rdCondition(GetElec3rdCondition());
	pinfo->SetSquenceStr(GetSquenceStr());

	pinfo->SetLengthPunchJoinDist(GetLengthPunchJoinDist());
	pinfo->SetLengthPunchOffsetDist(GetLengthPunchOffsetDist());
	pinfo->SetCoreTotalLength(GetCoreTotalLength());
	pinfo->SetCoreTolerance(GetCoreTolerance());
	pinfo->SetCoreStepLength(GetCoreStepLength());
	pinfo->SetPauseLength(GetPauseLength());
	pinfo->SetColor(GetColor());

	pinfo->SetEjectAngle_0(GetEjectAngle_0());
	pinfo->SetEjectAngle_1(GetEjectAngle_1());
	pinfo->SetEjectAngle_2(GetEjectAngle_2());
	pinfo->SetEjectAngle_3(GetEjectAngle_3());
	pinfo->SetEjectLength_st(GetEjectLength_st());
	pinfo->SetEjectAngle_ht(GetEjectAngle_ht());
	pinfo->SetEjectAngle_Second(GetEjectAngle_Second());
	pinfo->SetEjectMode(GetEjectMode());
	pinfo->SetEjectLength_Land(GetEjectLength_Land());
*/
}

void CWireData::SetWaterjetCondition()
{
	SetCorelessCut(FALSE);
	SetPause(FALSE);
	SetSequenceMode(SQC_COMPLETE);
	SetPathType(PATH_ONE_WAY);
	SetGridTaperDir(0,NO_TAPER);
	SetCodeBefor_Rct(2);
	SetApp2nd(FALSE);
	SetApproachType(0,0);
	SetRetractType(0,0);
	SetStriperUnused(TRUE);
	SetIncornerUnused(TRUE);
	SetOutcornerUnused(TRUE);
	SetInitial_AppCode(0,_T(""));
	SetTaperHt(3);
	SetEDMHt(3);
	SetTaperEndHt(0);
}

void CWireData::SetMarkingCondition()
{
	SetAppNorLength(0,0);
	SetAppExtLength(0,0);
	SetRctNorLength(0,0);
	SetRctExtLength(0,0);
	SetOffsetDir(0,OFFSET_ON);
}


double CWireData::GetHtProduct(){return fabs(GetTaperHt() - GetTaperEndHt());}

//double CWireData::GetEjectAngle_0(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,0);}
double CWireData::GetEjectAngle_0(){return GetGridTaperAngle(0);}
double CWireData::GetEjectAppClearance(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,1);}
double CWireData::GetEjectLandClearance(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,3);}
double CWireData::GetEjectSideClearance(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,2);}
//double CWireData::GetEjectAngle_3(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,3);}
double CWireData::GetEject_lng_Pause(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,4);}
//double CWireData::GetEjectAngle_ht(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,0);}
//double CWireData::GetEjectAngle_Second(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,1);}
int CWireData::GetEjectMode(){return (int)GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,2);}
double CWireData::GetEjectLength_Land(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,3);}

//void CWireData::SetEjectAngle_0(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,0,dd);}
void CWireData::SetEjectAngle_0(double dd){SetGridTaperAngle(0,dd);}
void CWireData::SetEjectAppClearance(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,1,dd);}
void CWireData::SetEjectSideClearance(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,2,dd);}
void CWireData::SetEjectLandClearance(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,3,dd);}
//void CWireData::SetEjectAngle_3(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,3,dd);}
void CWireData::SetEject_lng_Pause(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,4,dd);}
//void CWireData::SetEjectAngle_ht(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,0,dd);}
//void CWireData::SetEjectAngle_Second(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,1,dd);}
void CWireData::SetEjectMode(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,2,dd);}
void CWireData::SetEjectLength_Land(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,3,dd);}


int CWireData::IsEjectPin_CutMode()
{
	int rt = -1;
	int cnt;
	cnt = GetCutNoGrid();
	BOOL r1,r2;
	r1 = r2 = FALSE;
	int mode;
	for(int i =0;i < cnt; i++)
	{
		mode = GetGridTaperDir(i);
		if(mode == EJECT_TAPER)
			r1 = TRUE;
		else if(mode != EJECT_TAPER)
			r2 = TRUE;
	}
	rt = r1 + r2;
	if(r1 == FALSE)
		rt = 0;
	return rt;
}

bool CWireData::Compare(CWireData * pTag)
{
//	if(GetTurnType() != pTag->GetTurnType())
//		return false;
//	if(GetPathType() != pTag->GetPathType())
//		return false;
	if(GetCuttingNo() != pTag->GetCuttingNo())
		return false;
	int cnt = GetCutNoGrid();
	for(int i =0; i< cnt; i++)
//		for(int j=0;j<MAX_ROW_GRID;j++)
		for(int j=0;j<2;j++)
			for(int k=0;k<MAX_MACHINE_NO;k++)
			{
				if(m_pGridDouble[i][j][k] != pTag->m_pGridDouble[i][j][k])
					return false;
			}
	return true;
}

void CWireData::SetCuttingNo(int no)
{
	int i;
	i = (int)SetHeader[NO_CUTTING];
	i >>= 8;
	i <<= 8;
	SetHeader[NO_CUTTING] = (double)(i + no);
}

int CWireData::GetCuttingNo(BOOL bSave)
{
	int no = (int)SetHeader[NO_CUTTING];
	no &= 0xff;
// ㅈ펀치및 자동 가공은 1회 추가
	if(bSave == FALSE)
	{
		if((GetPathType() == PATH_PUNCH) || (GetPathType() == PATH_AUTO_ONE) || (GetPathType() == PATH_AUTO_ZIGZAG))
		{
/*			int cnt = GetPunchBridgeNo();
			if(cnt > 0)
			{
				no *= cnt;
				no += cnt;
			}
			else
				no++;
*/
			no++;
		}
		if(IsCorelessCut())
			no++;
	}
	return no;
}


int CWireData::GetCutNoGrid()
{
	int no = (int)SetHeader[NO_CUTTING];
	no &= 0xff;
	int nPath = GetPathType();
	if((GetPathType() == PATH_PUNCH) || (GetPathType() == PATH_AUTO_ONE) || (GetPathType() == PATH_AUTO_ZIGZAG))
		no++;
	else if(IsCorelessCut())
		no++;
	return no;
}


int CWireData::GetCutNo()
{
	int no = (int)SetHeader[NO_CUTTING];
	no &= 0xff;
	no--;
	if(no == -1)
		no = 0;
	return no;
}

int CWireData::GetMachineNo()
{
	int no = (int)SetHeader[NO_MACH];
	no &= 0xf000;
	no >>= 12;
	return no;
}

void CWireData::SetMachineNo(int cnt)
{
	UINT no = (int)SetHeader[NO_MACH];
	UINT rvs = 0xfff;
	no &= rvs;
	cnt <<= 12;
	no += cnt;
	SetHeader[NO_MACH] = (double)no;
}

int CWireData::GetMatrialNo()
{
	UINT org = (UINT)SetHeader[NO_MACH];
	return WFIELD_GET(org, POSINDI_MATRIAL, MACH_SHIFT);
/*	int no = (int)SetHeader[NO_MACH];
	no &= 0xf00;
	no >>= 8;
	return no;
*/
}

void CWireData::SetMatrialNo(int val)
{
	UINT org = (int)SetHeader[NO_MACH];
	WFIELD_SET(org, POSINDI_MATRIAL, MACH_SHIFT, val);
	SetHeader[NO_MACH] = (double)org;
}

int CWireData::GetThickNo()
{
	UINT org = (int)SetHeader[NO_MACH];
	return WFIELD_GET(org, POSINDI_THICK, THICK_SHIFT);
}

void CWireData::SetThickNo(int cnt)
{
	UINT org = (int)SetHeader[NO_MACH];
	WFIELD_SET(org, POSINDI_THICK, THICK_SHIFT, cnt);
	SetHeader[NO_MACH] = (double)org;
}


int CWireData::GetApproachType(int _no)
{
	return (int)GetGridData(_no,WIRE_ARR_APPTYPE);
}
void CWireData::SetApproachType(int _no,int val)
{
	SetGridData(_no,WIRE_ARR_APPTYPE,(double)val);
}

int CWireData::GetCutPathMode(int no)
{
	return (UINT)GetGridData(no,WIRE_ARR_CUTMODE);
}

void CWireData::SetGridCutModeDir(int nBit,int val)
{
	UINT org = (UINT)GetGridData(nBit,WIRE_ARR_CUTMODE);
	org = (org & ~0x0F) | ((UINT)val & 0x0F);
	SetGridData(nBit,WIRE_ARR_CUTMODE,(double)org);
}
int CWireData::GetGridCutModeDir(int nBit) 
{
	UINT org = 0;
	if((GetPathType() == PATH_PUNCH) || (GetPathType() == PATH_AUTO_ONE) || (GetPathType() == PATH_AUTO_ZIGZAG))
	{
		int cnt = GetCutNoGrid()-1;
		int i = GetPunchBridgeNo();
		if(i == 1)
		{
			org = (UINT)GetGridData(nBit,WIRE_ARR_CUTMODE);
			org &= 0x0f;
			return org;
		}
		else
		{
			int noMain = cnt * i;
			if(nBit >= noMain)
				return PATH_MODE_CUTOFF;
			else
			{
				org = nBit % cnt;
				if(org == 0)
					org = PATH_MODE_CUTOFF;
			}
		}
	}
	else
	{
		org = (UINT)GetGridData(nBit,WIRE_ARR_CUTMODE);
		org &= 0x0f;
	}
	return org;
}

int CWireData::GetAppEdgeType()
{
	UINT org = (UINT)GetShareData();
	return WFIELD_GET(org, POSINDI_PATH_REVERSE, APP_EDGE_SHIFT);
}  // 수직 or Edge 진입
void CWireData::SetAppEdgeType(int ntype)
{
	UINT org = (UINT)GetGridData(NO_COL_POS_INDI,ROW_POS_SAVE);
	if(ntype) org |=  POSINDI_PATH_REVERSE;   // 0x20
	else      org &= ~POSINDI_PATH_REVERSE;
	SetGridData(NO_COL_POS_INDI,ROW_POS_SAVE,(double)org);

}  // 수직 or Edge 진입

/////////////////////////////////////////////////////////////////////////////
//  Rewritten to use the bit defines / macros in WireSetInfor.h
//  - magic numbers removed
//  - org += rt  ->  WBIT_SET / WFIELD_SET   (no carry corruption)
//  - rt <<= n removed (BOOL arg != 1 no longer spills into next bit)
/////////////////////////////////////////////////////////////////////////////

int CWireData::GetPunchBridgeNo()
{
	UINT org = (UINT)SetHeader[NO_PUNCH_BRIDGE];
	return (int)(org >> PUNCHBRIDGE_NO_SHIFT);
}

void CWireData::SetPunchBridgeNo(int no)
{
	UINT org = (UINT)SetHeader[NO_PUNCH_BRIDGE];
	org = (org & PUNCHBRIDGE_LOW_MASK) | ((UINT)no << PUNCHBRIDGE_NO_SHIFT);
	SetHeader[NO_PUNCH_BRIDGE] = (double)org;
}

int CWireData::GetColor()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return (int)(org & CLCOLOR_COLOR);
}

void CWireData::SetColor(int col)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WFIELD_SET(org, CLCOLOR_COLOR, 0, col);
	SetHeader[NO_CL_COLOR] = (double)org;
}

////////////////////////////////////////////////////////
BOOL CWireData::IsApproachRadiusUnused()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return WBIT_TEST(org, CLCOLOR_APP_RAD_UNUSED);
}
void CWireData::SetApproachRadiusUnused(BOOL rt)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WBIT_SET(org, CLCOLOR_APP_RAD_UNUSED, rt);
	SetHeader[NO_CL_COLOR] = (double)org;
}

BOOL CWireData::IsApproachExtendLngUnused()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return WBIT_TEST(org, CLCOLOR_APP_EXTLNG_UNUSED);
}
void CWireData::SetApproachExtendLngUnused(BOOL rt)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WBIT_SET(org, CLCOLOR_APP_EXTLNG_UNUSED, rt);
	SetHeader[NO_CL_COLOR] = (double)org;
}

BOOL CWireData::IsApproachNormalLngUnused()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return WBIT_TEST(org, CLCOLOR_APP_NORLNG_UNUSED);
}
void CWireData::SetApproachNormalLngUnused(BOOL rt)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WBIT_SET(org, CLCOLOR_APP_NORLNG_UNUSED, rt);
	SetHeader[NO_CL_COLOR] = (double)org;
}

BOOL CWireData::IsApproachCodeUnused()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return WBIT_TEST(org, CLCOLOR_APP_CODE_UNUSED);
}
void CWireData::SetApproachCodeUnused(BOOL rt)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WBIT_SET(org, CLCOLOR_APP_CODE_UNUSED, rt);
	SetHeader[NO_CL_COLOR] = (double)org;
}

BOOL CWireData::IsRetractRadiusUnused()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return WBIT_TEST(org, CLCOLOR_RCT_RAD_UNUSED);
}
void CWireData::SetRetractRadiusUnused(BOOL rt)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WBIT_SET(org, CLCOLOR_RCT_RAD_UNUSED, rt);
	SetHeader[NO_CL_COLOR] = (double)org;
}

BOOL CWireData::IsRetractExtendLngUnused()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return WBIT_TEST(org, CLCOLOR_RCT_EXTLNG_UNUSED);
}
void CWireData::SetRetractExtendLngUnused(BOOL rt)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WBIT_SET(org, CLCOLOR_RCT_EXTLNG_UNUSED, rt);
	SetHeader[NO_CL_COLOR] = (double)org;
}

BOOL CWireData::IsRetractNormalLngUnused()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return WBIT_TEST(org, CLCOLOR_RCT_NORLNG_UNUSED);
}
void CWireData::SetRetractNormalLngUnused(BOOL rt)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WBIT_SET(org, CLCOLOR_RCT_NORLNG_UNUSED, rt);
	SetHeader[NO_CL_COLOR] = (double)org;
}

BOOL CWireData::IsRetractCodeUnused()
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	return WBIT_TEST(org, CLCOLOR_RCT_CODE_UNUSED);
}
void CWireData::SetRetractCodeUnused(BOOL rt)
{
	UINT org = (UINT)SetHeader[NO_CL_COLOR];
	WBIT_SET(org, CLCOLOR_RCT_CODE_UNUSED, rt);
	SetHeader[NO_CL_COLOR] = (double)org;
}
////////////////////////////////////////////////////////

BOOL CWireData::IsPunchBridgeEnd()
{
	if(IsPunchCut() == FALSE) return FALSE;
	UINT org = (UINT)GetShareData();
	return WBIT_TEST(org, POSINDI_PUNCH_BRIDGE_END);
}
void CWireData::SetPunchBridgeEnd(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_PUNCH_BRIDGE_END, rt);
	SetShareData((double)org);
}

BOOL CWireData::IsAppCode_to_MainCnd()
{
	UINT org = (UINT)GetShareData();
	return WBIT_TEST(org, POSINDI_APPCODE_TO_MAINCND);
}
void CWireData::SetAppCode_to_MainCnd(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_APPCODE_TO_MAINCND, rt);
	SetShareData((double)org);
}

BOOL CWireData::IsSplitLayer()
{
	UINT org = (UINT)GetShareData();
	return WBIT_TEST(org, POSINDI_SPLIT_LAYER);
}
void CWireData::SetSplitLayer(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_SPLIT_LAYER, rt);
	SetShareData((double)org);
}

BOOL CWireData::IsStriperUnused()
{
	UINT org = (UINT)GetShareData();
	return WBIT_TEST(org, POSINDI_STRIPER_UNUSED);
}
void CWireData::SetStriperUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_STRIPER_UNUSED, rt);
	SetShareData((double)org);
}

BOOL CWireData::IsOutcornerUnused()
{
	UINT org = (UINT)GetShareData();
	return WBIT_TEST(org, POSINDI_OUTCORNER_UNUSED);
}
void CWireData::SetOutcornerUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_OUTCORNER_UNUSED, rt);
	SetShareData((double)org);
}

BOOL CWireData::IsIncornerUnused()
{
	UINT org = (UINT)GetShareData();
	return WBIT_TEST(org, POSINDI_INCORNER_UNUSED);
}
void CWireData::SetIncornerUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_INCORNER_UNUSED, rt);
	SetShareData((double)org);
}

BOOL CWireData::IsSplitPunch()
{
	UINT org = (UINT)GetShareData();
	return WBIT_TEST(org, POSINDI_SPLIT_PUNCH);
}
void CWireData::SetSplitPunch(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_SPLIT_PUNCH, rt);
	SetShareData((double)org);
}

void CWireData::SetApproachAngle(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_APPROACH_ANGLE, rt);
	SetShareData((double)org);
}

BOOL CWireData::IsUnderCutRecover()
{
	UINT org = (UINT)GetShareData();
	return WBIT_TEST(org, POSINDI_UNDERCUT_RECOVER);
}
void CWireData::SetUnderCutRecover(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	WBIT_SET(org, POSINDI_UNDERCUT_RECOVER, rt);
	SetShareData((double)org);
}

//  bit 18-19 is a 2bit field -> use WFIELD_* (return value 0..3 preserved)
BOOL CWireData::IsPause()
{
	UINT org = (UINT)GetShareData();
	return (BOOL)WFIELD_GET(org, POSINDI_PAUSE, POSINDI_PAUSE_SHIFT);
}
void CWireData::SetPause(BOOL i)
{
	UINT org = (UINT)GetShareData();
	WFIELD_SET(org, POSINDI_PAUSE, POSINDI_PAUSE_SHIFT, i);
	SetShareData((double)org);
}

BOOL CWireData::GetThreadType(int no)
{
	int nodir = (int)GetGridData(0,WIRE_ARR_THREAD,no);
	return nodir;
}  // 펀치 시작점으로
 void CWireData::SetThreadType(int no,int i)
 {
		SetGridData(0,WIRE_ARR_THREAD,no,(double)i);
 }  // 펀치 시작점으로

void CWireData::SetReturnHome(BOOL rt)
 {
	UINT org = (UINT)GetShareData();
	if (rt) org |=  POSINDI_HOMERETURN;
	else    org &= ~POSINDI_HOMERETURN;
	SetShareData((double)org);
}  // 펀치 시작점으로

void CWireData::SetColorCnd_Apply(BOOL rt)
 {
		UINT org = (UINT)GetShareData();
		if (rt) org |=  POSINDI_COLORCND;
		else    org &= ~POSINDI_COLORCND;
		SetShareData((double)org);
}  // 펀치 시작점으로

BOOL CWireData::IsColorCnd_Apply()
{
	UINT org = (UINT)GetShareData();
	return (org & POSINDI_COLORCND) != 0;
}  // 펀치 시작점으로


BOOL CWireData::IsReturnHome()
{
	UINT org = (UINT)GetShareData();
	return (org & POSINDI_HOMERETURN) != 0;
}  // 펀치 시작점으로

BOOL CWireData::IsCorelessCut()
 {
	UINT org = (UINT)GetShareData();
	return (org & POSINDI_CORELESS) != 0;
 }  // 펀치 시작점으로

void CWireData::SetCorelessCut(BOOL rt)
{
	UINT org = (UINT)GetShareData();
	if (rt) org |=  POSINDI_CORELESS;
	else    org &= ~POSINDI_CORELESS;
	SetShareData((double)org);
}  // 펀치 시작점으로

/*
BOOL CWireData::IsStopBeforHome()
 {
	UINT org = (UINT)GetShareData();
	org &= 0x8000;
	org >>=  15;
	return org;
 }  // 펀치 시작점으로

 void CWireData::SetStopBeforHome(BOOL rt)
 {
	UINT rvs = 0x8000;
	rvs = ~0x8000;
	UINT org = (UINT)GetShareData();
	org &= rvs;
	rt <<= 15;
	org += rt;
	SetShareData((double)org);
 }  // 펀치 시작점으로
*/
int CWireData::GetAppendCondition()
{
	UINT org = (UINT)GetShareData();
   return (int)((org & POSINDI_CUTOFF_APP) >> POSINDI_CUTOFFAPP_SHIFT);
}  // 펀치 시작점으로

 void CWireData::SetAppendCondition(int rt)
 {
	UINT org = (UINT)GetShareData();
   org = (org & ~POSINDI_CUTOFF_APP) | ((UINT)(rt & 0x03) << POSINDI_CUTOFFAPP_SHIFT);
	SetShareData((double)org);
 }  // 펀치 시작점으로
 BOOL CWireData::IsApp2nd()
 {
	UINT org = (UINT)GetShareData();
	return (org & POSINDI_APP2ND) != 0;
 }  // 펀치 시작점으로

 void CWireData::SetApp2nd(BOOL rt)
 {
	UINT org = (UINT)GetShareData();
	if (rt) org |=  POSINDI_APP2ND;
	else    org &= ~POSINDI_APP2ND;
	SetShareData((double)org);
 }  // 펀치 시작점으로
BOOL CWireData::IsPunchApplyOffset()
 {
	UINT org = (UINT)GetShareData();
	return (org & POSINDI_PUNCH_APP_OFF) != 0;
 }  // 펀치 시작점으로

 void CWireData::SetPunchApplyOffset(BOOL rt)
 {
	UINT org = (UINT)GetShareData();
	if (rt) org |=  POSINDI_PUNCH_APP_OFF;
	else    org &= ~POSINDI_PUNCH_APP_OFF;
	SetShareData((double)org);
 }  // 펀치 시작점으로


 BOOL CWireData::IsPunchStartPoint()
 {
	UINT org = (UINT)GetShareData();
	return (org & POSINDI_PUNCH_ST_POINT) != 0;
 }  // 펀치 시작점으로

 void CWireData::SetPunchStartPoint(BOOL rt)
 {
	UINT org = (UINT)GetShareData();
	if (rt) org |=  POSINDI_PUNCH_ST_POINT;
	else    org &= ~POSINDI_PUNCH_ST_POINT;
	SetShareData((double)org);
 }  // 펀치 시작점으로

BOOL CWireData::IsPunchCut()
{
	return GetPathType() == PATH_PUNCH ? TRUE : FALSE;
}
int CWireData::GetPathType()   // 한방향/지그자그  3bit
{
	UINT org = (UINT)GetShareData();
	org &= 0x700;
	org >>=  8;
	return org;
}
void CWireData::SetPathType(int i)  // 한방향/지그자그  3bit
{
	UINT rvs = 0xfffff7ff;
	UINT org = (UINT)GetShareData();
	org &= rvs;
	i <<= 8;
	org += i;
	SetGridData(NO_COL_POS_INDI,ROW_POS_SAVE,(double)org);
}

int CWireData::GetSequenceMode()  // 진입방향 왼쪽/오른쪽
{
	UINT org = (UINT)GetShareData();
	org &= 0xc0;
	org >>=  6;
	return org;
}

void CWireData::SetSequenceMode(int val)
{
	UINT rvs = 0xc0;
	rvs = ~0xc0;
	UINT org = (UINT)GetShareData();
	org &= rvs;
	val <<= 6;
	org += val;
	SetShareData((double)org);
}

int CWireData::GetTurnType()  // 진입방향 왼쪽/오른쪽
{
	UINT org = (UINT)GetShareData();
	org &= 0x10;
	org >>=  4;
	return org;
}

void CWireData::SetTurnType(int val) // 진입방향 왼쪽/오른쪽
{
	UINT rvs = 0x10;
	rvs = ~0x10;
	UINT org = (UINT)GetShareData();
	org &= rvs;
	val <<= 4;
	org += val;
	SetShareData((double)org);
}


CString CWireData::double2Str(int no,double val)
{
    CString str;
    str.Format(_T("%.*f"), no, val);

    // 소수점 이하가 모두 0이면 소수점만 남기고 0 제거
    if (str.Find(_T('.')) >= 0)
    {
        // 뒤에서부터 '0' 제거
        while (str.GetLength() > 0 && str[str.GetLength()-1] == _T('0'))
        {
            str = str.Left(str.GetLength() - 1);
        }
        // 소수점만 남은 경우 ("???." 상태) -> 그대로 리턴
        // 소수점도 제거하려면 아래 주석 해제
				if(no == -1)
				{
         if (str[str.GetLength()-1] == _T('.'))
           str = str.Left(str.GetLength() - 1);
				}
    }

    return str;
}

double CWireData::GetEdgeIn_Width(int no)
{
	CString str = GetEdgeInText(no);
	str.TrimLeft();
	str.TrimRight();
	int i = str.Find('/',0);
	str = str.Left(i);
	str.TrimLeft();
	str.TrimRight();
	return _tstof(str); 
}

double CWireData::GetEdgeIn_Height(int no)
{
	CString str = GetEdgeInText(no);
	str.TrimLeft();
	str.TrimRight();
	int i = str.Find('/',0);
	i++;
	str = str.Right(str.GetLength()-i);
	str.TrimLeft();
	str.TrimRight();
	return _tstof(str);
}

double CWireData::GetEdgeOut_Width(int no)
{
	CString str = GetEdgeOutText(no);
	str.TrimLeft();
	str.TrimRight();
	int i = str.Find('/',0);
	str = str.Left(i);
	str.TrimLeft();
	str.TrimRight();
	return _tstof(str); 
}

double CWireData::GetEdgeOut_Height(int no)
{
	CString str = GetEdgeOutText(no);
	str.TrimLeft();
	str.TrimRight();
	int i = str.Find('/',0);
	i++;
	str = str.Right(str.GetLength()-i);
	str.TrimLeft();
	str.TrimRight();
	return _tstof(str);
}

//GetPathType
void CWireData::PresetNormalLength()
{
	SetAppNorLength(0,0.);
	if(GetRctNorLength(0) <= 0)
	{
//		SetRctNorLength(0,pFrm->m_pDoc->GetPunchNormalLng());
		SetRctNorLength(0,0.5);
	}

	switch(GetPathType())
	{
		case PATH_AUTO_ONE:
		case PATH_AUTO_ZIGZAG:
		{
			if(GetRctExtLength(0) >= 0)
			{
				SetRctExtLength(0,-1.);
			}
		}break;
		case PATH_PUNCH:
		{
			if(GetRctExtLength(0) >= 0)
			{
				SetRctExtLength(0,-3.);
			}
		}break;
	}
}

void CWireData::SetAppExtLength(int no,CString slng)
{
	SetGridData_2(no,POS_APP_LNG,slng);
}
void CWireData::SetAppExtLength(int no,double val)
{
	CString str = double2Str(NO_PERIOD,val);
	SetGridData_2(no,POS_APP_LNG,str);
}


CString CWireData::SplitString_Number(CString str,double & d2nd,BOOL & bTail)
{
	d2nd = 0;
	CString str1;
	int n;
	n = str.Find('/');
	bTail = FALSE;
	if(n > 0)
	{
		CString stmp = str.Left(n);
		int nt = stmp.Find('T');
		if(nt > 0)
			bTail = TRUE;
		d2nd = _wtof(stmp);
		str1 = str.Right(str.GetLength()-n-1);
	}
	else
	{
		str1 = str;
		int nt = str1.Find('T');
		if(nt > 0)
		{
			bTail = TRUE;
			str1 = str1.Left(nt);
		}
		d2nd = _wtof(str1);
	}
	return str1;
}
void CWireData::SetPostprocessDefineID(int no)
{
	m_nMach_PostDef_ID = no;
}

BOOL CWireData::GetEjectPin_LandApp()   // EjectPin Land
{
	int no = (int)SetHeader[NO_EJECTPIN_LANDAPP];
	no &= 0xf0;
	no >>= 4;
	return no;
}
void CWireData::SetEjectPin_LandApp(BOOL i)  // EjectPin Land
{
	i <<= 4;
	int t = (int)SetHeader[NO_EJECTPIN_LANDAPP];
	t &= 0xffffff0f;
	t |= i;
	SetHeader[NO_EJECTPIN_LANDAPP] = (double)t;
}
void CWireData::SetPunchExtLength(int nClose,double lng)
{
	int no = GetCutNoGrid();
	double lngold_0 = fabs(GetRctExtLength(0));
	double lngold_1 = GetRctExtLength(no-1);
	double lngold_2 = GetAppExtLength(no-1);
	int i;
	for(i = 0; i < no-1; i++)
	{
		if(i & 1)
		{
			SetAppExtLength(i,lng);
			SetRctExtLength(i,0.);
		}
		else
		{
			SetAppExtLength(i,0);
			SetRctExtLength(i,lng);
		}
	}
	if(i & 1)
	{
		SetAppExtLength(no-1,fabs(lng));
//		SetRctExtLength(no-1,lngold_1);
	}
	else
	{
		lngold_0 -= lngold_1;
		SetRctExtLength(no-1,fabs(lng+lngold_0));
		SetAppExtLength(no-1,0);
	}
//	AdjustPunchType(nClose,TRUE);
}

void CWireData::AdjustPunchType(int nClose,BOOL bAll)
{
/*
	if((GetPathType() == PATH_AUTO_ONE) || ((GetPathType() == PATH_AUTO_ZIGZAG)))
	{
		PullGridData(2);
	}
*/
//	AdjustZigZagType(nClose,FALSE);
	SetPathType(PATH_PUNCH);
	int no = GetCuttingNo();
	SetOffsetDir(no-1,GetOffsetDir(no-2));
	SetGridCutModeDir(no-1,PATH_MODE_CUTOFF); // 펀치컷으로 지정
	if(bAll)
	{
		double dApp,dRct,dANor,dRNor;
	int dirTaper;
		PresetNormalLength();
		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dANor = dRNor = GetRctNorLength(0);
		dirTaper = GetGridTaperDir(0);
		for(int i = 1; i < no; i++)
		{
			SetAppExtLength(i,dRct);
			SetRctExtLength(i,dApp);
			SetAppNorLength(i,dANor);
			SetRctNorLength(i,dRNor);
			SetGridTaperDir(i,dirTaper);
			i++;
			if(i < no)
			{
				SetAppExtLength(i,dApp);
				SetRctExtLength(i,dRct);
				SetAppNorLength(i,dANor);
				SetRctNorLength(i,dRNor);
				SetGridTaperDir(i,dirTaper);
			}
		}
		if((no & 1) == 0)
		{
			SetAppExtLength(no-1,0-dRct);
			SetRctExtLength(no-1,0-dApp);
			SetRctNorLength(no-1,0);
			SetAppNorLength(no-1,dANor);
			SetGridTaperAngle(no-1,GetGridTaperAngle(0));
		}
		else
		{
			SetAppExtLength(no-1,0-dApp);
			SetRctExtLength(no-1,0-dRct);
			SetRctNorLength(no-1,dANor);
			SetAppNorLength(no-1,0);
			if(GetGridTaperAngle(0) != 0)
				SetGridTaperAngle(no-1,0-GetGridTaperAngle(0));
		}

		SetAppNorLength(0,0);

//		SetOffsetAddress(no-1,GetOffsetAddress(0));
		SetOffClearance(no-1,GetOffClearance(0));
//		SetFeedrate(no-1,GetFeedrate(0));
//		SetElectronic(no-1,GetElectronic(0));
		SetHeight(no-1,GetHeight(0));
//		SetGridTaperDir(no-1,GetGridTaperDir(0));
// 홀수차수에서 시작점으로 이동 하게 함
//		no = GetCuttingNo();no--;
	}
	return;
}

double CWireData::GetEdgeOutRadius(int no)
{
	return _tstof(GetGridData_2(no,POS_EDGE_RAD));
}
void CWireData::SetEdgeOutRadius(int no,CString val)
{
	SetGridData_2(no,POS_EDGE_RAD,val);
}
CString CWireData::GetEdgeOutText(int no)
{
	CString str = GetGridData_2(no,POS_EDGE_RAD);
	str.Trim();
	return str;
}
CString CWireData::GetCornerRadiusControlText(int no)
{
	CString str = GetGridData_2(no,POS_CONER_RAD);
	str.Trim();
	return str;
}
void CWireData::SetCornerRadiusControlText(int no,CString str)
{
	SetGridData_2(no,POS_CONER_RAD,str);
}

CString CWireData::GetComment()
{
	return m_strComment;
}
void CWireData::SetComment(CString val)
{
	m_strComment = val;
}

void CWireData::SetClearance_Str(CString str)
{
	return SetGridData_2(1,POS_CLEARANCE,str);
}

CString CWireData::GetClearance_Str()
{
	return GetGridData_2(1,POS_CLEARANCE);
}

CString CWireData::GetElePauseCondition()
{
	return GetGridData_2(0,POS_PAUSE_ELE);
}

CString CWireData::GetInitial_AppCode(int no)
{
	return GetGridData_2(no,POS_APP_INI_CODE);
}

CString CWireData::GetInitial_AppCodeMach(int no,int nomach)
{
	return GetGridData_2(no,POS_APP_INI_CODE,nomach);
}

void CWireData::SetLandHeight_Str(CString str)
{
	return SetGridData_2(0,POS_LAND_HT,str);
}

CString CWireData::GetLandHeight_Str()
{
	return GetGridData_2(0,POS_LAND_HT);
}

double CWireData::GetLandHeight()
{
	CString str = GetLandHeight_Str();
	double lng = _tstof(str);
	return lng;
}
void CWireData::SetLandHeight(double lng)
{
	CString str;
	str = double2Str(2,lng);
	SetLandHeight_Str(str);
}
void CWireData::SetElePauseCondition(CString str)
{
	SetGridData_2(0,POS_PAUSE_ELE,str);
}

int CWireData::GetCodeBefor_Rct()
{
	return (int)GetGridData(0,POS_CODE_BEFOR_RCT);
}
void CWireData::SetCodeBefor_Rct(int no )
{
	SetGridData(0,POS_CODE_BEFOR_RCT,no);
}

CString CWireData:: GetElec2ndCondition()
{
	return GetGridData_2(0,POS_2ND_ELE);
}

double CWireData::GetLengthBridge()
{
	CString str = GetGridData_2(0,POS_LNG_BRIDGE);
	double lng = _tstof(str);
	return lng;
}
void CWireData::SetLengthBridge(double val)
{
	CString str;
	str = double2Str(2,val);
	SetGridData_2(0,POS_LNG_BRIDGE,str);
}

void CWireData::SetElec2ndCondition(CString str)
{
	SetGridData_2(0,POS_2ND_ELE,str);
}

CString CWireData:: GetElec3rdCondition()
{
	return  GetGridData_2(0,POS_3RD_ELE);
}

void CWireData::SetElec3rdCondition(CString str)
{
	SetGridData_2(0,POS_3RD_ELE,str);
}

double CWireData::GetLength2ndCondition(int no,BOOL &bTail)
{
	double lng;
	CString stmp;
	bTail = FALSE;
	if(no == 2)
	{
		stmp = m_sLng2nd;
	}
	else 
	{
		stmp = m_sLng3rd;
	}
	stmp.MakeUpper();
	int nt = stmp.Find('T');
	if(nt > 0)
		bTail = TRUE;
	lng = _wtof(stmp);
	return lng;
}

CString CWireData::GetCommandAppElecAdd(int cnt,double & d2nd,BOOL & bTail)
{
	CString s2nd;
	CString str;
	str.Empty();;
	d2nd = 0;

	if(cnt == 2)
	{
		str = GetElec2ndCondition();
	}
	else 
	{
		str = GetElec3rdCondition();
	}
	d2nd = GetLength2ndCondition(cnt,bTail);
	return str;
}

void CWireData::AdjustOFfsetDir_Taper(int dirOrg)
{
	BOOL bchg = FALSE;
	BOOL offchg = FALSE;
	int dir = dirOrg;
	double ang;
	if(GetOffsetDir(0) != dir)
	{
		for(int i=0; i < GetCutNoGrid(); i++)
		{
			dir = GetOffsetDir(i);
			if(dir != OFFSET_ON)
			{
				dir ^= 3;
				SetOffsetDir(i,dir);
			}
			if(IsTaperCut(i) == TRUE)
			{
				ang = GetTaperAngle(i,TRUE);
				SetGridTaperAngle(i,-ang);
			}
		}
	}

	if((GetPathType() == PATH_ONE_WAY) || (GetPathType() == PATH_AUTO_ONE))
	{
		SetPathType(PATH_ZIGZAG);
		for(int i=1; i < GetCutNoGrid(); i++)
		{
			if((GetPathType() == PATH_ZIGZAG) || (GetPathType() == PATH_AUTO_ZIGZAG))
				dir ^= 3;
			if((i & 1) > 0)
				SetGridCutModeDir(i,PATH_MODE_REVERSE);
			else
				SetGridCutModeDir(i,PATH_MODE_FOREWAD);

			SetOffsetDir(i,dir);
			if(IsTaperCut(i) == TRUE)
			{
				if((i & 1) > 0)
				{
					ang = GetTaperAngle(i,TRUE);
					SetGridTaperAngle(i,-ang);
				}
			}
		}
		if(dirOrg > 0)
			SetTurnType(dirOrg-1);
		else
			SetTurnType(0);
	}
}

void CWireData::SetShareData(double val)
{
	m_pGridDouble[NO_COL_POS_INDI][ROW_POS_SAVE][0] = val;
}
double CWireData::GetShareData()
{
	int no = GetCutNo();
	double val = m_pGridDouble[NO_COL_POS_INDI][ROW_POS_SAVE][0];
	return val;
}

double CWireData::GetGridData(int nCol,int nRow,int nomach)
{
	double val = m_pGridDouble[nCol][nRow][nomach];
	return val;
}
void CWireData::SetGridData(int nCol,int nRow,int nomach,double val)
{ 
	int no = GetCutNo();
	m_pGridDouble[nCol][nRow][nomach] = val;
}


void CWireData::SetGridData(int nCol,int nRow,double val)
{
	int no = GetMachineNo();
	m_pGridDouble[nCol][nRow][no] = val;
}

double CWireData::GetGridData(int nCol,int nRow)
{
	int no = GetMachineNo();
	double val = m_pGridDouble[nCol][nRow][no];
	return val;
}


CString CWireData:: GetGridData_2(int nCol,int nRow)
{
	CString str = m_pGrid_ch[nCol][nRow][GetMachineNo()];
	str.Trim();
	return str;
}

CString CWireData:: GetGridData_2(int nCol,int nRow,int nomach)
{
	CString str = m_pGrid_ch[nCol][nRow][nomach];
	str.Trim();
	return str;
}

void CWireData::SetGridData_2(int nCol,int nRow,CString val)
{
	int nCut,nmhc,nthk,len;
	nCut =GetCutNo();
	nmhc = GetMatrialNo();
	nthk = GetThickNo();
	len = val.GetLength()+1;
	_tcscpy_s(m_pGrid_ch[nCol][nRow][GetMachineNo()], len, val);
}

void CWireData::SetOffsetDir(int no,int nOffDir)
{
	SetGridData(no,WIRE_ARR_OFFSET,(double)nOffDir);
}

int CWireData::GetOffsetDir(int no)
{
	int nodir = (int)GetGridData(no,WIRE_ARR_OFFSET);
/*
	if(GetGridCutModeDir(no) == PATH_PUNCH_CUT)
	{
		nodir = nodir ^ 3;
	}
*/
	
	return nodir;
}
void CWireData::SetGridTaperDir(int no,double tap)
{
	SetGridData(no,WIRE_ARR_TAPER,tap);
}

int CWireData::GetEjectCut_Mode(int no)
{
	int t;
	if(GetGridTaperDir(no) == EJECT_TAPER)
		t = EJECT_TAPER;
	else 
		t = 0;
	return t;
}
int CWireData::GetTaperDir(int no)
{
	int t;
	int mode = GetGridTaperDir(no);
	switch(mode)
	{
		case NO_TAPER: 
			t=0;	break;
		case EJECT_TAPER:
		case RIGHT_TAPER_CONE:
		case RIGHT_TAPER_CYLINDER:
			t = 2; break;
		case TAPER_NORMAL:
			t = GetOffsetDir(no);break;
		case TAPER_REVERSE:
			t = GetOffsetDir(no) ^ 3;break;
	}
	return t;
}

BOOL CWireData::IsTaperCut(int no)
{
	int cnt,noCut,nobrg;
	nobrg = GetPunchBridgeNo();
	noCut = GetCutNoGrid();
//  noCut = GetCuttingNo();
	if(nobrg > 1)
	{
		cnt = no % noCut;
	}
	else
		cnt = no;

	int rt,mode;
	mode = GetTaperDir(cnt);
	if(mode != NO_TAPER)
		rt = TRUE;
	else
		rt = FALSE;
	return rt;
}

double  CWireData::StrSlash2double(CString str,double drad,double & srad)
{
	double rad;
	int n;
	srad = drad;
	n = str.Find('/');
	if(n < 0)
	{
		rad = _tstof(str);
		return rad;
	}
	CString s = str.Left(n);
	rad = _tstof(s);
	str.Delete(0,n+1);
	srad = _tstof(str);
	return rad;
}

double CWireData::GetPauseLength()
{
	if(IsPause() == FALSE) return 0;
	double lng = GetHeaderData(NO_LNG_STOP_PAUSE);
	return lng;
}  // 잠시멈춤 길이

void CWireData::SetPauseLength(double dist)
{
	SetHeaderData(NO_LNG_STOP_PAUSE,dist);
}  // 잠시멈춤 길이

double CWireData:: GetCoreTolerance()
{
	return GetHeaderData(NO_PUNCH_CORELESS_CLEARANCE);
}
void CWireData::SetCoreTolerance(double dist)
{
	SetHeaderData(NO_PUNCH_CORELESS_CLEARANCE,dist);
}

double CWireData::GetCoreStepLength()
{
	return GetHeaderData(NO_PUNCH_CORELESS_STEP);
}
void CWireData::SetCoreStep(double dist)
{
	SetHeaderData(NO_PUNCH_CORELESS_STEP,dist);
}

double CWireData::GetCoreTotalLength()
{
	return GetHeaderData(NO_PUNCH_CORELESS_TOTAL);
}
void CWireData::SetCoreTotalLength(double dLng)
{
	SetHeaderData(NO_PUNCH_CORELESS_TOTAL,dLng);
}
double CWireData::GetLengthPunchJoinDist()
{
	return GetHeaderData(NO_PUNCH_JOIN_DIST);
}

void CWireData::SetLengthPunchJoinDist(double dist)
{
	SetHeaderData(NO_PUNCH_JOIN_DIST,dist);
}

double CWireData::GetLengthPunchOffsetDist()
{
	return GetHeaderData(NO_PUNCH_OFF_DIST);
}

void CWireData::SetLengthPunchOffsetDist(double dist)
{
	SetHeaderData(NO_PUNCH_OFF_DIST,dist);
}

void CWireData::SetEdgeInType(int no,double val)
{
	SetGridData_2(no,POS_EDGE_INTYPE,double2Str(NO_PERIOD,val));
}

void CWireData::SetEdgeOutType(int no,double val)
{
 	SetGridData_2(no,POS_EDGE_OUTTYPE,double2Str(NO_PERIOD,val));
}

int CWireData::GetEdgeOutType(int no)
{
	CString str=GetGridData_2(no,POS_EDGE_OUTTYPE);
	str.Trim();
	return _tstoi(str);
}

void CWireData::SetAppRadius(int no,double val)
{
	int len;
	CString str = double2Str(NO_PERIOD,val);
	len = str.GetLength()+1;
	_tcscpy_s(m_pGrid_ch[no][POS_APP_RAD][GetMachineNo()], len, str);
//	m_pGrid_ch[GetCutNo()][GetMatrialNo()][GetThickNo()][no][0] = ;
}
double CWireData::GetAppRadius(int no,double raddefault,double & srad)
{
	double lng;
	if((GetApproachType(no) == APPROACH_TYPE_NOMAL) || (IsApproachRadiusUnused() == TRUE))
	{
		lng = 0.;
		srad = 0.;
	}
	else
		lng = StrSlash2double(GetGridData_2(no,POS_APP_RAD),raddefault,srad);
	return lng;
}

double CWireData::GetRctRadius(int no,double raddefault,double & srad)
{
	double lng;
	if((GetRetractType(no) == RETRACT_TYPE_NOMAL) || (IsRetractRadiusUnused() == TRUE))
	{
		lng = 0.;
		srad = 0.;
	}
	else
		lng = StrSlash2double(GetGridData_2(no,POS_RCT_RAD),raddefault,srad);
	return lng;
}

double CWireData::GetEdgeInRadius(int no,double raddefault,double & srad)
{
	return StrSlash2double(GetGridData_2(no,POS_EDGE_INRAD),raddefault,srad);
}

double power( double a, int num )
{
    if( num == 0 )
        return 1;   
 
    return a * power( a, num-1 );
}

BOOL CWireData::IsSkipCut(int n)
{
	BOOL bok;
	int nbit = (int)power(2,n);
//	int nbit = GetSquareNumber(n+1);
	int i = GetCuttingAble();
	i = nbit & i;
	if(i != 0)
		bok = TRUE;
	else
		bok = FALSE;
	return bok;
}
int CWireData::GetSquareNumber(int n)
{
	int j = 1;
	if(n != 1)
	{
		for(int i = 1; i < n; i++)
			j *= 2;
	}
	return j;
}

BOOL CWireData::SetRemoveCut(int no)
{
	int nbit = GetSquareNumber(no);

	int nabl = GetCuttingAble();
	nabl =	(nbit ^ GetCuttingAble());
	SetCuttingAble(nabl);
	int j = (nabl & nbit);
	return j;
}
int CWireData::IsTaperCutOne()
{
	int i;
	for(i = 0; i < GetCutNoGrid(); i++)
	{
		if(IsTaperCut(i))
			return ++i;
	}
	return 0;
}

double CWireData::GetTaperAngle_Max()
{
	double ang_max = 0;
	for(int i = 0; i < GetCutNoGrid(); i++)
	{
		if(IsTaperCut(i))
		{
			double angle;
			angle = GetGridTaperAngle(i);
			if(fabs(angle) > ang_max)
				ang_max = angle;
		}
	}
	return ang_max;
}

double CWireData::GetTaperAngle(int no,BOOL bTpDir)
{
	double angle = 0.;
	if(IsTaperCut(no))
		angle = GetGridTaperAngle(no);
	return angle;
}


int CWireData::GetRetractType(int cnt)
{
	return _tstoi(GetGridData_2(cnt,POS_RCT_TYPE));
}

void CWireData::SetRetractType(int cnt,int val)
{
	CString str;
	str = double2Str(NO_PERIOD,(double)val);
	SetGridData_2(cnt,POS_RCT_TYPE,str);
}

double CWireData::GetApproachEscapeHole(int no)
{
	double lng,rad;
	lng =	StrSlash2double(GetGridData_2(no,POS_APP_NOR_LNG),0,rad);
	return rad;
}

CString CWireData::GetStrRctractNormal(int no)
{
	return GetGridData_2(no,POS_RCT_NOR_LNG);
}

double CWireData::GetRctractEscapeHole(int no)
{
	double lng,rad;
	lng =	StrSlash2double(GetGridData_2(no,POS_RCT_NOR_LNG),0,rad);
	return rad;
}

double CWireData::GetRctNorLength(int no)
{
	if(IsRetractNormalLngUnused() == TRUE)
		return 0.;
	double lng;
	if(GetGridData_2(no,POS_RCT_NOR_LNG) == '#')
		lng = DIACOM_CANCEL_VALUE;
	else
	{
		CString str;
		str = GetGridData_2(no,POS_RCT_NOR_LNG);
		str.Trim();
		lng = _tstof(str);
	}
	return lng;
}

BOOL CWireData::IsApproachAngle(int no)
{
	BOOL rt = FALSE;
	CString sExt = GetGridData_2(no,POS_APP_LNG);
	sExt.Trim();
	int lng = sExt.GetLength();
	if(lng <= 0)
		rt =  FALSE;
	else
	{
		TCHAR ch;
		ch = sExt.GetAt(lng-1);
		if((ch == 'd') || (ch == 'D'))
			rt = TRUE;
	}
	return rt;
}

double CWireData::GetAppNorLength(int no)
{
	if(IsApproachNormalLngUnused() == TRUE)
		return 0.;
	return _tstof(GetGridData_2(no,POS_APP_NOR_LNG));
}
double CWireData::GetAppExtLength(int no)
{ 
	if(IsApproachExtendLngUnused() == TRUE)
		return 0.;
	double lng = 0.;
	double tlng = 0.;
	if(GetPathType() != PATH_PUNCH)
	{
		int mode;
		for(int i=0; i < GetCutNoGrid(); i++)
		{
			mode = GetApproachType(i);
			if(mode != APPROACH_TYPE_NOMAL)
			{
				return 0.;
			}
		}
	}
	BOOL bRvs,bAng;
	bAng = IsApproachAngle(0);
	CString sExt = GetGridData_2(0,POS_APP_LNG);
	sExt.Trim();
	int size = sExt.GetLength();
	if(bAng == TRUE)
	{
		sExt = sExt.Left(size-1);
		size--;
	}
	if(size < 1)
		sExt = _T("0.");

	if(sExt.GetAt(0) == '@')
	{
		sExt.Delete(0,1);
		lng = _tstof(sExt);
	}
	else
	{
		lng = _tstof(sExt);
	}
	
	bRvs = FALSE;
	for(int i = 1; i <= no; i++)
	{
		bAng = IsApproachAngle(i);
		sExt = GetGridData_2(i,POS_APP_LNG);
		size = sExt.GetLength();
//		if(sExt.GetLength() < 1)
//			return 0.;

		if(bAng == TRUE)
				sExt.Delete(size-1,1);
		if(sExt.GetAt(0) == '@')
		{
			sExt.Delete(0,1);
			tlng = _tstof(sExt);
			bRvs = TRUE;
			lng += tlng;
		}
		else
		{
			bRvs = FALSE;
			lng = _tstof(sExt);
		}
	}
//	int zz = GetGridCutModeDir(i);
	if(bAng == FALSE)
	{
		if((GetGridCutModeDir(no) == PATH_MODE_REVERSE) && bRvs)
			lng = 0 - lng;
	}
	return lng;
}

double CWireData::GetAppExtLength_Open(int no)
{ 
	double lng = 0.;
	CString sExt = GetGridData_2(0,POS_APP_LNG);
	sExt.Trim();
	if(IsApproachExtendLngUnused() == TRUE)
		lng = 0;
	else
		lng = _tstof(sExt);
/*
	if(bAng == FALSE)
	{
		if((GetGridCutModeDir(no) == PATH_MODE_REVERSE) && bRvs)
			lng = 0 - lng;
	}
*/
	return lng;
}


BOOL CWireData::GetControlCornerRad(CString * pStr,double & dtol,double & minrad,double & maxrad)
{
	BOOL bOk = TRUE;
//	CString str = GetCornerRadiusControlText(no);
	minrad = 0;
	maxrad = 1e9;
	int i = pStr->Find('/');
	if(i < 0)
	{
		dtol = _tstof(*pStr);
		if(dtol != 0.)
		{
			return TRUE;
		}
		else 
			return FALSE;
	}
	else
	{
		CString s1st,s2nd,sMin,sMax;
		s1st = pStr->Left(i);
		dtol = _tstof(s1st);
		if(dtol == 0.)
			return FALSE;

		s2nd = pStr->Mid(i+1);
		int j = s2nd.Find('~');
		if(j > 0)
		{
			sMin = s2nd.Left(j);
			sMax = s2nd.Mid(j+1);
			minrad = _tstof(sMin);
			if(sMax.GetLength() > 0)
				maxrad = _tstof(sMax);
		}
		else
		{
			maxrad = _tstof(s2nd);
			if(maxrad == 0.)
				bOk = FALSE;
		}
	}

	return bOk;
}

int CWireData::GetNoWen_Hole(int no)
{
	int noHole = 0;
	CString sExt = GetRctExtLengthtext(no);
	sExt.Trim();
	int cnt;
	cnt = sExt.Find('/');
	if(cnt > 0)
	{
		sExt = sExt.Mid(cnt+1);
		noHole = _tstoi(sExt);
	}
	return noHole;
}
double CWireData::GetRctExtLength_Open(int no)
{
	if(IsRetractExtendLngUnused() == TRUE)
		return 0.;
	CString sExt = GetRctExtLengthtext(no);
	sExt.Trim();
	return _tstof(sExt);
}

double CWireData::GetRctExtLength(int no)
{
	if(IsRetractExtendLngUnused() == TRUE)
		return 0.;
	if(GetPathType() != PATH_PUNCH)
	{
		int mode;
		for(int i=0; i < GetCutNoGrid(); i++)
		{
			mode = GetRetractType(i);
			if((mode >= RETRACT_TYPE_ROUND) && (mode <= RETRACT_TYPE_FILLET))
			{
				return 0.;
			}
		}
	}
	double lng;
	CString sExt = GetRctExtLengthtext(no);
	sExt.Trim();
	int cnt;
	cnt = sExt.Find('/');
	if(cnt > 0)
		sExt = sExt.Left(cnt);
	if(sExt.GetLength() < 1)
		return 0.;
	if(sExt.GetAt(0) == '@')
	{
		sExt.Delete(0,1);
		lng = _tstof(sExt);
		lng = lng - GetAppExtLength(no);
	}
	else
	{
		double temp;
		lng = StrSlash2double(sExt,0,temp);
	}
	return lng;
}

double CWireData::GetRctExtLengthAbs(int no)
{
	if(GetPathType() != PATH_PUNCH)
	{
		int mode;
		for(int i=0; i < GetCutNoGrid(); i++)
		{
			mode = GetRetractType(i);
			if(mode != RETRACT_TYPE_NOMAL)
			{
				return 0.;
			}
		}
	}
	double lng;
	CString sExt = GetRctExtLengthtext(no);
	sExt.Trim();
	int cnt;
	cnt = sExt.Find('/');
	if(cnt > 0)
		sExt = sExt.Left(cnt);

	if(sExt.GetLength() < 1)
		return 0.;
	if(sExt.GetAt(0) == '@')
	{
		sExt.Delete(0,1);
		lng = _tstof(sExt);
	}
	else
	{
		double temp;
		lng = StrSlash2double(sExt,0,temp);
	}
	return lng;
}

void CWireData::SetStr2Condition(CString szCmd, double & edm,double & feed,double & add,double & ang)
{
	int type,cnt;
	TCHAR ch;
	BOOL bStart = FALSE;
	CString szNum;

	cnt = szCmd.GetLength();
	for(int i=0; i < cnt; i++)
	{
		ch = szCmd.GetAt(i);
		switch(ch)
		{
			case 'E':
			case 'S':
			case 'C':
			case 'P':
			{
				type = NO_TEMP_EDM;
				szNum.Empty();
				bStart = TRUE;
				ch = szCmd.GetAt(i+1);
				if(ch == 'H')
					i++;
			}break;
			case 'F':
			{
				type = NO_TEMP_FEED;
				szNum.Empty();
				bStart = TRUE;
				ch = szCmd.GetAt(i+1);
				if(ch == 'H')
					i++;
			} break;
			case 'H':
			case 'D':
			{
				type = NO_TEMP_DIAADD;
				szNum.Empty();
				bStart = TRUE;
			}break;
			case 'A':
			{
				type = NO_TEMP_ANGLE;
				szNum.Empty();
				bStart = TRUE;
				ch = szCmd.GetAt(i+1);
				if(ch == 'H')
					i++;
			}break;
		}
		if(bStart)
		{
			CString sChar;
			while(i < cnt)
			{
				i++;
				sChar = szCmd.Mid(i, 1);
				if(sChar.FindOneOf(_T(".1234567890")) >= 0)
				{
					szNum += sChar;
				}
				else
				{
					double val = _ttof(szNum);
					switch(type)
					{
						case NO_TEMP_EDM: edm = val; break;
						case NO_TEMP_FEED: feed = val; break;
						case NO_TEMP_DIAADD: add = val; break;
						case NO_TEMP_ANGLE: ang = val; break;
					}
					i--;
					szNum.Empty();
					bStart = FALSE;
					break;
				}
			}
		}
	}
}

void CWireData::SetApproachCondition(int no)
{
	CString str;
	for(int nomach = 0; nomach < MAX_MACHINE_NO; nomach++)
	{
		m_cndFst_EFH[NO_TEMP_EDM][nomach] = GetElectronicMach(no,nomach,TRUE);
		m_cndFst_EFH[NO_TEMP_FEED][nomach] = GetFeedrateMach(no,nomach,TRUE);
		m_cndFst_EFH[NO_TEMP_DIAADD][nomach] = GetOffsetAddressMach(no,nomach,TRUE);
		m_cndFst_EFH[NO_TEMP_ANGLE][nomach] = GetTaperAngleMach(no,nomach);
		str = GetInitial_AppCodeMach(no,nomach);
		SetStr2Condition(str,m_cndFst_EFH[NO_TEMP_EDM][nomach],m_cndFst_EFH[NO_TEMP_FEED][nomach],
			m_cndFst_EFH[NO_TEMP_DIAADD][nomach],m_cndFst_EFH[NO_TEMP_ANGLE][nomach]);
	}
}

void CWireData::SetRetractCondition(int no)
{
	CString str;
	for(int nomach = 0; nomach < MAX_MACHINE_NO; nomach++)
	{
		m_cndFst_EFH[NO_TEMP_EDM][nomach] = GetElectronicMach(no,nomach,TRUE);
		m_cndFst_EFH[NO_TEMP_FEED][nomach] = GetFeedrateMach(no,nomach,TRUE);
		m_cndFst_EFH[NO_TEMP_DIAADD][nomach] = GetOffsetAddressMach(no,nomach,TRUE);
		m_cndFst_EFH[NO_TEMP_ANGLE][nomach] = GetTaperAngleMach(no,nomach);
		str = GetInitial_RctCodeMach(no,nomach);
		SetStr2Condition(str,m_cndFst_EFH[NO_TEMP_EDM][nomach],m_cndFst_EFH[NO_TEMP_FEED][nomach],
			m_cndFst_EFH[NO_TEMP_DIAADD][nomach],m_cndFst_EFH[NO_TEMP_ANGLE][nomach]);
	}
}

double CWireData::GetOffsetAddress(int no,BOOL bAbs)
{
	double add;
	if((IsAppCode_to_MainCnd() == TRUE) && (bAbs == FALSE))
		add = m_cndFst_EFH[NO_TEMP_DIAADD][GetMachineNo()];
	else
		add = GetGridData(no,WIRE_ARR_OFFADD); 
	return add;
}

double CWireData::GetOffsetAddressMach(int no,int nomach,BOOL bAbs)
{
	double add;
	if((IsAppCode_to_MainCnd() == TRUE) && (bAbs == FALSE))
		add = m_cndFst_EFH[NO_TEMP_DIAADD][nomach];
	else
		add = GetGridData(no,WIRE_ARR_OFFADD,nomach); 
	return add;
}

double CWireData::GetElectronic(int no,BOOL bAbs)
{
	double add;
	if((IsAppCode_to_MainCnd() == TRUE) && (bAbs == FALSE))
		add = m_cndFst_EFH[NO_TEMP_EDM][GetMachineNo()];
	else
		add = GetGridData(no,WIRE_ARR_ELEC); 
	return add;
}

double CWireData::GetElectronicMach(int no,int nomach,BOOL bAbs)
{
	double add;
	if((IsAppCode_to_MainCnd() == TRUE) && (bAbs == FALSE))
		add = m_cndFst_EFH[NO_TEMP_EDM][nomach];
	else
		add = GetGridData(no,WIRE_ARR_ELEC,nomach); 
	return add;
}

double CWireData::GetFeedrate(int no,BOOL bAbs)
{
	double add;
	if((IsAppCode_to_MainCnd() == TRUE) && (bAbs == FALSE))
		add = m_cndFst_EFH[NO_TEMP_FEED][GetMachineNo()];
	else
		add = GetGridData(no,WIRE_ARR_FEED); 
	return add;
}

double CWireData::GetFeedrateMach(int no,int nomach,BOOL bAbs)
{
	double add;
	if((IsAppCode_to_MainCnd() == TRUE) && (bAbs == FALSE))
		add = m_cndFst_EFH[NO_TEMP_FEED][nomach];
	else
		add = GetGridData(no,WIRE_ARR_FEED,nomach); 
	return add;
}
