#pragma once
#include "afx.h"

#include "Draw.h"
#include "..\\Interface\\vc\\globalarr.h"

//#define NO_SEL_PUNCH_MAX 100

#define MAXSTRHEAD 21
#define MAXARRAYHEAD 200
#define MAXARRAYHEAD_SUB 5
#define MAX_TOL_CL 10

class CDrawLinkProperty;
class CCl_Group;
class CCl_Ele;
class CDPoint;
class CMyText;
class DRAW_EXPORT CClLinkList :	public CObject
{
public:
	CClLinkList(void);
	virtual ~CClLinkList(void);

	CClLinkList * m_pNext,* m_pPre;
	CPtrArray * m_pArrRapidPoint;
	REALRECT m_Rect;
	CCl_Ele * m_pSimulate,* m_pTail;
public:
	double m_offValue[MAXARRAYHEAD][MAXARRAYHEAD_SUB];
private:
	CCl_Group * m_pHeadCl,* m_pTailCl;
	CString m_NameGroup;
	CString m_strHead[MAXSTRHEAD];
	double m_dScale;
	GLuint m_ngenList;
	// Origin-point label geometry, built once on first render and reused
	CMyText * m_pOriginText;

	BOOL m_bIsDraw,m_bSplit;
	CDPoint m_ptLinkStart;
	CDPoint m_ptOrigin;//사용안함

	double m_dGuideAbove,m_dGuideBelow,m_dMatrial,m_dTol;
	double m_dWireDia,m_dClerance,m_dProductThick,m_TaperHt;

public:
///////////////////////
////Waterjet
///////////////////////
	void RedefineOldVer();
	BOOL PopGroup_Arrange(CClLinkList * pLink);
	BOOL PushGroup_Arrange(CClLinkList * pLink);
	int GetWaterTotalAmount();
	void SetWaterTotalAmount(int no);
	int GetWaterAmount();
	void SetWaterAmount(int no);
	void IncreaseWaterAmount();
	void DecreaseWaterAmount();
	void SetNameLink(CString sName){m_NameGroup = sName;};
	CString GetNameLink(){return m_NameGroup;};
	void WriteBitmap(VIEW * pView, CDC * pDC, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	BOOL AddList(CPtrList * pList);
	void ChangeProperty();
	BOOL ChangeSequence();
	CCl_Group * CheckBlanking();
	BOOL CheckBlank_Include_Grp(CCl_Group * pGrpTar);
	void GetLargeAndBlanking(double doff);
	int DisplaySub(int no,VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void ReGenerate(VIEW * pView);
	void Remove_CallList();
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotHidden(HDC hdc, HGLRC hRC,VIEW * pView,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	GLuint GetNoGenList(){return m_ngenList;}
///////////////////////
	REALRECT * GetRect(){return &m_Rect;}
	CCl_Group * GetHead(){return m_pHeadCl;}
	CCl_Group * GetTail(){return m_pTailCl;}
	void SetCheckTail();
	void SetRepleaceRapidData(CCl_Ele * pData); 
	void SetRepleaceRapidData(CCl_Ele * pData,CCl_Group * pFirst,CCl_Group * pEnd,CDPoint * ptStart); 
	CPtrArray * GetArrayRapid(){return m_pArrRapidPoint;}
	void RemoveRapidAll();


	BOOL Add(CCl_Group * pGrp,int mode = AUTOCUT_SQC);
	BOOL AddLinkList(CClLinkList * pList);
	BOOL AddHead(CCl_Group * pGrp);
	BOOL Add(CDrawLinkProperty * pGroup);
	void AddRapid(int no,CCl_Ele * pEle);
	BOOL InsertAfter(CCl_Group * pSrc,CCl_Group * pTgt);
	BOOL InsertBefore(CCl_Group * pSrc,CCl_Group * pTgt);
	bool IsPostProcessFinished();
	unsigned int GetSize();
	BOOL IsDraw(){return (m_bIsDraw == 1) ? TRUE : FALSE;}
	void PlotRapidLine(VIEW * pView, COLORREF rgbcolor, CPtrArray * pArr,CDPoint pt1,CDPoint pt2);
	void DisplayNo(int no,VIEW * pView, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Display(int no,VIEW * pView, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void RemoveAll_CallList(VIEW * pView);
	void SetDraw(BOOL b){m_bIsDraw = b;}
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotRapidLine(VIEW * pView, HDC hdc, COLORREF rgbcolor,CPtrArray * pArr,CDPoint pt1,CDPoint pt2);
	void DisplayOriginPoint(VIEW * pView, COLORREF rgbcolor,int no, double x=0, double y=0);
	void OnPrintStartPosition(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int nColor,double ht,int penwidth,int flag);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int nColor,double ht,int penwidth,int flag);
//	void DisplayOffset(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor);
	CCl_Ele * RemoveAtRapid(int cnt);
	CCl_Group * GetAt(unsigned int cnt);
	unsigned int GetAtNo(CCl_Group * pSel);
	double GetLinkLength1st(int mode);
	double GetLinkLengthOfCut(int mode);
	void RemoveAll();
	BOOL RemoveAt(unsigned int cnt);
	BOOL RemoveAtRapid(unsigned int cnt,CDPoint ptPick);
	void ReCallNumber(CCl_Group * pCl);
	BOOL RemoveAt(CCl_Group * pCl);
//	void RemoveAllSelected(bool bDel);
	BOOL ExtractAt(CCl_Group * pCl);
	BOOL ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2);
	void SetRect();
	void SetRect(REALRECT	* pRect);
	void SetRectRapid();
	BOOL IsInitProduct();
	void SetInitProduct(double pd,double tp,double dia);
	void GetInitProduct(double & pd,double & tp,double & dia);
	void MachSimulator();
	CDPoint WriteRapidPosition(CDPoint & ptOld,CPtrArray * pArr);
	void AddSimuEle(CCl_Ele * pEle);
	void RemoveAllSimulatorEle();
	CCl_Ele * GetSimulatorEle(){return m_pSimulate;}
	CCl_Ele * GetSimulatorEleTail(){return m_pTail;}
	CCl_Ele * GetAtRapid(int cnt);

	CDPoint GetLinkHomeStartPoint(){return m_ptLinkStart;}
	void SetLinkHomeStartPoint(double x,double y,double z){m_ptLinkStart.x = x;m_ptLinkStart.y = y;m_ptLinkStart.z = z;}
	void SetLinkHomeStartPoint(CDPoint pt){m_ptLinkStart = pt;;}
	void MoveLinkHomeStartPoint(CDPoint pt);

	CCl_Group * FindRapidPoint(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,int & no);
	int FindGroupRect(UINT pitemmask,VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr);
	CCl_Group * FindGroup(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick);
	CCl_Ele * FindSimulator(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick);
//	CCl_Group * FindGroupIndi(CDPoint pt,int &no,int &noCut,int &iEleNo, int &iLink, BOOL &bPre);
//	CCl_Group * FindGroupIndiView(CDPoint pt,int &no,int &noCut,int &iEleNo,int &iLink ,BOOL &bPre);

  void SetHeaderStr(int i, CString str);
	void SetHeadStringEmpty();
	int SetUsedCompensation(int nID,BOOL bApply);  // 하위 그룹에서 사용한 보정 번지를 m_strHead에 저장
	void SearchCondition(CPtrList & list);
	void PreDefineDiaCom(int nmach,CPtrList & list);
	int GetHeadOffsetAddress(int no);
	double GetHeadOffsetValue(int no);
	int GetHeadEleValue(int no);
	double GetHeadFeedValue(int no);
	double GetHeadAngleTaper(int no);
	double GetScale() {return m_dScale;};
	void SetPostBusy();

	void Serialize(CArchive& ar);
	DECLARE_SERIAL(CClLinkList)

};

