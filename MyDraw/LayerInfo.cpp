// LayerInfo.cpp: implementation of the CLayerInfo class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "LayerInfo.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLayerInfo::CLayerInfo()
{
	m_name = _T("이름 없음");
	m_bOn = TRUE;
}

CLayerInfo::~CLayerInfo()
{

}


////////////////////////////////////
void CLayerInfoPtrList::operator =(CLayerInfoPtrList& list)
{
	// empty the list
	RemoveAll();
	
	// copy the elements
	POSITION pos = list.GetHeadPosition();
	while (pos != NULL)
	{
		CLayerInfo* pInfo = list.GetNext(pos);
		AddTail(pInfo);
	}
}

void CLayerInfoPtrList::DeleteContents()
{
	while (!IsEmpty())
	{
		delete RemoveHead();
	}
}


BOOL CLayerInfoPtrList::SetLayerOn(CLayerInfoPtrList& list, int i)
{
	// copy the elements
	POSITION pos = list.GetHeadPosition();
	int size = GetCount();
	if(i > size)
		return FALSE;
	CLayerInfo* pInfo;
	for(int j = 0; j < (i+1); j++)
		pInfo = list.GetNext(pos);
	pInfo->SetOn(TRUE);
	return TRUE;
}

BOOL CLayerInfoPtrList::SetDrawCLOnOff(CLayerInfoPtrList& list, int i,BOOL bDraw)
{
	// copy the elements
	POSITION pos = list.GetHeadPosition();
	int size = GetCount();
	if(i > size)
		return FALSE;
	CLayerInfo* pInfo;
	for(int j = 0; j < (i+1); j++)
		pInfo = list.GetNext(pos);
	pInfo->SetOnCL(bDraw);
	return TRUE;
}