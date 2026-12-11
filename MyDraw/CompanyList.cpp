#include "StdAfx.h"
#include "CompanyList.h"
#include "uni2ansi.h"

IMPLEMENT_SERIAL(CCompanyList,CObject,1)


CCompanyList::CCompanyList(void)
{
	m_arrAdd.RemoveAll();
	m_arrItem.RemoveAll();
//	ReadItem();
	ReadData();
}


CCompanyList::~CCompanyList(void)
{
	WriteData();
	COMPANYHEADER * ent;
	int cnt = m_arrAdd.GetSize();
	for(int i=0;i< cnt; i++)
	{
		ent = (PCOMPANYHEADER)m_arrAdd.GetAt(i);
		delete ent;
	}

	BUSINESS_TABLE * pbs,* pdel;
	cnt = m_arrBusiness.GetSize();
	for(int i=0;i< cnt; i++)
	{
		pbs = (BUSINESS_TABLE*)m_arrBusiness.GetAt(i);
/*		data = (BUSINESS_TABLE*)m_arrBusiness.GetAt(i);
		int cnt = GetRegidtSize(data);
		fwrite(&cnt, sizeof(int), 1,p_file); 
		while(data)
		{
			fwrite(data, sizeof(BUSINESS_TABLE), 1,p_file); 
			data = data->pNext;
		}
*/
		while(pbs)
		{
			pdel = pbs;
			pbs = pbs->pNext;
			pdel->pNext = NULL;
			delete pdel;
		}
	}

	m_arrAdd.RemoveAll();
	m_arrBusiness.RemoveAll();
}

PCOMPANYHEADER CCompanyList::Add(PCOMPANYHEADER data)
{
	if(data == NULL)
	{
		data = new COMPANYHEADER;
		memset(data,0,sizeof(COMPANYHEADER));
		int cnt = m_arrAdd.GetSize();
		data->ID = cnt+1;
	}
	m_arrAdd.Add(data);
	return data;
}

void CCompanyList::AddBusiness(BUSINESS_TABLE * pdata)
{
	BUSINESS_TABLE *pAdd, * pcmp;
	if(pdata == NULL)
	{
		pAdd = new BUSINESS_TABLE;
		memset(pdata,0,sizeof(BUSINESS_TABLE));
	}
	else
	{
		pAdd = new BUSINESS_TABLE;
		memcpy(pAdd,pdata,sizeof(BUSINESS_TABLE));
	}

	int size = m_arrBusiness.GetSize();
	int ncmp = -1;
	for(int i=0; i < size; i++)
	{
		pcmp = (BUSINESS_TABLE*)m_arrBusiness.GetAt(i);
		ncmp = memcmp(&pdata->notax,&pcmp->notax,sizeof(NO_TAX));
		if(ncmp == 0)
			break;
	}
	if(ncmp == 0)  // 추가
	{
		while(pcmp->pNext)
		{
			if(Sort(pAdd,pcmp->pNext))
			{
				pAdd->pNext = pcmp->pNext;
				pcmp->pNext = pAdd;
				break;
			}
			else
			{
				pcmp = pcmp->pNext;
			}
		}
		pcmp->pNext = pAdd;
	}
	else  // 새로운 업체에 추가
	{
		m_arrBusiness.Add(pAdd);
	}
}

BOOL CCompanyList::Sort(BUSINESS_TABLE * p1st,BUSINESS_TABLE * p2nd,int mode)
{
	BOOL rt = FALSE;
	if(p1st->Year <= p2nd->Year)
	{
		if(p1st->Month < p2nd->Month)
		{
			rt = TRUE;
		}
		else if(p1st->Month == p2nd->Month)
		{
			if(p1st->Day < p2nd->Day)
			{
				rt = TRUE;
			}
		}
	}
	return rt;
}
void CCompanyList::ReadItem()
{
	BOOL ok = TRUE;
	CString strPath,strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("db\\")+_T("myitem.txt");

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
}
END_CATCH
  
	CFile file(strFile, CFile::modeRead);

	int len = (int)file.GetLength();
	char *buf = new char[len+1];
	file.Read(buf, len);
	CString strbuf(buf, len);
	CString	str;
	file.Close();
	char * ptr;
	char * context = NULL;
	char separator = '\n';

	ptr = strtok_s(buf, &separator,&context);
  while(ptr != NULL )
	{
      TRACE( "%s\n" , ptr);
			str.Format(_T("%s"),ptr);
			m_arrItem.Add(str);
			ptr = strtok_s(NULL, &separator,&context);
  }
	delete [] buf;
}
void CCompanyList::ReadData()
{
	BOOL ok = TRUE;
	CString strPath,strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("db\\")+_T("mycpy.cmp");

	memset(&m_MyCmp,0,sizeof(COMPANYHEADER)); // 울회사 최기화

	char * z  = StringToChar(strFile);
	FILE *p_file = fopen(z, "rb"); 
	int size = 0;
	COMPANYHEADER  * pdata;
	if(NULL != p_file)
	{ 
		fread(&m_MyCmp, sizeof(COMPANYHEADER), 1,p_file);
		fread(&size, sizeof(int), 1,p_file); 
		for(int i=0;i<size;i++)
		{
			pdata = new COMPANYHEADER;
			memset(pdata,0,sizeof(COMPANYHEADER));
			fread(pdata, sizeof(COMPANYHEADER), 1,p_file);
			m_arrAdd.Add(pdata);
		}
		fclose(p_file); 
	} 
	delete z;

	strFile = strPath + _T("db\\")+_T("my2016.myd");
	z  = StringToChar(strFile);
	p_file = fopen(z, "rb"); 
	if(NULL != p_file)
	{ 
		BUSINESS_TABLE  * pbuss,* phead,* ptail;
		int size,cnt;
		fread(&size, sizeof(int), 1,p_file); 
TRACE(_T("CCompanyList::ReadData() = 회사 cnt = %d\n"),size);
		for(int i=0;i<size;i++)
		{
			fread(&cnt, sizeof(int), 1,p_file); 
TRACE(_T("CCompanyList::ReadData() = No %d cnt = %d\n"),i,cnt);
			phead = new BUSINESS_TABLE;
			memset(phead,0,sizeof(BUSINESS_TABLE));
			fread(phead, sizeof(BUSINESS_TABLE), 1,p_file);
			phead->pNext = NULL;
			m_arrBusiness.Add(phead);
			for(int i=1; i < cnt; i++)
			{
				pbuss = new BUSINESS_TABLE;
				memset(pbuss,0,sizeof(BUSINESS_TABLE));
				fread(pbuss, sizeof(BUSINESS_TABLE), 1,p_file);
				pbuss->pNext = NULL;
				ptail = phead;
				while(ptail->pNext)
				{
					ptail = ptail->pNext;
				}
				ptail->pNext = pbuss;
			}
		}
		fclose(p_file); 
	} 
	else
	{
		BUSINESS_TABLE  * pbuss;
		for(int i=0;i<size;i++)
		{
			pdata = (COMPANYHEADER*)m_arrAdd.GetAt(i);
			pbuss = new BUSINESS_TABLE;
			memset(pbuss,0,sizeof(BUSINESS_TABLE));
			memcpy(&pbuss->notax,&pdata->notax,sizeof(NO_TAX));
			m_arrBusiness.Add(pbuss);
		}
	}
	delete z;
}

void CCompanyList::WriteData()
{
	BOOL ok = TRUE;
	CString strPath,strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("db\\")+_T("mycpy.cmp");

	char * z  = StringToChar(strFile);
	FILE *p_file = fopen(z, "wb"); 
	if(NULL != p_file)
	{ 
		fwrite(&m_MyCmp, sizeof(COMPANYHEADER), 1,p_file);
		int size = m_arrAdd.GetSize();
		fwrite(&size, sizeof(int), 1,p_file); 
		COMPANYHEADER  * data;
		for(int i=0;i<size;i++)
		{
			data = (PCOMPANYHEADER)m_arrAdd.GetAt(i);
			fwrite(data, sizeof(COMPANYHEADER), 1,p_file); 
		}
		fclose(p_file); 
	} 
	delete z;

	strFile = strPath + _T("db\\")+_T("my2016.myd");
	z  = StringToChar(strFile);
	p_file = fopen(z, "wb"); 
	if(NULL != p_file)
	{ 
		int size = m_arrAdd.GetSize();
		fwrite(&size, sizeof(int), 1,p_file); 
TRACE(_T("CCompanyList::WrieData() = 회사 cnt = %d\n"),size);
		BUSINESS_TABLE  * pdata;
		int cnt;
		for(int i=0;i<size;i++)
		{
			pdata = (BUSINESS_TABLE*)m_arrBusiness.GetAt(i);
			cnt = GetRegidtSize(pdata,0);

			fwrite(&cnt, sizeof(int), 1,p_file); 
TRACE(_T("CCompanyList::WrieData() = No %d cnt = %d\n"),i,cnt);
			for(int j=0; j < cnt; j++)
			{
				fwrite(pdata, sizeof(BUSINESS_TABLE), 1,p_file); 
				pdata = pdata->pNext;
			}
		}
		fclose(p_file); 
	} 
	delete z;


}

void CCompanyList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
	}
	else
	{	// loading code
	}
}

CString CCompanyList::GetNameCompany(int i)
{
	CString str;
	COMPANYHEADER  * data;
	data = (PCOMPANYHEADER)m_arrAdd.GetAt(i);
	str = data->name_cpm;
	return str;
}

COMPANYHEADER *  CCompanyList::GetCompanyData(int i)
{
	if(m_arrAdd.GetSize() == 0)
		return NULL;
	COMPANYHEADER  * data;
	data = (PCOMPANYHEADER)m_arrAdd.GetAt(i);
	return data;
}

BUSINESS_TABLE* CCompanyList::GetBusinessSize(NO_TAX * pNoTax)
{
	int cnt = m_arrBusiness.GetSize();
	BUSINESS_TABLE  * data;
	data = NULL;
	for(int i=0;i<cnt;i++)
	{
		data = (BUSINESS_TABLE*)m_arrBusiness.GetAt(i);
		if(memcmp(&data->notax,pNoTax,sizeof(NO_TAX)) == 0)
			return data;
	}
	return NULL;
}

BUSINESS_TABLE * CCompanyList::GetAtBusiness(NO_TAX * pNoTax,int cnt,unsigned short month)
{
	int no = 0;
	int size = m_arrBusiness.GetSize();
	BUSINESS_TABLE * pdata;
	for(int i=0; i < size; i++)
	{
		pdata = (BUSINESS_TABLE*)m_arrBusiness.GetAt(i);
		if(memcmp(&pdata->notax,pNoTax,sizeof(NO_TAX)) == 0)
		{
			while(pdata)
			{
				if((no == cnt) && (pdata->Month == month))
					return pdata;
				if(pdata->Month == month)
					no++;
				pdata = pdata->pNext;
			}
		}
	}
	return NULL;
}

double CCompanyList::GetRegidtTotal(BUSINESS_TABLE* pHead,unsigned short month)
{
	double tot = 0;
	BUSINESS_TABLE  * data;
	data = pHead;
	data = data->pNext;
	while(data)
	{
		if(data->Month == month)
			tot += data->mny_total;
		data = data->pNext;
	}
	return tot;
}

int CCompanyList::GetRegidtSize(BUSINESS_TABLE* pHead,unsigned short month)
{
	int rt=0;
	BUSINESS_TABLE  * data;
	data = pHead;
	while(data)
	{
		if((data->Month == month) || (month == 0))
			rt++;
		data = data->pNext;
	}
	return rt;
}

BUSINESS_TABLE * CCompanyList::GetAtRegist(BUSINESS_TABLE* pHead,int no)
{
	int rt=0;
	BUSINESS_TABLE  * data;
	data = pHead;
	for(int i=0; i < no; i++)
	{
		data = data->pNext;
	}
	return data;
}

void CCompanyList::RemoveAtBuss(NO_TAX * pNoTax,int cnt)
{
	int no = 0;
	int size = m_arrBusiness.GetSize();
	BUSINESS_TABLE * pdata,* ppre;
	cnt++;
	for(int i=0; i < size; i++)
	{
		pdata = (BUSINESS_TABLE*)m_arrBusiness.GetAt(i);
		if(memcmp(&pdata->notax,pNoTax,sizeof(NO_TAX)) == 0)
		{
			BUSINESS_TABLE * pdel;
			ppre = GetAtRegist(pdata,cnt-1);
			pdel = ppre->pNext;
			ppre->pNext = ppre->pNext->pNext;
			pdel->pNext = NULL;
			delete pdel;
			return;
		}
	}
	return;
}
