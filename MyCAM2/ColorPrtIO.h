#pragma once

// CColorPrtIO 명령 대상입니다.

class CColorPrtIO
{
public:
	CColorPrtIO();
	virtual ~CColorPrtIO();

	BOOL FileOpen(LPCTSTR FileName,UINT * pColorNo);
	BOOL FileSave(LPCTSTR FileName,UINT * pColorNo);
};


