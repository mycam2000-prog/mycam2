#ifndef __NC2EMT__
#define __NC2EMT__

#include "drawlinkarray.h"
//////////////////////////////////////////////////
class DRAW_EXPORT CNC2EMT
{
public:
	CNC2EMT();
	~CNC2EMT() {};
	// mode = 0 이면 NC데이타를 그림으로 바꾼다.
	// mode = 1 이면 NC데이타를 가공 경로로 바꾼다.

protected:
  FILE * infile;
	char linbuf[1024];
	CString m_strCur;
	int curGCode,oldGCode,m_DiaOff;
	double curX,curY,curZ,oldX,oldY,oldZ;
	double arcI,arcJ;
	double dFeed;
	BOOL m_bIsSave;   // x,y,z코드가 있으면 참
	BOOL m_bAbsolute,m_bExellon;
	int m_iMode;
	BOOL m_bIsSkip;  // G40이면 다음 G00이 올때까지 Skip한다.
	BOOL m_bMill;
	int m_nFileType;
	BOOL m_bArcCenPt;
	CDrawLinkArray * m_pArray;
	int m_layer;
	CCl_Ele * m_pEle;
	CCl_Group * m_pGrp;
public:
	void Load(LPCTSTR stFilename,CDrawLinkArray * pDrawArr,int lay,int mode,int nFileType);
protected:
	void ConvertCL2Element(BOOL bSkip = TRUE);
	BOOL GetGgroupCode();
	BOOL GetCoordi(wchar_t ch);
	void AddElement();  // mode = 0면 CurrentLayer에 1이면 0번 레이어에 저장한다.
	void ConvertNC2CL();

};

#endif __NC2EMT__
