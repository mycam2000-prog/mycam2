#ifndef __GLOBAL__
#define __GLOBAL__

#pragma once

extern "C" __declspec(dllexport) HINSTANCE g_hInstance;
extern "C" __declspec(dllexport) BOOL g_bClArror;  // 1=가공 경로 화살표 그리기
extern "C" __declspec(dllexport) unsigned short g_iSizeClArror;  // 1=가공 경로 화살표 그리기

#endif __GLOBAL__
