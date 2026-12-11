#include "StdAfx.h"
#include "OldData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
IMPLEMENT_SERIAL(COldData,CObject,1)

COldData::COldData(void)
{
}


COldData::~COldData(void)
{
}

void COldData::Serialize(CArchive& ar)
{
	if(ar.IsStoring())
	{//  데이타를 저장한다.
	}
	else
	{//  데이타를 읽어온다.
		int cnt;
		ar >> cnt;
	}
}