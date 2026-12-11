#pragma once
#include "..\\Interface\\VC\\DrawingDef.h"
#include "drawlink.h"

#define NO_DIM_SCALE_SZIE 29
#define NO_DIM_TEXT_HEIGHT 28
class CClLinkList;
class DRAW_EXPORT CDrawLinkProperty :	public CObject
{
public:
	CDrawLinkProperty(void);
	CDrawLinkProperty(LAYER * player,LTYPE * pLType);
	CDrawLinkProperty(BLOCKHEADER * blockheader);
	~CDrawLinkProperty(void);

	enum{SET_DRAW,SET_CL,SET_BOTH};

protected:
	BOOL m_bIsDraw,m_bIsSelected;
  CString m_sRemark;
	double m_dPcbCircle,m_dPcbPinSize;
	int m_iSymbol,m_iDrillCutNo;
	CDPoint m_ptOrigin;
	CDrawLinkGroup * m_pHead;
	CClLinkList * m_pHeadCL;
	void Initial();

public:
	CDrawLinkProperty * m_pNext,* m_pReverse,* m_pTail;
	BLOCKHEADER	m_Blocks;
	LAYER * m_pLayer;
	LTYPE * m_pLType;
	int m_layer,m_noLineType,m_noLayerType;

public:
	void SetDimScaleSize(double ht){GetLineType()->Elements[NO_DIM_SCALE_SZIE] = ht;}
	double GetDimScaleSize();
	void SetDimTextHeight(double ht){GetLineType()->Elements[NO_DIM_TEXT_HEIGHT] = ht;}
	double GetDimTextHeight();
	void WriteBitmap(VIEW * pView, CDC * pDC, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	int GetSizeArrange();
	CClLinkList * GetAtArrangeLink(int no);

	CDrawLinkProperty * CreateEle(BLOCKHEADER * pHeader = NULL);
	REALRECT	* GetRect();
	PLTYPE GetLineType(){return m_pLType;}
	int GetNoLineType(){return m_pLType->Objhandle;}
	void SetBlock(BLOCKHEADER * pHeader);
	void SetBlockHandle(DWORD hdl);
	void SetProperty(LTYPE * pType,LAYER * pLayer,PENTITYHEADER pHeader);
	void SetPropertyLType(LTYPE * pType);
	void SetPropertyLayer(LAYER * pLayer);
	void SetTable(TABLES * pTable);
	int GetNoLayer(){return m_layer;}
	void SetNoLayer(int no){m_layer = no;}
	LTYPE * GetLineType(unsigned int no);
	BLOCKHEADER * GetBlockHeader(){return &m_Blocks;}
	void SetRect(int mode = SET_DRAW);
	ULONG GetSize(){return m_pHead->GetSize();}
	CDrawLinkGroup * GetHead(){return m_pHead;}
	CClLinkList * GetHeadCL(){return m_pHeadCL;}
	void SetHead(CDrawLinkGroup * pGp){m_pHead = pGp;}
	DWORD GetLayerHandle(){return m_pLayer->Objhandle;}
	void SetLayerHandle(DWORD wd){m_pLayer->Objhandle = wd;}
	UINT GetBlockHandle(){return m_Blocks.Objhandle;}
	BOOL IsDrawCL();
	BOOL IsDraw(){return m_bIsDraw & 1;}
	void SetDraw(BOOL b){m_bIsDraw = b;}
	void SetDrawCL(BOOL b);
	BOOL IsSelected();
	void SetSeleted(BOOL b);
	int GetColor();
	COLORREF GetColorRGB();
	void SetName(LPCTSTR pst);
	CString GetNameArrange();
	CString GetName();
	LPCTSTR GetBlockName();
	void SetOriginPoint(double x,double y,double z);
	void SetOriginPoint(CDPoint pt){m_ptOrigin = pt;}
	CDPoint GetOriginPoint(){return m_ptOrigin;}
	void SetPcbCircle(double cir){m_dPcbCircle = cir;}
	double GetPcbCircle(){return m_dPcbCircle;}
	void SetPcbDrillCutNo(int no){m_iDrillCutNo = no;}
	int GetPcbDrillCutNo(){return m_iDrillCutNo;}
	void SetPcbPinSize(double cir){m_dPcbPinSize = cir;}
	double GetPcbPinSize(){return m_dPcbPinSize;}
	void SetSymbol(int iSymbol) {m_iSymbol = iSymbol;}
	int GetSymbol(){return m_iSymbol;}
	void SetRemark(CString str){m_sRemark = str;}
	CString GetRemark(){return m_sRemark;}
	LAYER * GetLayerType(){return m_pLayer;}
	BOOL Add(CDrawLinkGroup *pDraw);
	BOOL ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2);
	void Move(double x,double y,double z=0);
	void Rotate(CDPoint ptCen,double ang);


	DECLARE_SERIAL(CDrawLinkProperty)
	void Serialize(CArchive& ar);

};

