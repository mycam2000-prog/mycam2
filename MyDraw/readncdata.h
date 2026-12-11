#ifndef __CReadNCData__
#define __CReadNCData__

#include "drawlinkarray.h"
//////////////////////////////////////////////////
class DRAW_EXPORT CReadNCData
{
public:
	CReadNCData();
	~CReadNCData() {};
	// mode = 0 이면 NC데이타를 그림으로 바꾼다.
	// mode = 1 이면 NC데이타를 가공 경로로 바꾼다.

protected:
  FILE * infile;
	char linbuf[1024];
	CString m_strCur,m_nSqc;
	int curGCode,oldGCode,m_DiaOff,m_NoGroup;
	double curX,curY,curZ,oldX,oldY,oldZ,curU,curV,oldU,oldV;
	double m_dx,m_dy;
	double arcI,arcJ,arcK,arcL,m_nNoRegist;
	double m_dFeed,m_add;
	BOOL m_bIsSave;   // x,y,z코드가 있으면 참
	BOOL m_bAbsolute,m_bExellon,m_bRegister;
	int m_iMode;
	BOOL m_bIsSkip;  // G40이면 다음 G00이 올때까지 Skip한다.
	BOOL m_bMill;
	int m_nFileType;
	BOOL m_bArcCenPt;
	CDrawLinkArray * m_pArray;
	int m_layer;
	CCl_Ele * m_pEle,* m_pOrg,* m_pTail;
	CCl_Group * m_pGrp;
public:
	CCl_Group * Load(LPCTSTR stFilename,CDrawLinkArray * pDrawArr,int lay,int mode,int nFileType,double z_pos = 50.);
	void Load2EMT(LPCTSTR stFilename,CDrawLinkArray * pDrawArr,int lay,int mode,int nFileType); 
protected:
	void ConvertCL2Element(BOOL bSkip = TRUE);
	BOOL GetGgroupCode();
	BOOL GetCoordi(wchar_t ch);
	CDraw * AddElement();  // mode = 0면 CurrentLayer에 1이면 0번 레이어에 저장한다.
	void ConvertNC2CL();

};

#endif __CReadNCData__
