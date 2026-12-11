#ifndef __DLL_H__
#define __DLL_H__
//dll.h


#include "elitee.h"


extern "C"  __declspec(dllexport) BOOL __stdcall GA_FindOpenSenselock(PELE_DEVICE_CONTEXT pDevCtx);
extern "C"  __declspec(dllexport) BOOL __stdcall GA_CloseSenselock(PELE_DEVICE_CONTEXT pDevCtx);

extern "C"  __declspec(dllexport) BOOL __stdcall GA_GetSerialNum(PELE_DEVICE_CONTEXT pDevCtx,char sn[8]);



// 읽기전용 값
extern "C"  __declspec(dllexport) BOOL __stdcall GA_GetCompanyID(PELE_DEVICE_CONTEXT pDevCtx, char cid[16]);


extern "C"  __declspec(dllexport) BOOL __stdcall GA_SetProductID(PELE_DEVICE_CONTEXT pDevCtx, char pid[16], char wpr[8]);
extern "C"  __declspec(dllexport) BOOL __stdcall GA_GetProductID(PELE_DEVICE_CONTEXT pDevCtx, char pid[16], char rpr[8]);

extern "C"  __declspec(dllexport) BOOL __stdcall GA_InitUserData(PELE_DEVICE_CONTEXT pDevCtx , char wpr[8]);
extern "C"  __declspec(dllexport) BOOL __stdcall GA_SetUserData(PELE_DEVICE_CONTEXT pDevCtx, char ud[64] , char wpr[8]);
extern "C"  __declspec(dllexport) BOOL __stdcall GA_GetUserData(PELE_DEVICE_CONTEXT pDevCtx, char ud[64] , char rpr[8]);



extern "C"  __declspec(dllexport) BOOL __stdcall GA_plusf(PELE_DEVICE_CONTEXT pDevCtx, float p01, float p02, float *p_result);
extern "C"  __declspec(dllexport) BOOL __stdcall GA_multiplef(PELE_DEVICE_CONTEXT pDevCtx, float p01, float p02, float *p_result);


extern "C"  __declspec(dllexport) BOOL __stdcall  
 GA_SetMaxCount(PELE_DEVICE_CONTEXT pDevCtx, char mc[8] , char wpr[8]);

extern "C"  __declspec(dllexport) BOOL __stdcall 
  GA_GetMaxCount(PELE_DEVICE_CONTEXT pDevCtx, char mc[8] , char rpr[8]);

#endif //__DLL_H__