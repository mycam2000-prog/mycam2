// WireSetInfor.cpp : implementation file
//

#include "stdafx.h"
#include "WireSetInfor.h"
#include "uni2ansi.h"
#include <math.h>

#include "global_draw.h"
#include "../emtio/global.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CWireData * g_WireData = NULL;
///////////   그리드 셀 저장 번호
/////////////////////////////////////////////////////////////////////////////
// CWireSetInfor dialog

CWireSetInfor::CWireSetInfor()
{
	CreateWire_Condition();
	m_sNameMhc.Empty();
	m_sSqc_User.Empty();
	m_sFileName.Empty();
	m_dTempRctExt = m_dTempRctNor = 0.;
	m_nMach_PostDef_ID = -1;
	m_bitCondition = 0;
}
CWireSetInfor::~CWireSetInfor()
{
//	SaveWireConditionData();
	RemoveWire_Condition();
	m_pGridDouble = NULL;
	m_pGrid_ch = NULL;
	m_dMiscArray = NULL;
	SetHeader = NULL;
	if(g_WireData)
		delete g_WireData;
}

int CWireSetInfor::GetListNumber(int cutno,int & mat,int & thk)
{
//	unsigned __int64 nlist,nbit = 0;
	UINT nlist,nbit = 0;
	nbit = 0x3f << (cutno*6);
	nlist = m_bitCondition & nbit;
	nbit = nlist >> (cutno*6);
	mat = nbit / MAX_SUB_THICKE_NO;
	thk = nbit % MAX_SUB_THICKE_NO;
	return nbit;
}


void CWireSetInfor::SetListNumber(int cutno,int noList)
{
//	unsigned __int64 nbit = 0;
//	unsigned __int64 nnot,nlist;
	UINT nbit = 0;
	UINT nnot,nlist;
	nbit = 0x3f << (cutno*6);
	nlist = noList << (cutno*6);
	nnot = ~nbit;
	m_bitCondition &= nnot;
	m_bitCondition |= nlist;
}

void CWireSetInfor::SetListNumber(int cutno,int mat, int thk)
{
//int cnt = (noMat * MAX_SUB_THICKE_NO) + noThk;
	int noList = (mat * MAX_SUB_THICKE_NO) + thk;
	SetListNumber(cutno,noList);
}

void CWireSetInfor::CopyProperty(int no)
{
	int len,i,j,k,h,len_ch;
	len = _msize(m_pGridDouble[0][0][0][0][0]);
//	double temp[MAX_MACHINE_NO] ;
	for (i = 0; i < NO_CUT_GRID-1; i++)
	{
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			for (k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				for (h = 0; h < MAX_ROW_GRID_2; h++)
				{
					memcpy(m_pGridDouble[i][j][k][0][h],m_pGridDouble[9][0][0][h][no],len);
					for (int n = 0; n < MAX_MACHINE_NO; n++)
					{
						len_ch = _msize(m_pGrid_ch[9][0][0][0][no][n]);
						memcpy(m_pGrid_ch[i][j][k][0][h][n], m_pGrid_ch[9][0][0][0][no][n], len_ch);
					}
				}
			}
		}
	}
}

void CWireSetInfor::Copy_Condition(CWireSetInfor * pinfo)
{
	int len,i,j,k,l,h,len_ch;
	len = _msize(SetHeader);
	memcpy(pinfo->GetHeader(),SetHeader,len);
	len = _msize(m_dMiscArray);
	memcpy(pinfo->m_dMiscArray,m_dMiscArray,len);
//	double temp[MAX_MACHINE_NO] ;

	len = _msize(m_pGridDouble[0][0][0][0][0]);
	len_ch = _msize(m_pGrid_ch[0][0][0][0][0][0]);
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			for (k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				for (l = 0; l < i+2; l++)
				{
					for (h = 0; h < MAX_ROW_GRID_2; h++)
					{
						memcpy(pinfo->m_pGridDouble[i][j][k][l][h],m_pGridDouble[i][j][k][l][h],len);
						for (int n = 0; n < MAX_MACHINE_NO; n++)
						{
							memcpy(pinfo->m_pGrid_ch[i][j][k][l][h][n], m_pGrid_ch[i][j][k][l][h][n], len_ch);
						}
					}
				}
			}
		}
	}

	int cnt = MAX_SUB_MATRIAL_NO * MAX_SUB_THICKE_NO;
	len = _msize(m_pCutName[0][0]);
	for (int i = 0; i < NO_CUT_GRID; i++)
	{
		for(int j=0; j < cnt; j++)
		{
			memcpy(pinfo->m_pCutName[i][j],m_pCutName[i][j], len);
		}
	}
}

void CWireSetInfor::ReSet()
{
	int i,j,k,l,n,h,len,cnt;
	len = _msize(SetHeader);
	memset(SetHeader,0,len);
	len = _msize(m_dMiscArray);
	memset(m_dMiscArray,0,len);
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			for (k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				for (l = 0; l < i+2; l++)
				{
					for (h = 0; h < MAX_ROW_GRID_2; h++)
					{
						len = _msize(m_pGridDouble[i][j][k][l][h]);
						memset(m_pGridDouble[i][j][k][l][h],0,len);
					}
				}
			}
		}
	}
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			for (k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				for (l = 0; l < i+2; l++)
				{
					for (n = 0; n < MAX_ROW_GRID_2; n++)
					{
						for (h = 0; h < MAX_MACHINE_NO; h++)
						{
							len = _msize(m_pGrid_ch[i][j][k][l][n][h]);
							ZeroMemory(m_pGrid_ch[i][j][k][l][n][h], len);
						}
					}
				}
			}
		}
	}
	cnt = MAX_SUB_MATRIAL_NO * MAX_SUB_THICKE_NO;
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		for(j=0; j < cnt; j++)
		{
			len = _msize(m_pCutName[i][j]);
			ZeroMemory(m_pCutName[i][j], len);
		}
	}

}

void CWireSetInfor::CreateWire_Condition()
{
	int i,j,k,l,n,h,len,cnt;
	SetHeader = new double[SETTING_PAGE_DATA_MAX_ARRAY];
	len = _msize(SetHeader);
	memset(SetHeader,0,len);
	m_dMiscArray = new double[MAX_DOUBLE_ARR];
	len = _msize(m_dMiscArray);
	memset(m_dMiscArray,0,len);

	m_pGridDouble = new double *****[NO_CUT_GRID]; 
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		m_pGridDouble[i] = new double ****[MAX_SUB_MATRIAL_NO]; 
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			m_pGridDouble[i][j] = new double ***[MAX_SUB_THICKE_NO]; 
			for (k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				m_pGridDouble[i][j][k] = new double **[i+2]; 
				for (l = 0; l < i+2; l++)
				{
					m_pGridDouble[i][j][k][l] = new double *[MAX_ROW_GRID_2]; 
					for (h = 0; h < MAX_ROW_GRID_2; h++)
					{
						m_pGridDouble[i][j][k][l][h] = new double[MAX_MACHINE_NO] ;
						len = _msize(m_pGridDouble[i][j][k][l][h]);
						memset(m_pGridDouble[i][j][k][l][h],0,len);
					}
				}
			}
		}
	}
	m_pGrid_ch = new TCHAR ******[NO_CUT_GRID]; 
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		m_pGrid_ch[i] = new TCHAR *****[MAX_SUB_MATRIAL_NO]; 
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			m_pGrid_ch[i][j] = new TCHAR ****[MAX_SUB_THICKE_NO]; 
			for (k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				m_pGrid_ch[i][j][k] = new TCHAR ***[i+2]; 
				for (l = 0; l < i+2; l++)
				{
					m_pGrid_ch[i][j][k][l] = new TCHAR **[MAX_ROW_GRID_2]; 
					for (n = 0; n < MAX_ROW_GRID_2; n++)
					{
						m_pGrid_ch[i][j][k][l][n] = new TCHAR *[MAX_MACHINE_NO]; 
						for (h = 0; h < MAX_MACHINE_NO; h++)
						{
							m_pGrid_ch[i][j][k][l][n][h] = new TCHAR [SIZE_DOUBLE_CHAR]; 
							len = _msize(m_pGrid_ch[i][j][k][l][n][h]);
							ZeroMemory(m_pGrid_ch[i][j][k][l][n][h], len);
						}
					}
				}
			}
		}
	}
	cnt = MAX_SUB_MATRIAL_NO * MAX_SUB_THICKE_NO;
	m_pCutName = new TCHAR **[NO_CUT_GRID]; 
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		m_pCutName[i] = new TCHAR *[cnt]; 
		for(j=0; j < cnt; j++)
		{
			m_pCutName[i][j] = new TCHAR [SIZE_CUTNAME_CHAR]; 
			len = _msize(m_pCutName[i][j]);
			ZeroMemory(m_pCutName[i][j], len);
		}
	}

}

void CWireSetInfor::RemoveWire_Condition()
{
	int i,j,k,l,n,h,cnt;


	for (i = 0; i < NO_CUT_GRID; i++)
	{
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			for (k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				for (l = 0; l < i+2; l++)
				{
					for (h = 0; h < MAX_ROW_GRID_2; h++)
					{
							delete [] m_pGridDouble[i][j][k][l][h];
					}
					delete [] m_pGridDouble[i][j][k][l];
				}
				delete [] m_pGridDouble[i][j][k];
			}
			delete [] m_pGridDouble[i][j];
		}
		delete [] m_pGridDouble[i];
	}
	delete [] m_pGridDouble;

  for (i = 0; i < NO_CUT_GRID; i++)
	{
    for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
        for (k = 0; k < MAX_SUB_THICKE_NO; k++)
				{
					for (l = 0; l < i+2; l++)
					{
						for (n = 0; n < MAX_ROW_GRID_2; n++)
						{
							for (h = 0; h < MAX_MACHINE_NO; h++)
							{
								delete [] m_pGrid_ch[i][j][k][l][n][h];
							}
							delete [] m_pGrid_ch[i][j][k][l][n];
						}
					delete [] m_pGrid_ch[i][j][k][l];
				}
				delete [] m_pGrid_ch[i][j][k];
			}
			delete [] m_pGrid_ch[i][j];
		}
		delete [] m_pGrid_ch[i];
	}
	delete [] m_pGrid_ch;

	cnt = MAX_SUB_MATRIAL_NO * MAX_SUB_THICKE_NO;
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		for(j=0; j < cnt; j++)
		{
				delete [] m_pCutName[i][j]; 
		}
		delete [] m_pCutName[i]; 
	}
	delete [] m_pCutName;


	delete [] SetHeader;
	delete [] m_dMiscArray;
}


void CWireSetInfor::SetWaterjetCondition()
{
	SetCorelessCut(FALSE);
	SetPause(FALSE);
	SetSequenceMode(SQC_COMPLETE);
	SetPathType(PATH_ONE_WAY);
	SetGridTaperDir(0,NO_TAPER);
	SetCodeBefor_Rct(0,2);
	SetApp2nd(FALSE);
	SetStriperUnused(TRUE);
	SetIncornerUnused(TRUE);
	SetOutcornerUnused(TRUE);
}


void CWireSetInfor::LoadWireConditionData(CString * pfilename)
{
	BOOL ok = TRUE;
	CString strPath,strFile,strTemp;;
	TCHAR exeFolder[1024];
	GetModuleFileName(NULL,exeFolder,MAX_PATH);
	strPath.Format(_T("%s"),exeFolder);
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	if(pfilename != NULL)
	{
		strTemp = *pfilename;
	}
	else
	{
		strTemp = g_GetArrCharName(NO_INW_FILENAME);
	}
	if(strTemp.IsEmpty() == TRUE)
		strTemp = _T("mycam2");
	strFile = strPath + _T("post\\") + strTemp + _T(".wi2");//g_szDefaultFileName;
//	return sname;
TRY
{
	CFile file(strFile, CFile::modeRead);
//	CFile f( pFileName, CFile::modeCreate | CFile::modeWrite );
}
CATCH( CFileException, e )
{
	#ifdef _DEBUG
		afxDump << "File could not be opened " << e->m_cause << "\n";
	#endif
	AfxMessageBox(strFile);
	return;
}
END_CATCH
  
	CFile file(strFile, CFile::modeRead);

	int len = (int)file.GetLength();
	char *buf = new char[len+1];
	file.Read(buf, len);
	CString strbuf(buf, len);
	file.Close();
	char * ptr;
	char * context = NULL;
	char *separator = " \n"; 	
	int nVer;
	int i,j,k,n,h,l;
	CString strtmp;
	ptr = strtok_s(buf, separator,&context);
  while(ptr != NULL )
	{
      TRACE( "%s\n" , ptr);
      ptr = strtok_s(NULL, separator,&context);
			nVer = atoi(ptr);
			break;
  }

	for(i = 0 ; i < SETTING_PAGE_DATA_MAX_ARRAY ; i++)
	{
    ptr = strtok_s(NULL, "\n",&context);
		SetHeader[i] = atof(ptr);
	}

	for(i = 0 ; i < MAX_DOUBLE_ARR ; i++)
	{
    ptr = strtok_s(NULL, "\n",&context);
		m_dMiscArray[i] = atof(ptr);
	}

	for (i = 0; i < NO_CUT_GRID; i++)
	{
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			for (k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				for (l = 0; l < i+2; l++)
				{
					for (n = 0; n < MAX_ROW_GRID_2; n++)
					{
						ptr = strtok_s(NULL,"^",&context);
						for (h = 0; h < MAX_MACHINE_NO; h++)
						{
							ptr = strtok_s(NULL,"^",&context);
							if(ptr == NULL)
							{
								m_pGridDouble[i][j][k][l][n][h] = 0;
//	TRACE(_T("LoadWireConditionData Load Exit double %d,%d,%d,%d,%d,%d\n"),h,i,j,k,l,n);
							}
							else
							{
								m_pGridDouble[i][j][k][l][n][h] = atof(ptr);
							}
						}
						ptr = strtok_s(NULL,"\n",&context);
					}
				}
			}
		}
	}
	delete [] buf;
// 문자 가공조건 grid 10-30
	strFile = strPath + _T("post\\") + strTemp + _T(".wi1");//g_szDefaultFileName;
TRY
{
	CFile file2(strFile, CFile::modeRead);
//	CFile f( pFileName, CFile::modeCreate | CFile::modeWrite );
}
CATCH( CFileException, e )
{
	#ifdef _DEBUG
		afxDump << "File could not be opened " << e->m_cause << "\n";
	#endif
  strFile =  strPath+ _T("mycam2.wi1");
	AfxMessageBox(strFile);
	return;
}
END_CATCH
  
	CFile file2(strFile, CFile::modeRead);

	len = (int)file2.GetLength();
	buf = new char[len+1];
	file2.Read(buf, len);
	CString strbuf2(buf, len);
	file2.Close();
// 가공 조건명
	ptr = strtok_s(buf,"\n",&context); // CH_END

int lng;
CString str;
for (i = 0; i < NO_CUT_GRID; i++)
{
  for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
	{
    for (k = 0; k < MAX_SUB_THICKE_NO; k++)
		{
	    for (l = 0; l < i+2; l++)
			{
		    for (n = 0; n < MAX_ROW_GRID_2; n++)
				{
					ptr = strtok_s(NULL,"^",&context);
					for (h = 0; h < MAX_MACHINE_NO; h++)
					{
						ptr = strtok_s(NULL,"^",&context);
						if(ptr == NULL)
						{
							memcpy(m_pGrid_ch[i][j][k][l][n][h], " ", 2);
						}
						else
						{
							str = ptr;
//							_tcscpy(m_pGrid_ch[i][j][k][l][n][h], str);
							str.Trim();
							lng = str.GetLength()+1;
							if(lng > SIZE_DOUBLE_CHAR)
							{
								str = str.Left(SIZE_DOUBLE_CHAR-1);
								lng = SIZE_DOUBLE_CHAR;
							}
							_tcscpy_s(m_pGrid_ch[i][j][k][l][n][h], lng, str);
						}
					}
//					ptr = strtok_s(NULL,"\n",&context);
				}
			}
		}
	}
}

	delete [] buf;
	strFile = strPath + _T("post\\") + strTemp + _T(".wi3");//g_szDefaultFileName;
	i = GetCuttingAble();
TRY
{
	CFile file1(strFile, CFile::modeRead);
//	CFile f( pFileName, CFile::modeCreate | CFile::modeWrite );
}
CATCH( CFileException, e )
{
	#ifdef _DEBUG
		afxDump << "File could not be opened " << e->m_cause << "\n";
	#endif
  strFile =  strPath+ _T("mycam2.wi3");
	AfxMessageBox(strFile);
	return;
}
END_CATCH
  
	CFile file1(strFile, CFile::modeRead);

	len = (int)file1.GetLength();
	buf = new char[len+1];
	file1.Read(buf, len);
	CString strbuf1(buf, len);
	file1.Close();
// 가공 조건명
	ptr = strtok_s(buf,"\n",&context); // CH_END
	CString cs;
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		cs.Format( _T("Item %d"), i );
		int cnt;
    for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
	    for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
				cnt = (j * MAX_SUB_THICKE_NO) + k;
				ptr = strtok_s(NULL,"^",&context);
				if(ptr == NULL)
				{
					str.Format(_T("%s%02d"),cs,cnt);
					lng = str.GetLength()+1;
					_tcscpy_s(m_pCutName[i][cnt], lng, str);
				}
				else
				{
					str = ptr;
					lng = str.GetLength()+1;
					_tcscpy_s(m_pCutName[i][cnt], lng, str);
				}
			}
			ptr = strtok_s(NULL,"\n",&context);
		}
	}
	delete [] buf;
	TRACE(_T("LoadWireConditionData Load Done %d,%d,%d,%d,%d,%d\n"),h,i,j,k,l,n);
	All_CutterAble();
	return ;
///////
}

void CWireSetInfor::SaveWireConditionData(CString * pFileName,CWireSetInfor * pInfor)
{
	if(pInfor)
	{
		Copy_Condition(pInfor);
	}
	FILE * file;
	CString strPath,strFile,fileName;
	fileName = *pFileName;
	TCHAR exeFolder[1024];
	GetModuleFileName(NULL,exeFolder,MAX_PATH);
	strPath.Format(_T("%s"),exeFolder);
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("post\\")+fileName+_T(".wi2");
	if( (file = _tfopen( strFile, _T("wt"))) == NULL)
	{
		fileName = fileName + _T(".wi2 not opend ");
		AfxMessageBox(fileName);
		return;
	}
	int i,j,n,h,cnt;
	fprintf(file,"%s %d\n","MYCAM",CURRENT_VERSION);
	for(i = 0 ; i < SETTING_PAGE_DATA_MAX_ARRAY ; i++)
	{
		fprintf(file,"%0.3f\n",SetHeader[i]);
	}
	i = GetCuttingAble();
	for(i = 0 ; i < MAX_DOUBLE_ARR ; i++)
	{
		fprintf(file,"%0.3f\n",m_dMiscArray[i]);
	}

	CString szTemp,szAdd;
	char * pCSum;
#if 1
	cnt=0;
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
      for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
			{
	      for (int l = 0; l < i+2; l++)
				{
					for (h = 0; h < MAX_ROW_GRID_2; h++)
					{
						fprintf(file,"%d^",cnt++);
		        for (n = 0; n < MAX_MACHINE_NO; n++)
						{
							fprintf(file,"%0.3f^",m_pGridDouble[i][j][k][l][h][n]);
						}
						fprintf(file,"\n");
					}
				}
			}
		}
	}
	fprintf(file,"\n");
	fclose(file);

	strFile = strPath + _T("post\\")+fileName+_T(".wi1");
	if( (file = _tfopen( strFile, _T("wt"))) == NULL)
	{
		AfxMessageBox(_T("mycam2.wi1 not opend "));
		return;
	}

	fprintf(file,"%s %d\n","MYCAM",CURRENT_VERSION);
	cnt=0;
	for (i = 0; i < NO_CUT_GRID; i++)
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
			for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
				for (int l = 0; l < i+2; l++)
					for (n = 0; n < MAX_ROW_GRID_2; n++)
					{
						szTemp.Format(_T("%d^"),cnt++);
						for (h = 0; h < MAX_MACHINE_NO; h++)
						{
							szAdd.Format(_T("%s^"),m_pGrid_ch[i][j][k][l][n][h]);
							if(szAdd.GetLength() == 1)
								szAdd = _T(" ^");
							szTemp += szAdd;
						}
						szTemp.Trim();
						pCSum = StringToChar(szTemp);
						fprintf(file,pCSum);
//						fprintf(file,"\n");
						delete pCSum;
					}

	fprintf(file,"\n");
	fclose(file);

	strFile = strPath + _T("post\\")+fileName+_T(".wi3");
	if( (file = _tfopen( strFile, _T("wt"))) == NULL)
	{
		AfxMessageBox(_T("mycam2.wi3 not opend "));
		return;
	}

	fprintf(file,"%s %d\n","MYCAM",CURRENT_VERSION);
	for (i = 0; i < NO_CUT_GRID; i++)
	{
		int cnt;
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			szTemp = "";
			for(int k=0;k < MAX_SUB_THICKE_NO; k++)
			{
				cnt = (j * MAX_SUB_THICKE_NO) + k;
				szAdd.Format(_T("%s^"),m_pCutName[i][cnt]);
				if(szAdd.GetLength() == 1)
					szAdd = _T(" ^");
				szTemp += szAdd;
			}
			pCSum = StringToChar(szTemp);
			fprintf(file,pCSum);
			fprintf(file,"\n");
			delete pCSum;
		}
	}
#else
	for (i = 0; i < NO_CUT_GRID; i++)
		for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
      for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
	      for (int l = 0; l < MAX_COLUMN_GRID; l++)
					for (h = 0; h < MAX_ROW_GRID_2; h++)
						{
							fprintf(file,"0.000");
							for (n = 1; n < MAX_MACHINE_NO-1; n++)
							{
								fprintf(file," 0.000");
							}
							fprintf(file," 0.000\n");
						}

	for (i = 0; i < NO_CUT_GRID; i++)
    for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
      for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
	      for (int l = 0; l < MAX_COLUMN_GRID; l++)
		      for (n = 0; n < MAX_ROW_GRID_2; n++)
						for (h = 0; h < MAX_MACHINE_NO; h++)
						{
							fprintf(file," ^");
						}
		CString szSum;
		for (i = 0; i < NO_CUT_GRID; i++)
		{
			szTemp.Format( _T("Item %d"), i );
			for (j = 0; j < MAX_SUB_MATRIAL_NO*MAX_SUB_THICKE_NO; j++)
			{
					szAdd.Format(_T("%s%02d^"),szTemp,j);
					szSum += szAdd;
			}
			pCSum = StringToChar(szSum);
			fprintf(file,pCSum);
			delete pCSum;
			szSum.Empty();
		}
#endif

	fprintf(file,"\n");
	fclose(file);
}


#if 0
void CWireSetInfor::CopyData(CWireData * pinfo)
{
#ifdef _DEBUG
		clock_t start_time, end_time; 
		start_time = clock();
#endif
		int i,j,k,l,n,h;
/*
	double b[5];
		double * p = new double[5];
		for (i = 0; i < 5; i++)
		{
			p[i] = i;
		}
		memcpy(b,p,5*sizeof(double));
		delete[] p;
*/
/*
		double ** p = new double *[3];
		int m=0;
		for (j = 0; j < 3; j++)
		{
			p[j] = new double[5];
			for (i = 0; i < 5; i++)
			{
				p[j][i] = m++;
			}
			memcpy(b,p[j],5*sizeof(double));
			delete[] p[j];
		}
		delete[] p;
*/
/*
		double *** p = new double **[2];
		int m=0;
		for (k = 0; k < 2; k++)
		{
			p[k] = new double*[3];
			for (j = 0; j < 3; j++)
			{
				p[k][j] = new double[5];
				for (i = 0; i < 5; i++)
				{
					p[k][j][i] = m++;
				}
				memcpy(b,p[k][j],5*sizeof(double));
				delete[] p[k][j];
			}
			delete[] p[k];
		}
			delete[] p;
		double **** p = new double ***[4];
		int m=0;
		for (l = 0; l < 4; l++)
		{
			p[l] = new double**[2];
			for (k = 0; k < 2; k++)
			{
				p[l][k] = new double*[3];
				for (j = 0; j < 3; j++)
				{
					p[l][k][j] = new double[5];
					for (i = 0; i < 5; i++)
					{
						p[l][k][j][i] = m++;
					}
					memcpy(b,p[l][k][j],5*sizeof(double));
					delete[] p[l][k][j];
				}
				delete[] p[l][k];
			}
			delete[] p[l];
		}
		delete[] p;
*/

	for(i = 0; i < SETTING_PAGE_DATA_MAX_ARRAY; i++)
		SetCutCondition(i,pinfo->GetCutCondition(i));
	UINT size;// = sizeof(double);
//	size = 8*MAX_ROW_GRID_2*MAX_COLUMN_GRID*MAX_SUB_THICKE_NO*
//		MAX_SUB_MATRIAL_NO;
//		memcpy(m_pGridDouble,pinfo->m_pGridDouble,size);
//		for (i = 0; i < NO_CUT_GRID; i++)
//				memcpy(m_pGridDouble[i],pinfo->m_pGridDouble[i],size);
		size = 8*MAX_ROW_GRID_2;
		for (h = 0; h < MAX_MACHINE_NO; h++)
			for (i = 0; i < NO_CUT_GRID; i++)
			{
        for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
				{
            for (k = 0; k < MAX_SUB_THICKE_NO; k++)
						{
	            for (l = 0; l < MAX_COLUMN_GRID; l++)
							{
								memcpy(m_pGridDouble[h][i][j][k][l],pinfo->m_pGridDouble[h][i][j][k][l],size);
							}
						}
					}
			}

		size = sizeof(TCHAR)*SIZE_DOUBLE_CHAR+1;
		for (h = 0; h < MAX_MACHINE_NO; h++)
			for (i = 0; i < NO_CUT_GRID; i++)
			{
        for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
				{
            for (k = 0; k < MAX_SUB_THICKE_NO; k++)
						{
//									memcpy(m_pGrid_ch[i][j][k],pinfo->m_pGrid_ch[i][j][k],(sizeof(TCHAR)*64+1)*MAX_ROW_GRID_2*MAX_COLUMN_GRID);
		            for (l = 0; l < MAX_COLUMN_GRID; l++)
							{
//									memcpy(m_pGrid_ch[i][j][k][l],pinfo->m_pGrid_ch[i][j][k][l],(sizeof(TCHAR)*64+1)*MAX_ROW_GRID_2);
								for (n = 0; n < MAX_ROW_GRID_2; n++)
								{
									memcpy(m_pGrid_ch[h][i][j][k][l][n],pinfo->m_pGrid_ch[h][i][j][k][l][n],size);
								}
							}
						}
					}
			}

/*
			for (i = 0; i < NO_CUT_GRID-9; i++)
        for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
            for (k = 0; k < MAX_SUB_THICKE_NO; k++)
	            for (l = 0; l < MAX_COLUMN_GRID; l++)
							{
		            for (n = 0; n < MAX_ROW_GRID_2; n++)
									m_pGridStr[i][j][k][l][n] = pinfo->m_pGridStr[i][j][k][l][n];
							}
*/

	for(i = 0 ; i < SETTING_PAGE_STRING ; i++)
		SetSetString(i,pinfo->GetSetString(i));
	for(i = 0 ; i < MAX_DOUBLE_ARR ; i++)
		m_dMiscArray[i] = pinfo->m_dMiscArray[i];

	m_sNameMhc = pinfo->m_sNameMhc;
	m_strComment = pinfo->m_strComment;
	m_sSqc_User = pinfo->m_sSqc_User;

	m_dTempRctExt = pinfo->m_dTempRctExt;
	m_dTempRctNor = pinfo->m_dTempRctNor;
	m_nMach_PostDef_ID = pinfo->m_nMach_PostDef_ID;
#ifdef _DEBUG
		end_time = clock();
		 TRACE(_T("CCl_Group::SetCondition : %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif
}
#endif

CString CWireSetInfor::GetName()
{
	CString str;
	str.Empty();
	int cnt,noCut,noMat,noThk;
	noCut = GetCutNo();
	noMat = GetMatrialNo();
	noThk = GetThickNo();
	cnt = (noMat * MAX_SUB_THICKE_NO) + noThk;
	str = m_pCutName[noCut][cnt];

	return str;
}

double CWireSetInfor::GetTaperHt(){	return m_dMiscArray[NO_HT_Z1];}
double CWireSetInfor::GetEDMHt(){return m_dMiscArray[NO_HT_Z2];}
double CWireSetInfor::GetTaperEndHt(){return m_dMiscArray[NO_HT_Z5];}
double CWireSetInfor::GetHtProduct(){return m_dMiscArray[NO_HT_WORK];}
double CWireSetInfor::GetHtLand(){return m_dMiscArray[NO_HT_LAND];}

void CWireSetInfor::SetTaperHt(double val)
{
	m_dMiscArray[NO_HT_Z1] = val;
}
void CWireSetInfor::SetEDMHt(double val)
{
	m_dMiscArray[NO_HT_Z2] = val;
}
void CWireSetInfor::SetTaperEndHt(double val)
{
	m_dMiscArray[NO_HT_Z5] = val;
}
void CWireSetInfor::SetHtProduct(double val)
{
	m_dMiscArray[NO_HT_WORK] = val;
}

BOOL CWireSetInfor::LeadTypeArc()
{
	int i = (int)SetHeader[4];
	return ((i == 0) || (i == 1) || (i == 5)) ? FALSE : TRUE;
}  //접근/빠짐

 void CWireSetInfor::SetFileName(CString str)
 {
	 m_sFileName = str;
 }

CString CWireSetInfor::GetFileName()
{
	return m_sFileName;
}

CString CWireSetInfor::SplitString_Number(CString str,double & d2nd)
{
/*
	d2nd = 0;
	CString strf,strt;
	AfxExtractSubString( strf, str , 0, '/' );
	AfxExtractSubString( strt, str , 1, '/' );
	d2nd = _tstof(strf);
	return strt;
*/
	d2nd = 0;
	CString str1;
	int n;
	n = str.Find('/');
	if(n > 0)
	{
		CString stmp = str.Left(n);
		d2nd = _tstof(stmp);
		str1 = str.Right(str.GetLength()-n-1);
	}
	return str1;

}

CString CWireSetInfor::GetCommandAppElecAdd(int cnt,double & d2nd)
{
	CString s2nd;
	CString str;
	str.Empty();;
	d2nd = 0;

	if(cnt == 2)
		s2nd = GetElec2ndCondition();
	else 
		s2nd = GetElec3rdCondition();
	str = SplitString_Number(s2nd,d2nd);
	return str;
}


CString CWireSetInfor::double2Str(int no,double val)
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

int CWireSetInfor::IsEjectPin_CutMode()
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


int CWireSetInfor::GetEjectCut_Mode(int no)
{
	int t;
	if(GetGridTaperDir(no) == EJECT_TAPER)
		t = EJECT_TAPER;
	else 
		t = 0;
	return t;
}
int CWireSetInfor::GetTaperDir(int no)
{
	int t;
	switch(GetGridTaperDir(no))
	{
		case NO_TAPER: 
			t=0;	break;
		case EJECT_TAPER:
		case RIGHT_TAPER_CONE:
		case RIGHT_TAPER_CYLINDER:
			t = 1; break;
	}
	return t;
}


int CWireSetInfor::IsTaperCutOne()
{
	int i;
	for(i = 0; i < GetCuttingNo(); i++)
	{
		if(IsTaperCut(i))
			return ++i;
	}
	return 0;
}

double CWireSetInfor::GetGridTaperAngle(int no) 
{
	return GetGridData(no,WIRE_ARR_ANGLE);
}

void CWireSetInfor::SetGridTaperAngle(int no,double ang)
{
	ang = ang + 0.0;
	SetGridData(no,WIRE_ARR_ANGLE,ang);
}

double CWireSetInfor::GetTaperAngle(int no,BOOL bTpDir)
{
/*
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
*/
	double angle = 0.;
	if(IsTaperCut(no) && (bTpDir == TRUE))
		angle = GetGridTaperAngle(no);
	else
		angle = GetGridTaperAngle(no);
	return angle;
}

double  CWireSetInfor::StrSlash2double(CString str,double drad,double & srad)
{
/*
	double rad;
	srad = drad;
	CString strf,strt;
	AfxExtractSubString( strf, str , 0, '/' );
	AfxExtractSubString( strt, str , 1, '/' );

	rad = _tstof(strf);
	srad = _tstof(strt);
	return rad;
*/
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
void CWireSetInfor::SetEdgeInType(int no,double val)
{
	SetGridData_2(no,9,double2Str(NO_PERIOD,val));
}

void CWireSetInfor::SetEdgeOutType(int no,double val)
{
 	SetGridData_2(no,11,double2Str(NO_PERIOD,val));
}

int CWireSetInfor::GetEdgeOutType(int no)
{
	CString str=GetGridData_2(no,11);
	return _tstoi(str);
}

void CWireSetInfor::SetAppRadius(int no,double val)
{
	int len;
	CString str = double2Str(NO_PERIOD,val);
	len = str.GetLength()+1;
	_tcscpy_s(m_pGrid_ch[GetCutNo()][GetMatrialNo()][GetThickNo()][no][POS_APP_RAD][0], len, str);
//	m_pGrid_ch[GetCutNo()][GetMatrialNo()][GetThickNo()][no][0] = ;
}
double CWireSetInfor::GetAppRadius(int no,double raddefault,double & srad)
{
	return StrSlash2double(GetGridData_2(no,0),raddefault,srad);
}

double CWireSetInfor::GetRctRadius(int no,double raddefault,double & srad)
{
	return StrSlash2double(GetGridData_2(no,5),raddefault,srad);
}

double CWireSetInfor::GetEdgeInRadius(int no,double raddefault,double & srad)
{
	return StrSlash2double(GetGridData_2(no,10),raddefault,srad);
}

/*int CWireSetInfor::GetPathType()   // 한방향/지그자그
{
	int no = (int)SetHeader[1];
	no &= 0xf;
	return no;
}
void CWireSetInfor::SetPathType(int i)  // 한방향/지그자그
{
	int j;
	j = (int)SetHeader[1];
	j &= 0xfffffff0;
	j |= i;
	SetHeader[1] = j;
}
*/

BOOL CWireSetInfor::GetEjectPin_LandApp()   // EjectPin Land
{
	int no = (int)SetHeader[NO_EJECTPIN_LANDAPP];
	no &= 0xf0;
	no >>= 4;
	return no;
}
void CWireSetInfor::SetEjectPin_LandApp(BOOL i)  // EjectPin Land
{
	i <<= 4;
	int t = (int)SetHeader[NO_EJECTPIN_LANDAPP];
	t &= 0xffffff0f;
	t |= i;
	SetHeader[NO_EJECTPIN_LANDAPP] = (double)t;
}


int CWireSetInfor::GetPunchBridgeNo()
{
	int no = (int)SetHeader[NO_PUNCH_BRIDGE];
	no >>= 8;
	return no;
}

void CWireSetInfor::SetPunchBridgeNo(int no)
{
	no <<= 8;
	int t = (int)SetHeader[NO_PUNCH_BRIDGE];
	t &= 0xff;
	t |= no;
	SetHeader[NO_PUNCH_BRIDGE] = (double)t;
}

int CWireSetInfor::GetCutNoGrid()
{
	int no = (int)SetHeader[NO_CUTTING];
	no &= 0xff;
	if((GetPathType() == PATH_PUNCH) || (GetPathType() == PATH_AUTO_ONE) || (GetPathType() == PATH_AUTO_ZIGZAG))
		no++;
	else if(IsCorelessCut())
		no++;
	return no;
}

int CWireSetInfor::GetCutNo()
{
	int no = (int)SetHeader[NO_CUTTING];
	no &= 0xff;
	no--;
	if(no == -1)
		no = 0;
	return no;
}


int CWireSetInfor::GetCuttingNo(BOOL bSave)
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
*/
			no++;
		}
		if(IsCorelessCut())
			no++;
	}
	return no;
}

int CWireSetInfor::GetMachineNo(int nRow,BOOL bUpper)
{
	int no=0;
	no = (int)SetHeader[NO_MACH];
	no &= 0xf000;
	no >>= 12;
	return no;
/*
	if(nRow == WIRE_LOAD_MACH)
	{
		no = (int)SetHeader[NO_MACH];
		no &= 0xf000;
		no >>= 12;
	}
	if(bUpper)
	{
		switch(nRow)
		{
			case WIRE_ARR_OFFADD:
			case WIRE_ARR_OFFVAL:
			case WIRE_ARR_FEED:
			case WIRE_ARR_ELEC:
			case POS_CODE_BEFOR_RCT:
			case WIRE_ARR_THREAD:
			{
				no = (int)SetHeader[NO_MACH];
				no &= 0xf000;
				no >>= 12;
			}break;
		}
	}
	else
	{
		switch(nRow)
		{
			case POS_APP_INI_CODE:
			case POS_RCT_CODE:
			case POS_PAUSE_ELE:
			case POS_3RD_ELE:
			case POS_2ND_ELE:
			{
				no = (int)SetHeader[NO_MACH];
				no &= 0xf000;
				no >>= 12;
			}break;
		}
	}
	return no;
*/
}

void CWireSetInfor::SetMachineNo(int cnt)
{
	UINT no = (int)SetHeader[NO_MACH];
	UINT rvs = ~0xf000;
	no &= rvs;
	cnt <<= 12;
	no += cnt;
	SetHeader[NO_MACH] = (double)no;
}

int CWireSetInfor::GetMatrialNo()
{
	int no = (int)SetHeader[NO_MACH];
	no &= 0xf00;
	no >>= 8;
	return no;
}

void CWireSetInfor::SetMatrialNo(int cnt)
{
	UINT no = (int)SetHeader[NO_MACH];
	UINT rvs = ~0xf00;
	no &= rvs;
	cnt <<= 8;
	no += cnt;
	SetHeader[NO_MACH] = (double)no;
}

int CWireSetInfor::GetThickNo()
{
	int no = (int)SetHeader[NO_MACH];
	no &= 0xf0;
	no >>= 4;
	return no;
}

void CWireSetInfor::SetThickNo(int cnt)
{
	UINT no = (int)SetHeader[NO_MACH];
	UINT rvs = ~0xf0;
	no &= rvs;
	cnt <<= 4;
	no += cnt;
	SetHeader[NO_MACH] = (double)no;
}

double CWireSetInfor::GetGridData(int nCol,int nRow)
{
	int no = GetCutNo();
	int nomach = GetMachineNo(nRow,TRUE);
	double val = m_pGridDouble[no][GetMatrialNo()][GetThickNo()][nCol][nRow][nomach];
	return val;
}

double CWireSetInfor::GetGridData(int nCol,int nRow,int nomach)
{
	int no = GetCutNo();
	double val = m_pGridDouble[no][GetMatrialNo()][GetThickNo()][nCol][nRow][nomach];
	return val;
}

double CWireSetInfor::GetGridData(int mch_no,int cut_no,int mat_no,int thk_no,int nCol,int nRow)
{ 
	double val = m_pGridDouble[cut_no][mat_no][thk_no][nCol][nRow][mch_no];
	return val;
}

void CWireSetInfor::SetGridData(int nCol,int nRow,int nomach,double val)
{ 
	int no = GetCutNo();
	m_pGridDouble[no][GetMatrialNo()][GetThickNo()][nCol][nRow][nomach] = val;
}
void CWireSetInfor::SetGridData(int nCol,int nRow,double val)
{
	int no = GetCutNo();
	switch(nRow)
	{
		case WIRE_ARR_OFFADD:
		case WIRE_ARR_OFFVAL:
		case WIRE_ARR_FEED:
		case WIRE_ARR_ELEC:
		case WIRE_ARR_HEIGHT:
		{
			if(g_isAutoChangeDiaTaper() == TRUE)
			{
				for(int i =0; i < MAX_MACHINE_NO; i++)
					m_pGridDouble[no][GetMatrialNo()][GetThickNo()][nCol][nRow][i] = val;
			}
			else
			{
				int nomach = GetMachineNo(nRow,TRUE);
				m_pGridDouble[no][GetMatrialNo()][GetThickNo()][nCol][nRow][nomach] = val;
			}
		}break;
		case POS_CODE_BEFOR_RCT:
		case WIRE_ARR_THREAD:
		{
			int nomach = GetMachineNo(nRow,TRUE);
			m_pGridDouble[no][GetMatrialNo()][GetThickNo()][nCol][nRow][nomach] = val;
		}break;
		default:
		{
			for(int i =0; i < MAX_MACHINE_NO; i++)
				m_pGridDouble[no][GetMatrialNo()][GetThickNo()][nCol][nRow][i] = val;
		}break;
	}
}

void CWireSetInfor::SetGridData_2_Inid(int nCol,int nRow,CString val)
{
	int nCut,nmhc,nthk,nmtr;
	nmhc = GetMachineNo(nRow,FALSE);
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	int len;
	len = val.GetLength()+1;
	len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	ZeroMemory(m_pGrid_ch[nCut][nmtr][nthk][nCol][nRow][nmhc],len);
	_tcscpy(m_pGrid_ch[nCut][nmtr][nthk][nCol][nRow][nmhc], val.GetBuffer());
}
void CWireSetInfor::SetGridData_2(int nCol,int nRow,CString val)
{
	int nCut,nmhc,nthk,nmtr;
	nmhc = GetMachineNo(nRow,FALSE);
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	SetGridData_2(nmhc,nCut,nmtr,nthk,nCol,nRow,val);
}
void CWireSetInfor::SetGridData_2(int no,int nCol,int nRow,CString val)
{
	int nCut,nmhc,nthk,nmtr;
	nmhc = GetMachineNo(nRow,FALSE);
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	_tcscpy(m_pGrid_ch[nCut][nmtr][nthk][nCol][nRow][0], val.GetBuffer());
//	SetGridData_2(nmhc,nCut,nmtr,nthk,nCol,nRow,val);
}
void CWireSetInfor::SetGridData_2(int nCol,int nRow,double val)
{
	CString str = double2Str(NO_PERIOD,val);
	SetGridData_2(nCol,nRow,str);
}
void CWireSetInfor::SetGridData_2(int mch_no,int cut_no,int mat_no,int thk_no,int nCol,int nRow,CString val)
{
	int len;
	len = val.GetLength()+1;
	len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	switch(nRow)
	{
		case POS_APP_INI_CODE:
		case POS_RCT_CODE:
		case POS_PAUSE_ELE:
//		case POS_CODE_BEFOR_RCT:
		case POS_2ND_ELE:
		case POS_3RD_ELE:
			ZeroMemory(m_pGrid_ch[cut_no][mat_no][thk_no][nCol][nRow][mch_no],len);
			_tcscpy(m_pGrid_ch[cut_no][mat_no][thk_no][nCol][nRow][mch_no], val.GetBuffer());
			break;
		default:
		for(int i =0; i < MAX_MACHINE_NO; i++)
		{
			ZeroMemory(m_pGrid_ch[cut_no][mat_no][thk_no][nCol][nRow][i],len);
			_tcscpy(m_pGrid_ch[cut_no][mat_no][thk_no][nCol][nRow][i], val.GetBuffer());
		}break;
	}
}

void CWireSetInfor::SetShareData(int col,double val)
{
	m_pGridDouble[GetCutNo()][GetMatrialNo()][GetThickNo()][col][ROW_POS_SAVE][0] = val;
}
double CWireSetInfor::GetShareData(int col)
{
	int no = GetCutNo();
	int mno = GetMatrialNo();
	int tno = GetThickNo();
TRACE(_T("no = %d, mno = %d, tno = %d\n"),no,mno,tno);
	double val = m_pGridDouble[no][mno][tno][col][ROW_POS_SAVE][0];
	return val;
}

double CWireSetInfor::GetPauseLength()
{
	double val = GetGridData(0,ROW_POS_SAVE,COL_LNG_STOP_PAUSE);
	return val;
}  // 잠시멈춤 길이

void CWireSetInfor::SetPauseLength(double dist)
{
	SetGridData(0,ROW_POS_SAVE,COL_LNG_STOP_PAUSE,dist);
}  // 잠시멈춤 길이


double CWireSetInfor:: GetCoreTolerance()
{
	return GetGridData(0,ROW_POS_SAVE,COL_PUNCH_CORELESS_CLEARANCE);
}
void CWireSetInfor::SetCoreTolerance(double dist)
{
	SetGridData(0,ROW_POS_SAVE,COL_PUNCH_CORELESS_CLEARANCE,dist);
}

double CWireSetInfor::GetCoreStepLength()
{
	return GetGridData(0,ROW_POS_SAVE,COL_PUNCH_CORELESS_STEP);
}
void CWireSetInfor::SetCoreStepLength(double dist)
{
	SetGridData(0,ROW_POS_SAVE,COL_PUNCH_CORELESS_STEP,dist);
}

double CWireSetInfor::GetCoreTotalLength()
{
	return GetGridData(0,ROW_POS_SAVE,COL_PUNCH_CORELESS_TOTAL);
}
void CWireSetInfor::SetCoreTotalLength(double dLng)
{
	SetGridData(0,ROW_POS_SAVE,COL_PUNCH_CORELESS_TOTAL,dLng);
}
double CWireSetInfor::GetLengthPunchJoinDist()
{
	return GetGridData(1,ROW_POS_SAVE,COL_PUNCH_JOIN_DIST);
}

void CWireSetInfor::SetLengthPunchJoinDist(double dist)
{
	SetGridData(1,ROW_POS_SAVE,COL_PUNCH_JOIN_DIST,dist);
}

double CWireSetInfor::GetLengthPunchOffsetDist()
{
	return GetGridData(1,ROW_POS_SAVE,COL_PUNCH_OFF_DIST);
}

void CWireSetInfor::SetLengthPunchOffsetDist(double dist)
{
	SetGridData(1,ROW_POS_SAVE,COL_PUNCH_OFF_DIST,dist);
}

double CWireSetInfor::GetEjectAngle_0(){return GetGridTaperAngle(0);}
//double CWireSetInfor::GetEjectAngle_0(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,0);}
double CWireSetInfor::GetEjectAppClearance(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,1);}
double CWireSetInfor::GetEjectSideClearance(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,2);}
double CWireSetInfor::GetEjectLandClearance(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,3);}
double CWireSetInfor::GetEject_lng_Pause(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,4);}

int CWireSetInfor::GetEjectMode(){return (int)GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,2);}
double CWireSetInfor::GetEjectLength_Land(){return GetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,3);}

//void CWireSetInfor::SetEjectAngle_0(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,0,dd);}
void CWireSetInfor::SetEjectAngle_0(double dd){SetGridTaperAngle(0,dd);}
void CWireSetInfor::SetEjectAppClearance(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,1,dd);}
void CWireSetInfor::SetEjectSideClearance(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,2,dd);}
void CWireSetInfor::SetEjectLandClearance(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,3,dd);}
void CWireSetInfor::SetEject_lng_Pause(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT,4,dd);}
void CWireSetInfor::SetEjectMode(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,2,dd);}
void CWireSetInfor::SetEjectLength_Land(double dd){SetGridData(COL_EJECT_ANGLE,ROW_POS_EJECT_SECOND,3,dd);}

int CWireSetInfor::GetApproachType(int _no)
{
	return (int)GetGridData(_no,WIRE_ARR_APPTYPE);
}

void CWireSetInfor::SetApproachType(int _no,int val)
{
	SetGridData(_no,WIRE_ARR_APPTYPE,(double)val);
}

double CWireSetInfor::GetApproachRadius(int _no)
{
	double val;
	val = _ttof(GetGridData_2(_no,POS_APP_RAD));
	return val;
}

void CWireSetInfor::SetApproachLength(int _no,CString val)
{
		SetGridData_2(_no,POS_APP_LNG,val);
}

double CWireSetInfor::GetApproachLength(int _no)
{
	double val;
	val = _ttof(GetGridData_2(_no,POS_APP_LNG));
	return val;
}

void CWireSetInfor::SetApproachRadius(int _no,CString val)
{
//	for(int i=0;i < MAX_MACHINE_NO; i++)
		SetGridData_2(_no,POS_APP_RAD,val);
}

double CWireSetInfor::GetRetractRadius(int _no)
{
	double val;
	val = _ttof(GetGridData_2(_no,POS_RCT_RAD));
	return val;
}

void CWireSetInfor::SetRetractRadius(int _no,CString val)
{
	SetGridData_2(_no,POS_RCT_RAD,val);
}

void CWireSetInfor::SetInitial_RctCode(int no,CString str)
{
	 SetGridData_2(no,POS_RCT_CODE,str);
}
int CWireSetInfor::GetAppEdgeType()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x20;
	org >>=  5;
	return org;
}  // 수직 or Edge 진입
void CWireSetInfor::SetAppEdgeType(int ntype)
{
	ntype = NORMAL_CUT;
	UINT rvs = 0x20;
	rvs = ~0x20;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	ntype <<= 5;
	org += ntype;
	SetShareData(COL_POS_INDI,(double)org);

}  // 수직 or Edge 진입

int CWireSetInfor::GetPathType()   // 한방향/지그자그
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x700;
	org >>=  8;
	return org;
}
void CWireSetInfor::SetPathType(int i)  // 한방향/지그자그
{
	UINT rvs = 0x700;
	rvs = ~0x700;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	i <<= 8;
	org += i;
	SetShareData(COL_POS_INDI,(double)org);
}

COLORREF CWireSetInfor::GetColorRGB()
{
	UINT org = GetColor();
	COLORREF clr;
	clr = CadColor[g_Color_Select()];
	return clr;
}  // 펀치 시작점으로
////////////////////////////////////////////
///COL_POS_COLOR
int CWireSetInfor::GetColor()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &= 0xff;
	return (UINT)org;
}

void CWireSetInfor::SetColor(int col)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xffffff00;
	org += col;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}

BOOL CWireSetInfor::IsApproachRadiusUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0x00000100;
	return (org > 0) ? TRUE : FALSE; 
}
void CWireSetInfor::SetApproachRadiusUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xfffffeff;
	rt <<= 8;
	org |= rt;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}

BOOL CWireSetInfor::IsApproachExtendLngUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0x00000200;
	return (org > 0) ? TRUE : FALSE; 
}
void CWireSetInfor::SetApproachExtendLngUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xfffffdff;
	rt <<= 9;
	org |= rt;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}

BOOL CWireSetInfor::IsApproachNormalLngUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0x00000400;
	return (org > 0) ? TRUE : FALSE; 
}
void CWireSetInfor::SetApproachNormalLngUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xfffffbff;
	rt <<= 10;
	org |= rt;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}

BOOL CWireSetInfor::IsApproachCodeUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0x00000800;
	return (org > 0) ? TRUE : FALSE; 
}
void CWireSetInfor::SetApproachCodeUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xfffff7ff;
	rt <<= 11;
	org |= rt;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}


BOOL CWireSetInfor::IsRetractRadiusUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0x00001000;
	return (org > 0) ? TRUE : FALSE; 
}
void CWireSetInfor::SetRetractRadiusUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xffffefff;
	rt <<= 12;
	org |= rt;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}

BOOL CWireSetInfor::IsRetractExtendLngUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0x00002000;
	return (org > 0) ? TRUE : FALSE; 
}
void CWireSetInfor::SetRetractExtendLngUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xffffdfff;
	rt <<= 13;
	org |= rt;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}

BOOL CWireSetInfor::IsRetractNormalLngUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0x00004000;
	return (org > 0) ? TRUE : FALSE; 
}
void CWireSetInfor::SetRetractNormalLngUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xffffbfff;
	rt <<= 14;
	org |= rt;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}

BOOL CWireSetInfor::IsRetractCodeUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0x00008000;
	return (org > 0) ? TRUE : FALSE; 
}
void CWireSetInfor::SetRetractCodeUnused(BOOL rt)
{
	UINT org = (UINT)GetShareData(COL_POS_COLOR);
	org &=  0xffff7fff;
	rt <<= 15;
	org |= rt;
	SetGridData(COL_POS_COLOR,ROW_POS_SAVE,(double)org);
}


/////////////////////////////////////////////////////
///////COL_POS_INDI
BOOL CWireSetInfor::IsPunchBrideEnd()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x10000000;
	org >>=  28;
	return (BOOL)org;
}  // 펀치 시작점으로

void CWireSetInfor::SetPunchBrideEnd(BOOL rt)
 {
	UINT rvs = 0x10000000;
	rvs = ~0x10000000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 28;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsPunchNormal_Zero()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x8000000;
	org >>=  27;
	return (BOOL)org;
}  // 펀치 시작점으로

void CWireSetInfor::SetPunchNormal_Zero(BOOL rt)
 {
	UINT rvs = 0x8000000;
	rvs = ~0x8000000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 27;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsSplitLayer()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x4000000;
	org >>=  26;
	return (BOOL)org;
}  // 펀치 시작점으로

void CWireSetInfor::SetSplitLayer(BOOL rt)
 {
	UINT rvs = 0x4000000;
	rvs = ~0x4000000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 26;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로


BOOL CWireSetInfor::IsStriperUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x2000000;
	org >>=  25;
	return (BOOL)org;
}  // 펀치 시작점으로

void CWireSetInfor::SetStriperUnused(BOOL rt)
 {
	UINT rvs = 0x2000000;
	rvs = ~0x2000000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 25;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로


BOOL CWireSetInfor::IsOutcornerUnused()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x1000000;
	org >>=  24;
	return (BOOL)org;
}  // 펀치 시작점으로

void CWireSetInfor::SetOutcornerUnused(BOOL rt)
 {
	UINT rvs = 0x1000000;
	rvs = ~0x1000000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 24;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로

void CWireSetInfor::SetIncornerUnused(BOOL rt)
 {
	UINT rvs = 0x800000;
	rvs = ~0x800000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 23;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsIncornerUnused()
{
//	GetGridValue_2
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x800000;
	org >>=  23;
	return (BOOL)org;
}  // 펀치 시작점으로

void CWireSetInfor::SetSplitPunch(BOOL rt)
 {
	UINT rvs = 0x400000;
	rvs = ~0x400000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 22;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsSplitPunch()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x400000;
	org >>=  22;
	return (BOOL)org;
}  // 펀치 시작점으로

void CWireSetInfor::SetApproachAngle(BOOL rt)
 {
	UINT rvs = 0x200000;
	rvs = ~0x200000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 21;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsApproachAngle()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x200000;
	org >>=  21;
	return (BOOL)org;
}  // 펀치 시작점으로

void CWireSetInfor::SetUnderCutRecover(BOOL rt)
 {
	UINT rvs = 0x100000;
	rvs = ~0x100000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 20;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsUnderCutRecover()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x100000;
	org >>=  20;
	return (BOOL)org;
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsPause()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0xC0000;
	org >>=  18;
	return (BOOL)org;
}  // 펀치 시작점으로
 void CWireSetInfor::SetPause(BOOL i)
 {
	UINT rvs = 0xC0000;
	rvs = ~0xC0000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	i <<= 18;
	org += i;
	SetShareData(COL_POS_INDI,(double)org);
 }  // 펀치 시작점으로
//	t &= 0xff;
//	t |= i;
void CWireSetInfor::SetReturnHome(BOOL rt)
 {
		UINT org = (UINT)GetShareData(COL_POS_INDI);
		if (rt) org |=  POSINDI_HOMERETURN;
		else    org &= ~POSINDI_HOMERETURN;
		SetShareData(COL_POS_INDI, (double)org);
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsReturnHome()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	return (org & POSINDI_HOMERETURN) != 0;
}  // 펀치 시작점으로

void CWireSetInfor::SetColorCnd_Apply(BOOL rt)
 {
		UINT org = (UINT)GetShareData(COL_POS_INDI);
		if (rt) org |=  POSINDI_COLORCND;
		else    org &= ~POSINDI_COLORCND;
		SetShareData(COL_POS_INDI, (double)org);
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsColorCnd_Apply()
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	return (org & POSINDI_COLORCND) != 0;
}  // 펀치 시작점으로

BOOL CWireSetInfor::IsCorelessCut()
 {
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	return (org & POSINDI_CORELESS) != 0;
 }  // 펀치 시작점으로

void CWireSetInfor::SetCorelessCut(BOOL rt)
{
		UINT org = (UINT)GetShareData(COL_POS_INDI);
		if (rt) org |=  POSINDI_CORELESS;
		else    org &= ~POSINDI_CORELESS;
		SetShareData(COL_POS_INDI, (double)org);
}  // 펀치 시작점으로

/*
BOOL CWireSetInfor::IsStopBeforHome()
 {
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= 0x8000;
	org >>=  15;
	return org;
 }  // 펀치 시작점으로

 void CWireSetInfor::SetStopBeforHome(BOOL rt)
 {
	UINT rvs = 0x8000;
	rvs = ~0x8000;
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	org &= rvs;
	rt <<= 15;
	org += rt;
	SetShareData(COL_POS_INDI,(double)org);
 }  // 펀치 시작점으로
 */
int CWireSetInfor::IsCutoffApp()
 {
    UINT org = (UINT)GetShareData(COL_POS_INDI);
    return (int)((org & POSINDI_CUTOFF_APP) >> POSINDI_CUTOFFAPP_SHIFT);
 }  // 펀치 시작점으로

 void CWireSetInfor::SetCutoffApp(int rt)
 {
    UINT org = (UINT)GetShareData(COL_POS_INDI);
    org = (org & ~POSINDI_CUTOFF_APP) | ((UINT)(rt & 0x03) << POSINDI_CUTOFFAPP_SHIFT);
    SetShareData(COL_POS_INDI, (double)org);
 }  // 펀치 시작점으로
 BOOL CWireSetInfor::IsApp2nd()
 {
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	return (org & POSINDI_APP2ND) != 0;
 }  // 펀치 시작점으로

 void CWireSetInfor::SetApp2nd(BOOL rt)
 {
		UINT org = (UINT)GetShareData(COL_POS_INDI);
		if (rt) org |=  POSINDI_APP2ND;
		else    org &= ~POSINDI_APP2ND;
		SetShareData(COL_POS_INDI, (double)org);
 }  // 펀치 시작점으로
BOOL CWireSetInfor::IsPunchApplyOffset()
 {
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	return (org & POSINDI_PUNCH_APP_OFF) != 0;
 }  // 펀치 시작점으로

 void CWireSetInfor::SetPunchApplyOffset(BOOL rt)
 {
		UINT org = (UINT)GetShareData(COL_POS_INDI);
		if (rt) org |=  POSINDI_PUNCH_APP_OFF;
		else    org &= ~POSINDI_PUNCH_APP_OFF;
		SetShareData(COL_POS_INDI, (double)org);
 }  // 펀치 시작점으로


 BOOL CWireSetInfor::IsPunchStartPoint()
 {
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	return (org & POSINDI_PUNCH_ST_POINT) != 0;
 }  // 펀치 시작점으로

 void CWireSetInfor::SetPunchStartPoint(BOOL rt)
 {
		UINT org = (UINT)GetShareData(COL_POS_INDI);
		if (rt) org |=  POSINDI_PUNCH_ST_POINT;
		else    org &= ~POSINDI_PUNCH_ST_POINT;
		SetShareData(COL_POS_INDI, (double)org);
 }  // 펀치 시작점으로

int CWireSetInfor::GetSequenceMode()  // 진입방향 왼쪽/오른쪽
{
  UINT org = (UINT)GetShareData(COL_POS_INDI);
  return (int)((org & POSINDI_SQC_MODE) >> POSINDI_SQC_MODE_SHIFT);
}

void CWireSetInfor::SetSequenceMode(int val)
{
    UINT org = (UINT)GetShareData(COL_POS_INDI);
    org = (org & ~POSINDI_SQC_MODE) | ((UINT)(val & 0x03) << POSINDI_SQC_MODE_SHIFT);
    SetShareData(COL_POS_INDI, (double)org);
}
/////////////////////////////////////////////////
// 0 -3 접근방향
// 4    가공방향
// 5    정방향 역방향
// 6-7  가공순서
// 8-10   한방향,지그자그,펀치,자동오토,지그자그 오토,이어가공
// 11     펀치시 시작점 출발
// 12     펀치시 옵셋적용
// 13   진입조건 추가
// 14    펀치시 Cutoff 적용
// 15     복귀전 잠시멈춤
// 16     Coreless
// 17     홈 리턴
// 18    잠시멈춤
// 26    Splitlayer
// 27    수직값 제로
int CWireSetInfor::GetTurnType()  // 진입방향 왼쪽/오른쪽
{
	UINT org = (UINT)GetShareData(COL_POS_INDI);
	return (org & POSINDI_TRUETYPE) != 0;
}

void CWireSetInfor::SetTurnType(int val) // 진입방향 왼쪽/오른쪽
{
		UINT org = (UINT)GetShareData(COL_POS_INDI);
		if (val) org |=  POSINDI_TRUETYPE;
		else    org &= ~POSINDI_TRUETYPE;
		SetShareData(COL_POS_INDI, (double)org);
}
void CWireSetInfor::SetGridCutModeDir(int nBit,int val)
{
	UINT org = (UINT)GetGridData(nBit,WIRE_ARR_CUTMODE);
	org >>= 4;
	org <<= 4;
	org += val;

	SetGridData(nBit,WIRE_ARR_CUTMODE,(double)org);
}
int CWireSetInfor::GetGridCutModeDir(int nBit) 
{
	UINT org = (UINT)GetGridData(nBit,WIRE_ARR_CUTMODE);
	org &= 0x0f;
	return org;
}

int CWireSetInfor::GetRetractType(int cnt)
{
	return _tstoi(GetGridData_2(cnt,POS_RCT_TYPE));
}

void CWireSetInfor::SetRetractType(int cnt,int val)
{
	CString str;
	str = double2Str(NO_PERIOD,(double)val);
	SetGridData_2(cnt,POS_RCT_TYPE,str);
/*
UINT org = (UINT)GetGridData(cnt,val);
	UINT rvs = 0xf0;
	rvs = ~0xf0;
	org &= rvs;
	val <<= 4;
	org += val;
	SetGridData(cnt,ROW_POS_IMAGE,org);
*/
}

void CWireSetInfor::SetOffsetDir(int no,int nOffDir)
{
	for(int i=0; i < MAX_MACHINE_NO; i++)
		SetGridData(no,WIRE_ARR_OFFSET,i,(double)nOffDir);
}

int CWireSetInfor::GetOffsetDir(int no)
{
	int nodir = (int)GetGridData(no,WIRE_ARR_OFFSET);
	return nodir;
}

int CWireSetInfor::GetThreadType(int no)
{
	int nodir = (int)GetGridData(0,WIRE_ARR_THREAD,no);
	return nodir;
}  // 펀치 시작점으로
 void CWireSetInfor::SetThreadType(int no,int i)
 {
		SetGridData(0,WIRE_ARR_THREAD,no,(double)i);
 }  // 펀치 시작점으로

int CWireSetInfor::GetCodeBefor_Rct()
{
	return (int)GetGridData(0,POS_CODE_BEFOR_RCT);
}
void CWireSetInfor::SetCodeBefor_Rct(int no ,double val)
{
	SetGridData(0,POS_CODE_BEFOR_RCT,no,val);
}

int CWireSetInfor::GetGridTaperDir(int no)
{
	return (int)GetGridData(no,WIRE_ARR_TAPER);
}
void CWireSetInfor::SetGridTaperDir(int no,double tap)
{
	for(int i=0; i < MAX_MACHINE_NO; i++)
		SetGridData(no,WIRE_ARR_TAPER,i,tap);
}

int CWireSetInfor::GetCuttingAble()
{
	int rt = (int)SetHeader[NO_CUT_ABLE];
	return rt;
}  // 가공 횟수 마다 가공여부 저징

BOOL CWireSetInfor::IsSkipCut(int n)
{
	BOOL bok;
	int nbit = GetSquareNumber(n+1);
	int i = GetCuttingAble();
	i = nbit & i;
	if(i == 0)
		bok = TRUE;
	else
		bok = FALSE;
	return bok;
}
BOOL CWireSetInfor::SetSkipCut(int no)
{
	int nbit = GetSquareNumber(no);

	int nabl = GetCuttingAble();
	nabl =	(nbit ^ GetCuttingAble());
	SetCuttingAble(nabl);
	int j = (nabl & nbit);
	return j;
}

int CWireSetInfor::GetSquareNumber(int n)
{
	int j = 1;
	if(n != 1)
	{
		for(int i = 1; i < n; i++)
			j *= 2;
	}
	return j;
}


void CWireSetInfor::SetCuttingNo(int no)
{
	int i;
	i = (int)SetHeader[NO_CUTTING];
	i &= 0xffffff00;
	SetHeader[NO_CUTTING] = (double)(i + no);
}

void CWireSetInfor::SetCutConditionBit(int i, int noBit,int dval)
{
	int nBit = (int)SetHeader[i];
	int nshift = 1 << noBit;
	unsigned int nrvs =  ~nshift;
	nBit &= nrvs;
	if(dval == 1)
		nBit += nshift;
	SetHeader[i] = (double)nBit;
}

void CWireSetInfor::SetPunchExtLength(int nClose,CString lng)
{
	int no = GetCuttingNo();
	int i;
	if(lng.IsEmpty() == FALSE)
	{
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
			SetAppExtLength(i,lng);
			SetRctExtLength(i,0);
		}
		else
		{
			SetRctExtLength(i,lng);
			SetAppExtLength(i,0);
		}
	}
	AdjustPunchType(nClose,TRUE);
}


CString CWireSetInfor::FileLoad(CString fname,BOOL bIsDlgLoad,int & nVer)
{
	BOOL ok = TRUE;
	CString sname;
	CString errormsg = _T("file format is wrong!!");

	CString str =_T("Files(*.inw)|*.inw|Color files(*.cnd)|*.cnd|All files(*.*)|*.*||");

	CString strPath,strFile;
/*
*/

	if(bIsDlgLoad)
	{
		CWinApp *pApp = AfxGetApp();
		strPath = pApp->GetProfileString(_T("DIRECTORY"), _T("CONDITIONDIR"), _T(""));
		if(strPath.IsEmpty())
			strPath = fname;
	  CFileDialog dlg(TRUE, _T("*.inw"),strPath,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
//	CGerberFileDlg dlg(TRUE, _T("*.inw"), strPath,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
	
		if(dlg.DoModal()==IDOK)
		{ 
			sname = dlg.GetPathName();
			SetFileName(dlg.GetPathName());	
			pApp->WriteProfileString(_T("DIRECTORY"), _T("CONDITIONDIR"), dlg.GetPathName());
		}
		else 
			return _T("");
	}
	else 
	{
		HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
		GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
		strPath.ReleaseBuffer();
		strPath = strPath.Left(strPath.ReverseFind('\\')+1);
		strFile = strPath + _T("post\\")+fname;
		sname = strFile;
	}

//	return sname;
TRY
{
	CFile file(sname, CFile::modeRead);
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
  
	CFile file(sname, CFile::modeRead);

	int len = (int)file.GetLength();
	char *buf = new char[len+1];
	file.Read(buf, len);
	CString strbuf(buf, len);
	CString	strsub;
	file.Close();
	char * ptr;
	char * context = NULL;
	char *separator = " \n"; 	
	int idx;
	int i,j;
	CString strtmp;

	int nLineNo = 15;
	int nGridColumn = 6;
	int nMach_no = 1;
	nVer = 0;
	idx = strbuf.Find('\r');

	ptr = strtok_s(buf, separator,&context);
  while(ptr != NULL )
	{
//      TRACE( "%s\n" , ptr);
			ptr = strtok_s(NULL, separator,&context);
			nVer = atoi(ptr);
			break;
  }
	ptr = strtok_s(NULL, "\n",&context);

	for(i = 0 ; i < SETTING_PAGE_DATA_MAX_ARRAY ; i++)
	{
//    TRACE( "%s\n" , ptr);
    SetCutCondition(i,atof(ptr));
		ptr = strtok_s(NULL, "\n",&context);
	}
//   TRACE( "======SETTING_PAGE_DATA_MAX_ARRAY\n");
	for(i = 0 ; i < MAX_DOUBLE_ARR-1 ; i++)
	{
//    TRACE( "%s\n" , ptr);
		m_dMiscArray[i] = atof(ptr);
		ptr = strtok_s(NULL, "\n",&context);
	}
	m_dMiscArray[i] = atof(ptr);
//   TRACE( "======MAX_DOUBLE_ARR\n");

	m_pGridDouble = m_pGridDouble;
	m_pGrid_ch = m_pGrid_ch;

delete [] buf;
return sname;


	int n,h;
	for (h = 0; h < MAX_MACHINE_NO; h++)
		for (i = 0; i < NO_CUT_GRID; i++)
		{
      for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
			{
          for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
					{
	          for (int l = 0; l < MAX_COLUMN_GRID; l++)
						{
		          for (n = 0; n < MAX_ROW_GRID_2; n++)
							{
								ptr = strtok_s(NULL, separator,&context);
								if(ptr == NULL)
								{
	TRACE(_T("CWireSetInfor() Load %d,%d,%d,%d,%d,%d\n"),h,i,j,k,l,n);
										delete [] buf;
										return sname;
								}
								m_pGridDouble[h][i][j][k][l][n] = atof(ptr);
							}
						}
					}
			}
	}
int lng;
//CString str;
separator = "^";
	for (h = 0; h < MAX_MACHINE_NO; h++)
		for (i = 0; i < NO_CUT_GRID; i++)
		{
      for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
			{
          for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
					{
	          for (int l = 0; l < MAX_COLUMN_GRID; l++)
						{
		          for (n = 0; n < MAX_ROW_GRID_2; n++)
							{
								ptr = strtok_s(NULL, separator,&context);
								if(ptr == NULL)
								{
										delete [] buf;
										return sname;
								}
									str = ptr;
									lng = str.GetLength()+1;
									_tcscpy_s(m_pGrid_ch[h][i][j][k][l][n], lng, str);
							}
						}
					}
			}
	}
	delete [] buf;
	return sname;
///////
}

BOOL CWireSetInfor::FileSave(CString sfile)
{
	CString ss;
	int i,j,n,h;
	FILE * file;
	if( (file = _tfopen(sfile.GetBuffer(), _T("wt"))) != 0 )
	{
		AfxMessageBox(_T("The file not opend"));
		return FALSE;
	}
	fprintf(file,"%s %d\n","MYCAM",CURRENT_VERSION);

// 문자를 저장한다.

// 실수를 저장한다.
	for(i = 0; i < SETTING_PAGE_DATA_MAX_ARRAY; i++)
	{
		fprintf(file,"%0.5f\n",GetCutCondition(i));
	}

	for(i = 0 ; i < MAX_DOUBLE_ARR ; i++)
		fprintf(file,"%0.3f\n",m_dMiscArray[i]);

	fprintf(file,"\n");
	fclose(file);
	return TRUE;

#if 1
    // 모든 배열원소 초기화(중요하다)
	for (h = 0; h < MAX_MACHINE_NO; h++)
	  for (i = 0; i < NO_CUT_GRID; i++)
      for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
        for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
	        for (int l = 0; l < MAX_COLUMN_GRID; l++)
					{
						fprintf(file,"%0.3f",m_pGridDouble[h][i][j][k][l][0]);
		        for (n = 1; n < MAX_ROW_GRID_2-1; n++)
						{
							fprintf(file," %0.3f",m_pGridDouble[h][i][j][k][l][n]);
						}
						fprintf(file," %0.3f\n",m_pGridDouble[h][i][j][k][l][n]);
					}
	CString szTemp,szAdd,zzz;
	char * pCSum;
	for (h = 0; h < MAX_MACHINE_NO; h++)
		for (i = 0; i < NO_CUT_GRID; i++)
			for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
        for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
	        for (int l = 0; l < MAX_COLUMN_GRID; l++)
					{
						//szTemp = m_pGrid_ch[i][j][k][l][0];
						szTemp = "";
		        for (n = 0; n < MAX_ROW_GRID_2; n++)
						{
							szAdd.Format(_T("%s^"),m_pGrid_ch[h][i][j][k][l][n]);
							szTemp += szAdd;
						}
						pCSum = StringToChar(szTemp);
						fprintf(file,pCSum);
						delete pCSum;
					}
#else
	for (h = 0; h < MAX_MACHINE_NO; h++)
			for (i = 0; i < NO_CUT_GRID; i++)
				for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
          for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
	          for (int l = 0; l < MAX_COLUMN_GRID; l++)
						{
							fprintf(file,"0.000");
		          for (n = 1; n < MAX_ROW_GRID_2-1; n++)
							{
								fprintf(file," 0.000");
							}
							fprintf(file," 0.000\n");
						}

	for (h = 0; h < MAX_MACHINE_NO; h++)
		for (i = 0; i < NO_CUT_GRID; i++)
      for (j = 0; j < MAX_SUB_MATRIAL_NO; j++)
          for (int k = 0; k < MAX_SUB_THICKE_NO; k++)
	          for (int l = 0; l < MAX_COLUMN_GRID; l++)
						{
		          for (n = 0; n < MAX_ROW_GRID_2; n++)
							{
								fprintf(file," ^");
							}
						}
#endif

	fprintf(file,"\n");
	fclose(file);
	return TRUE;
}

double CWireSetInfor::GetElecLength(int no)
{
	double lng;
	CString str = GetElec2ndCondition();
	lng = _ttof(str);
	return lng;
}

CString CWireSetInfor::GetElec1stCode(int no)
{
	CString sCode;
	return sCode;
}

double CWireSetInfor::GetEdgeIn_Width(int no)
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

double CWireSetInfor::GetEdgeIn_Height(int no)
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

double CWireSetInfor::GetEdgeOut_Width(int no)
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

double CWireSetInfor::GetEdgeOut_Height(int no)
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
double CWireSetInfor::GetRctExtLength(int no)
{
	double lng;
	CString sExt = GetRctExtLengthtext(no);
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

double CWireSetInfor::GetRctExtLengthAbs(int no)
{
	double lng;
	CString sExt = GetRctExtLengthtext(no);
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

void CWireSetInfor::PresetNormalLength()
{
	SetAppNorLength(0,0.);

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
			if(GetRctNorLength(0) == 0)
			{
				SetRctNorLength(0,0.5);
			}
			if(GetRctExtLength(0) >= 0)
			{
				SetRctExtLength(0,-3.);
			}
		}break;
	}
}
void CWireSetInfor::SetAppExtLength(int no,double val)
{
	CString str = double2Str(NO_PERIOD,val);
	SetGridData_2(no,POS_APP_LNG,str);
}

int CWireSetInfor::GetWaterPiercing()
{
	return GetSequenceMode();
}
void CWireSetInfor::SetWaterPiercing(int n)
{
	SetSequenceMode(n);
}

void CWireSetInfor::SetWaterFeedrate(int no,double dFeed)
{
	int nomach = GetMachineNo(WIRE_LOAD_MACH);
	int noCut = GetCutNo();
	m_pGridDouble[noCut][GetMatrialNo()][GetThickNo()][no][WIRE_ARR_FEED][nomach] = dFeed;
}
void CWireSetInfor::SetWaterAppExtLength(int no,double val)
{
	CString str = double2Str(NO_PERIOD,val);
	SetGridData_2_Inid(no,POS_APP_LNG,str);
}

BOOL CWireSetInfor::WaterCndNameFileSave(LPCTSTR szFile)
{
	FILE * file;
	CString strFile,szTemp,strPath,szAdd,strTemp;
	TCHAR exeFolder[1024];
	GetModuleFileName(NULL,exeFolder,MAX_PATH);
	strPath.Format(_T("%s"),exeFolder);
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strTemp = g_GetArrCharName(NO_INW_FILENAME);
	strFile = strPath + _T("post\\")+strTemp+_T(".wi3");

	if( (file = _tfopen( strFile, _T("wt"))) == NULL)
	{
		AfxMessageBox(_T("mycam2.wi3 not opend "));
		return FALSE;
	}

	fprintf(file,"%s %d\n","MYCAM",CURRENT_VERSION);
	for (int i = 0; i < NO_CUT_GRID; i++)
	{
		int cnt;
		for (int j = 0; j < MAX_SUB_MATRIAL_NO; j++)
		{
			szTemp = "";
			for(int k=0;k < MAX_SUB_THICKE_NO; k++)
			{
				cnt = (j * MAX_SUB_THICKE_NO) + k;
				szAdd.Format(_T("%s^"),m_pCutName[i][cnt]);
				if(szAdd.GetLength() == 1)
					szAdd = _T(" ^");
				szTemp += szAdd;
			}
			_ftprintf(file,szTemp.GetBuffer());
			_ftprintf(file,_T("\n"));
		}
	}
	_ftprintf(file,_T("\n"));
	fclose(file);
	return TRUE;
}

void CWireSetInfor::SetAppExtLength(int no,CString slng)
{
	SetGridData_2(no,POS_APP_LNG,slng);
}

void CWireSetInfor::AdjustPunchType(int nClose,BOOL bAll)
{
/*
	if((GetPathType() == PATH_AUTO_ONE) || ((GetPathType() == PATH_AUTO_ZIGZAG)))
	{
		PullGridData(2);
	}
*/
	AdjustZigZagType(nClose,FALSE);
	SetPathType(PATH_PUNCH);
	int no = GetCutNoGrid();
	SetOffsetDir(no-1,GetOffsetDir(no-2));
	SetGridCutModeDir(no-1,PATH_MODE_CUTOFF); // 펀치컷으로 지정
	if(bAll)
	{
		double dApp,dRct,dANor,dRNor,dAng;
		int dirTaper;
		PresetNormalLength();
		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dANor = dRNor = GetRctNorLength(0);
		dirTaper = GetGridTaperDir(0);
		dAng = GetGridTaperAngle(0);
		for(int i = 1; i < no; i++)
		{
			SetAppExtLength(i,dRct);
			SetRctExtLength(i,dApp);
			if(IsPunchNormal_Zero())
			{
				if((i & 1) > 0)
				{
					SetAppNorLength(i,dANor);
					SetRctNorLength(i,0);
				}
				else
				{
					SetAppNorLength(i,0);
					SetRctNorLength(i,dANor);
				}
			}
			else
			{
				SetAppNorLength(i,dRNor);
				SetRctNorLength(i,dRNor);
			}

			SetGridTaperDir(i,dirTaper);
			if((dirTaper == RIGHT_TAPER_CONE) || (dirTaper == RIGHT_TAPER_CYLINDER))
			{
					dAng = -dAng;
			}
			SetGridTaperAngle(i,dAng);
			g_swap(dRct,dApp,dRct,dApp);
		}

		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dAng = GetGridTaperAngle(0);
		if((no & 1) == 0)
		{
			dRct = fabs(dRct);
			dApp = GetLengthBridge();
			if(IsPunchStartPoint() == TRUE)
			{
				SetAppExtLength(no-1,dRct+dApp);
				SetRctExtLength(no-1,0);
				SetRctNorLength(no-1,0);
				SetAppNorLength(no-1,dANor);
			}
			else
			{
				SetAppExtLength(no-1,dRct);
				SetRctExtLength(no-1,dApp);
				SetRctNorLength(no-1,0);
				SetAppNorLength(no-1,dANor);
			}
			if((dirTaper == RIGHT_TAPER_CONE) || (dirTaper == RIGHT_TAPER_CYLINDER))
				SetGridTaperAngle(no-1,dAng);
		}
		else
		{
			dRct = fabs(dRct);
			dRct += GetLengthBridge();
			SetAppExtLength(no-1,0-dApp);
			SetRctExtLength(no-1,dRct);
			SetRctNorLength(no-1,dANor);
			SetAppNorLength(no-1,0);
			if((dirTaper == RIGHT_TAPER_CONE) || (dirTaper == RIGHT_TAPER_CYLINDER))
				SetGridTaperAngle(no-1,-dAng);
		}

		SetAppNorLength(0,0);

//		SetOffsetAddress(no-1,GetOffsetAddress(0));
//		SetOffClearance(no-1,GetOffClearance(0));
//		SetFeedrate(no-1,GetFeedrate(0));
//		SetElectronic(no-1,GetElectronic(0));
//		SetHeight(no-1,GetHeight(0));
//		SetGridTaperDir(no-1,GetGridTaperDir(0));
// 홀수차수에서 시작점으로 이동 하게 함
//		no = GetCuttingNo();no--;
	}
	return;
}

void CWireSetInfor::ReverseOffset()
{
	int dir,cnt;
	double ang;
	cnt = GetCutNoGrid();
	for(int i = 0; i < cnt; i++)
	{
		dir = GetOffsetDir(i);
		if(dir != 0)
			dir ^= 3;
		SetOffsetDir(i,dir);
		if(IsTaperCut(i) == TRUE)
		{
			ang = GetGridTaperAngle(i);
			SetGridTaperAngle(i,-ang);
		}
//		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
//		SetGridTaperAngle(i,ang);
	}
}
void CWireSetInfor::ResetOnewayType()
{
	int off = GetPathType();
	SetGridCutModeDir(0,PATH_MODE_FOREWAD);
	if(GetTurnType() == TURN_LEFT)
		SetOffsetDir(0,OFFSET_LEFT);
	else
		SetOffsetDir(0,OFFSET_RIGHT);

	int j = GetOffsetDir(0);
	int k = GetGridCutModeDir(0);
	SetPathType(PATH_ONE_WAY);
	double ang;
	for(int i = 0; i < GetCutNoGrid(); i++)
	{
		SetOffsetDir(i,j);
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
		if(IsTaperCut(i) == TRUE)
		{
			ang = fabs(GetTaperAngle(i,TRUE));
			if(GetOffsetDir(i) == OFFSET_LEFT)
				SetGridTaperAngle(i,-ang);
			else
				SetGridTaperAngle(i,ang);
		}
	}
	return;
}

void CWireSetInfor::ResetAutoOnewayType()
{
	int no = GetCuttingNo();
	SetPathType(PATH_AUTO_ONE);

	if(GetTurnType() == TURN_LEFT)
		SetOffsetDir(0,OFFSET_LEFT);
	else
		SetOffsetDir(0,OFFSET_RIGHT);

	int j = GetOffsetDir(0);
	int k = GetGridCutModeDir(0);
	double ang;
	for(int i = 0; i < GetCutNoGrid(); i++)
	{
		SetOffsetDir(i,j);
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
		if(IsTaperCut(i) == TRUE)
		{
			ang = fabs(GetTaperAngle(i,TRUE));
			if(GetOffsetDir(i) == OFFSET_LEFT)
				SetGridTaperAngle(i,-ang);
			else
				SetGridTaperAngle(i,ang);
		}
	}
	SetOffsetDir(1,GetOffsetDir(0) ^ 3);
	SetGridCutModeDir(1,PATH_MODE_AUTO); //rest으로 지정
	if(IsTaperCut(1) == TRUE)
	{
		ang = fabs(GetTaperAngle(1,TRUE));
		if(GetOffsetDir(1) == OFFSET_LEFT)
			SetGridTaperAngle(1,-ang);
		else
			SetGridTaperAngle(1,ang);
	}
}

void CWireSetInfor::ResetAutoZigZagType()
{
	if(GetTurnType() == TURN_LEFT)
		SetOffsetDir(0,OFFSET_LEFT);
	else
		SetOffsetDir(0,OFFSET_RIGHT);
	int no = GetCuttingNo();
	int j = GetOffsetDir(0) ^ 3;
	int k = GetGridCutModeDir(0) ^ 1;
	double ang = GetTaperAngle(0,TRUE);
	SetPathType(PATH_AUTO_ZIGZAG);

	for(int i = 0; i < no; i++)
	{
		j = j ^ 3;
		SetOffsetDir(i,j);
		k = k ^ 1;
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
		if(IsTaperCut(i) == TRUE)
		{
			ang = fabs(GetTaperAngle(i,TRUE));
			if(GetOffsetDir(i) == OFFSET_LEFT)
				SetGridTaperAngle(i,-ang);
			else
				SetGridTaperAngle(i,ang);
		}
	}
	SetOffsetDir(1,GetOffsetDir(0) ^ 3);
	SetGridCutModeDir(1,PATH_MODE_AUTO); //rest으로 지정
	if(IsTaperCut(1) == TRUE)
	{
		ang = fabs(GetTaperAngle(1,TRUE));
		if(GetOffsetDir(1) == OFFSET_LEFT)
			SetGridTaperAngle(1,-ang);
		else
			SetGridTaperAngle(1,ang);
	}
}

void CWireSetInfor::AdjustOnewayType(int nClose,BOOL bAll)
{
	int nochg;
	if(IsCorelessCut() == TRUE)
	{
		nochg = 1;
	}
	else
	{
		nochg = 0;
	}

	SetGridCutModeDir(nochg,PATH_MODE_FOREWAD);
	if(GetTurnType() == TURN_LEFT)
		SetOffsetDir(nochg,OFFSET_LEFT);
	else
		SetOffsetDir(nochg,OFFSET_RIGHT);

	int diroff = GetOffsetDir(nochg);
	int dircut = GetGridCutModeDir(nochg);
	SetPathType(PATH_ONE_WAY);
	double ang = GetTaperAngle(nochg,TRUE);;
	for(int i = 1; i < GetCutNoGrid(); i++)
	{
		SetOffsetDir(i,diroff);
		SetGridCutModeDir(i,dircut); 
		if(IsTaperCut(i) == TRUE)
		{
			SetGridTaperAngle(i,ang);
		}
	}
	return;
}

void CWireSetInfor::ReverseTaperAngle()
{
	double ang;
	int cnt = GetCutNoGrid();
	for(int i=0; i < cnt; i++)
	{
		if(IsTaperCut(i) != NO_TAPER)
		{
			ang = GetGridTaperAngle(i);
			ang = 0 - ang;
			SetGridTaperAngle(i,ang);
		}
	}
}

void CWireSetInfor::AdjustZigZagType(int nClose,BOOL bAll)
{
	SetPathType(PATH_ZIGZAG);
	int nochg;
	double ang = GetTaperAngle(0,TRUE);
	if(IsCorelessCut() == TRUE)
	{
		nochg = 1;
		if(GetTurnType() == TURN_LEFT)
			SetOffsetDir(nochg,OFFSET_LEFT);
		else
			SetOffsetDir(nochg,OFFSET_RIGHT);
		SetGridCutModeDir(nochg,PATH_MODE_FOREWAD);
//		if(ang != 0)
//			SetGridTaperAngle(nochg,-ang);

	}
	else
	{
		nochg = 0;
		SetGridCutModeDir(nochg,PATH_MODE_FOREWAD);
		if(GetTurnType() == TURN_LEFT)
			SetOffsetDir(nochg,OFFSET_LEFT);
		else
			SetOffsetDir(nochg,OFFSET_RIGHT);
	}

	int j = GetOffsetDir(nochg);
	int k = GetGridCutModeDir(nochg);
//	if(IsTaperCut(nochg) == TRUE)
//	{
//		if(GetOffsetDir(nochg) == OFFSET_LEFT)
//			SetGridTaperAngle(nochg,-ang);
//		else
//			SetGridTaperAngle(nochg,ang);
			SetGridTaperAngle(nochg,ang);
//	}
//	k = 0;
	for(int i = nochg+1; i < GetCutNoGrid(); i++)
	{
		if((GetGridTaperDir(i) == NO_TAPER) || (GetGridTaperDir(i) == RIGHT_TAPER_CONE) ||
			(GetGridTaperDir(i) == RIGHT_TAPER_CYLINDER))
		{
			ang = 0 - ang;
		}
		j = j ^ 3;
		SetOffsetDir(i,j);
		k = k ^ 1;
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
//		if(IsTaperCut(i) == TRUE)
//		{
//			if(GetOffsetDir(i) == OFFSET_LEFT)
//				SetGridTaperAngle(i,-ang);
//			else
//				SetGridTaperAngle(i,ang);
				SetGridTaperAngle(i,ang);
//		}
	}

/*
	if(bAll)
	{
		int no = GetCuttingNo();
		double dApp,dRct,dANor,dRNor;
		PresetNormalLength();
		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dANor = GetAppNorLength(0);
		dRNor = GetRctNorLength(0);

		if((nClose == OPEN_CUT) || (nClose == OPEN_CUT_WATERJET))
		{
			for(int i = 1; i < MAX_COLUMN_GRID-1; i++)
			{
				if(i & 1)
				{
					SetAppExtLength(i,dRct);
					SetRctExtLength(i,dApp);
				}
				else
				{
					SetAppExtLength(i,dApp);
					SetRctExtLength(i,dRct);
				}
				SetAppNorLength(i,dANor);
				SetRctNorLength(i,dRNor);
			}
			SetAppNorLength(0,0);
		}
		else
		{
			for(int i = 1; i < GetCutNoGrid()-1; i++)
			{
			if((GetApproachType(0) != APPROACH_TYPE_HALF) && (GetApproachType(0) != APPROACH_TYPE_FULL))
				SetAppExtLength(i,pApp->GetProfileString(_T("INITIAL"), _T("APP_OVER"),_T("@0.2")));
			else
				SetAppExtLength(i,_T("@0"));

				SetRctExtLength(i,pApp->GetProfileString(_T("INITIAL"), _T("RCT_OVER"),_T("@0")));
				SetAppNorLength(i,dRNor);
				SetRctNorLength(i,dRNor);
			}
			SetAppNorLength(0,0);
		}
	}
*/
	return;
}


void CWireSetInfor::ResetZigZagType(int nClose)
{
	CWinApp *pApp = AfxGetApp();
	if((GetPathType() == PATH_AUTO_ONE) || ((GetPathType() == PATH_AUTO_ZIGZAG)))
	{
//		PullGridData(2);
	}
	SetGridCutModeDir(0,PATH_MODE_FOREWAD);
	if(GetTurnType() == TURN_LEFT)
		SetOffsetDir(0,OFFSET_LEFT);
	else
		SetOffsetDir(0,OFFSET_RIGHT);

	int j = GetOffsetDir(0);
	int k = GetGridCutModeDir(0);
	SetPathType(PATH_ZIGZAG);
	double ang = fabs(GetTaperAngle(0,TRUE));
	if(IsTaperCut(0) == TRUE)
	{
		if(GetOffsetDir(0) == OFFSET_LEFT)
			SetGridTaperAngle(0,-ang);
		else
			SetGridTaperAngle(0,ang);
	}
	for(int i = 1; i < GetCutNoGrid(); i++)
	{
		j = j ^ 3;
		SetOffsetDir(i,j);
		k = k ^ 1;
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
		if(IsTaperCut(i) == TRUE)
		{
			ang = fabs(GetTaperAngle(i,TRUE));
			if(GetOffsetDir(i) == OFFSET_LEFT)
				SetGridTaperAngle(i,-ang);
			else
				SetGridTaperAngle(i,ang);
		}
	}
	BOOL bAll = FALSE;
	if(bAll)
	{
		int no = GetCuttingNo();
		double dApp,dRct,dANor,dRNor;
		PresetNormalLength();
		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dANor = GetAppNorLength(0);
		dRNor = GetRctNorLength(0);

		if((nClose == OPEN_CUT) || (nClose == OPEN_CUT_WATERJET))
		{
			for(int i = 1; i < MAX_COLUMN_GRID-1; i++)
			{
				if(i & 1)
				{
					SetAppExtLength(i,dRct);
					SetRctExtLength(i,dApp);
				}
				else
				{
					SetAppExtLength(i,dApp);
					SetRctExtLength(i,dRct);
				}
				SetAppNorLength(i,dANor);
				SetRctNorLength(i,dRNor);
			}
			SetAppNorLength(0,0);
		}
		else
		{
			for(int i = 1; i < GetCutNoGrid()-1; i++)
			{
			if((GetApproachType(0) != APPROACH_TYPE_HALF) && (GetApproachType(0) != APPROACH_TYPE_FULL))
				SetAppExtLength(i,pApp->GetProfileString(_T("INITIAL"), _T("APP_OVER"),_T("@0.2")));
			else
				SetAppExtLength(i,_T("@0"));

				SetRctExtLength(i,pApp->GetProfileString(_T("INITIAL"), _T("RCT_OVER"),_T("@0")));
				SetAppNorLength(i,dRNor);
				SetRctNorLength(i,dRNor);
			}
			SetAppNorLength(0,0);
		}
	}
	return;
}

void CWireSetInfor::ResetPunchType()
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
	int j = GetTurnType() + 1;
	SetGridCutModeDir(0,PATH_MODE_FOREWAD);
	SetOffsetDir(0,j);
	int k = PATH_MODE_FOREWAD;
	double ang = GetTaperAngle(0,TRUE);
	ang = 0 - ang;
	if(IsTaperCut(0) == TRUE)
		SetGridTaperAngle(0,ang);
//	k = 0;
	for(int i = 1; i < no; i++)
	{
		ang = 0 - ang;
		j = j ^ 3;
		SetOffsetDir(i,j);
		k = k ^ 1;
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
		SetGridTaperAngle(i,ang);
	}


	SetOffsetDir(no-1,GetOffsetDir(no-2));
	SetGridCutModeDir(no-1,PATH_MODE_CUTOFF); // 펀치컷으로 지정
	if(IsTaperCut(no-1) == TRUE)
	{
		SetGridTaperAngle(no-1,GetTaperAngle(no-2,TRUE));
	}
	return;
}


void CWireSetInfor::AdjustOnewayCorelessType(int nClose,BOOL bAll)
{
	CWinApp *pApp = AfxGetApp();
	SetOffsetDir(0,OFFSET_ON);
	SetGridCutModeDir(0,PATH_MODE_CORELESS);
	SetGridCutModeDir(1,PATH_MODE_FOREWAD);
	if(GetTurnType() == TURN_LEFT)
		SetOffsetDir(1,OFFSET_LEFT);
	else
		SetOffsetDir(1,OFFSET_RIGHT);

	int j = GetOffsetDir(1);
	int k = GetGridCutModeDir(1);
	SetPathType(PATH_ONE_WAY);
	for(int i = 2; i < GetCutNoGrid(); i++)
	{
		SetOffsetDir(i,j);
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
	}

/*
	if(bAll)
	{
		int no = GetCuttingNo();
		double dApp,dRct,dANor,dRNor;
		PresetNormalLength();
		SetAppExtLength(0,0);
		SetAppNorLength(0,0);
		SetRctExtLength(0,0);
		SetRctNorLength(0,0);

		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dANor = GetAppNorLength(0);
		dRNor = GetRctNorLength(0);




		for(int i = 1; i < MAX_COLUMN_GRID; i++)
		{
			dApp += 0.2;
			SetAppExtLength(i,dApp);
			SetRctExtLength(i,pApp->GetProfileString(_T("INITIAL"), _T("RCT_OVER"),_T("@0")));
			SetAppNorLength(i,dANor);
			SetRctNorLength(i,dRNor);
			SetOffsetDir(i,j);
			SetGridCutModeDir(i,k); 
		}
	}
*/
	return;
}


void CWireSetInfor::AdjustZigZagCorelessType(int nClose,BOOL bAll)
{
	CWinApp *pApp = AfxGetApp();
	SetOffsetDir(0,OFFSET_ON);
	SetGridCutModeDir(0,PATH_MODE_CORELESS);
	SetGridCutModeDir(1,PATH_MODE_FOREWAD);
	if(GetTurnType() == TURN_LEFT)
	{
		SetOffsetDir(1,OFFSET_LEFT);
	}
	else
	{
		SetOffsetDir(1,OFFSET_RIGHT);
	}

	int j = GetOffsetDir(1);
	int k = GetGridCutModeDir(1);
	SetPathType(PATH_ZIGZAG);
	for(int i = 2; i < GetCutNoGrid(); i++)
	{
		j = j ^ 3;
		SetOffsetDir(i,j);
		k = k ^ 1;
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
	}

	if(bAll)
	{
		int no = GetCuttingNo();
		double dApp,dRct,dANor,dRNor;
		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dANor = GetAppNorLength(0);
		dRNor = GetRctNorLength(0);
		SetAppExtLength(1,dApp);



		for(int i = 1; i < GetCutNoGrid(); i++)
		{
			dApp += 0.2f;
			SetAppExtLength(i,dApp);
			SetRctExtLength(i,pApp->GetProfileString(_T("INITIAL"),_T("RCT_OVER"),_T("@0")));
			SetAppNorLength(i,dANor);
			SetRctNorLength(i,dRNor);
			j = j ^ 3;
			SetOffsetDir(i,j);
			k = k ^ 1;
			SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
		}
	}
	return;
}

void CWireSetInfor::AdjustAutoZigZagType(BOOL nCnd,BOOL blng)
{
	int no = GetCuttingNo();
	int noff = GetOffsetDir(0);// ^ 3;
	int nfwd = GetGridCutModeDir(0);// ^ 1;
	double ang = GetTaperAngle(0,TRUE);
	if(nCnd == TRUE)
	{
		PushGridData(2);
		if(GetTurnType() == TURN_LEFT)
			SetOffsetDir(0,OFFSET_LEFT);
		else
			SetOffsetDir(0,OFFSET_RIGHT);
		SetPathType(PATH_AUTO_ZIGZAG);

		for(int i = 2; i < no; i++)
		{
			if((GetGridTaperDir(i) == RIGHT_TAPER_CONE) || 
				(GetGridTaperDir(i) == RIGHT_TAPER_CYLINDER))
			{
				ang = 0 - ang;
			}
			noff = noff ^ 3;
			SetOffsetDir(i,noff);
			nfwd = nfwd ^ 1;
			SetGridCutModeDir(i,nfwd); // 역방향으로 바꾼다.
			SetGridTaperAngle(i,ang);
		}

		SetGridTaperAngle(1,-GetGridTaperAngle(0));
		SetOffsetDir(1,GetOffsetDir(0) ^ 3);
		SetGridCutModeDir(1,PATH_MODE_AUTO); //rest으로 지정

		int dirTp = GetGridTaperDir(0);
		if(dirTp != NO_TAPER)
		{// 테이퍼 값 변경
			SetGridTaperDir(1,dirTp);
			switch(dirTp)
			{
				case RIGHT_TAPER_CONE:
				case RIGHT_TAPER_CYLINDER:
					SetGridTaperAngle(1,-ang);break;
				default:
					SetGridTaperAngle(1,ang);break;
			}
		}
	} // bcnd
	if(blng)
	{
		double dApp,dRct,dANor,dRNor;
		PresetNormalLength();
		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dANor = GetAppNorLength(0);
		dRNor = GetRctNorLength(0);
		if(fabs(dRNor) < ZERO)
		{
			dRNor = 0.5;
			SetRctNorLength(0,dRNor);
		}

		CWinApp *pApp = AfxGetApp();
		for(int i = 2; i < no; i++)
		{
			if((GetApproachType(0) != APPROACH_TYPE_HALF) && (GetApproachType(0) != APPROACH_TYPE_FULL))
				SetAppExtLength(i,pApp->GetProfileString(_T("INITIAL"),_T("APP_OVER"),_T("@0.2")));
			else
				SetAppExtLength(i,_T("@0"));

			SetRctExtLength(i,pApp->GetProfileString(_T("INITIAL"),_T("RCT_OVER"),_T("@0")));
			SetAppNorLength(i,dRNor);
			SetRctNorLength(i,dRNor);
		}

		SetAppExtLength(1,GetAppExtLength(0));
		SetRctExtLength(1,fabs(dRct));
		SetRctNorLength(1,fabs(dRNor));
		SetAppNorLength(1,0);
		SetAppNorLength(0,0);
	}

	return;
}


BOOL CWireSetInfor::GetControlCornerRad(int no,double & dtol,double & drad)
{
	BOOL bOk = FALSE;
	CString str = GetCornerRadiusControlText(no);
	int i = str.Find('/');
	if(i < 0)
	{
		dtol = _tstof(str);
		if(dtol != 0.)
			bOk = TRUE;
		else 
			bOk = FALSE;
		drad = 99999.;
	}
	else
	{
		CString s1st,s2nd;
		s1st = str.Left(i);
		s2nd = str.Right(str.GetLength() - i - 1);

		dtol = _tstof(s1st);
		if(dtol != 0.)
		{
			drad = _tstof(s2nd);
			if(drad != 0.)
				bOk = TRUE;
			else
				bOk = FALSE;
		}
		else 
			bOk = FALSE;

		return bOk;

		drad = _tstof(s2nd);
		if(drad != 0.)
			bOk = TRUE;
		else 
			bOk = FALSE;
	}

	return bOk;
}

void CWireSetInfor::AdjustCoreless(int nClose,BOOL bAll)
{

//	if(!IsCorelessCut())
//		SetGridCutModeDir(0,1);
	if(IsCorelessCut())
	{
		int no = GetMachineNo(WIRE_LOAD_MACH);
		for(int i=0; i < MAX_MACHINE_NO; i++)
		{
			SetMachineNo(i);
			CorelessGridData();
			BOOL rt = GetPathType();
			if(GetPathType() == PATH_ONE_WAY)
				AdjustOnewayType(nClose,bAll);
			else
				AdjustZigZagType(nClose,bAll);
//				if(GetPathType() == PATH_ONE_WAY)
//					AdjustOnewayCorelessType(nClose,bAll);
//				else
//					AdjustZigZagCorelessType(nClose,bAll);
		}
		SetOffsetDir(0,OFFSET_ON);
		SetGridCutModeDir(0,PATH_MODE_CORELESS); //rest으로 지정
		SetMachineNo(no);
	}
	else
	{
		int no = GetMachineNo(WIRE_LOAD_MACH);
		for(int i=0; i < MAX_MACHINE_NO; i++)
		{
				SetMachineNo(i);
//			if(bAll)
//				PullGridData(1);
//			BOOL rt = IsCorelessCut();
			if(GetPathType() == PATH_ONE_WAY)
				AdjustOnewayType(nClose,bAll);
			else
				AdjustZigZagType(nClose,bAll);
		}
		SetMachineNo(no);
	}
	return;
}

void CWireSetInfor::PushGridDataCoreless()
{
	int i,j;
	int no = GetCuttingNo()-1;
	CString str[SETTING_PAGE_STRING];
//	CString GridStrRct[MAX_MACHINE_NO][2][GRID_PAGE_DARRAY_2];
 	double Grid_1[ROW_POS_CORELESS];
 	CString Grid_2[MAX_ROW_GRID_2];
	for(j = 0; j < GRID_PAGE_DARRAY_2; j++)
			Grid_1[j] = GetGridData(no,j);
	for(i = no-1; i >= 0; i--)
	{
		for(j = 0; j < GRID_PAGE_DARRAY_2; j++)
				SetGridData(i+1,j,GetGridData(i,j));
	}
	for(j = 0; j < GRID_PAGE_DARRAY_2; j++)
			SetGridData(0,0,0,0,0,j,Grid_1[j]);

	for(j = 0; j < MAX_ROW_GRID_2; j++)
			Grid_2[j] = GetGridData_2(no,j);

	for(i = no-1; i >= 0; i--)
	{
		for(j = 0; j < MAX_ROW_GRID_2; j++)
				SetGridData_2(i+1,j,GetGridData_2(i,j));
	}
	for(j = 0; j < MAX_ROW_GRID_2; j++)
			SetGridData_2(0,j,Grid_2[j]);

	SetGridCutModeDir(0,PATH_MODE_CORELESS); //rest으로 지정
}

void CWireSetInfor::RemoveAutoCutData(int nCol)
{
	int i,j;
	int cnt = GetCutNoGrid();
 	double Grid_1[ROW_POS_CORELESS];
	double val;
 	CString Grid_2[MAX_ROW_GRID_2];
	CString str;
//	for(i = 0 ; i < SETTING_PAGE_STRING ; i++)
//		str[i] = GetSetString(9);
//// 실수 배열
	for(j = 0; j < ROW_POS_CORELESS; j++)
	{
			val = GetGridData(nCol,j);
			Grid_1[j] = GetGridData(nCol,j);
	}
	for(i = nCol+1; i < cnt; i++)
	{
		for(j = 0; j < ROW_POS_CORELESS; j++)
		{
			val = GetGridData(i,j);
			SetGridData(i-1,j,val);
		}
	}
	for(j = 0; j < ROW_POS_CORELESS; j++)
			SetGridData(cnt-1,j,Grid_1[j]);

//// 문자 배열
	for(j = 0; j < ROW_POS_CORELESS; j++)
	{
		str = GetGridData_2(nCol,j);
		Grid_2[j] = str;
	}

	for(i = nCol+1; i < cnt; i++)
	{
		for(j = 0; j < ROW_POS_CORELESS; j++)
				SetGridData_2(i-1,j,GetGridData_2(i,j));
	}
	for(j = 0; j < ROW_POS_CORELESS; j++)
			SetGridData_2(cnt-1,j,Grid_2[j]);
}

void CWireSetInfor::CorelessGridData()
{
	int i,j,cnt;
 	double Grid_1[ROW_POS_CORELESS];
	double val;
 	CString Grid_2[MAX_ROW_GRID_2];
	CString str;
//	for(i = 0 ; i < SETTING_PAGE_STRING ; i++)
//		str[i] = GetSetString(9);
//// 실수 배열
	cnt = GetCutNoGrid() -1;
	for(j = 0; j < ROW_POS_CORELESS; j++)
			Grid_1[j] = GetGridData(cnt,j);
	for(i = cnt-1; i >= 0; i--)
	{
		for(j = 0; j < ROW_POS_CORELESS; j++)
		{
			val = GetGridData(i,j);
			SetGridData(i+1,j,val);
		}
	}
	for(j = 0; j < ROW_POS_CORELESS; j++)
			SetGridData(0,j,Grid_1[j]);

//// 문자 배열
	for(j = 0; j < ROW_POS_CORELESS; j++)
	{
		str = GetGridData_2(cnt,j);
		Grid_2[j] = str;
	}

	for(i = cnt-1; i >= 0; i--)
	{
		for(j = 0; j < ROW_POS_CORELESS; j++)
				SetGridData_2(i+1,j,GetGridData_2(i,j));
	}
	for(j = 0; j < ROW_POS_CORELESS; j++)
			SetGridData_2(0,j,Grid_2[j]);
}

void CWireSetInfor::PushGridData(int idx)
{
	int i,j,cnt;
	CString str[MAX_ROW_GRID_2];
//	CString GridStrRct[MAX_MACHINE_NO][2][GRID_PAGE_DARRAY_2];
 	double Grid_1[ROW_POS_CORELESS];
 	CString Grid_2[MAX_ROW_GRID_2];
//	for(i = 0 ; i < SETTING_PAGE_STRING ; i++)
//		str[i] = GetSetString(9);
//// 실수 배열
	cnt = GetCutNoGrid();
	cnt--;
	for(j = 0; j < ROW_POS_CORELESS; j++)
			Grid_1[j] = GetGridData(cnt,j);
	for(i = GetCutNoGrid()-2; i >= idx-1; i--)
	{
		for(j = 0; j < ROW_POS_CORELESS; j++)
				SetGridData(i+1,j,GetGridData(i,j));
	}
	for(j = 0; j < ROW_POS_CORELESS; j++)
			SetGridData(idx-1,j,Grid_1[j]);

//// 문자 배열
	for(j = 0; j < ROW_POS_CORELESS; j++)
			Grid_2[j] = GetGridData_2(cnt,j);

	for(i = GetCutNoGrid()-2; i >= idx-1; i--)
	{
		for(j = 0; j < ROW_POS_CORELESS; j++)
				SetGridData_2(i+1,j,GetGridData_2(i,j));
	}
	for(j = 0; j < ROW_POS_CORELESS; j++)
			SetGridData_2(idx-1,j,Grid_2[j]);
}

void CWireSetInfor::PullGridData(int idx)
{
	int i,j;
	CString str[SETTING_PAGE_STRING];
//	CString GridStrRct[MAX_MACHINE_NO][2][GRID_PAGE_DARRAY_2];
 	double Grid_1[ROW_POS_CORELESS];
 	CString Grid_2[MAX_ROW_GRID_2];
	int cnt = GetCutNoGrid();
	cnt--;
	for(j = 0; j < ROW_POS_CORELESS; j++)
			Grid_1[j] = GetGridData(idx-1,j);

	for(i = idx; i <= cnt; i++)
	{
		for(j = 0; j < ROW_POS_CORELESS; j++)
		{
				SetGridData(i-1,j,GetGridData(i,j));
		}
	}
	for(j = 0; j < ROW_POS_CORELESS; j++)
			SetGridData(cnt,j,Grid_1[j]);

	for(j = 0; j < ROW_POS_CORELESS; j++)
			Grid_2[j] = GetGridData_2(idx-1,j);

	for(i = idx; i <= cnt; i++)
	{
		for(j = 0; j < ROW_POS_CORELESS; j++)
				SetGridData_2(i-1,j,GetGridData_2(i,j));
	}
	for(j = 0; j < ROW_POS_CORELESS; j++)
		SetGridData_2(cnt,j,Grid_2[j]);
}

double CWireSetInfor::GetRctractEscapeHole(int no)
{
	double lng,rad;
	lng =	StrSlash2double(GetGridData_2(no,POS_RCT_NOR_LNG),0.,rad);
	return rad;
}
double CWireSetInfor::GetRctNorLength(int no)
{
	double lng;
	if(GetGridData_2(no,POS_RCT_NOR_LNG) == '#')
		lng = DIACOM_CANCEL_VALUE;
	else
	{
		lng = _tstof(GetGridData_2(no,POS_RCT_NOR_LNG));
	}
	return lng;
}
void CWireSetInfor::SetRctNorLength(int no,CString val)
{
	SetGridData_2(no,POS_RCT_NOR_LNG,val);
}

void CWireSetInfor::AdjustAutoHalfType(int nClose,BOOL bAll)
{
	SetApproachType(1,APPROACH_TYPE_HALF);
	SetRetractType(0,RETRACT_TYPE_HALF);
	SetRetractType(1,RETRACT_TYPE_HALF);
	SetGridData_2(1,POS_APP_RAD,GetGridData_2(0,POS_APP_RAD));
	SetGridData_2(1,POS_RCT_RAD,GetGridData_2(0,POS_RCT_RAD));
}

void CWireSetInfor::AdjustOFfsetDir_Taper(int dirOrg)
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


void CWireSetInfor::Set_Zero_OverCut()
{
	int mode,rt;
	rt = FALSE;
	if(GetPathType() == PATH_PUNCH)
		return;

	for(int i=0; i < GetCutNoGrid(); i++)
	{
		mode = GetApproachType(i);
		if(mode != APPROACH_TYPE_NOMAL)
		{
			rt = TRUE;
			break;
		}
	}
	if(rt == TRUE)
	{
		for(int i=0; i < GetCutNoGrid(); i++)
		{
			SetAppExtLength(i,0);
			SetRctExtLength(i,0);
		}
	}
}

void CWireSetInfor::SetAutoCutExtLength(int nClose,CString lng)
{
	int no = GetCuttingNo();
	double dApp,dRct,dANor,dRNor;
	PresetNormalLength();
	dApp = GetAppExtLength(0);
	dRct = GetRctExtLength(0);
	dANor = GetAppNorLength(0);
	dRNor = GetRctNorLength(0);

//		SetOffsetDir(1,GetOffsetDir(0) ^ 3);
//		SetGridCutModeDir(1,PATH_MODE_REST); //rest으로 지정

	for(int i = 2; i < no; i++)
	{
//		if((GetApproachType(0) != APPROACH_TYPE_HALF) && (GetApproachType(0) != APPROACH_TYPE_FULL))
//			SetAppExtLength(i,_T("@0.2"));
//		else
//			SetAppExtLength(i,_T("@0"));

//		SetRctExtLength(i,_T("@0"));
		SetAppNorLength(i,dRNor);
		SetRctNorLength(i,dRNor);
	}
	SetAppExtLength(1,GetAppExtLength(0));
	SetRctExtLength(1,fabs(dRct));
	SetRctNorLength(1,fabs(dRNor));
	SetAppNorLength(1,0);
	SetAppNorLength(0,0);
	if((GetGridTaperDir(1) == RIGHT_TAPER_CONE) || (GetGridTaperDir(1) == RIGHT_TAPER_CYLINDER))
	{// 테이퍼 값 변경
		SetGridTaperAngle(1,0.-GetGridTaperAngle(0));
	}
}

void CWireSetInfor::AdjustPath(BOOL nCnd,BOOL blng)
{
	switch(GetPathType())
	{
		case PATH_ONE_WAY:AdjustOnewayType(0,0);break;
		case PATH_PUNCH_JOIN:
		case PATH_ZIGZAG:AdjustZigZagType(nCnd,blng);break;
		case PATH_AUTO_ONE:AdjustAutoOnewayType(nCnd,blng);break;
		case PATH_AUTO_ZIGZAG:AdjustAutoZigZagType(nCnd,blng);break;
		case PATH_PUNCH:AdjustPunchType(0,TRUE);
	}
}

void CWireSetInfor::AdjustAutoOnewayType(int nClose,BOOL bAll)
{
	int no = GetCuttingNo();

	PushGridData(2);
	SetPathType(PATH_AUTO_ONE);

	if(GetTurnType() == TURN_LEFT)
		SetOffsetDir(0,OFFSET_LEFT);
	else
		SetOffsetDir(0,OFFSET_RIGHT);

	int j = GetOffsetDir(0);
	int k = GetGridCutModeDir(0);
	double ang = GetTaperAngle(0,TRUE);
	for(int i = 1; i < GetCutNoGrid(); i++)
	{
		SetOffsetDir(i,j);
		SetGridCutModeDir(i,k); // 역방향으로 바꾼다.
		SetGridTaperAngle(i,ang);
	}

	SetGridTaperDir(1,GetGridTaperDir(0));
	SetOffsetDir(1,GetOffsetDir(0) ^ 3);
	SetGridCutModeDir(1,PATH_MODE_AUTO); //rest으로 지정
	if((GetGridTaperDir(1) == RIGHT_TAPER_CONE) || (GetGridTaperDir(1) == RIGHT_TAPER_CYLINDER))
		SetGridTaperAngle(1,-ang);
	else
		SetGridTaperAngle(1,ang);

	if(bAll)
	{
		double dApp,dRct,dANor,dRNor;
		PresetNormalLength();
		dApp = GetAppExtLength(0);
		dRct = GetRctExtLength(0);
		dANor = GetAppNorLength(0);
		dRNor = GetRctNorLength(0);

//		SetOffsetDir(1,GetOffsetDir(0) ^ 3);
//		SetGridCutModeDir(1,PATH_MODE_REST); //rest으로 지정

		for(int i = 2; i < no; i++)
		{
			if((GetApproachType(0) != APPROACH_TYPE_HALF) && (GetApproachType(0) != APPROACH_TYPE_FULL))
				SetAppExtLength(i,_T("@0.2"));
			else
				SetAppExtLength(i,_T("@0"));

			SetRctExtLength(i,_T("@0"));
			SetAppNorLength(i,dRNor);
			SetRctNorLength(i,dRNor);
		}
		SetAppExtLength(1,GetAppExtLength(0));
		SetRctExtLength(1,fabs(dRct));
		SetRctNorLength(1,fabs(dRNor));
		SetAppNorLength(1,0);
		SetAppNorLength(0,0);
	}
	return;
}

void CWireSetInfor::SetClearance_Str(CString str)
{
	return SetGridData_2(1,POS_CLEARANCE,str);
}

CString CWireSetInfor::GetClearance_Str()
{
	return GetGridData_2(1,POS_CLEARANCE);
}

void CWireSetInfor::SetLandHeight_Str(CString str)
{
	return SetGridData_2(0,POS_LAND_HT,str);
}

CString CWireSetInfor::GetLandHeight_Str()
{
	return GetGridData_2(0,POS_LAND_HT);
}

double CWireSetInfor::GetLandHeight()
{
	CString str = GetLandHeight_Str();
	double lng = _tstof(str);
	return lng;
}
void CWireSetInfor::SetLandHeight(double lng)
{
	CString str;
	str = double2Str(2,lng);
	SetLandHeight_Str(str);
}

CString CWireSetInfor::GetElePauseCondition()
{
	return GetGridData_2(0,POS_PAUSE_ELE);
}
void CWireSetInfor::SetElePauseCondition(CString str)
{
	SetGridData_2(0,POS_PAUSE_ELE,str);
}
CString CWireSetInfor:: GetElec2ndCondition()
{
	return GetGridData_2(0,POS_2ND_ELE);
}

void CWireSetInfor::SetElec2ndCondition(CString str)
{
	SetGridData_2(0,POS_2ND_ELE,str);
}
double CWireSetInfor::GetLengthBridge()
{
	CString str = GetGridData_2(0,POS_LNG_BRIDGE);
	double lng = _tstof(str);
	return lng;
}
void CWireSetInfor::SetLengthBridge(double val)
{
	CString str;
	str = double2Str(2,val);
	SetGridData_2(0,POS_LNG_BRIDGE,str);
}

CString CWireSetInfor:: GetElec3rdCondition()
{
	return  GetGridData_2(0,POS_3RD_ELE);
}
void CWireSetInfor::SetElec3rdCondition(CString str)
{
	SetGridData_2(0,POS_3RD_ELE,str);
}

CString CWireSetInfor::GetComment()
{
	int nCut,nthk,nmtr;
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	CString str;
	str.Empty();
	for(int i=COL_COMMENT; i < MAX_MACHINE_NO; i++)
		str += m_pGrid_ch[nCut][nmtr][nthk][COL_2ND_LNG][POS_2ND_LNG][i];
	return str;
//	return GetGridData_2(1,POS_COMMENT);
}
void CWireSetInfor::SetComment(CString str)
{
	int nCut,nthk,nmtr,len;
//	nmhc = GetMachineNo(nRow,FALSE);
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	for(int i=COL_COMMENT; i < MAX_MACHINE_NO; i++)
			ZeroMemory(m_pGrid_ch[nCut][nmtr][nthk][COL_2ND_LNG][POS_2ND_LNG][i],len);
	for(int i=COL_COMMENT; i < MAX_MACHINE_NO; i++)
	{
		if(str.GetLength() > (SIZE_DOUBLE_CHAR-2))
		{
			CString strsub = str.Left(SIZE_DOUBLE_CHAR-3);
			_tcscpy(m_pGrid_ch[nCut][nmtr][nthk][COL_2ND_LNG][POS_2ND_LNG][i], strsub.GetBuffer());
			str = str.Mid(SIZE_DOUBLE_CHAR-3);
		}
		else
		{
			_tcscpy(m_pGrid_ch[nCut][nmtr][nthk][COL_2ND_LNG][POS_2ND_LNG][i], str.GetBuffer());
			break;
		}
	}
//	SetGridData_2(1,POS_COMMENT,str);
}


CString CWireSetInfor:: GetLength2ndCondition()
{
	int nCut,nthk,nmtr;
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	CString str = m_pGrid_ch[nCut][nmtr][nthk][COL_2ND_LNG][POS_2ND_LNG][COL_2ND_3RD_LNG];
	return str;
}

void CWireSetInfor::SetLength2ndCondition(CString str)
{
	int len;
	int nCut,nthk,nmtr;
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	ZeroMemory(m_pGrid_ch[nCut][nmtr][nthk][COL_2ND_LNG][POS_2ND_LNG][COL_2ND_3RD_LNG],len);
	_tcscpy(m_pGrid_ch[nCut][nmtr][nthk][COL_2ND_LNG][POS_2ND_LNG][COL_2ND_3RD_LNG], str.GetBuffer());
}

CString CWireSetInfor:: GetLength3rdCondition()
{
	int nCut,nthk,nmtr;
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	CString str = m_pGrid_ch[nCut][nmtr][nthk][COL_3RD_LNG][POS_2ND_LNG][COL_2ND_3RD_LNG];
	return str;
}

void CWireSetInfor::SetLength3rdCondition(CString str)
{
	int len;
	int nCut,nthk,nmtr;
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	ZeroMemory(m_pGrid_ch[nCut][nmtr][nthk][COL_3RD_LNG][POS_2ND_LNG][COL_2ND_3RD_LNG],len);
	_tcscpy(m_pGrid_ch[nCut][nmtr][nthk][COL_3RD_LNG][POS_2ND_LNG][COL_2ND_3RD_LNG], str.GetBuffer());
}

void CWireSetInfor::SetShareData_Str(int col,CString val)
{
	int len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
	ZeroMemory(m_pGrid_ch[GetCutNo()][GetMatrialNo()][GetThickNo()][0][ROW_POS_SAVE][col],len);
	_tcscpy(m_pGrid_ch[GetCutNo()][GetMatrialNo()][GetThickNo()][0][ROW_POS_SAVE][col], val.GetBuffer());
}
CString CWireSetInfor::GetShareData_Str(int col)
{
	int no = GetCutNo();
	return m_pGrid_ch[no][GetMatrialNo()][GetThickNo()][0][ROW_POS_SAVE][col];
}


CString CWireSetInfor:: GetGridData_2(int nCol,int nRow)
{
	int nCut,nmhc,nthk,nmtr;
	nmhc = GetMachineNo(nRow,FALSE);
	nCut =GetCutNo();
	nmtr = GetMatrialNo();
	nthk = GetThickNo();
	CString str = m_pGrid_ch[nCut][nmtr][nthk][nCol][nRow][nmhc];
	return str;
}
CString CWireSetInfor::GetGridData_2(int mch_no,int cut_no,int mat_no,int thk_no,int nCol,int nRow)
{
	return m_pGrid_ch[cut_no][mat_no][thk_no][nCol][nRow][mch_no];
}
double CWireSetInfor::GetGridValue_2(int nCol,int nRow)
{
	return _tstof(m_pGrid_ch[GetCutNo()][GetMatrialNo()][GetThickNo()][nCol][nRow][GetMachineNo(nRow,FALSE)]);
}

void CWireSetInfor::SetReverseTaper()
{
/*
	for(int i = 0; i < no; i++)
	{
		if((GetGridTaperDir(i) >= 1) && (GetGridTaperDir(i) < 5))
			SetGridTaperAngle(i,-GetGridTaperAngle(i));
		else
			SetGridTaperAngle(i,0);
	}
*/
}

double CWireSetInfor::GetAppExtLength(int no)
{ 
	double lng = 0.;
	double tlng = 0.;
	BOOL bRvs;
	CString sExt = GetGridData_2(0,1);
	if(sExt.GetLength() < 1)
		sExt = _T("0");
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
		sExt = GetGridData_2(0,1);
		if(sExt.GetLength() < 1)
			return 0.;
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
	if(IsApproachAngle() == FALSE)
	{
		if((GetGridCutModeDir(no) == PATH_MODE_REVERSE) && bRvs)
			lng = 0 - lng;
	}
	return lng;
}

