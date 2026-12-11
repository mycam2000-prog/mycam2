// PostProcessor.h: interface for the PostProcessor class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_POSTPROCESSOR_H__B578A014_820E_47AC_8F03_C5147C9090B9__INCLUDED_)
#define AFX_POSTPROCESSOR_H__B578A014_820E_47AC_8F03_C5147C9090B9__INCLUDED_
#pragma once
#include <map>
#include "createwire.h"
#include "../mydraw/WireSetInfor.h"
#include "toolmodify.h"

// 이번 한 번의 CMD 처리 동안만 쓰는 상태 (호출 간 유지 상태는 멤버로 남긴다)
struct PostCtx {
    int      nNo;
    CDPoint  pt;
    int      GCodeCur;
    BOOL     bIsModal;
    CCl_Ele* pClEle;
    BOOL     bApp;
    CString  strPre;
    CString  CMD;

    double   NcReal;
    double   dUX, dUY;
    CString& strNC;      // PS/LF 등이 직접 수정하므로 참조
    CString  strReal;
    bool     handled;    // 맵 핸들러가 처리했으면 true

    PostCtx(CString& nc)
        : strNC(nc), NcReal(-999999.), dUX(0.), dUY(0.), handled(false) {}
};


// 옮긴 핸들러들 (처음엔 몇 개만, 점차 늘림)

class CWirePostListSetup;
class WIRE_EXPORT CPostProcessor : public CCl_Multi_Select  
{
public:
	CPostProcessor(int mode);
	virtual ~CPostProcessor();
	typedef void (CPostProcessor::*CmdFn)(PostCtx& ctx);


private:
	std::map<CString, CmdFn> m_cmdMap; // 멤버로 이동

	CString m_strNULL;
	CString m_postfile;
//	CString m_strInit[NOPRECMT+1];
	int m_noPcbTool;
	int m_nMachType;
	bool m_b4Axis,m_bSqcOn;
	double m_orgX,m_orgY;
	BOOL m_bWindow;
protected:
	CString m_strWrite;
	CDPoint m_ptOld, m_pt4Old,m_ptHome;
	CCl_Ele  * m_pClOld;
  CCl_Group * m_pGrpCur;
	FILE * m_file;
	CString m_strDecimal;
	int m_nCutGrpNo,m_nCutCLNo;
	unsigned int m_numberSqc;
	CWirePostListSetup * postdlg;
	double m_dDistWork,m_dDistUpper,m_dDistLower,m_lng_V,m_lng_U;
	double m_z1,m_z2,m_z5;
  int m_noSqc,m_DirTaper;
	BOOL m_bLockFound,m_bRvsCut,m_bRestCut,m_bDiaCom,m_bCorelesscut;
	int m_nAgieSplit;  // 아지포맷에서 Append에 :문자를 삽입한다.
	int m_noMach;  // 기계설정
	CClLinkList * m_pList;
	CDPoint m_pt1st;
	double m_GCodeOld,m_nDiaComOld,m_nEDMOld,m_nOffsetOld,m_dFeedOld,m_TaperAngOld;

public:
	CClLinkList * GetCurrentList(){return m_pList;}
	void PostExec();
	BOOL SetMachine(HWND hwnd,CString szMachName);
	void WriteKMT(int machtype,CString filename);
	void OnLButtonDown(UINT nFlags, CPoint point);
//	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void InitCmdMap();



	void InitMsg();
	void OnZ1(PostCtx& c);
	void OnZ2(PostCtx& c);
	void OnZ5(PostCtx& c);
	void OnMessage(PostCtx& c);
	void On_2Axis_X(PostCtx& c);
	void On_2Axis_I(PostCtx& c);
	void On_ShortWorkPiece(PostCtx& c); //작은 형상 수
	void On_TotalLength(PostCtx& c); //총 길이
	void On_RemainLength(PostCtx& c);//작은 형상 뺀 길이


protected:
// 
	void Write_NC_Drill_File(CString filename);
	void Write_NC_File(CString filename);
	void Write_NC_Charmill_CMD(CString filename);
	void WriteDrillCut();
	void WriteHead(CClLinkList * pList);
	void WriteTail(CClLinkList * pList,CPtrArray * pArray,BOOL bOldAxis,int nThreadType);
	void WriteMoveNextPosition(int no,BOOL b4Axis,CDPoint ptNext,CCl_Ele *  pEle,bool bReturnHome);
	void WriteNextPosition(int curCut,int fincut);
	CString ConvertAgieFormat(CString strPre, CString strformat,double coordi);
	void WriteRapidPosition(CCl_Ele * ptNext,CPtrArray * pArr,BOOL b4Axis,BOOL bFirst);
	CString IncreaseFileName(CString strFile);
	void WriteCommon(int machtype = 0);
	void WriteCharMill();
	void WriteDrill_PCB();
	int GetPcbDrillToolNo(){return m_noPcbTool;}
	CString ConvertPost(int nNo, CString str1stEle,CString str2ndEle,CDPoint pt, int GCodeCur, BOOL bIsModal, CCl_Ele * pClEle,BOOL bApp,short int nStart=0,short int nEnd=20);
	void WriteCL2NC(short int axis, CCl_Ele * pEle, double Taperang,BOOL bApp=FALSE);
	void WriteFile(CString cmtOrg, CString num2str, BOOL bApp = FALSE,BOOL bSpace = TRUE,BOOL bRapid = FALSE);
	void ConvertGeo2CL(int noCut);
	void WriteHeadandCompasation(CClLinkList * pList);
	void WriteNoCut(CCl_Group * pGrp,CPtrArray * pArray,int nos,int norpt);
	void LineArcSplit33(int nMode, CDPoint ptOld, CDPoint pt4Old, CCl_Ele * pEle, double dTol);
	void LineArcSplit31(int nMode, CDPoint ptOld, CDPoint pt4Old, CCl_Ele * pEle, double dTol);
	void LineArcSplit13(int nMode, CDPoint ptOld, CDPoint pt4Old, CCl_Ele * pEle, double dTol);
	void PLine2PLineSplit44(int nMode, CDPoint ptOld, CDPoint pt4Old, CCl_Ele * pEle, double dTol);
	void CorelessCut();
	void SplitPunchCode(CCl_Group * pGrp);
};


#endif // !defined(AFX_POSTPROCESSOR_H__B578A014_820E_47AC_8F03_C5147C9090B9__INCLUDED_)
