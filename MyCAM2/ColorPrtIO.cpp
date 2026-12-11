// ColorPrtIO.cpp : 구현 파일입니다.
//
#pragma warning(disable 4996)

#include "stdafx.h"
#include "MyCAM2.h"
#include "ColorPrtIO.h"

#include "..\interface\vc\colors.h"

// CColorPrtIO

CColorPrtIO::CColorPrtIO()
{
}

CColorPrtIO::~CColorPrtIO()
{
}

// CColorPrtIO 멤버 함수
BOOL CColorPrtIO::FileOpen(LPCTSTR FileName,UINT * pColorNo)
{
	FILE * pStream;
	CString strPath,strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath +_T("mycam.pct");
	if( (pStream = _tfopen( strFile.GetBuffer(), _T("rb") )) == NULL )
	{
		FileSave(NULL,pColorNo);
		return FALSE;
	}
//	for(int i =0; i < MAX_COLOR; i++)
//	{
//		fread(&pColorNo[i], sizeof(UINT), 1, pStream);
//	}
	fread(pColorNo, sizeof(UINT), MAX_COLOR, pStream);
//	int no = pColorNo[2];
	fclose(pStream);
	return TRUE;
}

BOOL CColorPrtIO::FileSave(LPCTSTR FileName,UINT * pColorNo)
{
	FILE * pStream;
	CString strPath,strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("mycam.pct");
	if( (pStream = _tfopen( strFile.GetBuffer(), _T("wb") )) == NULL )
	{
		return FALSE;
	}
//	for(int i =0; i < MAX_COLOR; i++)
//	{
//		fwrite(&pColorNo[i], sizeof(UINT), 1,pStream);
//	}
		fwrite(pColorNo, sizeof(UINT), MAX_COLOR,pStream);
	fclose(pStream);
	int no = pColorNo[2];
	return TRUE;
}
