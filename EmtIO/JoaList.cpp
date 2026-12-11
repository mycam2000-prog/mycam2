// JoaList.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "JoaList.h"


// CJoaList
double power( double a, int num )
{
    if( num == 0 )
        return 1;   
 
    return a * power( a, num-1 );
}

int factorial(int n)
{
   if (n == 1)      // n이 1일 때
        return 1;    // 1을 반환하고 재귀호출을 끝냄

    return n * factorial(n - 1);    // n과 factorial 함수에 n - 1을 넣어서 반환된 값을 곱함
}

CJoaList::CJoaList()
{
	ReadName();
}

CJoaList::~CJoaList()
{
	RemoveAll();
}

void CJoaList::RemoveAll()
{
	NAME_TT* pData;
  POSITION pos = m_Name.GetHeadPosition();
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_Name.GetNext(pos);
		delete pData;
	}
	m_Name.RemoveAll();

	NAME_TT_GAME_GROUP* pLeague;
  pos = m_Game_Group.GetHeadPosition();
	while (pos != NULL)
	{
		pLeague = (NAME_TT_GAME_GROUP*)m_Game_Group.GetNext(pos);
		delete pLeague;
	}
	m_Game_Group.RemoveAll();

	NAME_TT_GAME* pScore;
  pos = m_Game.GetHeadPosition();
	while (pos != NULL)
	{
		pScore = (NAME_TT_GAME*)m_Game.GetNext(pos);
		delete pScore;
	}
	m_Game.RemoveAll();
}
// CJoaList 멤버 함수
int CJoaList::Find_Grade_Name(int grade,CPtrArray * parr)
{
	int no=0;
	NAME_TT* pData;
  POSITION pos = m_Name.GetHeadPosition();
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_Name.GetNext(pos);
		if(pData->Grade == grade)
		{
			parr->Add(pData);
			no++;
		}
	}
	return no;
}

void CJoaList::FillterPlayer(int method,CPtrArray * parr)
{
	NAME_TT * pData,* pSort;
	switch(method)
	{
		case BEFORE_MONTH:
		{
		}break;
		case TOP_GRADE:
		{
			POSITION pos = m_Name.GetHeadPosition();
DONE:
			while (pos != NULL)
			{
				pData = (NAME_TT*)m_Name.GetNext(pos);
				if(IsAttend(pData) == TRUE)
				{
					int cnt = parr->GetSize();
					for(int i = 0; i < cnt; i++)
					{
						pSort = (NAME_TT*)parr->GetAt(i);
						if(pSort->Grade > pData->Grade)
						{
							parr->InsertAt(i,pData);
							goto DONE;
						}
					}
					parr->Add(pData);
				}
			}
		}break;
		case NONE_GAME:
		{
		}break;
		case SEL_DIRECT:
		{
		}break;
	}
}

int CJoaList::Find_Grade(int grade)
{
	int no=0;
	NAME_TT* pData;
  POSITION pos = m_Name.GetHeadPosition();
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_Name.GetNext(pos);
		if(pData->Grade == grade)
			no++;
	}
	return no;
}

NAME_TT * CJoaList::GetID(int id)
{
	NAME_TT* pData;
  POSITION pos = m_Name.GetHeadPosition();
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_Name.GetNext(pos);
		if(pData->ID == id)
			return pData;
	}
	return pData;
}

NAME_TT * CJoaList::GetID_NAME(LPCTSTR  * pStr)
{
	NAME_TT* pData;
  POSITION pos = m_Name.GetHeadPosition();
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_Name.GetNext(pos);
		if(_tcscmp(pData->name,(TCHAR*)pStr) == 0)
			return pData;
	}
	return pData;
}

void CJoaList::SetSex(int id,int sex)
{
	sex <<= JOA_SEX;
	NAME_TT* pData = GetID(id);
	unsigned int attend = pData->attend;
	attend &= 0xfffffffd;
	attend |= sex;
	pData->attend = attend;
}

BOOL CJoaList::IsAttend(int id)
{
	NAME_TT* pData = GetID(id);
	return IsAttend(pData);
}

BOOL CJoaList::IsAttend(NAME_TT* pData)
{
	unsigned int attend = pData->attend;
	unsigned int fac = (int)power(2,JOA_ATTEND);
	attend &= fac;
	attend >>= JOA_ATTEND;
	BOOL rt = (attend ==   0) ? TRUE : FALSE;
	return rt;
}

void CJoaList::SetAttend(NAME_TT * pData,BOOL bAtt)
{
	bAtt <<= JOA_ATTEND;
	unsigned int attend = pData->attend;
	unsigned int fac = (int)power(2,JOA_ATTEND);
	fac ^= 0xffffffff;
	attend &= fac;
	attend |= bAtt;
	pData->attend = attend;
}

BOOL CJoaList::IsPlaying(NAME_TT* pData)
{
	unsigned int attend = pData->attend;
	unsigned int fac = (int)power(2,JOA_PLAYING);
	attend &= fac;
	attend >>= JOA_PLAYING;
	BOOL rt = (attend ==   0) ? FALSE : TRUE;
	return rt;
}

void CJoaList::SetPlaying(NAME_TT * pData,BOOL bAtt)
{
	bAtt <<= JOA_PLAYING;
	unsigned int attend = pData->attend;
	unsigned int fac = (int)power(2,JOA_PLAYING);
	fac ^= 0xffffffff;
	attend &= fac;
	attend |= bAtt;
	pData->attend = attend;
}

void CJoaList::SetSex(NAME_TT * pData,int sex)
{
	sex <<= JOA_SEX;
	unsigned int attend = pData->attend;
	unsigned int fac = (int)power(2,JOA_SEX);
	fac ^= 0xffffffff;
	attend &= fac;
	attend |= sex;
	pData->attend = attend;
}

BOOL CJoaList::GetSex(int id)
{
	NAME_TT* pData = GetID(id);
	unsigned int attend = pData->attend;
	unsigned int fac = (int)power(2,JOA_SEX);
	attend &= fac;
	attend >>= JOA_SEX;
	return attend;
}

int CJoaList::GetNoSex(int sex)
{
	int no = 0;
	unsigned int attend;
	unsigned int fac = (int)power(2,JOA_SEX);
	NAME_TT* pData;
  POSITION pos = m_Name.GetHeadPosition();
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_Name.GetNext(pos);
		attend = pData->attend;
		attend &= fac;
		attend >>= JOA_SEX;
		if(sex == attend)
			no++;
	}
	return  no;
}

CString CJoaList::GetSexName(NAME_TT* pData)
{
	CString str;
	unsigned int attend;
	unsigned int fac = (int)power(2,JOA_SEX);
	attend = pData->attend;
	attend &= fac;
	attend >>= JOA_SEX;

	attend == MALE ? str = _T("남") : str = _T("여");
	return str;
}

NAME_TT_GAME_GROUP *  CJoaList::Regist_Group(int method,int nPlayer,CPtrArray * pArr)
{
	NAME_TT_GAME_GROUP * group;
	NAME_TT * pName;
	group = new NAME_TT_GAME_GROUP;
	memset(group,0,sizeof(NAME_TT_GAME_GROUP)); // 울회사 최기화
	int cnt = m_Game_Group.GetCount();
	cnt++;
	int noTotalPlayer = pArr->GetSize();
	int noleague = noTotalPlayer / nPlayer;
	int k = 0;
	int i;
	group->Game_No = cnt;
	group->no_Team = noleague;

	for(i=0; i < noleague; i++)
	{
		for(int j=0; j < nPlayer; j++)
		{
			pName = (NAME_TT *)pArr->GetAt(k);
			group->Player_List_ID[i][j] = pName->ID;
			k++;
		}
	}
	i--;
	noTotalPlayer = noTotalPlayer - k;
	for(int j=0; j < noTotalPlayer; j++)
	{
		pName = (NAME_TT *)pArr->GetAt(k);
		group->Player_List_ID[i][j] = pName->ID;
		k++;
	}
	return group;
}

NAME_TT_GAME_GROUP * CJoaList::FindLeague(int year,int month,int day)
{
	NAME_TT_GAME_GROUP * pleague = NULL;
  POSITION pos = m_Game_Group.GetHeadPosition();
	while (pos != NULL)
	{
		pleague = (NAME_TT_GAME_GROUP*)m_Game_Group.GetNext(pos);
		if((pleague->Year == year) && (pleague->Month == month) && 
			(pleague->Day == day))
		{
			return pleague;
		}
	}
	return NULL;
}


void CJoaList::SaveLeague(NAME_TT_GAME_GROUP * group)
{
	POSITION pos,posDel;
	pos = m_Game_Group.GetHeadPosition();
	NAME_TT_GAME_GROUP * pDel;
	while (pos != NULL)
	{
		posDel = pos;
		pDel = (NAME_TT_GAME_GROUP*)m_Game_Group.GetNext(pos);
		if(pDel->Game_No == group->Game_No)
		{
			m_Game_Group.RemoveAt(posDel);
		}
	}
	m_Game_Group.AddTail(group);
}
void CJoaList::ReadName()
{
	BOOL ok = TRUE;
	CString strPath,strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("db\\")+_T("tt_name.name");
	memset(&m_Namestr,0,sizeof(NAME_TT)); // 울회사 최기화
	unsigned int attend,fac;

	FILE *p_file = _wfopen(strFile, _T("rb")); 
	int size = 0;
	NAME_TT  * pdata;
	if(p_file != NULL)
	{ 
		fread(&size, sizeof(int), 1,p_file); 
		for(int i=0;i<size;i++)
		{
			pdata = new NAME_TT;
			memset(pdata,0,sizeof(NAME_TT));
			fread(pdata, sizeof(NAME_TT), 1,p_file);

			attend = pdata->attend;
			fac = (int)power(2,JOA_PLAYING);
			fac ^= 0xffffffff;
			attend &= fac;
			pdata->attend = attend;
			m_Name.AddTail(pdata);
		}
		fclose(p_file); 
	} 

	strFile = strPath + _T("db\\")+_T("tt_league.joa");
	p_file = _wfopen(strFile, _T("rb")); 
	size = 0;
	NAME_TT_GAME_GROUP  * pleague;
	if(p_file != NULL)
	{ 
		fread(&size, sizeof(int), 1,p_file); 
		for(int i=0;i<size;i++)
		{
			pleague = new NAME_TT_GAME_GROUP;
			memset(pleague,0,sizeof(NAME_TT_GAME_GROUP));
			fread(pleague, sizeof(NAME_TT_GAME_GROUP), 1,p_file);
			m_Game_Group.AddTail(pleague);
		}
		fclose(p_file); 
	} 

	strFile = strPath + _T("db\\")+_T("tt_score.joa");
	p_file = _wfopen(strFile, _T("rb")); 
	size = 0;
	NAME_TT_GAME  * pscore;
	if(p_file != NULL)
	{ 
		fread(&size, sizeof(int), 1,p_file); 
		for(int i=0;i<size;i++)
		{
			pscore = new NAME_TT_GAME;
			memset(pscore,0,sizeof(NAME_TT_GAME));
			fread(pscore, sizeof(NAME_TT_GAME), 1,p_file);
			m_Game.AddTail(pscore);
		}
		fclose(p_file); 
	} 
}

void CJoaList::WriteData()
{
	BOOL ok = TRUE;
	CString strPath,strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("db\\")+_T("tt_name.name");
	FILE *p_file;
	int size = m_Name.GetCount();
	if(size > 0)
	{
		p_file = _wfopen(strFile, _T("wb")); 
		if(NULL != p_file)
		{ 
			fwrite(&size, sizeof(int), 1,p_file); 
			NAME_TT  * data;
			POSITION pos = m_Name.GetHeadPosition();
			while (pos != NULL)
			{
				data = (NAME_TT*)m_Name.GetNext(pos);
				fwrite(data, sizeof(NAME_TT), 1,p_file); 
			}
			fclose(p_file); 
		}
	}
	size = m_Game_Group.GetCount();
	NAME_TT_GAME_GROUP  * pleague;
	strFile = strPath + _T("db\\")+_T("tt_league.joa");
	p_file = _wfopen(strFile, _T("wb")); 
	if(NULL != p_file)
	{ 
		fwrite(&size, sizeof(int), 1,p_file); 
		POSITION pos = m_Game_Group.GetHeadPosition();
		while (pos != NULL)
		{
			pleague = (NAME_TT_GAME_GROUP*)m_Game_Group.GetNext(pos);
			fwrite(pleague, sizeof(NAME_TT_GAME_GROUP), 1,p_file); 
		}
		fclose(p_file); 
	}

	NAME_TT_GAME  * pscore;
	strFile = strPath + _T("db\\")+_T("tt_score.joa");
	p_file = _wfopen(strFile, _T("wb")); 
	if(NULL != p_file)
	{ 
		size = m_Game.GetCount();
		fwrite(&size, sizeof(int), 1,p_file); 
		POSITION pos = m_Game.GetHeadPosition();
		while (pos != NULL)
		{
			pscore = (NAME_TT_GAME*)m_Game.GetNext(pos);
			fwrite(pscore, sizeof(NAME_TT_GAME), 1,p_file); 
		}
		fclose(p_file); 
	}
}