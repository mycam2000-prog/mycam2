// WireSetInfor.cpp : implementation file
//

#include "stdafx.h"
#include "mycam2.h"

#include "WireSetInfo_old.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWireSetInfo_Old dialog

CWireSetInfo_Old::CWireSetInfo_Old()
{
	int i,j,k;
	for(i = 0 ; i < OLD_SETTING_PAGE_DATA_MAX_ARRAY ; i++)
    SetCutCondition(i,0.);
	for(i = 0 ; i < OLD_SETTING_PAGE_STRING ; i++)
    SetString[i].Empty();

	for(k = 0 ; k < OLD_MAX_MACHINE_NO ; k++)
	{
		for(i = 0 ; i < 2 ; i++)
			for(j = 0 ; j < OLD_GRID_PAGE_DARRAY_2 ; j++)
				GridStrRct[k][i][j].Empty();
	}

	for(k = 0 ; k < OLD_MAX_MACHINE_NO ; k++)
	{
		for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1 ; i++)
			for(j = 0 ; j < OLD_GRID_PAGE_DARRAY_2 ; j++)
				GridHeader[k][i][j] = 0.;
	}

	for(k = 0 ; k < OLD_MAX_MACHINE_NO ; k++)
	{
		for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1 ; i++)
			for(j = 0 ; j < OLD_MAX_ROW_GRID_2 ; j++)
				GridHeader_2[k][i][j].Empty();
	}

	m_sNameMhc.Empty();
	m_strComment.Empty();
	m_strElec2nd.Empty();
	m_strElec3rd.Empty();

	m_dTempRctExt = m_dTempRctNor = 0.;
	m_nMach_PostDef_ID = -1;
	All_CutterAble();
}
CWireSetInfo_Old::~CWireSetInfo_Old()
{
}

BOOL CWireSetInfo_Old::LeadTypeArc()
{
	int i = (int)SetHeader[4];
	return ((i == 0) || (i == 1) || (i == 5)) ? FALSE : TRUE;
}  //접근/빠짐
BOOL CWireSetInfo_Old::ReadFile(CFile * file)
{
	UINT len = file->GetLength();
	char *buf = new char[len+1];
	file->Read(buf, len);
	CString strbuf(buf, len);
	CString strtmp = strbuf;
	CString	strsub;
	file->Close();
	delete [] buf;

	int idx;
	int i,j,k;

	for(i = 0 ; i < OLD_SETTING_PAGE_DATA_MAX_ARRAY ; i++)
    SetCutCondition(i,0.);
	for(i = 0 ; i < OLD_SETTING_PAGE_STRING ; i++)
    SetString[i].Empty();

	for(k = 0 ; k < OLD_MAX_MACHINE_NO ; k++)
	{
		for(i = 0 ; i < 2 ; i++)
			for(j = 0 ; j < OLD_GRID_PAGE_DARRAY_2 ; j++)
				GridStrRct[k][i][j].Empty();
	}

	for(k = 0 ; k < OLD_MAX_MACHINE_NO ; k++)
	{
		for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1 ; i++)
			for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
				SetGridData(k,i,j,0.);
	}
		
/////////////////////////////////////////
// 99.4.29 inw 버젼 첵크
	int nLineNo = 15;
	idx = strbuf.Find('\r');
	strtmp = strbuf.Left(idx);
	if(strtmp == "MYCAM 30")
	{
		strbuf = strbuf.Mid(idx+2);
		nLineNo = 30;
		for(i = 0 ; i < OLD_SETTING_PAGE_STRING ; i++)
		{
			idx = strbuf.Find('\r');
			strtmp = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+2);
			SetString[i] = strtmp;
		}
	}

//////////////
	for(i = 0 ; i < nLineNo ; i++)
	{
		idx = strbuf.Find('\r');
		strtmp = strbuf.Left(idx);
		strbuf = strbuf.Mid(idx+2);
    SetHeader[i] = _ttof(strtmp);
	}


	for(k = 0 ; k < 1 ; k++)
	{
		for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1 ; i++)
		{
			idx = strbuf.Find('\r');
			strtmp = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+2);
			
			for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
			{
				idx = strtmp.Find(' ');
				strsub = strtmp.Left(idx);
				strtmp = strtmp.Mid(idx+1);
				GridHeader[k][i][j] = _ttof(strsub);
			}
		}
	}
////////  주석문을 읽어온다.
  SetComment(strbuf);
///////
	return TRUE;
}


CString CWireSetInfo_Old::double2Str(int no,double val)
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
      // if (str[str.GetLength()-1] == _T('.'))
      //     str = str.Left(str.GetLength() - 1);
  }
	return str;
}

void CWireSetInfo_Old::ReSet()
{
	int i,j,k;

	for(i = 0 ; i < OLD_SETTING_PAGE_DATA_MAX_ARRAY ; i++)
    SetCutCondition(i,0.);
	for(i = 0 ; i < OLD_SETTING_PAGE_STRING ; i++)
    SetString[i].Empty();

	for(k = 0 ; k < OLD_MAX_MACHINE_NO; k++)
	{
		for(i = 0 ; i < 2; i++)
			for(j = 0 ; j < OLD_GRID_PAGE_DARRAY_1 ; j++)
				GridStrRct[k][i][j].Empty();
	}

	for(k = 0 ; k < OLD_MAX_MACHINE_NO; k++)
	{
		for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1 ; i++)
			for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
				SetGridData(k,i,j,0.);
	}

	SetCuttingNo(1);
	SetColor(RGB(0,128,0));
	SetCoreStep(0.1);
}


int CWireSetInfo_Old::GetTaperDir(int no)
{
	int t;
	if(!IsTaperCut(no))
	  t = 0;
	else
	{
		if(GetGridTaperDir(no) == 1)
			t = GetOffsetDir(no);
		else if(GetGridTaperDir(no) == 2)
			t = GetOffsetDir(no) ^ 3;
		else if(GetGridTaperDir(no) == 3)
			t = 1;
		else if(GetGridTaperDir(no) == 4)
			t = 2;
		else if(GetGridTaperDir(no) == 5)
		{
			if(GetOffsetDir(no) == 1)
				t = 2;
			else	if(GetOffsetDir(no) == 2)
				t = 1;
		}
		else if(GetGridTaperDir(no) == 6)
		{
			if(GetOffsetDir(no) == 1)
				t = 1;
			else	if(GetOffsetDir(no) == 2)
				t = 2;
		}
	}
	return t;
}

double CWireSetInfo_Old::GetTaperAngleOne()
{
	double angle = 0.;
	for(int i = 0; i < GetCuttingNo(); i++)
	{
		if(IsTaperCut(i))
		{
			angle = GetGridTaperAngle(i);
			if(GetGridTaperDir(i) == 2)
				angle = 0. - angle;
			return angle;
		}
	}
	return angle;
}

int CWireSetInfo_Old::IsTaperCutOne()
{
	int i;
	for(i = 0; i < GetCuttingNo(); i++)
	{
		if(IsTaperCut(i))
			return ++i;
	}
	return 0;
}

double CWireSetInfo_Old::GetTaperAngle(int no,BOOL bTpDir)
{
	double angle = 0.;
	if(IsTaperCut(no))
	{
		angle = GetGridTaperAngle(no);
		if((GetGridTaperDir(no) == 2) && !bTpDir)
			angle = 0. - angle;
		else if((GetGridTaperDir(no) == 5) && !bTpDir)
		{
			if(GetOffsetDir(no) == 2)
				angle = 0. - angle;
		}
		else if(GetGridTaperDir(no) == 6)
		{
			if(GetOffsetDir(no) == 1)
				angle = 0. - angle;
		}
	}
	return angle;
}


CString CWireSetInfo_Old::GetElec3rdCondition()
{
	CString str = GridHeader_2[GetMachineID()][1][19];
	str = str.Right( str.GetLength()-str.ReverseFind( _T('/') )-1 );
	return str;
}

CString CWireSetInfo_Old::GetElec3rdLength()
{
	CString str = GridHeader_2[GetMachineID()][1][19];
	int no = str.Find( _T('/'));
	str = str.Left(no);
	return str;
}

CString CWireSetInfo_Old::GetElec2ndCondition()
{
	CString str = GridHeader_2[GetMachineID()][0][19];
	str = str.Right( str.GetLength()-str.ReverseFind( _T('/') )-1 );
	return str;
}

CString CWireSetInfo_Old::GetElec2ndLength()
{
	CString str = GridHeader_2[GetMachineID()][0][19];
	int no = str.Find( _T('/'));
	str = str.Left(no);
	return str;
}

int CWireSetInfo_Old::GetTurnType()
{
	int no = (int)SetHeader[2];
	no &= 0xff;
	return no;
}

int CWireSetInfo_Old::GetCuttingNo(BOOL bSave)
{
	int no = (int)SetHeader[6];
	no &= 0xff;
// ㅈ펀치및 자동 가공은 1회 추가
	if(bSave == FALSE)
	{
		if(GetPathType() >= OLD_PATH_PUNCH)
			no++;
		if(IsCorelessCut())
			no++;
	}
	return no;
}

int CWireSetInfo_Old::GetOffsetDir(int no)
{
	int nodir = (int)GridHeader[GetMachineID()][no][2];
/*
	if(GetGridCutModeDir(no) == PATH_PUNCH_CUT)
	{
		nodir = nodir ^ 3;
	}
*/
	
	return nodir;
}


BOOL CWireSetInfo_Old::IsSkipCut(int n)
{
	BOOL bok;
	int nbit = GetSquareNumber(n);
	int i = GetCuttingAble();
	i = nbit & i;
	if(i == 0)
		bok = TRUE;
	else
		bok = FALSE;
	return bok;
}
int CWireSetInfo_Old::GetSquareNumber(int n)
{
	int j = 1;
	if(n != 1)
	{
		for(int i = 1; i < n; i++)
			j *= 2;
	}
	return j;
}

BOOL CWireSetInfo_Old::SetRemoveCut(int no)
{
	int nbit = GetSquareNumber(no);

	int nabl = GetCuttingAble();
	nabl =	(nbit ^ GetCuttingAble());
	SetCuttingAble(nabl);
	int j = (nabl & nbit);
	return j;
}


void CWireSetInfo_Old::SetTurnType(int off)
{
	int i;
	i = (int)SetHeader[2];
	i >>= 8;
	i <<= 8;
	SetHeader[2] = (i + off);
}
void CWireSetInfo_Old::SetCuttingNo(int no)
{
	int i;
	i = (int)SetHeader[6];
	i >>= 8;
	i <<= 8;
	SetHeader[6] = (i + no);
}
void CWireSetInfo_Old::SetCutNoMachID(int no,int mode)
{
	mode <<= 8;
	SetHeader[6] = (no + mode);
}


int CWireSetInfo_Old::GetPunchBridgeNo()
{
	int no = (int)SetHeader[2];
	no >>= 8;
	return no;
}

void CWireSetInfo_Old::SetPunchBridgeNo(int no)
{
	no <<= 8;
	int t = GetTurnType();
	SetHeader[2] = (no + t);
}

int CWireSetInfo_Old::IsSameProperty(int des,int src)
{
	int rt=-1;
	const int cnt = 3;
	int add[cnt],valdes,valsrc;
	ZeroMemory(&add,sizeof(add));
	add[0] = 2;
	add[1] = 8;
	add[2] = 9;
	for(int i =0;i < cnt; i++)
	{
	  valdes = (int)GetGridValue(des,add[i]);
	  valsrc = (int)GetGridValue(src,add[i]);
		if(valdes == valsrc)
			return i;
	}
	return -1;
}

void CWireSetInfo_Old::SetPunchExtLength(int nClose,double lng)
{
	int no = GetCuttingNo();
	int i;
	for(i = 0; i < no-1; i++)
	{
		if(i & 1)
		{
			SetAppExtLength(i,lng);
//			SetRctExtLength(i,0.);
		}
		else
		{
//			SetAppExtLength(i,0);
			SetRctExtLength(i,lng);
		}
	}
	if(i & 1)
	{
		SetAppExtLength(i,fabs(lng));
		SetRctExtLength(i,0);
	}
	else
	{
		SetRctExtLength(i,fabs(lng));
		SetAppExtLength(i,0);
	}
//	AdjustPunchType(nClose,FALSE);
}

int CWireSetInfo_Old::GetComboMachineNo()
{
	div_t div_result;
	div_result = div(GetMachineID(),OLD_MAX_SUB_THICKE_NO);
	return 	div_result.quot;
}
int CWireSetInfo_Old::GetComboThickNo()
{
	int zz = GetMachineID();
	div_t div_result;
	div_result = div(GetMachineID(),OLD_MAX_SUB_THICKE_NO);
	return 	div_result.rem;
}

int CWireSetInfo_Old::GetMachineID()
{
	int no;
	if(IsPostprocessExec())
	{
		no = GetPostprocessDefineID();
	}
	else
	{
		no = (int)SetHeader[6];
		no >>= 8;
	}
	return no;
}
void CWireSetInfo_Old::SetMachineID(int nMach,int nThick)
{
	int no;
	no = (nMach * 10) + nThick;
	SetCutNoMachID(GetCuttingNo(TRUE),no);
}

void CWireSetInfo_Old::RebuildCornerControl()
{
	int j;
	CString str,str2;
	double lng;
	for(int i = 0; i < OLD_MAX_CUT_NO; i++)
	{
		if(GetSetString(0).GetLength() > 0)
		{ // 오목
			j = GetSetString(0).Find(',');
			if(j > 0)
			{
				str2 = GetSetString(0).Left(j);
				str = GetSetString(0).Right(GetSetString(0).GetLength()-j-1);
				SetSetString(0,str);
			}
			else
			{
				str2 = GetSetString(0);
				SetSetString(0,_T(""));
			}
			
			lng = _ttof(str2);
			if(lng == 0)
			{
				SetEdgeInType(i,1);
				SetEdgeInRadius(i,str2);
			}
			else if(lng > 0)
			{
				SetEdgeInType(i,2);
				SetEdgeInRadius(i,str2);
			}
			else
			{
				SetEdgeInType(i,2);
				SetEdgeInRadius(i,str2);
			}
		}

		if(GetSetString(1).GetLength() > 0)
		{ // 볼록
			j = GetSetString(1).Find(',');
			if(j > 0)
			{
				str2 = GetSetString(1).Left(j);
				str = GetSetString(1).Right(GetSetString(1).GetLength()-j-1);
				SetSetString(1,str);
			}
			else
			{
				str2 = GetSetString(1);
				SetSetString(1,_T(""));
			}
			
			lng = _ttof(str2);
			if(lng == 0)
			{
				SetEdgeOutType(i,1);
				SetEdgeOutRadius(i,str2);
			}
			else if(lng > 0)
			{
				SetEdgeOutType(i,2);
				SetEdgeOutRadius(i,str2);
			}
			else
			{
				SetEdgeOutType(i,2);
				SetEdgeOutRadius(i,str2);
			}
		}
	}
}
void CWireSetInfo_Old::RebuildAppRctType()
{
	double lng;
	for(int i = 0; i < OLD_MAX_CUT_NO; i++)
	{
		switch ((int)GetCutCondition(4))
		{ //진입조건
			case 0:
			{
				SetAppExtLength(i,GetCutCondition(8));
				SetAppNorLength(i,GetCutCondition(9));
				SetRctExtLength(i,GetCutCondition(10));
				SetRctNorLength(i,GetCutCondition(11));
			}break;
			case 3:
			{
				SetAppExtLength(i,0.);
				SetAppNorLength(i,0.);
				SetRctExtLength(i,0.);
				SetRctNorLength(i,0.);

				SetApproachType(i,1);
				SetRetractType(i,1);
				SetAppRadius(i,GetCutCondition(13));
				SetRctRadius(i,GetCutCondition(13));
			}break;
			case 1:
			case 5:
			{
				SetAppExtLength(i,0.);
				SetAppNorLength(i,0.);
				SetRctExtLength(i,0.);
				SetRctNorLength(i,0.);
				lng = GetCutCondition(13);

				if(i == 0)
				{
					if((int)GetCutCondition(4) == 5)
						SetApproachType(i,0);
					else 
						SetApproachType(i,1);

					if((int)GetCutCondition(4) == 5)
						SetRetractType(i,3);
					else 
						SetRetractType(i,1);
				}
				else
				{
					SetApproachType(i,0);
					SetRetractType(i,0);
				}

				SetAppRadius(i,GetCutCondition(13));
				SetRctRadius(i,GetCutCondition(13));
			}break;
			case 4:
			{
				SetAppExtLength(i,0.);
				SetAppNorLength(i,0.);
				SetRctExtLength(i,0.);
				SetRctNorLength(i,0.);
				if(i == 0)
				{
					lng = GetCutCondition(13);
					SetApproachType(i,2);
					SetRetractType(i,2);
					SetAppRadius(i,GetCutCondition(13));
					SetRctRadius(i,GetCutCondition(13));
				}
				else
				{
					SetApproachType(i,0);
					SetRetractType(i,0);
					SetAppRadius(i,0.);
					SetRctRadius(i,0.);
				}
			}break;
			case 6:
			{
				SetAppExtLength(i,0.);
				SetAppNorLength(i,0.);
				SetRctExtLength(i,0.);
				SetRctNorLength(i,0.);
				lng = GetCutCondition(13);

				if(i == 0)
				{
					SetApproachType(i,3);
					SetRetractType(i,0);
				}
				else
				{
					SetApproachType(i,0);
					SetRetractType(i,0);
				}

				SetAppRadius(i,GetCutCondition(13));
				SetRctRadius(i,GetCutCondition(13));
			}break;
		}// switct
	}
}


CString CWireSetInfo_Old::FileLoad(CString fname,BOOL bIsDlgLoad,int & nVer)
{
	BOOL ok = TRUE;
	CString str;
	CString strPath,strFile;
/*
*/

TRY
{
	CFile file(fname, CFile::modeRead);
//	CFile f( pFileName, CFile::modeCreate | CFile::modeWrite );
}
CATCH( CFileException, e )
{
	#ifdef _DEBUG
		afxDump << "File could not be opened " << e->m_cause << "\n";
	#endif
  str =  strPath+ _T("post\\die.inw");
}
END_CATCH
  
	CFile file(fname, CFile::modeRead);

	int len = file.GetLength();
	char *buf = new char[len+1];
	file.Read(buf, len);
	CString strbuf(buf, len);
	CString	strsub;
	file.Close();
	delete [] buf;

	int idx;
	int i,j,k;

/////////////////////////////////////////
// 99.4.29 inw 버젼 첵크
	for(i = 0 ; i < OLD_SETTING_PAGE_STRING ; i++)
		SetString[i].Empty();
	for(i = 0 ; i < OLD_SETTING_PAGE_DATA_MAX_ARRAY ; i++)
		SetCutCondition(i,0.);
	All_CutterAble();
	for(k = 0 ; k < OLD_MAX_MACHINE_NO; k++)
	{
		for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1 ; i++)
			for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
					SetGridData(k,i,j,0.);
	}

	for(k = 0 ; k < OLD_MAX_MACHINE_NO; k++)
	{
		for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1; i++)
			for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
					SetGridData_2(k,i,j,_T(""));
	}

	CString strtmp;
	int nLineNo = 15;
	int nGridColumn = 6;
	int nMach_no = 1;
	nVer = 0;
	idx = strbuf.Find('\r');
	strtmp = strbuf.Left(idx);
//	strbuf = strbuf.Mid(idx+2);
	strtmp = strtmp.Mid(strtmp.FindOneOf(_T(" "))+1);
	nVer = _ttoi(strtmp);
	if(nVer == 30)
	{
		strbuf = strbuf.Mid(idx+2);
		nLineNo = OLD_SETTING_PAGE_DATA_MAX_ARRAY;
	}
	else if(nVer == 50)
	{
		strbuf = strbuf.Mid(idx+2);
		nLineNo = OLD_SETTING_PAGE_DATA_MAX_ARRAY;
		nGridColumn = 9;
	}
	else if((nVer == 51) || (nVer == 52))
	{
		strbuf = strbuf.Mid(idx+2);
		nLineNo = OLD_SETTING_PAGE_DATA_MAX_ARRAY;
		nGridColumn = OLD_GRID_PAGE_DARRAY_2;
	}
	else if(nVer == 53)
	{
		strbuf = strbuf.Mid(idx+2);
		nLineNo = OLD_SETTING_PAGE_DATA_MAX_ARRAY;
		nGridColumn = OLD_GRID_PAGE_DARRAY_2;
		nMach_no = 10;
	}
	else
	{
		strbuf = strbuf.Mid(idx+2);
		nLineNo = OLD_SETTING_PAGE_DATA_MAX_ARRAY;
		nGridColumn = OLD_GRID_PAGE_DARRAY_2;
		nMach_no = OLD_MAX_MACHINE_NO;
	}

	if(nVer >= 30)
	{
		for(i = 0 ; i < OLD_SETTING_PAGE_STRING ; i++)
		{
			idx = strbuf.Find('\r');
			strtmp = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+2);
			SetString[i] = strtmp;
		}
	}

//////////////
	for(i = 0 ; i < nLineNo ; i++)
	{
		idx = strbuf.Find('\r');
		strtmp = strbuf.Left(idx);
		strbuf = strbuf.Mid(idx+2);
    SetCutCondition(i,_ttof(strtmp));
	}

	if(nVer == 30)
	{
		SetCutCondition(19,((int)SetHeader[19] ^ 1));
		SetCutCondition(22,(IsCornerBreak() ^ 1));
	}

	int tp,of;
	for(k = 0 ; k < nMach_no ; k++)
	{
		for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1 ; i++)
		{
			idx = strbuf.Find('\r');
			strtmp = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+2);
			for(j = 0; j < nGridColumn; j++)
			{
				idx = strtmp.Find(' ');
				if(idx >= 0)
				{
					strsub = strtmp.Left(idx);
					strtmp = strtmp.Mid(idx+1);
				}
				else
					strsub = strtmp;

				if((nVer < 51) && (j > 0))
					GridHeader[k][i][j+1] = _ttof(strsub);
				else
					GridHeader[k][i][j] = _ttof(strsub);
			}
			if(nVer == 50)
			{
				idx = strtmp.Find(' ');
				strsub = strtmp.Left(idx);
				strtmp = strtmp.Mid(idx+1);
			}

			idx = strtmp.Find('^');
			if(idx >= 0)
			{
				strsub = strtmp.Left(idx);
				strtmp = strtmp.Mid(idx+1);
				SetGridText(k,0,i,strsub);
				SetGridText(k,1,i,strtmp);
			}
			else
			{
				SetRetractStr(i,strtmp);
				SetApproachStr(i,_T(""));
			}

			if(nVer == 30)
			{
				tp = GetGridTaperDir(i);
				of = GetOffsetDir(i);
				if(tp > 0)
				{
					if((tp - of) == 0)
						SetGridTaperDir(i,1);
					else
						SetGridTaperDir(i,2);
				}
			}
		}
	}
////////  주석문을 읽어온다.
	if((nVer >= 30) || (nVer < 55))
	{
		idx = strbuf.Find('\r');
		if(idx >= 0)
		{
			strtmp = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+2);
			SetComment(strtmp);
			idx = strbuf.Find('\r');
			if(idx >= 0)
			{
				strtmp = strbuf.Left(idx);
				strbuf = strbuf.Mid(idx+2);
				SetMachineName(strtmp);
				idx = strbuf.Find('\r');
				if(idx >= 0)
				{
					strtmp = strbuf.Left(idx);
					strbuf = strbuf.Mid(idx+2);
					SetAppElecSecond(strtmp);
					idx = strbuf.Find('\r');
					if(idx >= 0)
					{
						strtmp = strbuf.Left(idx);
						SetAppElecThird(strtmp);
					}
				}
			}
		}
	}

	if(nVer >= 55)
	{
		for(k = 0 ; k < nMach_no ; k++)
		{
			for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_1 ; i++)
			{
				for(j = 0 ; j < OLD_MAX_ROW_GRID_2 ; j++)
				{
					idx = strbuf.Find('^');
					if(idx >= 0)
					{
						strsub = strbuf.Left(idx);
						strbuf = strbuf.Mid(idx+1);
						SetGridData_2(k,i,j,strsub);
					}
				}
			}
		}
// comment
		idx = strbuf.Find('^');
		if(idx >= 0)
		{
			strsub = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+1);
			SetComment(strsub);
		}
//
		idx = strbuf.Find('^');
		if(idx >= 0)
		{
			strsub = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+1);
			SetMachineName(strsub);
		}
		idx = strbuf.Find('^');
		if(idx >= 0)
		{
			strsub = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+1);
			SetAppElecSecond(strsub);
		}
		SetAppElecThird(strbuf);
	}
	if(nVer < 55)
	{
		for(k = 0 ; k < nMach_no ; k++)
		{
			for(i = 0 ; i < OLD_GRID_PAGE_DARRAY_2 ; i++)
			{
//				strsub = GetGridText(k,1,i);
				SetGridData_2(k,i,OLD_NO_RETRACT_CODE,GetGridText(k,0,i));
//				strsub = GetGridText(k,0,i);
				SetGridData_2(k,i,OLD_NO_APP_CODE,GetGridText(k,1,i));
//				SetGridData_2(k,i,j,strsub);
			}
		}
	}
	if(nVer <= 55)
	{
		SetInOutStripMode(0);
	}
	return fname;
///////
}

BOOL CWireSetInfo_Old::IsPostFinish(int no)
{
	BOOL bOk = FALSE;
	no++;
	if(no >= GetCuttingNo())
		bOk = TRUE;
	return bOk;
}


/*
double CWireSetInfo_Old::GetElecLength(int no)
{
	double lng;
	CString str = GetApproachStr(no);
	return lng;
}
*/
CString CWireSetInfo_Old::GetElec1stCode(int no)
{
	CString sCode;
	return sCode;
}

double CWireSetInfo_Old::GetEdgeIn_Width(int no)
{
	CString str = GetEdgeInText(no);
	str.TrimLeft();
	str.TrimRight();
	int i = str.Find('/',0);
	str = str.Left(i);
	str.TrimLeft();
	str.TrimRight();
	return _ttof(str); 
}

double CWireSetInfo_Old::GetEdgeIn_Height(int no)
{
	double dht = 0.;
	CString str = GetEdgeInText(no);
	str.TrimLeft();
	str.TrimRight();
	int i = str.Find('/',0);
	i++;
	str = str.Right(str.GetLength()-i);
	str.TrimLeft();
	str.TrimRight();
	return _ttof(str);
}

double CWireSetInfo_Old::GetEdgeOut_Width(int no)
{
	CString str = GetEdgeOutText(no);
	str.TrimLeft();
	str.TrimRight();
	int i = str.Find('/',0);
	str = str.Left(i);
	str.TrimLeft();
	str.TrimRight();
	return _ttof(str); 
}

double CWireSetInfo_Old::GetEdgeOut_Height(int no)
{
	double dht = 0.;
	CString str = GetEdgeOutText(no);
	str.TrimLeft();
	str.TrimRight();
	int i = str.Find('/',0);
	i++;
	str = str.Right(str.GetLength()-i);
	str.TrimLeft();
	str.TrimRight();
	return _ttof(str);
}

//GetPathType
CString CWireSetInfo_Old::GetRctExtLengthtext(int no)
{
	return GridHeader_2[GetMachineID()][no][6];
}


int CWireSetInfo_Old::GetFinishandNextGroup()
{
	return (int)SetHeader[8];
}  // 완가공 or 1차후 완가공

double CWireSetInfo_Old::GetOffsetAddress(int no)
{
	int ii = GetMachineID();
	return GridHeader[ii][no][0];
}



void CWireSetInfo_Old::PushGridDataCoreless()
{
	int i,j;
	int no = GetCuttingNo()-1;
	CString str[OLD_SETTING_PAGE_STRING];
//	CString GridStrRct[MAX_MACHINE_NO][2][GRID_PAGE_DARRAY_2];
 	double Grid_1[OLD_GRID_PAGE_DARRAY_2];
 	CString Grid_2[OLD_MAX_ROW_GRID_2];
//	for(i = 0 ; i < SETTING_PAGE_STRING ; i++)
//		str[i] = GetSetString(9);
	for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
			Grid_1[j] = GetGridData(GetMachineID(),no,j);
	for(i = no-1; i >= 0; i--)
	{
		for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
				SetGridData(GetMachineID(),i+1,j,GetGridData(GetMachineID(),i,j));
	}
	for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
			SetGridData(GetMachineID(),0,j,Grid_1[j]);

	for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
			Grid_2[j] = GetGridData_2(GetMachineID(),no,j);

	for(i = no-1; i >= 0; i--)
	{
		for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
				SetGridData_2(GetMachineID(),i+1,j,GetGridData_2(GetMachineID(),i,j));
	}
	for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
			SetGridData_2(GetMachineID(),0,j,Grid_2[j]);

	SetGridCutModeDir(0,OLD_PATH_MODE_CORELESS); //rest으로 지정
}

void CWireSetInfo_Old::PushGridData(int idx)
{
	int i,j;
	CString str[OLD_SETTING_PAGE_STRING];
//	CString GridStrRct[MAX_MACHINE_NO][2][GRID_PAGE_DARRAY_2];
 	double Grid_1[OLD_GRID_PAGE_DARRAY_2];
 	CString Grid_2[OLD_MAX_ROW_GRID_2];
//	for(i = 0 ; i < SETTING_PAGE_STRING ; i++)
//		str[i] = GetSetString(9);
	for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
			Grid_1[j] = GetGridData(GetMachineID(),9,j);
	for(i = OLD_MAX_COLUMN_GRID-idx; i >= idx-1; i--)
	{
		for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
				SetGridData(GetMachineID(),i+1,j,GetGridData(GetMachineID(),i,j));
	}
	for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
			SetGridData(GetMachineID(),idx-1,j,Grid_1[j]);

	for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
			Grid_2[j] = GetGridData_2(GetMachineID(),9,j);

	for(i = OLD_MAX_COLUMN_GRID-idx; i >= idx-1; i--)
	{
		for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
				SetGridData_2(GetMachineID(),i+1,j,GetGridData_2(GetMachineID(),i,j));
	}
	for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
			SetGridData_2(GetMachineID(),idx-1,j,Grid_2[j]);
}

void CWireSetInfo_Old::PullGridData(int idx)
{
	int i,j;
	CString str[OLD_SETTING_PAGE_STRING];
//	CString GridStrRct[MAX_MACHINE_NO][2][GRID_PAGE_DARRAY_2];
 	double Grid_1[OLD_GRID_PAGE_DARRAY_2];
 	CString Grid_2[OLD_MAX_ROW_GRID_2];
//	for(i = 0 ; i < SETTING_PAGE_STRING ; i++)
//		str[i] = GetSetString(9);
	for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
			Grid_1[j] = GetGridData(GetMachineID(),idx-1,j);
	for(i = idx; i < OLD_MAX_COLUMN_GRID; i++)
	{
		for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
				SetGridData(GetMachineID(),i-1,j,GetGridData(GetMachineID(),i,j));
	}
	for(j = 0; j < OLD_GRID_PAGE_DARRAY_2; j++)
			SetGridData(GetMachineID(),OLD_MAX_COLUMN_GRID-1,j,Grid_1[j]);

	for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
			Grid_2[j] = GetGridData_2(GetMachineID(),idx-1,j);

	for(i = idx; i < OLD_MAX_COLUMN_GRID; i++)
	{
		for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
				SetGridData_2(GetMachineID(),i-1,j,GetGridData_2(GetMachineID(),i,j));
	}
	for(j = 0; j < OLD_MAX_ROW_GRID_2; j++)
			SetGridData_2(GetMachineID(),OLD_MAX_COLUMN_GRID-1,j,Grid_2[j]);
}

double CWireSetInfo_Old::GetRctNorLength(int no)
{
	double lng;
	if(GridHeader_2[GetMachineID()][no][7] == '#')
		lng = OLD_DIACOM_CANCEL_VALUE;
	else
		lng = _ttof(GridHeader_2[GetMachineID()][no][7]);
	return lng;
}
void CWireSetInfo_Old::SetReverseTaper()
{
	for(int i = 0; i < OLD_MAX_CUT_NO; i++)
	{
		if((GetGridTaperDir(i) >= 1) && (GetGridTaperDir(i) < 5))
			SetGridTaperAngle(i,-GetGridTaperAngle(i));
		else
			SetGridTaperAngle(i,0);
	}
}

