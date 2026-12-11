// MachineArray.cpp: implementation of the CMachineArray class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MachineArray.h"

#include "DNCComm.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMachineArray::CMachineArray()
{
	TRACE("sizeof(m_pPortMap) = %d\n", sizeof(m_pPortMap));
	::ZeroMemory(m_pPortMap, sizeof(m_pPortMap));
}

CMachineArray::~CMachineArray()
{
	for (int i = 0; i < GetSize(); i++)
	{
//		GetAt(i)->DestroyWindow();
		delete GetAt(i);
	}
}

BOOL CMachineArray::Initialize(CWnd* pParent)
{
	ASSERT_VALID(pParent);
	HWND hwnd = pParent->GetSafeHwnd();
	int nPort = 1;	
	try
	{
			CWinApp *pApp = AfxGetApp();
		int nNo = pApp->GetProfileInt(_T("Settings"), _T("Max Machine No"), 12);
//		for (int i = 1; i <= sizeof(m_pPortMap); i++)
		for (int i = 1; i <= nNo; i++)
		{
			if(nPort < MAX_PORTS)
			{
				CDNCComm* pComm = new CDNCComm();
				if (pComm->InitPort(i,hwnd))
				{
					Add(pComm);
					m_pPortMap[nPort] = pComm;
					TRACE("MachineArray::Initialize Port[%d] Finded\n",nPort);
					nPort++;
				}
				else
				{
	//				pComm->DestroyWindow();
					delete pComm;
				}
			}
		}
	}
	catch (CException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}
#ifdef _DEBUG
	TRACE("Port Map\n");
	for (int i = 1; i <= MAX_PORTS; i++)
	{
		TRACE("port=%2d pComm=%p\n", i, m_pPortMap[i]);
	}
#endif
	return TRUE;
}
