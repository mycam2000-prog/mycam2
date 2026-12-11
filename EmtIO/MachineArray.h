// MachineArray.h: interface for the CMachineArray class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MACHINEARRAY_H__7462EC15_9762_11D3_B2FD_00001CD3E917__INCLUDED_)
#define AFX_MACHINEARRAY_H__7462EC15_9762_11D3_B2FD_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MAX_PORTS 34

class CDNCComm;

class CMachineArray : public CTypedPtrArray<CPtrArray, CDNCComm*>
{
public:
	CMachineArray();
	virtual ~CMachineArray();
	BOOL Initialize(CWnd* pParent);
	CDNCComm* GetComm(int nPort)
	{
		ASSERT(1 <= nPort && nPort <= MAX_PORTS);
		return m_pPortMap[nPort];
	}
private:
	CDNCComm* m_pPortMap[MAX_PORTS+1]; // Port number to CDNCComm* mapping
};

#endif // !defined(AFX_MACHINEARRAY_H__7462EC15_9762_11D3_B2FD_00001CD3E917__INCLUDED_)
