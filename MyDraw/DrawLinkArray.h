#pragma once

// CDrawLinkArray 명령 대상입니다.
#include "stdafx.h"
#include "..\Interface\VC\DXFDef.h"
#include "..\Interface\VC\DrawingDef.h"

#include "GLTypeEnums.h"
#include "DrawLinkProperty.h"
#include "DrawLink.h"
#include "cl_group.h"
#include "clarray.h"

#define NO_SAVE_GROUP 1

#define MARGIN_Y 8
#define MARGIN_X 8
#define MARGIN_IN 10
#define NO_INI_ARR 50

#define CL_JOIN_TWO_MORE 2 
#define CL_JOIN_DONE 1 
#define CL_JOIN_BREAK -1 

#define NO_BLOCK_ARROW 1
#define NO_EJECTOR_PIN 2
#define NO_LAYER_STRIP 3

class CUndo;
class CClLinkList;
class CCl_Group;
class CImageSelBar;
class DRAW_EXPORT CDrawLinkArray : public CObject
{
public:
	CDrawLinkArray();
	CDrawLinkArray(CWnd* pWnd,CDocument* pDoc,HWND hWndCommand);
	CDrawLinkArray(CDocument* pDoc);

	virtual ~CDrawLinkArray();
	CDrawLinkProperty * m_pHeadBlock,* m_pReverseBlock, * m_pTailBlock;
	CUndo * m_pUndo;
	CString m_szIniArr[NO_INI_ARR];
	CPtrArray m_ArrSelected;
	CPtrArray m_ArrArrange;
	CPtrArray m_arr_flag;
	REALRECT m_Rect;

	bool m_bresume;
	void AddSelect_Elemet(CPtrList * pArr);
	void ReStoreWorkArea();
	void Render(const GLDisplayMode& = GLWIREFRAME);
	void ReGenerateElement();
	void ReGenerate();
	void DisplayRegen(int no,CDrawLinkProperty * pGrp,VIEW * pView, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Display(int no,CDrawLinkProperty * pGroup,VIEW * pView, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayList(CDraw * pDraw,VIEW * pView, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void SaveDisplayList(CDraw * pDraw,VIEW * pView, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayCL(int cnt,CCl_Group * pCl,VIEW * pView, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void CDrawLinkArray::makeStringFont(TCHAR *str);
	char *createStringBitmapFont(HDC hDC, HFONT hFont, TCHAR *str, PSIZEL size);
	void CalculateData_Transaction(HEADER_UNIT * unit,HEADER_UNIT * data);

private:
	#define noPrintFulltRow 50
	CDrawLinkProperty * m_pHead,* m_pReverse, * m_pTail;
	CClLinkList * m_pHeadClList,* m_pTailClList;  //
	BOOL m_bWorkArea;
	int m_iSltNo,m_nVersion;
	CDraw * m_pDrawArr[20];
//  CDrawLinkGroup * m_pGroupBuf2;
//  CDrawLinkGroup * m_pGroupBuf3;
	CDocument* m_pDoc;
	VIEW * m_pView;
//	CWnd* m_ptrWnd;
	HWND m_hWndCommand;
	HDC m_hdc;  // view handle
	HGLRC m_hrc;
	CView * m_pMainView;
	CFont m_PrinterFont;
  int         m_nNumPages;
  CSize       m_CharSize,m_PaperSize,m_LogicalPageSize;
	CObList	*	m_pArrWorkArea;


//	int m_noChain;
	double * m_pOffset_arr;
	CWinThread* m_pFinderThread;
	HANDLE m_hFinderAbortEvent;

public:

	bool m_bDrawStop;
	OBJHANDLE	LastObjhandle,BlocksNumber;
	TABLES m_Table;
	void FindThreadStart();
	void ThreadCreateFinder();
	void FindThreadEnd();
	static UINT ThreadFunction(LPVOID pParam); 
	CWinThread* GetThread(){return m_pFinderThread;}


public:
//////////////////////////
///Waterjet
//////////////////////////
	CDrawLinkProperty * m_pWaterkCurrent;

	BOOL IsCl_Visible(){ return (m_nNumPages == 1) ? TRUE : FALSE;}
	void SetCl_Visible(BOOL rt){m_nNumPages = rt;}
	double GetLengthCL(int mode);
	BOOL IsWorkArea(){return m_bWorkArea;}
	void SetWorkArea(BOOL rt){m_bWorkArea = rt;}
	CClLinkList * GetAtProductCLName(CString name);
	CClLinkList * GetAtProductCL(int no);
	void AddProductCL(CClLinkList * pList);
	void SaveLaserArrange(double x,double y,double margin,CString strName);
	void PopArrange_Link(CDrawLinkProperty * pList);
	void PushArrange_Link(CDrawLinkProperty * pList);
	void SetCurrentArrange_Link(CDrawLinkProperty * pList);
	CDrawLinkProperty * GetCurrentArrange_Link(){return m_pWaterkCurrent;};
	void AddArrangeLinkPropertyHead(CDrawLinkProperty * pPro);
	CDrawLinkProperty * GetArrangeLinkProperty(int no);
	UINT GetSize_CL_Arrange();
	UINT GetSize_CL_Group();
	CString GetNameArrange(int no);
/////////////////////////////////////////

	BOOL RemoveSelectedAll(CDrawLinkProperty * pAdd);
	CView * GetMainView(){return m_pMainView;}
	CDocument* GetDoc(){return m_pDoc;}
	void DeleteData();
	double * GetOffsetArr(){return m_pOffset_arr;}
	void SetVersion(int ver){m_nVersion = ver;}
	int GetVersion(){return m_nVersion;}
	void SetLineTypeMaxNo(int no ){m_Table.NumLTypes = no;}
	int GetLineTypeMaxNo(){return m_Table.NumLTypes;}
	int GetLayerMaxNo(){return m_Table.NumLayers;}
	void GetLayerNameArray(CStringArray* pLayerName);
	CDraw * FindNear(CDPoint ptNear,CDPoint & ptInt,double & tol);
	CDraw * FindNearAbs(UINT itemmask,CDPoint ptNear,CDPoint & ptInt,double & tol);
//	CDraw * ConvertDxfFormatEntity(CDrawing * pDrawing,ENTITYHEADER	EntityHeader,LPVOID pEntityData);
//	CDraw * AddDXF2Group(CDrawLinkProperty * pBlock,CDrawing* pDrawing,PENTITYHEADER pEntityHeader, LPVOID pEntityData,double mx=0.,double my=0.,double xScale=1.,double yScale=1.,double zScale=1.,double Rotation=0.);
	//bool LoadDXF(LPCTSTR stFilename);
	int FindBlockPosByName(LPCTSTR strBlockName );
	OBJHANDLE CreateBlock_Header(PBLOCKHEADER pBlockHeader );
	OBJHANDLE FindTableType(DWORD dwTableType, DWORD dwFindType, LPVOID pTableType);
	void LoadLayerDlg(CImageSelBar * pBar);
	void DrawOriginUCS(PVIEW pView,HDC hdc);
	void SetCommandHWND(HWND hwnd);
	HWND GetCommandHWND(){return m_hWndCommand;}
//	void SetInsertParam(CDraw * pDraw);
	void InitBlockDisplayLists(HDC hdc, HGLRC hRC,VIEW * pView);
	void RemoveTableAll();
	void ReverseSelected(CPtrList * pList);
	short GetColorTable(int no);
	void  SetVisible();

	void AddArrowBlock();
	DWORD GetBlockLastHandle();
	VIEW * GetViewProperty(){return m_pView;}
	void SetViewProperty(VIEW * pView){m_pView = pView;}
	void AddDefaultLineType();
	UINT AddLineType(LTYPE * ltype);
	UINT AddLayer(LAYER & layer);
	UINT AddStyle(STYLE & style);
	UINT AddDimStyle(DIMSTYLE &dimstyle);
	UINT GetLineTypeHandle(OBJHANDLE no,LTYPE & linetype);
	int GetLayer(){return m_pView->layer;}
	int GetColor(){return m_pView->color;}
	int GetLineType();
	double GetLineWidth(){return m_pView->linewidth;}
	LTYPE * GetLineTypeHandle(OBJHANDLE no);
	LTYPE * GetLineType(int no);
	LAYER * GetLayerTable(int no);
	LAYER * GetLayerHandle(OBJHANDLE no);
	int GetLayerHandleNo(OBJHANDLE no);
	double GetCenterPt(VIEW * pView,CDPoint pt1, CDPoint pt2,CDPoint & ptCen);
	void CreateEletoBMP(CDC* pDC);
	CDrawLinkProperty * CreateCDrawLinkProperty();
	BOOL RemoveHandleBlock(int hdl);

	void GetElementCenter(BOOL bLayIgnore, double &cx, double &cy, double &ratio);
	long GetElementSize();
	void InitArray();
	CDrawLinkProperty * Add(CDrawLinkProperty *pGroup,CClLinkList * pCl);
	CDrawLinkProperty*  Add(CDrawLinkProperty *pGroup);
	void Add_DXF(CDrawLinkProperty * pGroup,PENTITYHEADER pEntityHeader, LPVOID pEntityData,bool bEntityGrp);
	void Add(CDrawLinkProperty * pGroup,LAYER & layer,LTYPE & ltype);
	void AddDrawEntity(CDraw * pDraw,UINT layer);
	void AddBlock(CDrawLinkProperty *pGroup);
	OBJHANDLE AddBlockHeader(BLOCKHEADER & BlockHeader);

	CDrawLinkProperty* AddName(CString sName,int color=COLOR_WHITE);
	void AddCount(int cnt);
	void SetHdc(HDC hdc,HGLRC hrc);
	BOOL AddDraw(int lay, CDraw * pDraw);
	CDrawLinkProperty * GetAtBlock(int n);
	CDrawLinkProperty * GetAt(int n,bool bOrg = false);
	CDrawLinkProperty * GetAtNo(int n);
	CDrawLinkProperty * GetAtHandle(OBJHANDLE hdl);
	BOOL RemoveAtCL(CCl_Group * pDel);
	BOOL RemoveAt(int n);
	void RemoveAll_CL();
	int GetAtNoCL(CClLinkList * pFind);
	int GetAtNo(CDrawLinkProperty * pFind);

	CClLinkList * GetAtCL(int n);
	CDrawLinkProperty * GetAtFormName(CString str);
	CDrawLinkProperty * GetHead(){return m_pHead;}
	CDrawLinkProperty * GetHeadBlock(){return m_pHeadBlock;}
  CDrawLinkProperty * GetPropertyLayerHandle(DWORD LayerObjhandle);
	CDrawLinkProperty * GetFindBlockHandle(OBJHANDLE n);
	CDrawLinkProperty * FindBlockHandle(UINT n);
	CDrawLinkProperty * FindBlockName(LPCTSTR stName);
	void BlockRecovery();
	void MoveDXF_Recovery();
	void SetRect(BOOL bAll = FALSE);
	REALRECT	* GetRect();
	UINT GetSize();
	UINT GetSizeBlock();
	ULONG GetSizeElement();
	int FindPunchBridgeCL(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp);
	CClLinkList * FindItemCL_Origin(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp);
	CClLinkList * FindItemCL(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp);
	CClLinkList * FindItemCLRapid(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp);
	CDraw * FindItem(int SnapM, UINT ItemM, VIEW * pView,  CDPoint point,CDPoint & ptPick,CPtrArray * pList,int nMaxGap,CDPoint * ptBase);
	int FindItemRectCL(VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr);
	ULONG FindItemRect(VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList * pArr,int nCol = -1);
	ULONG FindItemRectAll(VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr);
	void Serialize(CArchive& ar);
	void Serialize_Old(CArchive& ar);
	void ClearAllFlag();

	void ZoomExtend(BOOL bReset = FALSE);
	void DefCenterPt(VIEW * pView,CDPoint pt1, CDPoint pt2);
	void DefCenterPt(VIEW * pView,CPoint * pt11, CPoint * pt12);
	void Reset();
	void FindPolygonIn(CPtrArray * pArr,int ItemM);
	UINT FindDuplicateItem(CPtrList * pList,HDC hdc, HGLRC hRC);
	void FindJoinElement(HDC hdc, HGLRC hRC);
	int GetWindowSelectPoint(CDrawLinkGroup * pGrpAdd,CDPoint ptMin,CDPoint ptMax,int iItem, double Dist, int CutDir);

	void SetView(CView * pMainView,VIEW * pView);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color = COLOR_NORMAL);
	CString GetInforCondition(CClLinkList * pList,int row,int nBit);
	CSize GetMaxDistance(CDC * pDC,CClLinkList * pClLink,CWireData * pList,int row,int nBit);
	bool OnPrintGroupStartPt(int posiy,BOOL bCutLng,CDC* pDC, CPrintInfo* pInfo,VIEW * pView);
	int OnPrintGroupInfor(int nBit,int mode,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,int pos_x);
	CSize OnPrintText(bool bPrint,UINT nBit,CSize sz,CSize szinf,int yshift,CWireData* pData,int xx,int yy, CDC* pDC);
	CSize OnPrintCompanyInfor(CDC* pDC, CPrintInfo* pInfo,VIEW * pView);
	void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	void OnBeginPrinting(int lay,CDC* pDC, CPrintInfo* pInfo);
	int OnPrintInfor(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,double scale,CSize sz);
	void OnPrint(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect);
	void Print(int lay,CDC* pDC, CPrintInfo* pInfo);
	void OnPrintStartPosition(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect);
	BOOL ExtendNear(CDraw * pTrim, CDPoint pt,int & bInt1st,CDPoint& pt1st);
	BOOL TrimNear(CDraw * pTrim, CDPoint pt,BOOL& bInt1st,BOOL& bInt2nd,CDPoint& pt1st,CDPoint& pt2nd);
	void DeleteBufferGroup(int n);
  CDrawLinkProperty * ChainElement(int color,CDPoint ptStart, CDPoint ptFar,CDPoint ptEnd, ELEMENT eleStart, ELEMENT eleEnd,BOOL bStart,CPtrArray * pArrSel);
	BOOL ChainElement(int color,CDrawLinkProperty * pCl,CDPoint ptStart, CDPoint ptEnd, CDraw * pStart,CDraw * pEnd,CPtrArray * pArrSel);
	BOOL ChainElement(int color,CDrawLinkGroup * pCl,CDPoint ptStart, CDPoint ptEnd, CDraw * pStart,CDraw * pEnd,CPtrArray * pArrSel);
	BOOL ChainElement(int colskip,CCl_Group * pCl,CDPoint ptStart, CDPoint ptFar, CDPoint ptEnd, CDraw * pStart,CDraw * pEnd,CDraw * pSel,CPtrArray * pArrSel,bool bStart = true);
	int RemoveDuplicateCode(CPtrArray ** pArr,CPtrArray & pArrSkip);
	int ChainElement_Wire(bool bzoomin, int no_col,CDPoint ptStart, CDPoint ptEnd, 
														CDraw * pEle_St,CDraw * pEle_End,CPtrArray * pArrSel,CPtrArray * pArrChain);
	void ChainSelect(CDPoint * ptStart, CDPoint * ptEnd, CDraw* pDrawStart, CDraw* pDrawEnd,CPtrList * pArr);
	int ChainSelectAll(int no,CDPoint * ptStart, CDPoint * ptEnd, CDraw* pDrawStart, CDraw* pDrawEnd,CPtrList * pArr,BOOL & bSum);
	CDPoint JoinNextElement(int color,CCl_Group * pCl,CDPoint ptStart,CDPoint & ptEnd,CDPoint & ptFar,CDraw * pStart,CDraw * pEnd,bool & bReversePline,bool bStart = true);
	void PrintMessage(HWND hwnd,int mode,int wint,CDPoint * ptOrg);

	void WritePreviewBitmap(CView * pView,CFile *file,int cx,int cy);
	HANDLE DibFromBitmap(HBITMAP hbm, DWORD biStyle, WORD biBits, HPALETTE hpal);
	WORD PaletteSize (VOID FAR * pv);
	WORD DibNumColors (VOID FAR * pv);
	BOOL WriteDIB (CFile *file, HANDLE hdib);
	void WriteMapFileHeaderandConvertFromDwordAlignToPacked(CFile *file, LPBITMAPFILEHEADER pbf);
	bool IsJoinElement(int color,CCl_Group * pCl,CDraw * pLast,CDraw * pNext,CDPoint & pt,double lng);

	DECLARE_SERIAL(CDrawLinkArray)
};


