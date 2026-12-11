#include "StdAfx.h"
#include "CpmpanyList.h"
IMPLEMENT_SERIAL(CCpmpanyList,CObject,1)


CCpmpanyList::CCpmpanyList(void)
{
}


CCpmpanyList::~CCpmpanyList(void)
{
	COMPANYHEADER * ent;
	int cnt = m_arrAdd.GetSize();
	for(int i=0;i< cnt; i++)
	{
		cnt = (PCOMPANYHEADER)m_arrAdd.GetAt(i);
		delete cnt;
	}
	m_arrAdd.RemoveAll();
}
