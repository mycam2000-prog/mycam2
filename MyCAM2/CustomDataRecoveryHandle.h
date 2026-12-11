#pragma once
#include "afxdatarecovery.h"
class CCustomDataRecoveryHandle :
	public CDataRecoveryHandler
{
public:
 CCustomDataRecoveryHandle(
  _In_ DWORD dwRestartManagerSupportFlags,
  _In_ int nAutosaveInterval);
	virtual ~CCustomDataRecoveryHandle(void);
};

