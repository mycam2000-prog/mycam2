#include "StdAfx.h"
#include "CustomDataRecoveryHandle.h"


CCustomDataRecoveryHandle::CCustomDataRecoveryHandle(void)
{
}


CCustomDataRecoveryHandle::~CCustomDataRecoveryHandle(void)
{
}
CDataRecoveryHandler *CRestartDemoApp::GetDataRecoveryHandler()
{
 static BOOL bTriedOnce = FALSE;
 
 // Since the application restart and application recovery are supported only on Windows
 // Vista and above, we don't need a recovery handler on Windows versions less than Vista.
 if (afxGlobalData.bIsWindowsVista &&
  (SupportsRestartManager() || SupportsApplicationRecovery()))
 {
  if (!bTriedOnce && m_pDataRecoveryHandler == NULL)
  {
   m_pDataRecoveryHandler = 
     new CCustomDataRecoveryHandler(
      m_dwRestartManagerSupportFlags, m_nAutosaveInterval);
   if (!m_pDataRecoveryHandler->Initialize())
   {
    delete m_pDataRecoveryHandler;
    m_pDataRecoveryHandler = NULL;
   }
  }
 }
 
 bTriedOnce = TRUE;
 return m_pDataRecoveryHandler;
}