// DwgConvert.h
#pragma once
#include <windows.h>

#define WM_DWG_DONE  (WM_USER + 210)

struct DwgConvertResult
{
    wchar_t dxfPath[MAX_PATH];
    wchar_t fileName[MAX_PATH];
    BOOL    success;

    DwgConvertResult() : success(FALSE)
    {
        dxfPath[0]  = L'\0';
        fileName[0] = L'\0';
    }
};

void DwgStartConvert(const wchar_t* dwgPath, HWND hNotifyWnd);
void DwgWaitForConversion();

// Called by OnDwgDone -- takes ownership, caller must delete returned ptr
DwgConvertResult* DwgTakeResult();

// Progress dialog control (call from main thread only)
void DwgProgressStart(HWND hParent);
void DwgProgressStop();