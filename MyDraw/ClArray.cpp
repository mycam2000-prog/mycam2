#include "StdAfx.h"

#include "ClArray.h"
#include "ClLinkList.h"
#include "Cl_Group.h"
#include "Cl_Ele.h"

IMPLEMENT_SERIAL(CClArray,CObject,1)
CClArray::CClArray(void)
{
	m_pHeadLinkList = NULL;

	FILE * in;
	CString strPath;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strPath = strPath + _T("offset.dat");
//	char * ch = StringToChar(strPath);
	if((in = fopen((LPSTR)(LPCTSTR)strPath,"rb")) == NULL)
	{
		 m_offset_arr = new double[NO_MAX_OFFSET];
		 memcpy(m_offset_arr,0,sizeof(double)*NO_MAX_OFFSET);
		double off = 0.;
//		for(int i =0; i < NO_MAX_OFFSET; i++)
//		{
//			m_offset_arr[i] = 0;
//		}
	}
	else
	{
		 m_offset_arr = new double[NO_MAX_OFFSET];
		fread(m_offset_arr, sizeof(double[NO_MAX_OFFSET] ), 1, in);
	  fclose(in);
	}


}


CClArray::~CClArray(void)
{
//	if(m_pHeadLinkList)
//		delete m_pHeadLinkList;
		CClLinkList * pCl;
		while(m_pHeadLinkList)
		{
			pCl = m_pHeadLinkList;
			m_pHeadLinkList = m_pHeadLinkList->m_pNext;
			pCl->m_pNext = pCl->m_pPre = NULL;
			delete pCl;
		}
	delete [] m_offset_arr;

}

void CClArray::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		UINT size;
		size = GetSize();
		ar << size;
		CClLinkList * pCl = m_pHeadLinkList;		
		while(pCl)
		{
			pCl->Serialize(ar);
			pCl = pCl->m_pNext;
		}
	}
	else
	{	// loading code
		UINT size;
		ar >> size;
		for(UINT i = 0 ; i < size ; i++)	
		{
			CClLinkList * pCl;
			pCl = new CClLinkList();
			pCl->Serialize(ar);
			Add(pCl);
		}
	}
}

void CClArray::RemoveAll()
{
		CClLinkList * pTemp;
		pTemp = m_pHeadLinkList;
		while(pTemp->m_pNext)
		{
			pTemp->RemoveAll();
			pTemp = pTemp->m_pNext;
		}
}

BOOL CClArray::Add(CClLinkList * pLink)
{
	if(m_pHeadLinkList == NULL)
	{
		m_pHeadLinkList = pLink;
		m_pHeadLinkList->m_pPre = NULL;
	}
	else
	{
		CClLinkList * pTemp;
		pTemp = m_pHeadLinkList;
		while(pTemp->m_pNext)
			pTemp = pTemp->m_pNext;

		pLink->m_pPre = pTemp;
		pTemp->m_pNext = pLink;
	}
	return TRUE;
}

CClLinkList * CClArray::GetAt(UINT cnt)
{
	unsigned int i = 0;
	CClLinkList * pEle = m_pHeadLinkList;
	BOOL Flag = FALSE;
	while(pEle)
	{
		if(i++ == cnt)
		{
			Flag = TRUE;
			break;
		}
		pEle = pEle->m_pNext;
	}
	
	if(Flag == FALSE) pEle = NULL;
	
	return pEle;
}


UINT CClArray::GetSize()
{
	CClLinkList * pEle = m_pHeadLinkList;
	unsigned int i = 0;
	while(pEle)
	{
		i++;
		pEle = pEle->m_pNext;	
	}
  return i;
}


BOOL CClArray::RemoveAt(unsigned int cnt)
{
	CClLinkList * pG = GetAt(cnt);
	return RemoveAt(pG);
}
BOOL CClArray::RemoveAt(CClLinkList * pCl)
{
	CClLinkList * pPre;
	
	if(pCl == NULL) 
		return FALSE;
	
	pPre = pCl->m_pPre;
	
	if(pPre == NULL)
		m_pHeadLinkList = m_pHeadLinkList->m_pNext;
	else
		pPre->m_pNext = pCl->m_pNext ;
	
	pCl->m_pNext = NULL;
	delete pCl;

	pCl = NULL;

	return TRUE;
}

CClLinkList * CClArray::GetAt(int n)
{
	int i = 0;
	CClLinkList * pGroup = m_pHeadLinkList;
	BOOL Flag = FALSE;
	while(pGroup!=NULL)
	{
		if(i++ == n)
		{
			Flag = TRUE;
			break;
		}
		pGroup = pGroup->m_pNext;
	}
	
	if(Flag == FALSE) pGroup = NULL;
	
	return pGroup;
}

CClLinkList * CClArray::FindItem(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp)
{
	CString temp;
	CClLinkList * pLink,* pLinkSel;
	CCl_Group * pCl;
	CCl_Ele * pEle;
	CDPoint ptTemp;
	double oldtol = 9999.;
	double tol = 1e7;
	TRACE("Array Size = %d\n",GetSize());
	noGrp = 0;
	pLinkSel = NULL;
	pLink = m_pHeadLinkList->m_pNext;
	while(pLink)
	{
		if(pLink->IsDraw())
		{
			pCl = pLink->GetAt(0);
			while(pCl)
			{
				pEle = pCl->FindItem(SnapM,ItemM,pView,point,ptPick,tol,pEleFind);
				if(pEle)
				{
					if(tol == 1)
					{
						pLinkSel = pLink;
						pGroup[noGrp] = pCl;
						pEleFind[noGrp] = pEle;
						noGrp++;
						if(noGrp == NO_SEL_MAX)
							return pLinkSel;
					}
/*					else if(tol < oldtol)
					{
						*pGroup = pCl;
						*pEleFind = pEle;
						oldtol = tol;
						ptTemp = ptPick;
					}
*/
				}
				pCl = pCl->m_pNext;
			}
		}
		pLink = pLink->m_pNext;
	}
	return pLinkSel;
}