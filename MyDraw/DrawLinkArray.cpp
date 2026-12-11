// DrawLinkArray.cpp : implementation file.
//

#include "stdafx.h"
#include "MyDraw.h"
#include "undo.h"
#include "cllinklist.h"
#include "cl_group.h"
#include "cl_ele.h"
#include "DrawLink.h"
#include "DrawLinkproperty.h"

#include "DrawLinkArray.h"
#include "clarray.h"

#include "OcsToWcs.h"

#include "polyline.h"
#include "insert.h"
#include "lwpolyline.h"
#include "line.h"
#include "circle.h"
#include "arc.h"
#include "dimension.h"
#include "mymtext.h"
#include "solid.h"
#include "ellipse.h"
#include "Spline_NURBS.h"
#include "layerdialog.h"
//#include "ProgressBar.h"
#include "ProgDlg.h"

//#include "..\\emtio\\global.h"
#include "..\\Interface\\VC\\mydrawdef.h"
#include "..\\Interface\\VC\\messagedef.h"
#include "..\\Interface\\vc\\globalarr.h"
#include "global_draw.h"
//#include <GL/gl.h>
//#include <GL/glu.h>

#include "resource.h"
#define VIEW_MARGIN 0.1
//typedef int (*lpfnproc1)(double ,double);
//lpfnproc1 _swap;
// CDrawLinkArray
/*
#pragma data_seg("SHAREDATA")
int gnCount = 0;
//CDrawLinArray  * g_pDArray = NULL;
//TCHAR g_szText[12] = _T("hello world");
HHOOK g_hhook = NULL;
#pragma data_seg()
#pragma comment(linker, "/section:.SHAREDATA,rws")
*/
#define WIDTHBYTES(i)   ((i+31)/32*4)
#define SIZEOF_BITMAPFILEHEADER_PACKED  (   \
    sizeof(WORD) +      /* bfType      */   \
    sizeof(DWORD) +     /* bfSize      */   \
    sizeof(WORD) +      /* bfReserved1 */   \
    sizeof(WORD) +      /* bfReserved2 */   \
    sizeof(DWORD))      /* bfOffBits   */


// str �� sep �� �߶� pOut[0..nMax-1] �� ä���.
// ��ȯ�� = ������ ä�� ����
int SplitString(const CString& src, TCHAR sep, CString* pOut, int nMax)
{
	int i;
	for(i = 0; i < nMax; i++) pOut[i].Empty();

	int nCount = 0;
	int nStart = 0;
	while(nCount < nMax)
	{
		int nPos = src.Find(sep, nStart);
		if(nPos < 0)
		{
			pOut[nCount++] = src.Mid(nStart);
			break;
		}
		pOut[nCount++] = src.Mid(nStart, nPos - nStart);
		nStart = nPos + 1;
	}
	return nCount;
}

int SplitStringTrim(const CString& src, TCHAR sep, CString* pOut, int nMax)
{
	int n = SplitString(src, sep, pOut, nMax);
	for(int i = 0; i < n; i++) pOut[i].Trim();
	return n;
}


IMPLEMENT_SERIAL(CDrawLinkArray,CObject,1)
CDrawLinkArray::CDrawLinkArray()
{
	InitArray();
	AddDefaultLineType();
}

CDrawLinkArray::CDrawLinkArray(CDocument* pDoc)
{
	InitArray();
	AddDefaultLineType();
	m_pDoc= pDoc;
}

CDrawLinkArray::CDrawLinkArray(	CWnd* ptrWnd,CDocument* pDoc,HWND hWndCommand)
{
	InitArray();
	AddDefaultLineType();
//	m_ptrWnd = ptrWnd;
	m_hdc = ptrWnd->GetDC()->GetSafeHdc();// Get the Device context
	m_hWndCommand = hWndCommand;
	m_pDoc= pDoc;
}


CDrawLinkArray::~CDrawLinkArray()
{
//	DeleteThreadDraw();
	FindThreadEnd();
	m_Table.NumLTypes = 0;
	m_Table.NumLayers = 0;
	m_Table.NumStyles = 0;
	m_Table.NumDimStyles = 0;
	delete m_pUndo;
	delete m_pHead;
	m_pHead = NULL;

	delete [] m_pOffset_arr;

	delete m_pHeadBlock;
	m_pHeadBlock = NULL;

	if(m_pHeadClList)
		delete m_pHeadClList;

	int cnt = m_ArrArrange.GetSize();
	CDrawLinkProperty * pPro;
	for(int i =0; i < cnt; i++)
	{
		pPro = (CDrawLinkProperty*)m_ArrArrange.GetAt(i);
		delete pPro;
	}

	m_pArrWorkArea->RemoveAll();
	delete m_pArrWorkArea;
}

void CDrawLinkArray::InitArray()
{
	m_pFinderThread = NULL;
//	ThreadCreateDraw();
	BlocksNumber = LastObjhandle = 0;
	m_pHead = m_pHeadBlock = NULL;
	m_pReverse = m_pTail = NULL;
	m_pReverseBlock = m_pTailBlock = NULL;
	m_pHeadClList = m_pTailClList = NULL;
	m_pWaterkCurrent = NULL;
	m_bDrawStop = false;
	m_pUndo = new CUndo();
//  m_pGroupBuf2 = new CDrawLinkGroup();
//  m_pGroupBuf3 = new CDrawLinkGroup();
  m_pArrWorkArea = new CObList();
//	m_arr_flag.RemoveAll();
//	int i = m_arr_flag.GetSize();
//	m_ptrWnd = NULL;
	 m_pOffset_arr = new double[NO_MAX_OFFSET];
	 m_nNumPages = 0;
	FILE * in;
	CString strPath;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strPath = strPath + _T("post\\offset.dat");
//	char * ch = StringToChar(strPath);
	in = NULL;
	in = _tfopen(strPath.GetBuffer(),_T("rb"));
	if(in  == NULL)
	{
		double off = 0.;
		for(int i =0; i < NO_MAX_OFFSET; i++)
		{
			m_pOffset_arr[i] = off;
			off += 0.001;
		}
/*				FILE * out;
				CString strPath;
				HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
				GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
				strPath.ReleaseBuffer();
				strPath = strPath.Left(strPath.ReverseFind('\\')+1);
				strPath = strPath + _T("offset.dat");
				if((out = fopen((LPSTR)(LPCTSTR)strPath,"wb")) == NULL)
				{
					AfxMessageBox(_T("Can not have offset.dat"));
				}
				else
				{
					fwrite(m_pOffset_arr,sizeof(m_pOffset_arr),1,out);
					fclose(out);
				}
*/
	}
	else
	{
		fread(m_pOffset_arr, sizeof(m_pOffset_arr ), 1, in);
	  fclose(in);
		double off=0;
		for(int i =0; i < NO_MAX_OFFSET; i++)
		{
			m_pOffset_arr[i] = off;
			off += 0.001;
		}
		for(int i =0; i < NO_MAX_OFFSET; i++)
		{
			off = m_pOffset_arr[i];
		}
	}

	m_Table.NumLTypes = 0;
	m_Table.NumLayers = 0;
	m_Table.NumStyles = 0;
	m_Table.NumDimStyles = 0;
	m_bWorkArea = FALSE;
	m_hWndCommand = NULL;//g_hwndCommand;
	m_pView = NULL; //g_pDrawView;
}

UINT CDrawLinkArray::GetSize_CL_Arrange()
{
	return m_ArrArrange.GetSize();
}

UINT CDrawLinkArray::GetSize_CL_Group()
{
	UINT i=0;
	CClLinkList * pGroup = m_pHeadClList;
	while(pGroup)
	{
		i++;
		pGroup = pGroup->m_pNext;
	}
	return i;
}

CString CDrawLinkArray::GetNameArrange(int no)
{
	CString str;
	CDrawLinkProperty * pPro;
	pPro = (CDrawLinkProperty*)m_ArrArrange.GetAt(no);
	str = pPro->GetNameArrange();
	return str;
}

void CDrawLinkArray::AddArrangeLinkPropertyHead(CDrawLinkProperty * pPro)
{
	m_ArrArrange.Add(pPro);
}

CDrawLinkProperty * CDrawLinkArray::GetArrangeLinkProperty(int no)
{
	CDrawLinkProperty * pPro;
	pPro = (CDrawLinkProperty*)m_ArrArrange.GetAt(no);
	return pPro;
}

void CDrawLinkArray::SetCurrentArrange_Link(CDrawLinkProperty * pList)
{
	m_pWaterkCurrent = pList;
}

void CDrawLinkArray::PushArrange_Link(CDrawLinkProperty * pList)
{
	m_pHead->GetHead()->PopGroup_Arrange(pList->GetHead());
//	m_pHead->GetHeadCL()->PushGroup_Arrange(pList->GetHeadCL());
	m_pHead->GetHeadCL()->m_pNext = NULL;
	m_pWaterkCurrent = NULL;
}

void CDrawLinkArray::PopArrange_Link(CDrawLinkProperty * pList)
{
	ASSERT(pList);
	if(m_pWaterkCurrent != NULL)
	{
		PushArrange_Link(m_pWaterkCurrent);
		m_pWaterkCurrent = NULL;
	}
	m_pHead->GetHead()->PopGroup_Arrange(pList->GetHead());
	m_pHead->GetHeadCL()->m_pNext = pList->GetHeadCL();
//	m_pHead->GetHeadCL()->PopGroup_ARrange(pList->GetHeadCL());
	m_pWaterkCurrent = pList;
}

CClLinkList * CDrawLinkArray::GetAtProductCL(int no)
{
	CClLinkList * plist = m_pHeadClList;
	int cnt = 0;
	while(plist)
	{
		if(cnt == no)
			return plist;
		plist = plist->m_pNext;
		cnt++;
	}
	return plist;
}

CClLinkList * CDrawLinkArray::GetAtProductCLName(CString name)
{
	CClLinkList * plist = m_pHeadClList;
	CString str;;
	while(plist)
	{
		str = plist->GetNameLink();
		if(name == str)
			return plist;
		plist = plist->m_pNext;
	}
	return plist;
}


void CDrawLinkArray::AddProductCL(CClLinkList * pList)
{
	pList->m_pNext = NULL;
	if(m_pHeadClList == NULL)
	{	//add as first node
		m_pHeadClList = pList;
		m_pHeadClList->m_pPre = NULL;
	}	
	else
	{//add as last node
		m_pTailClList->m_pNext = pList;
		pList->m_pPre = m_pTailClList;
	}
	m_pTailClList = pList;
}


void CDrawLinkArray::FindThreadEnd()
{
//	m_pFinderThread->SuspendThread();
	if(m_pFinderThread)
	{
/*		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pFinderThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
//				m_pTransferThread->ResumeThread();
				m_bIsExit = true;
        int supendCount;
        do{//resume the suspended thread.
            supendCount = m_pFinderThread->ResumeThread();
        }while(supendCount > 0);
//				Sleep(1000);
//				SetEvent(m_hTransferAbortEvent);
//			TerminateThread(m_pTransferThread->m_hThread,nExitCode);
		}
//		else
//			CloseHandle(m_hTransferAbortEvent);
//		m_pTransferThread = NULL;
//		delete m_pTransferThread;
	}
*/
		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pFinderThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
        int supendCount;
        do{//resume the suspended thread.
            supendCount = m_pFinderThread->ResumeThread();
        }while(supendCount > 0);
		}
		SetEvent(m_hFinderAbortEvent);
		CloseHandle(m_hFinderAbortEvent);
		if(TerminateThread(m_pFinderThread->m_hThread,nExitCode) == FALSE)
			TRACE(_T("WaitForSingleObject Error Code: %d\n"), GetLastError());

	// check that the thread finished
	if(WaitForSingleObject(m_pFinderThread->m_hThread, INFINITE) == WAIT_FAILED)
			TRACE(_T("WaitForSingleObject Error Code: %d\n"), GetLastError());

	//	CloseHandle(m_pFinderThread->m_hThread);
	//	m_pFinderThread->m_hThread = NULL;
		delete m_pFinderThread;
		m_pFinderThread = NULL;
	}
}
void CDrawLinkArray::FindThreadStart()
{
	ThreadCreateFinder();
}
void CDrawLinkArray::ThreadCreateFinder()
{
//	m_hTransferAbortEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
//	ASSERT(m_hTransferAbortEvent);
	if(m_pFinderThread == NULL)
	{
		m_hFinderAbortEvent = CreateEvent(NULL,FALSE,FALSE,NULL);
		ASSERT(m_hFinderAbortEvent);

		m_pFinderThread = AfxBeginThread(ThreadFunction, this);
		ASSERT(m_pFinderThread);
//	CloseHandle(m_pFinderThread->m_hThread);
//	m_pFinderThread->m_hThread = NULL;
//		CloseHandle(m_pFinderThread);
	}
}

UINT CDrawLinkArray::ThreadFunction(LPVOID pParam) 
{
	CDrawLinkArray* pArray = (CDrawLinkArray*)pParam;
	ASSERT(pArray);
	CDrawLinkProperty * pProperty; 
	CDraw * pDraw ;
	int ltype;
	int i=1;
	int j=0;
	pProperty = pArray->GetAt(1);

//  HDC oldhDC = wglGetCurrentDC();
//  HGLRC oldhglRC = wglGetCurrentContext();
//	wglMakeCurrent(pArray->m_hdc, pArray->m_hrc);

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_BACK);


	while(pProperty)
	{
		if(pProperty)
		{
			pDraw = pProperty->GetHead()->GetAt(0);
			j=0;
			while(pDraw)
			{
				if(pDraw->GetShapeType() != ENT_INSERT)
				{
//					if(pDraw->GetNoGenList() == 0)
//					{
//							pDraw->m_ngenList = glGenLists(2);
//							BeginList(pDraw->m_ngenList,GL_COMPILE);
						ltype = pDraw->GetLineType();
						pDraw->Display(pArray->m_pView,pDraw->GetColorRGB(),ltype);
//					}
				}
				pDraw = pDraw->m_pNext;
				j++;
			}
		}

//TRACE(_T("CDrawLinkArray::ThreadDraw CDrawLinkProperty = %d / pDraw = %d\n"),i,j);
		i++;
		pProperty = pProperty->m_pNext;
		if(pProperty == NULL)
				pProperty = pArray->GetAt(1);
	}
	glPopMatrix();

//	wglMakeCurrent(oldhDC, oldhglRC);
	return 0;
}



void CDrawLinkArray::RemoveAll_CL()
{
	CDrawLinkProperty * pGroup;
	pGroup = GetHead();
	while(pGroup)
	{
		CClLinkList * pCl;
		pCl = pGroup->GetHeadCL();
		pCl->RemoveAll();
		pCl->RemoveRapidAll();
		pGroup = pGroup->m_pNext;
	}
}

void CDrawLinkArray::DeleteData()
{
	m_Table.NumLTypes = 0;
	m_Table.NumLayers = 0;
	m_Table.NumStyles = 0;
	m_Table.NumDimStyles = 0;
	delete m_pUndo;
	delete m_pHead;
	m_pHead = NULL;
	m_pUndo = NULL;

	delete m_pHeadBlock;
	m_pHeadBlock = NULL;

	delete [] m_pOffset_arr;
	m_pOffset_arr = NULL;

	m_pArrWorkArea->RemoveAll();
	delete m_pArrWorkArea;
	m_pArrWorkArea = NULL;
}


void CDrawLinkArray::LoadLayerDlg(CImageSelBar * pBar)
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	CLayerDialog dlg(this,pBar);
	if(dlg.DoModal() == IDOK)
	{
		int no = dlg.GetLayer();
		m_pView->layer = no;
	}
}

void CDrawLinkArray::SetCommandHWND(HWND hwnd)
{
	m_hWndCommand = hwnd;
//	m_pView = g_pDrawView;
}


UINT CDrawLinkArray::GetLineTypeHandle(OBJHANDLE no,LTYPE & linetype)
{
	UINT i;
	for(i =0; i< m_Table.NumLTypes; i++)
	{
		if(m_Table.LType[i].Objhandle == no)
		{
			linetype = m_Table.LType[i];
			break;
		}
	}
	return i;
}

void CDrawLinkArray::AddDefaultLineType()
{
	LTYPE	ltype;
		//  ByLayer
	ZeroMemory(&ltype, sizeof(ltype));
	_tcscpy(ltype.Name, _T("_MyByLayer"));
	_tcscpy(ltype.DescriptiveText, _T("Solid line"));
	ltype.Objhandle = LINETYPE_BYLAYER;
	AddLineType(&ltype);

		//  Continuous
	ZeroMemory(&ltype, sizeof(ltype));
	_tcscpy(ltype.Name, _T("_MyContinuous"));
	_tcscpy(ltype.DescriptiveText,  _T("Solid line"));
	ltype.Objhandle = LINETYPE_CONTINUOS;
	AddLineType(&ltype);

	//  Center
	ZeroMemory(&ltype, sizeof(ltype));
	_tcscpy(ltype.Name,  _T("_MyCenter"));
	_tcscpy(ltype.DescriptiveText,  _T("Dash dot (.5x) _._._._._._._._._._._._._._._."));
	ltype.Objhandle = LINETYPE_CENTER;
	ltype.ElementsNumber = 4;
	ltype.PatternLength = 1;
	ltype.Elements[0] = 0.6;
	ltype.Elements[1] = -0.15;
	ltype.Elements[2] = 0.1;
	ltype.Elements[3] = -0.15;
	AddLineType(&ltype);

	//  Hidden
	ZeroMemory(&ltype, sizeof(ltype));
	_tcscpy(ltype.Name,  _T("_MyHidden"));
	_tcscpy(ltype.DescriptiveText,  _T("Dash dot (.5x) _._._._._._._._._._._._._._._."));
	ltype.Objhandle = LINETYPE_HIDDEN;
	ltype.ElementsNumber = 2;
	ltype.PatternLength = 1;
	ltype.Elements[0] = 0.5;
	ltype.Elements[1] = -0.5;
//		ltype.Elements[2] = 0.0;
//		ltype.Elements[3] = -0.125;
	AddLineType(&ltype);

	//  DASHDOT1
	ZeroMemory(&ltype, sizeof(ltype));
	_tcscpy(ltype.Name,  _T("_MyDASHDOT"));
	_tcscpy(ltype.DescriptiveText,  _T("Dash dot (.5x) _._._._._._._._._._._._._._._."));
	ltype.Objhandle = LINETYPE_DASHDOT;
	ltype.ElementsNumber = 4;
	ltype.PatternLength = 0.5;
	ltype.Elements[0] = 0.25;
	ltype.Elements[1] = -0.125;
	ltype.Elements[2] = 0.0;
	ltype.Elements[3] = -0.125;
	AddLineType(&ltype);


	//  DASHDOT2
	ZeroMemory(&ltype, sizeof(ltype));
	_tcscpy(ltype.Name,  _T("_MyDASHDOT2"));
	_tcscpy(ltype.DescriptiveText,  _T("Dash dot (.5x) _._._._._._._._._._._._._._._."));
	ltype.Objhandle = LINETYPE_DASHDOT2;
	ltype.ElementsNumber = 6;
	ltype.PatternLength = 1;
	ltype.Elements[0] = 0.6;
	ltype.Elements[1] = -0.1;
	ltype.Elements[2] = 0.05;
	ltype.Elements[3] = -0.1;
	ltype.Elements[4] = 0.05;
	ltype.Elements[5] = -0.1;
	AddLineType(&ltype);


	LAYER layer;
	int no = IDS_LAYER_NAME_0;
	CString str;

	for(int i=0;i<4;i++)
	{
		ZeroMemory(&layer, sizeof(layer));
		str.LoadString(no++);
		_tcscpy(layer.Name, str);

		layer.Color = COLOR_WHITE;
		layer.Objhandle = i;
		layer.LineTypeObjhandle = 1; // Continuous
		layer.LineWeight = 0;
		layer.PlotFlag = TRUE;
		layer.PlotStyleObjhandle = 0;
		AddLayer(layer);
	}
}

CDrawLinkProperty * CDrawLinkArray::CreateCDrawLinkProperty()
{
	CDrawLinkProperty * pLink;
	pLink = new CDrawLinkProperty();
	return pLink;
}

LTYPE * CDrawLinkArray::GetLineTypeHandle(OBJHANDLE no)
{
	UINT i;
	for(i =0; i< m_Table.NumLTypes; i++)
	{
		if(m_Table.LType[i].Objhandle == no)
		{
			break;
		}
	}
	return	&m_Table.LType[i];
}

LTYPE * CDrawLinkArray::GetLineType(int no)
{
	return	&m_Table.LType[no];
}

LAYER * CDrawLinkArray::GetLayerHandle(OBJHANDLE no)
{
	UINT i;
	for(i =0; i< m_Table.NumLayers; i++)
	{
		if(m_Table.Layer[i].Objhandle == no)
		{
			break;
		}
	}
	return &m_Table.Layer[i];
}

short CDrawLinkArray::GetColorTable(int no)
{
	return m_Table.Layer[no].Color;
}
int CDrawLinkArray::GetLayerHandleNo(OBJHANDLE no)
{
	UINT i;
	OBJHANDLE hdl;
	for(i =0; i< m_Table.NumLayers; i++)
	{
		hdl = m_Table.Layer[i].Objhandle;
		if(hdl == no)
		{
			return i;
		}
	}
	if(no == -1)
		return hdl;

	return -1;
}

LAYER * CDrawLinkArray::GetLayerTable(int no)
{
	return	&m_Table.Layer[no];
}

void CDrawLinkArray::RemoveTableAll()
{
	m_Table.NumLTypes = 0;
	m_Table.NumLayers = 0;
	m_Table.NumStyles = 0;
	m_Table.NumDimStyles = 0;
}

UINT CDrawLinkArray::AddLineType(LTYPE * ltype)
{
	if(m_Table.NumLTypes < MAX_LTYPES)
	{
		m_Table.LType[m_Table.NumLTypes++] = *ltype;
	}
	return m_Table.NumLTypes;
}
UINT CDrawLinkArray::AddLayer(LAYER & layer)
{
	if(m_Table.NumLayers < MAX_LAYERS)
	{
		memcpy(&m_Table.Layer[m_Table.NumLayers++],&layer,sizeof(LAYER));
	}
	return m_Table.NumLayers;
}
UINT CDrawLinkArray::AddStyle(STYLE & style)
{
	if(m_Table.NumStyles < MAX_STYLES)
	{
		m_Table.Style[m_Table.NumStyles++] =style;
	}
	return m_Table.NumStyles;
}

UINT CDrawLinkArray::AddDimStyle(DIMSTYLE &dimstyle)
{
	if(m_Table.NumDimStyles < MAX_DIMSTYLES)
	{
		m_Table.DimStyle[m_Table.NumDimStyles++] = dimstyle;
	}
	return m_Table.NumDimStyles;
}

void CDrawLinkArray::SetView(CView * pMainView,VIEW * pView)
{
	ASSERT(pView);
	m_pView = pView;
	m_pMainView = pMainView;
	m_hdc = m_pMainView->GetDC()->GetSafeHdc();
}

void CDrawLinkArray::AddCount(int cnt)
{
	int no = IDS_LAYER_NAME_0;
	CDrawLinkProperty * pLink;
	CString str;
	for(int i = 0; i < cnt; i++)
	{
		pLink = Add(NULL,NULL);
		str.LoadString(no++);
		pLink->SetPropertyLayer(&m_Table.Layer[i]);
		pLink->SetPropertyLType(&m_Table.LType[i]);
//		pLink->SetName(str.GetBuffer());
	}
	no = GetSize();
	AddArrowBlock();
}

long CDrawLinkArray::GetElementSize()
{
	long i = 0;
	CDrawLinkProperty * pGroup = m_pHead ;
	while(pGroup)
	{
		i += pGroup->GetHead()->GetSize();
		pGroup = pGroup->m_pNext;
	}
	return i;
}



BOOL CDrawLinkArray::AddDraw(int lay, CDraw * pDraw)
{
	CDrawLinkProperty * pGroup;
	int nSize = GetSize();
	CString sName;
	if(lay >= nSize)
	{
		for(int i = nSize; i == lay; i++)
		{
			sName.Format(_T("%d"),lay);
			AddName(sName,COLOR_BYLAYER);
		}
	}
	pGroup = GetAt(lay);
	if(pGroup)
	{
		pDraw->SetLayer(lay);
		return pGroup->GetHead()->Add(pDraw,FALSE);
	}
	return FALSE;
}

BOOL CDrawLinkArray::RemoveAtCL(CCl_Group * pDel)
{
	BOOL rt;
	CDrawLinkProperty * pGroup = GetAt(NO_SAVE_GROUP);
	while(pGroup)
	{
		rt = pGroup->GetHeadCL()->RemoveAt(pDel);
		if(rt == TRUE)
			return TRUE;
		pGroup = pGroup->m_pNext;
	}
	CClLinkList * pList = m_pHeadClList;
	while(pList)
	{
		rt = pList->RemoveAt(pDel);
		if(rt == TRUE)
			return TRUE;
		pList = pList->m_pNext;
	}
	return FALSE;
}

BOOL CDrawLinkArray::RemoveSelectedAll(CDrawLinkProperty * pAdd)
{ 
	BOOL rt = FALSE;
	CDrawLinkProperty * pGrp;
	pGrp = GetAt(NO_SAVE_GROUP);
	while(pGrp)
	{
		if(pGrp->IsDraw() && pGrp->IsSelected())
		{
			if(pGrp->GetHead()->RemoveSelectedAll(pAdd->GetHead()) == TRUE)
			{
				pGrp->GetHead()->SetRect();
				rt = TRUE;
			}
		}
		pGrp = pGrp->m_pNext;
	}
	return rt;
}

BOOL CDrawLinkArray::RemoveAt(int n)
{
	if(GetSize() <= 1)
		return FALSE;
	CDrawLinkProperty * pGroup = GetAt(n);
	if(!pGroup)
		return FALSE;

	int size = pGroup->GetSize();
	if(size > 0)
		return FALSE;

	CDrawLinkProperty * pPre = GetAt(n-1);
	if(!pPre)
		m_pHead = m_pHead->m_pNext;
	else
		pPre->m_pNext = pGroup->m_pNext ;

	pGroup->m_pNext = NULL;
	delete pGroup;
	pGroup = NULL;
/////// CL delete 
	return TRUE;
}

BOOL CDrawLinkArray::RemoveHandleBlock(int hdl)
{
	if(GetSize() <= 1)
		return FALSE;
	CDrawLinkProperty * pGroup = FindBlockHandle(hdl);
	if(!pGroup)
		return FALSE;

	CDrawLinkProperty * pPre = pGroup->m_pReverse;
	if(pPre == NULL)
	{
		m_pHeadBlock = m_pHeadBlock->m_pNext;
		if(m_pHeadBlock)
			m_pHeadBlock->m_pReverse = NULL;
	}
	else
	{
		pPre->m_pNext = pGroup->m_pNext ;
		if(pGroup->m_pNext)
			pGroup->m_pNext->m_pReverse = pPre;
		else
			m_pTailBlock = pPre;
	}

	pGroup->m_pNext = NULL;
	pGroup->m_pReverse = NULL;
	delete pGroup;
/////// CL delete 
	return TRUE;
}


CDrawLinkProperty* CDrawLinkArray::AddName(CString sName,int color)
{
	CDrawLinkProperty * pGroup;
	pGroup = new CDrawLinkProperty();
	LAYER layer;
	memcpy(&layer, GetLayerTable(0),sizeof(LAYER));

	layer.Color = COLOR_WHITE;
	layer.Objhandle = LastObjhandle++;
	layer.LineTypeObjhandle = 1; // Continuous
	layer.LineWeight = 0;
	layer.PlotFlag = TRUE;
	layer.PlotStyleObjhandle = 0;
	int cnt = AddLayer(layer);

	LTYPE type;
	memcpy(&type, GetLineType(0),sizeof(LTYPE));
	AddLineType(&type);
	pGroup->SetProperty(GetLineType(0),GetLayerTable(cnt-1),NULL);
//	pGroup->SetProperty(&type,&layer,NULL);
	Add(pGroup);

	return pGroup;
}

void CDrawLinkArray::AddDrawEntity(CDraw * pDraw,UINT layer)
{
	CDrawLinkProperty * pPty;
	pPty = GetAt(layer);
	if(pPty)
	{
		CDrawLinkGroup * tmpGroup;
		tmpGroup = pPty->GetHead();
		tmpGroup->Add(pDraw);
	}
	else
	{
		TRACE(_T("CDrawLinkArray::AddDrawEntity CDrawLinkProperty = NULL"));
	}
}



#if 0
switch( pEntityHeader->EntityType )
	{
	case ENT_LINE:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTLINE));
		break;

	case ENT_POINT:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTPOINT));
		break;

	case ENT_CIRCLE:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTCIRCLE));
		break;

	case ENT_ELLIPSE:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTELLIPSE));
		break;

	case ENT_TEXT:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTTEXT));
		break;

	case ENT_MTEXT:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTMTEXT));
		break;

	case ENT_ARC:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTARC));
		break;

	case ENT_SOLID:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTSOLID));
		break;

	case ENT_INSERT:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTINSERT));
		break;

	case ENT_LEADER:
		PENTLEADERDATA pNode;
		pNode = new ENTLEADERDATA[((PENTPOLYLINE)pEntityData)->nVertex];
		memcpy(pNode, ((PENTLEADER)pEntityData)->pNode, sizeof(ENTLEADERDATA)*((PENTLEADER)pEntityData)->nNode);
		((PENTLEADER)pEntityData)->pNode = pNode;
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(PENTLEADER));
		break;

	case ENT_LWPOLYLINE:
	case ENT_POLYLINE:
		PENTVERTEX pVertex;
		pVertex = new ENTVERTEX[((PENTPOLYLINE)pEntityData)->nVertex];
		memcpy(pVertex, ((PENTPOLYLINE)pEntityData)->pVertex, sizeof(ENTVERTEX)*((PENTPOLYLINE)pEntityData)->nVertex);
		((PENTPOLYLINE)pEntityData)->pVertex = pVertex;
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTPOLYLINE));
		break;

	case ENT_SPLINE:
		PREALPOINT pCtr;
		PREALPOINT pFit;
		double * pdbl;
		pCtr = new REALPOINT[((PENTSPLINE)pEntityData)->nControlPt];
		memcpy(pCtr, ((PENTSPLINE)pEntityData)->pCtrPt, sizeof(REALPOINT)*((PENTSPLINE)pEntityData)->nControlPt);
		((PENTSPLINE)pEntityData)->pCtrPt = pCtr;

		pFit = new REALPOINT[((PENTSPLINE)pEntityData)->nFitPt];
		memcpy(pFit, ((PENTSPLINE)pEntityData)->pFitPt, sizeof(REALPOINT)*((PENTSPLINE)pEntityData)->nFitPt);
		((PENTSPLINE)pEntityData)->pFitPt = pFit;

		pdbl = new double[((PENTSPLINE)pEntityData)->nKnot];
		memcpy(pdbl, ((PENTSPLINE)pEntityData)->pKnotValue, sizeof(double)*((PENTSPLINE)pEntityData)->nKnot);
		((PENTSPLINE)pEntityData)->pKnotValue = pdbl;

		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTSPLINE));
		break;

	case ENT_DIMENSION:
		BlockObjhandle1 = ((PENTDIMENSION)pEntityData)->BlockheaderObjhandle;

		if(BlockObjhandle1==NULL)
		{
			DIMSTYLE		DimStyle;
			BLOCKHEADER		BlockHeader;
			OBJHANDLE		BlockObjhandle;
			char			buf[32];
			// Looking for dim style
			DimStyle.Objhandle = PENTDIMENSION(pEntityData)->DimStyleObjhandle;
			if(drwFindTableType_Direct(pDrawing, TAB_DIMSTYLE, FIND_BYHANDLE, &DimStyle)>0)
			{
				// Create a new Dimension Block
				ZeroMemory(&BlockHeader, sizeof(BLOCKHEADER));
				strcpy_s(BlockHeader.Name, "*D");
				strcat(BlockHeader.Name, ltoa(++pDrawing->LastDimBlkNum, buf, 10));
				BlockHeader.Flags = 1;
				BlockHeader.BasePoint.x = 0;
				BlockHeader.BasePoint.y = 0;
				BlockHeader.BasePoint.z = 0;
				BlockHeader.LayerObjhandle = pEntityHeader->LayerObjhandle;
				BlockObjhandle = drwAddBlock_Direct(pDrawing, &BlockHeader);

				if(BlockObjhandle!=NULL)
				{
					DimLinear( pDrawing, BlockObjhandle, pEntityHeader, PENTDIMENSION(pEntityData), &DimStyle );
					PENTDIMENSION(pEntityData)->BlockheaderObjhandle = BlockObjhandle;
				}
			}

		}
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTDIMENSION));
		break;

	default: // Entity is not accepted
		result = FALSE;
	}

	if(!result)
		return FALSE;
	else
		pEntities->EntitiesNumber++;

	return TRUE;
}
#endif

CDrawLinkProperty * CDrawLinkArray::Add(CDrawLinkProperty * pGroup,CClLinkList * pCl)
{
	pGroup = Add(pGroup);
//	if(pCl == NULL)
//		pCl = new CClLinkList();
//	m_pHeadCl->Add(pCl);
	return pGroup;
}

void CDrawLinkArray::SetHdc(HDC hdc,HGLRC hrc)
{
	m_hdc = hdc;
	m_hrc = hrc;
}

CDrawLinkProperty *  CDrawLinkArray::Add(CDrawLinkProperty * pGroup)
{
	CDrawLinkProperty * tmpGroup;
	if(pGroup == NULL)
	{
		pGroup = new CDrawLinkProperty();
//		pGroup->SetTable(&m_Table);
		int size = GetSize();
		CString str;
		str.Format(_T("mycam-%d"),size);
//		pGroup->SetName(str.GetBuffer());
	}
		
	if(m_pHead != NULL)
	{	//add as first node
		int cnt = 1;
		tmpGroup = m_pHead;
		
		//traverse the linked list with the while loop below.
		//tmpGroup->Add(pGroup);
		while(tmpGroup->m_pNext)
		{
			cnt++;
			tmpGroup = tmpGroup->m_pNext;
		}
		tmpGroup->m_pNext = pGroup;
		pGroup->m_pReverse = m_pTail;

	}	
	else
	{//add as last node
		m_pHead = pGroup;
		m_pHead->m_pReverse = NULL;
	}
	m_pTail = pGroup;

//	LAYER layer;
//	memset(&layer,0,sizeof(LAYER));
//	pGroup->SetPropertyLayer(&layer);
	return pGroup;
}

OBJHANDLE CDrawLinkArray::AddBlockHeader(BLOCKHEADER & BlockHeader)
{
	LAYER * pLa;
	LTYPE  * pLt;
	OBJHANDLE	NewBlockObjhandle;

	NewBlockObjhandle = LastObjhandle + 1;
	CDrawLinkProperty * pGroup;
	BlockHeader.Objhandle = NewBlockObjhandle;
	pGroup = new CDrawLinkProperty(&BlockHeader);
	pLa = GetLayerHandle(BlockHeader.LayerObjhandle);
	pLt = GetLineTypeHandle(pLa->LineTypeObjhandle);
	pGroup->SetProperty(pLt,pLa,NULL);

	AddBlock(pGroup);

	LastObjhandle++;
	return BlockHeader.Objhandle;
}

void CDrawLinkArray::AddBlock(CDrawLinkProperty * pGroup)
{
	if(pGroup == NULL)
	{
		pGroup = new CDrawLinkProperty();
//		pGroup->SetTable(&m_Table);
	}
	pGroup->SetRect();
	if(m_pHeadBlock != NULL)
	{	
		m_pTailBlock->m_pNext = pGroup;
		pGroup->m_pReverse = m_pTailBlock;
	}	
	else
	{
		m_pHeadBlock = pGroup;
		m_pHeadBlock->m_pReverse = NULL;
	}
	m_pTailBlock = pGroup;
	BlocksNumber++;
}


void CDrawLinkArray::Add(CDrawLinkProperty * pGroup,LAYER & layer,LTYPE & ltype)
{
	Add(pGroup);
	pGroup->SetPropertyLayer(&layer);
	pGroup->SetPropertyLType(&ltype);

}


ULONG CDrawLinkArray::GetSizeElement()
{
	ULONG i=0;
	CDrawLinkProperty * pGroup = m_pHead;
	while(pGroup)
	{
		i += pGroup->GetSize();
		pGroup = pGroup->m_pNext;
	}
	return i;
}

UINT CDrawLinkArray::GetSizeBlock()
{
	UINT i=0;
	CDrawLinkProperty * pGroup = m_pHeadBlock;
	while(pGroup)
	{
		i++;
		pGroup = pGroup->m_pNext;
	}
	return i;
}
	
UINT CDrawLinkArray::GetSize()
{
	UINT i=0;
	CDrawLinkProperty * pGroup = m_pHead;
	while(pGroup)
	{
		i++;
		pGroup = pGroup->m_pNext;
	}
	return i;
}
	

	
CDrawLinkProperty * CDrawLinkArray::GetAtFormName(CString str)
{
	CDrawLinkProperty * pGroup = m_pHead ;
	while(pGroup)
	{
		if(pGroup->GetName() == str)
		  break;
		pGroup = pGroup->m_pNext;
	}
	return pGroup;
}

void CDrawLinkArray::GetElementCenter(BOOL bLayIgnore, double &cx, double &cy, double &ratio)
{ //  1find the center of the elements.
	CDPoint ptS,ptE,ptCen,ptAng;
	ELEMENT eleExtend;
	eleExtend.Strp = CDPoint(9999999.,9999999.);
	eleExtend.Endp = CDPoint(-9999999.,-9999999.);
	BOOL bExe = FALSE;
	CDrawLinkProperty * pGroup = GetAt(1);

	while(pGroup)
	{
		pGroup->GetHead()->GetElementCenter(bLayIgnore,cx,cy,ratio,eleExtend);
		pGroup = pGroup->m_pNext;
	}

/*
	if(bExe)
	{
		cx = (eleExtend.Strp.x + eleExtend.Endp.x) / 2;
		cy = (eleExtend.Strp.y + eleExtend.Endp.y) / 2;
		ratio = pFrame->m_pDoc->m_pUsual->DefCenterPt(eleExtend.Strp,eleExtend.Endp);
	}
	else
	{
		cx = 0;
		cy = 0;
		ratio = G_Scale;
	}
*/
		cx = (eleExtend.Strp.x + eleExtend.Endp.x) / 2;
		cy = (eleExtend.Strp.y + eleExtend.Endp.y) / 2;
//		ratio = pFrame->m_pDoc->m_pUsual->DefCenterPt(eleExtend.Strp,eleExtend.Endp);
	return;
}

int CDrawLinkArray::GetWindowSelectPoint(CDrawLinkGroup * pGrpAdd,CDPoint ptMin,CDPoint ptMax,int iItem, double Dist, int CutDir)
{
	int cnt=0;
	CDrawLinkProperty * pGroup;
	pGroup = GetAt(0);
	CDraw* pDraw;
	BOOL rt;
	CDPoint ptOrg;
	while(pGroup)
	{
		if(pGroup->IsDraw())
		{
			pDraw = pGroup->GetHead()->GetHead();
			while(pDraw)
			{
				if((iItem & pDraw->GetShapeTypeBits()) > 0)
				{
					ptOrg = pDraw->GetOriginPoint();
					rt = g_DetectRectIn(ptMin.x,ptMin.y,ptMax.x,ptMax.y,ptOrg.x,ptOrg.y);
					if(rt)
					{
						if(CutDir == AUTOCUT_Y)
						 pGrpAdd->DuplicatePointYAxis(pDraw,Dist);  // tube-sheet duplicate along the X axis
						else
						 pGrpAdd->DuplicatePointXAxis(pDraw,Dist); // tube-sheet duplicate along the X axis
					}
				}
				pDraw = pDraw->m_pNext;
			}
		}
		pGroup = pGroup->m_pNext;
	}
	return cnt;
}

CDrawLinkProperty * CDrawLinkArray::GetPropertyLayerHandle(DWORD LayerObjhandle)
{
	CDrawLinkProperty * pGroup = m_pHead;
	BOOL Flag = FALSE;
	while(pGroup!=NULL)
	{
		if(pGroup->GetLayerHandle() == LayerObjhandle)
			return pGroup;
		pGroup = pGroup->m_pNext;
	}
	return pGroup;
}

CDrawLinkProperty * CDrawLinkArray::GetAtHandle(OBJHANDLE hdl)
{
	CDrawLinkProperty * pGroup = m_pHead;
	BOOL Flag = FALSE;
	while(pGroup!=NULL)
	{
		if(pGroup->GetLayerHandle() == hdl)
		{
			break;
		}
		pGroup = pGroup->m_pNext;
	}
	return pGroup;
}


CDrawLinkProperty * CDrawLinkArray::GetAt(int n,bool bOrg)
{
	if(n < 0) return NULL;
	int i = 0;
	CDrawLinkProperty * pGroup = m_pHead;
	BOOL Flag = FALSE;
	if((IsWorkArea() == TRUE) && (bOrg == false))
		return m_pHead;
	while(pGroup!=NULL)
	{
		if(i++ == n)
		{
			Flag = TRUE;
			break;
		}
		pGroup = pGroup->m_pNext;
	}
	
	if(Flag == FALSE) pGroup = NULL;
	
	return pGroup;
}

CDrawLinkProperty * CDrawLinkArray::GetAtNo(int n)
{
	if(n < 0) return NULL;
	int i = 0;
	CDrawLinkProperty * pGroup = m_pHead->m_pNext;
	BOOL Flag = FALSE;
	while(pGroup!=NULL)
	{
		if(i++ == n)
		{
			return pGroup;
		}
		pGroup = pGroup->m_pNext;
	}
	return NULL;
}

int CDrawLinkArray::GetAtNo(CDrawLinkProperty * pFind)
{
	int i = 0;
	CDrawLinkProperty * pGroup = m_pHead;
	BOOL Flag = FALSE;
	while(pGroup!=NULL)
	{
		if(pGroup == pFind)
		{
			return i;
		}
		i++;
		pGroup = pGroup->m_pNext;
	}
	return -1;
}

int CDrawLinkArray::GetAtNoCL(CClLinkList * pFind)
{
	int i = 0;
	CDrawLinkProperty * pGroup = m_pHead;
	BOOL Flag = FALSE;
	while(pGroup!=NULL)
	{
		if(pGroup->GetHeadCL() == pFind)
		{
			return i;
		}
		i++;
		pGroup = pGroup->m_pNext;
	}
	return -1;
}

DWORD CDrawLinkArray::GetBlockLastHandle()
{
	DWORD hdl=0;
	CDrawLinkProperty * pGroup = m_pHeadBlock;
	while(pGroup->m_pNext)
	{
		pGroup = pGroup->m_pNext;
	}
	hdl = pGroup->m_Blocks.Objhandle;
	return hdl;
}

CDrawLinkProperty * CDrawLinkArray::FindBlockHandle(UINT n)
{
	CDrawLinkProperty * pGroup = m_pHeadBlock;
	while(pGroup!=NULL)
	{
		if(pGroup->GetBlockHandle() == n)
		{
			return pGroup;
		}
		pGroup = pGroup->m_pNext;
	}
	return NULL;
}

REALRECT	* CDrawLinkArray::GetRect()
{
	REALRECT	* pRect = NULL;
	CDrawLinkProperty * pHead;
	pHead = m_pHead->m_pNext;
	while(pHead)
	{ //
		pRect = pHead->GetHead()->GetRect();
		if(pRect != NULL)
		{
			return &m_Rect;
		}
		pHead = pHead->m_pNext;
	}
	return NULL;
}

void CDrawLinkArray::SetRect(BOOL bAll)
{
	m_Rect.left = DBL_MAX;
	m_Rect.top = -DBL_MAX;
	m_Rect.right = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;
	REALRECT	* pRect;

	CDrawLinkProperty * pHead;
	pHead = m_pHead->m_pNext;
	while(pHead)
	{ //
		if(pHead->IsDraw() == TRUE)
		{
			if(bAll == TRUE)
				pHead->SetRect(CDrawLinkProperty::SET_BOTH);
			pRect = pHead->GetRect();
			if((pRect != NULL) && (pHead->IsDraw()))
			{
				m_Rect.top = __max(pRect->top, m_Rect.top);
				m_Rect.left = __min(pRect->left, m_Rect.left);
				m_Rect.bottom = __min(pRect->bottom, m_Rect.bottom);
				m_Rect.right = __max(pRect->right, m_Rect.right);
			}
		}
		pHead = pHead->m_pNext;
	}
}

void CDrawLinkArray::MoveDXF_Recovery()
{
	const int size = 1e3; 
	CDrawLinkProperty * pHead;
	pHead = m_pHead->m_pNext;
	double mx,my;
	SetRect();
	mx = (m_Rect.right + m_Rect.left) / 2;
	my = (m_Rect.top + m_Rect.bottom) / 2;
	if((mx > size) || (mx < -size) || (my > size) || (my < -size))
	{
		while(pHead)
		{ //
			pHead->Move(-mx,-my,0);
			pHead = pHead->m_pNext;
		}
	}
}

void CDrawLinkArray::BlockRecovery()
{
	CDrawLinkProperty * pHead;
	CDraw * pDraw;
	pHead = m_pHeadBlock;
	while(pHead)
	{ //
//		pHead->SetRect();
		pDraw = pHead->GetHead()->m_pHead;
		while(pDraw)
		{
			if(pDraw->GetShapeType() == ENT_INSERT)
			{
				if(((CInsert*)pDraw)->GetBlock() == NULL)
				{
					((CInsert*)pDraw)->SetBlock(FindBlockName(((CInsert*)pDraw)->m_blockData.BlockName));
					((CInsert*)pDraw)->GetBlock()->SetRect();
					pDraw->SetRect();
				}
			}
			pDraw = pDraw->m_pNext;
		}
		pHead = pHead->m_pNext;
	}
}
CDrawLinkProperty * CDrawLinkArray::FindBlockName(LPCTSTR stName)
{
	CDrawLinkProperty * pGroup = m_pHeadBlock;
	while(pGroup!=NULL)
	{
		if(_tcscmp(pGroup->GetBlockName(),stName) == 0)
		{
			return pGroup;
		}
		pGroup = pGroup->m_pNext;
	}
	return pGroup;
}

CDrawLinkProperty * CDrawLinkArray::GetAtBlock(int n)
{
	int i = 0;
	CDrawLinkProperty * pGroup = m_pHeadBlock;
	while(pGroup!=NULL)
	{
		if(i++ == n)
		{
			return pGroup;
		}
		pGroup = pGroup->m_pNext;
	}
	return NULL;
}

double CDrawLinkArray::GetLengthCL(int mode)
{
	CDrawLinkProperty * pGroup = m_pHead;
	double lng = 0;
	while(pGroup)
	{
		lng += pGroup->GetHeadCL()->GetLinkLength1st(mode);
		pGroup = pGroup->m_pNext;
	}
	return lng;
}

CClLinkList * CDrawLinkArray::GetAtCL(int n)
{
	if(n < 0) return NULL;
	CDrawLinkProperty * pGroup = m_pHead;
	int i = 0;
	while(pGroup!=NULL)
	{
		if(i++ == n)
		{
			return pGroup->GetHeadCL();
		}
		pGroup = pGroup->m_pNext;
	}
	return NULL;
}

BOOL CDrawLinkArray::TrimNear(CDraw * pTrim, CDPoint pt,BOOL& bInt1st,BOOL& bInt2nd,CDPoint& pt1st,CDPoint& pt2nd)
{
	BOOL rt = FALSE;
	CDrawLinkProperty * pGroup;
	CDraw * pEle;
	int intMode = 0;
	double lng = 1e7;
	double lng1st = 1e7;
	double lng2nd = 1e7;
	CDPoint ptInt;
	bInt1st = FALSE;
	bInt2nd = FALSE;
	pGroup = GetHead();
	int mask = MY_LINE|MY_ARC|MY_CIRCLE|MY_POLYLINE|MY_SPLINE|MY_PATTERN|MY_LWPOLYLINE;

	while(pGroup)
	{
		if((pGroup->IsDraw()) && (pGroup->IsSelected()))
		{
			pEle = pGroup->GetHead()->GetHead();
			while(pEle)
			{
				if(pEle->IsInRect(g_pDrawView->ViewLeft,g_pDrawView->ViewBottom,g_pDrawView->ViewRight,g_pDrawView->ViewTop))
				{
					if((pEle != pTrim) && ((pEle->GetShapeTypeBits() & mask) > 0))
					{
						switch(pEle->GetShapeType())
						{
							case ENT_POLYLINE:
							{
								CDraw * pSub;
								CDPoint ptNear;
								pSub = ((CPolyLine*)pEle)->FindElement(pt,ptNear,lng);
								if(pSub)
									ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
							}break;
							case ENT_LWPOLYLINE:
							{
								((CLWPolyLine*)pEle)->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
							}break;
							case ENT_SPLINE:
							{
								((CSpline_NURBS*)pEle)->GetPolyLine()->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
							}break;
							case ENT_ELLIPSE:
							{
								CDraw * pSub;
								CDPoint ptNear;
								pSub = ((CDrawPattern*)pEle)->GetData()->FindElement(pt,ptNear,lng);
								if(pSub)
									ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
							}break;
							case ENT_RECT:
							{
								CDraw * pSub;
								CDPoint ptNear;
								pSub = ((CDrawPattern*)pEle)->GetData()->FindElement(pt,ptNear,lng);
								if(pSub)
									ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
							}break;
							default:
								ptInt = pTrim->IntersectTrim(pEle,pt,intMode,lng);
								break;
						}
						if((intMode == DIR_TO_START) && (lng < lng1st))
						{  // nearest point (trace start)
							lng1st = lng;
							pt1st = ptInt;
							bInt1st = TRUE;
						}
						else if((intMode == DIR_TO_END) && (lng < lng2nd))
						{  // nearest point (trace start)
							lng2nd = lng;
							pt2nd = ptInt;
							bInt2nd = TRUE;
						}
						else if(intMode == DIR_TO_BOTH)
						{  // // both directions: find nearest and compare start/end
							if(lng < lng2nd)
							{
								lng2nd = lng;
								pt2nd = ptInt;
								bInt2nd = TRUE;
							}
							ptInt = pTrim->IntersectTrim(pEle,pt,intMode,lng,FALSE);
							if(lng < lng1st)
							{
								lng1st = lng;
								pt1st = ptInt;
								bInt1st = TRUE;
							}
						}
						else if((intMode == 4) || (intMode == 5))
						{ // nearest to trace
		onemore:						
							if(lng < lng1st)
							{
								lng1st = lng;
								pt1st = ptInt;
								bInt1st = TRUE;
							}
							lng = pTrim->GetLength() - lng;
							if(lng < lng2nd)
							{
								lng2nd = lng;
								pt2nd = ptInt;
								bInt2nd = TRUE;
							}
							if(intMode == 5)
							{
								ptInt = pTrim->IntersectTrim(pEle,pt,intMode,lng,FALSE);
								intMode = 4;
								goto onemore;
							}
						}
					}
				}
				pEle = pEle->m_pNext;
			}
		}
		pGroup = pGroup->m_pNext;
	}
	return rt;
}

BOOL CDrawLinkArray::ExtendNear(CDraw * pTrim, CDPoint pt,int & bInt1st,CDPoint& pt1st)
{
	ELEMENT ele;
	BOOL rt = FALSE;
	CDrawLinkProperty * pGroup;
	CDraw * pEle;
	int intMode = 0;
	double lng = 1e7;
	double lng1st = 1e7;
	double lng2nd = 1e7;
	double ang = 0.;
	switch(pTrim->GetShapeType())
	{
		case ENT_ARC:
		{
			if(pt.Length(pTrim->GetPoint(TRUE)) < pt.Length(pTrim->GetPoint(FALSE)))
			{
				ang = pTrim->GetAngle(TRUE);
				bInt1st = TRUE;
			}
			else
			{
				ang = pTrim->GetAngle(FALSE);
				bInt1st = FALSE;
			}
		}break;
		case ENT_LINE:
		{
			if(pt.Length(pTrim->GetPoint(TRUE)) < pt.Length(pTrim->GetPoint(FALSE)))
			{
				ang = pTrim->GetAngle(FALSE);
				bInt1st = TRUE;
			}
			else
			{
				ang = pTrim->GetAngle(TRUE);
				bInt1st = FALSE;
			}
		}break;
	}
	CDPoint ptInt;
	pGroup = GetHead();
	int mask = MY_LINE|MY_ARC|MY_CIRCLE;//|MY_POLYLINE|MY_SPLINE|MY_LWPOLYLINE;
	while(pGroup)
	{
		if((pGroup->IsDraw()) && (pGroup->IsSelected()))
		{
			pEle = pGroup->GetHead()->GetHead();
			while(pEle)
			{
				if(pEle->IsInRect(g_pDrawView->ViewLeft,g_pDrawView->ViewBottom,g_pDrawView->ViewRight,g_pDrawView->ViewTop))
				{
					if((pEle != pTrim) && ((pEle->GetShapeTypeBits() & mask) > 0))
					{
						switch(pEle->GetShapeType())
						{
							case ENT_POLYLINE:
							{
								CDraw * pSub;
								CDPoint ptNear;
								pSub = ((CPolyLine*)pEle)->FindElement(pt,ptNear,lng);
								if(pSub)
									ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
							}break;
							case ENT_LWPOLYLINE:
							{
								((CLWPolyLine*)pEle)->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
							}break;
							case ENT_SPLINE:
							{
								((CSpline_NURBS*)pEle)->GetPolyLine()->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
							}break;
							case ENT_ELLIPSE:
							{
								CDraw * pSub;
								CDPoint ptNear;
								pSub = ((CDrawPattern*)pEle)->GetData()->FindElement(pt,ptNear,lng);
								if(pSub)
									ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
							}break;
							case ENT_RECT:
							{
								CDraw * pSub;
								CDPoint ptNear;
								pSub = ((CDrawPattern*)pEle)->GetData()->FindElement(pt,ptNear,lng);
								if(pSub)
									ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
							}break;
							default:
								intMode = pTrim->IntersectExtend(bInt1st,ang,pEle,pt,ptInt,lng);
								break;
						}
						if(intMode == TRUE)
						{  // nearest point (trace start)
							if(lng < lng1st)
							{
								lng1st = lng;
								pt1st = ptInt;
								rt = TRUE ;
							}
						}
					}
				}
				pEle = pEle->m_pNext;
			}
		}
		pGroup = pGroup->m_pNext;
	}
	rt += bInt1st << 1;
	return rt;
}

CSize CDrawLinkArray::GetMaxDistance(CDC * pDC,CClLinkList * pClLink,CWireData * pList,int row,int nBit)
{
	CString str;
	CSize szinf;
	int szmax = 0;
	int i;
	int cnt = pList->GetCutNoGrid();
	CString off;
	str.Format(_T("<%s>"),pList->GetFileName());
	szinf = pDC->GetTextExtent(str,str.GetLength());
	szmax = szinf.cx;
	for(i = row; i < (cnt+row); i++)
	{
		str = GetInforCondition(pClLink,row,nBit);
		szinf = pDC->GetTextExtent(str,str.GetLength());
		if(szinf.cx > szmax)
			szmax = szinf.cx;
	}
	szinf.cx = szmax;
	szinf.cy = i;
	return szinf;
}

int CDrawLinkArray::OnPrintGroupInfor(int nBit,int mode,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,int pos_x)
{
	CSize sz = pDC->GetTextExtent(_T("��"),1);
	int xx,yy;
	int xshift = 3;
	int yshift = 3;
	CPtrList m_listCnd;
	CClLinkList * pList;
	CWireData* pData;
	CString str;	
	pList = GetAtCL(pView->layer);
	pList->SearchCondition(m_listCnd);
	double angMin = fabs(g_GetAngleTaperMin());
	int cnt = 0;
	CRect rectdraw;
	CSize szinf;

	if(mode == 0)
	{
		yy = pInfo->m_rectDraw.top - MARGIN_Y;
	}
	else if(mode == 1)
	{ // vertical arrangement
		int row = 0;
		POSITION pos = m_listCnd.GetHeadPosition();
		szinf = 0;
		while (pos != NULL)
		{
			pData = (CWireData*)m_listCnd.GetNext(pos);
			szinf = GetMaxDistance(pDC,pList,pData,row,nBit);
			if(xshift < szinf.cx)
				xshift = szinf.cx;
			row = szinf.cy;
			szinf = OnPrintText(false,nBit,sz,szinf,yshift,pData,1,1,pDC);
			if(xshift < szinf.cx)
				xshift = szinf.cx;
		}

		xx = 	pInfo->m_rectDraw.right-(xshift+MARGIN_X);
		yy = pInfo->m_rectDraw.top - MARGIN_Y;
		row = 0;
		pos = m_listCnd.GetHeadPosition();
		while (pos != NULL)
		{
			pData = (CWireData*)m_listCnd.GetNext(pos);
			if((nBit & 0x400) > 0)
			{
 				str.Format(_T("<%s>"),pData->GetFileName());
				pDC->TextOut(xx,yy,str);
			}
			else
			{
				yy += (sz.cy + yshift);
			}
			if((nBit & 0x10) > 0)
			{
				yy -= (sz.cy + yshift);
				str.Format(_T(" CR=%s"),pData->GetClearance_Str());
				pDC->TextOut(xx,yy,str);
			}
			cnt = pData->GetCutNoGrid();
			for(int i = 0; i < cnt; i++)
			{
				str = GetInforCondition(pList,row,nBit);
				if(str.IsEmpty() == false)
				{
					yy -= (sz.cy + yshift);
					pDC->TextOut(xx,yy,str);
				}
				row++;
			}
			szinf = OnPrintText(true,nBit,sz,szinf,yshift,pData,xx,yy,pDC);
			yy = szinf.cy;
			yy -= (int)(sz.cy +(sz.cy * 0.5));
		}
	}
	else if(mode == 2) // horizontal arrangement
	{
		const int mg_x = 10;
		int row = 0;
		int szmax  = 0;
		xx = 	pos_x + 10;
		yy = pInfo->m_rectDraw.top - MARGIN_Y;
		szmax = 0;
		POSITION pos = m_listCnd.GetHeadPosition();
		while (pos != NULL)
		{
			pData = (CWireData*)m_listCnd.GetNext(pos);
			szinf = GetMaxDistance(pDC,pList,pData,row,nBit);
			xshift = szinf.cx;
			szinf = OnPrintText(false,nBit,sz,szinf,yshift,pData,xx,yy,pDC);
			if(xshift < szinf.cx)
				xshift = szinf.cx;
			cnt = pData->GetCutNoGrid();
//			yy = pInfo->m_rectDraw.bottom + (sz.cy * (cnt+1)) + 50;
			yy = pInfo->m_rectDraw.top - MARGIN_Y;
			if((nBit & 0x400) > 0)
			{
 				str.Format(_T("<%s>"),pData->GetFileName());
				pDC->TextOut(xx,yy,str);
			}
			else
			{
				yy += (sz.cy + yshift);
			}
			if((nBit & 0x10) > 0)
			{
				yy -= (sz.cy + yshift);
				str.Format(_T(" CR=%s"),pData->GetClearance_Str());
				CSize sztemp = pDC->GetTextExtent(str,str.GetLength());
				if(sztemp.cx > szinf.cx)
					szinf = sztemp.cx;
				pDC->TextOut(xx,yy,str);
			}
			CString off;
			for(int i = 0; i < cnt; i++)
			{
				str = GetInforCondition(pList,row,nBit);
				if(str.IsEmpty() == false)
				{
					yy -= (sz.cy + yshift);
					pDC->TextOut(xx,yy,str);
				}
				row++;
			}
			OnPrintText(true,nBit,sz,szinf,yshift,pData,xx,yy,pDC);
			xx += xshift + mg_x;
		}
		yy = pInfo->m_rectDraw.top - 10;
	}

	return yy;
}

CSize CDrawLinkArray::OnPrintText(bool bPrint,UINT nBit,CSize sz,CSize szinf,int yshift,CWireData* pData,int xx,int yy, CDC* pDC)
{
	CString str,szTemp;
	CSize szMax;
	if(pData->IsTaperCutOne() == TRUE)
	{
		if((nBit & 0x100) > 0)
		{
			g_DoubleToStr(2,pData->GetTaperHt(),&szTemp);
			str.Format(_T(" Z1=%s"),szTemp);
			CSize sztemp = pDC->GetTextExtent(szTemp,szTemp.GetLength());
			if(sztemp.cx > szinf.cx)
				szinf = sztemp.cx;
			if(bPrint)
			{
				yy -= (sz.cy + yshift);
				pDC->TextOut(xx,yy,str);
			}
		}
		if((nBit & 0x200) > 0)
		{
			g_DoubleToStr(2,pData->GetTaperEndHt(),&szTemp);
			str.Format(_T(" Z5=%s"),szTemp);
			CSize sztemp = pDC->GetTextExtent(str,str.GetLength());
			if(sztemp.cx > szinf.cx)
				szinf = sztemp.cx;
			if(bPrint)
			{
				yy -= (sz.cy + yshift);
				pDC->TextOut(xx,yy,str);
			}
		}
		if((nBit & 0x20) > 0)
		{
			str.Format(_T(" ����=%s"),pData->GetLandHeight_Str());
			CSize sztemp = pDC->GetTextExtent(str,str.GetLength());
			if(sztemp.cx > szinf.cx)
				szinf = sztemp.cx;
			if(bPrint)
			{
				yy -= (sz.cy + yshift);
				pDC->TextOut(xx,yy,str);
			}
		}
	}
	if((nBit & 0x80) > 0)
	{
		CString strTemp;
		strTemp.Format(_T(" %s"),pData->GetComment());
		int cnt;
		while(1)
		{
			if(strTemp.GetLength() == 0)
				break;
			cnt = strTemp.Find(_T(';'));
			if(cnt == -1)
				str = strTemp;
			else
			{
				str = strTemp.Left(cnt);
				strTemp = strTemp.Mid(cnt+1);
				strTemp = ' ' + strTemp;
			}
			CSize sztemp = pDC->GetTextExtent(str,str.GetLength());
			if(sztemp.cx > szinf.cx)
				szinf.cx = sztemp.cx;
			if(bPrint)
			{
				yy -= (sz.cy + yshift);
				pDC->TextOut(xx,yy,str);
			}
			if(cnt == -1)
				break;
		}
	}
	szMax.cx = szinf.cx;
	szMax.cy = yy;
	return szMax;
}

/*
  CString strarr;
	strarr.LoadString(IDS_MESSAGE_1083);
	{ CString strTrans = CLangManager::GetInstance()->GetMenuItemString(strarr); if (!strTrans.IsEmpty()) strarr = strTrans; }
	CString stri;

//	const char *headers[MAX_ROW_GRID-1] = strarr;
	int j;
	CString  pName;
	for(int i = 0; i < m_grid.m_nCol; i++)
	{
		item.col = i;
		item.row = 0;
		j = strarr.Find(_T(","));
		if(j < 0)
		{
			stri = strarr;
			strarr.Empty();
		}
		else
		{
			stri = strarr.Left(j);
			strarr = strarr.Mid(j+1);
		}
//		item.strText.Format(_T("%s"), stri);
		item.strText.Format(_T("%s"), stri);
		m_grid.SetItem(&item);
	}
*/
CSize CDrawLinkArray::OnPrintCompanyInfor(CDC* pDC, CPrintInfo* pInfo,VIEW * pView)
{
	CWinApp *pApp = AfxGetApp();
	pDC->SetTextAlign(TA_LEFT);
	int x,y,lngtitle,lngname,mx,my;
	x = pInfo->m_rectDraw.right - MARGIN_X;
	y = pInfo->m_rectDraw.bottom + 5;//MARGIN_Y;
	CSize sz,sz_pos;
	lngname = 500;
	lngtitle = 0;
  CString strarr;
	strarr.LoadString(IDS_MESSAGE_PRT);
	CString	striniInfo[4];
	SplitStringTrim(strarr,_T(','),striniInfo,4);
	CString	strInfo[4];
	strInfo[0] = pApp->GetProfileString(_T("EMT_INFO"), _T("COMPANY"), _T(""));
	strInfo[1] = pApp->GetProfileString(_T("EMT_INFO"), _T("NAME_PRODUCT"), _T(""));
	strInfo[2] = pApp->GetProfileString(_T("EMT_INFO"), _T("NAME_DRAW"), _T(""));
	strInfo[3] = pApp->GetProfileString(_T("EMT_INFO"), _T("THICK"), _T(""));
	CString str;
	for(int i=0;i<4;i++)
	{
		str = striniInfo[i];
		sz = pDC->GetTextExtent(str,str.GetLength());
		if(sz.cx > lngtitle) lngtitle = sz.cx;
	}
	for(int i=0;i<4;i++)
	{
		if(strInfo[i].GetLength() > 0)
		{
			str = strInfo[i];
			sz = pDC->GetTextExtent(str,str.GetLength());
			if(sz.cx > lngname) lngname = sz.cx;
		}
	}
	mx = x - (lngtitle + lngname + 20);
	my = y;
  CRect   rc,rc1;
	rc.bottom = y;
	rc.left = mx;
	rc.right = x - (lngname + 10);

	rc1.bottom = y;
	rc1.right = x;
	rc1.left = x - (lngname + 10);

  int nPrevBkMode = pDC->SetBkMode(TRANSPARENT);
	for(int i=3;i>=0;i--)
	{
		my += (sz.cy+(sz.cy/2));
		rc.top = my;
		rc1.top = my;
	  pDC->DrawText( striniInfo[i], &rc, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX | DT_VCENTER);
	  pDC->DrawText( strInfo[i], &rc1, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX | DT_VCENTER);
		rc.bottom = rc.top;
		rc1.bottom = rc.top;
		pDC->MoveTo(x,my);
		pDC->LineTo(mx,my);
	}
  pDC->SetBkMode(nPrevBkMode);

	pDC->MoveTo(mx,y);
	pDC->LineTo(mx,my);
	mx = x - (lngname + 10);
	pDC->MoveTo(mx,y);
	pDC->LineTo(mx,my);

	return sz_pos;
}
int CDrawLinkArray::OnPrintInfor(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,double scale,CSize sz)
{
	CClLinkList * pCL;
	CWinApp *pApp = AfxGetApp();
	CSize szword;
	int xx,yy,lngword;
	lngword = 0;
	int yshift = 3;
	xx = pInfo->m_rectDraw.left + MARGIN_X;
	yy = pInfo->m_rectDraw.top - MARGIN_Y;

	pDC->SetTextAlign(TA_LEFT);

	HEADER_UNIT data,unit;
	CString str;
	memset(&data,0,sizeof(HEADER_UNIT));
	memset(&unit,0,sizeof(HEADER_UNIT));
	BOOL rt = 	pApp->GetProfileInt(_T("PRINT"), _T("DIANO"), 0);
	if(rt == 1)
	{
		str = pApp->GetProfileString(_T("PRINT"), _T("LESSRAD"), _T("0"));
		unit.lngsmall = _ttof(str);
	}
	CalculateData_Transaction(&unit,&data);

	CTime t = CTime::GetCurrentTime();
 	str.Format(_T("Date : %d/ %d/ %d"),t.GetYear(),t.GetMonth(),t.GetDay());
	pDC->TextOut(xx,yy,str);
	szword = pDC->GetTextExtent(str,str.GetLength());
	if(szword.cx > lngword) lngword = szword.cx;

	yy -= (sz.cy + yshift);
 	str.Format(_T("Scale : %0.3f"),scale);
	pDC->TextOut(xx,yy,str);
	szword = pDC->GetTextExtent(str,str.GetLength());
	if(szword.cx > lngword) lngword = szword.cx;

	yy -= (sz.cy + yshift);
	str = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
	str += ".nc";
	str = _T("NCfile : ") + str;
	pDC->TextOut(xx,yy,str);
	szword = pDC->GetTextExtent(str,str.GetLength());
	if(szword.cx > lngword) lngword = szword.cx;

	yy -= (sz.cy + yshift);
	double x,y;
	pCL = GetAt(pView->layer)->GetHeadCL();
	x = pCL->GetLinkHomeStartPoint().x - m_pView->Origin_X;
	y = pCL->GetLinkHomeStartPoint().y - m_pView->Origin_Y;
	CString strx,stry;
	g_DoubleToStr(3,x,&strx);
	g_DoubleToStr(3,y,&stry);
	str.Format(_T("Start Pt (X%s Y%s)"),strx,stry);
	pDC->TextOut(xx,yy,str);
	szword = pDC->GetTextExtent(str,str.GetLength());
	if(szword.cx > lngword) lngword = szword.cx;

	yy -= (sz.cy + yshift);
	str.Format(_T("Cutting length = %0.1fmm"),data.addRate[UNIT_LNG]);
	pDC->TextOut(xx,yy,str);
	szword = pDC->GetTextExtent(str,str.GetLength());
	if(szword.cx > lngword) lngword = szword.cx;

	yy -= (sz.cy + yshift);
	str.Format(_T("Sub %0.1f mm workpieces = %d"),unit.lngsmall,(int)data.addRate[UNIT_SHORT]);
	pDC->TextOut(xx,yy,str);
	szword = pDC->GetTextExtent(str,str.GetLength());
	if(szword.cx > lngword) lngword = szword.cx;

	return lngword + MARGIN_X;
}

bool CDrawLinkArray::OnPrintGroupStartPt(int posiy,BOOL bCutLng,CDC* pDC, CPrintInfo* pInfo,VIEW * pView)
{
	bool rt = true;
	CClLinkList * pCL;
	CSize sz = pDC->GetTextExtent(_T("��"),1);
	pDC->SetTextAlign(TA_LEFT);
	pCL = GetAt(pView->layer)->GetHeadCL();
	CDPoint ptOrg = GetAt(pView->layer)->GetOriginPoint();
	int size = pCL->GetSize();
	CString str;
	int xx,yy,my;
	yy = posiy;
	my =sz.cy;
	int xshift = 3;
	int yshift = 3;
	CCl_Group * pGp;
	double x,y;
	CString strx,stry,strln;
	xx = 0;
	pGp = pCL->GetAt(0);
	int cnt = 1;
	CStringArray arrstr;
	str=_T("<<StartPt>>");
	sz = pDC->GetTextExtent(str,str.GetLength());
	arrstr.Add(str);
	xx = sz.cx;
	while(pGp)
	{
		x = pGp->GetHomeStartPoint().x - ptOrg.x;
		y = pGp->GetHomeStartPoint().y - ptOrg.y;
		g_DoubleToStr(3,x,&strx);
		g_DoubleToStr(3,y,&stry);
		if(bCutLng == TRUE)
		{
			g_DoubleToStr(2,pGp->GetLength(),&strln);
			str.Format(_T("%d(X%s Y%s)(L=%s)"),cnt,strx,stry,strln);
		}
		else
			str.Format(_T("%d(X%s Y%s)"),cnt,strx,stry);
		sz = pDC->GetTextExtent(str,str.GetLength());
		if(sz.cx > xx)
			xx = sz.cx;

		arrstr.Add(str);
		cnt++;
		pGp = pGp->m_pNext;
	}
	xx = pInfo->m_rectDraw.right - (xx + 20);
	cnt = arrstr.GetSize(); 

	int  maxline = yy - (cnt * (my + yshift));
	if(maxline < 50)
		return false;
	for(int i=0; i < cnt; i++)
	{
		yy -= (my + yshift);
		str = arrstr.GetAt(i);
		pDC->TextOut(xx,yy,str);
	}
	return true;
}

void CDrawLinkArray::OnBeginPrinting(int lay,CDC* pDC, CPrintInfo* pInfo)
{
    ASSERT(pDC && pInfo);
    if (!pDC || !pInfo) return;
    CSize PaperPixelsPerInch(pDC->GetDeviceCaps(LOGPIXELSX), pDC->GetDeviceCaps(LOGPIXELSY));

    // Create the printer font
    int nFontSize = -10;
    CString strFontName = _T("Arial");
    m_PrinterFont.CreateFont(nFontSize, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);

    CFont *pOldFont = pDC->SelectObject(&m_PrinterFont);

    // Get the average character width (in GridCtrl units) and hence the margins
//    m_CharSize = pDC->GetTextExtent(_T("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSATUVWXYZ"),52);
    m_CharSize = pDC->GetTextExtent(_T("�ѱ����α׷�"),6);
    m_CharSize.cx /= 6;

//    int nMargins = (m_nLeftMargin+m_nRightMargin)*m_CharSize.cx;
    m_PaperSize = CSize(pDC->GetDeviceCaps(HORZRES), pDC->GetDeviceCaps(VERTRES));
//    m_LogicalPageSize.cx = GetVirtualWidth()+nMargins;

#ifdef _WIN32_WCE
    m_LogicalPageSize.cy = (m_LogicalPageSize.cx * m_PaperSize.cy) / m_PaperSize.cx;
#else
    m_LogicalPageSize.cy = MulDiv(m_LogicalPageSize.cx, m_PaperSize.cy, m_PaperSize.cx);
#endif

    m_nNumPages = 1;
    pInfo->SetMaxPage(m_nNumPages);

    // Set up the print info
		CClLinkList * pCL;
		pCL= GetAt(lay)->GetHeadCL();
		int size = pCL->GetSize();
		m_nNumPages = size % noPrintFulltRow;
		pInfo->SetMaxPage(m_nNumPages);
    pInfo->m_nCurPage = 1;                        // start printing at page# 1

    pDC->SelectObject(pOldFont);
}

void CDrawLinkArray::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
    m_PrinterFont.DeleteObject();
}// Clean up after printing


void CDrawLinkArray::Print(int lay,CDC* pDC, CPrintInfo* pInfo)
{
	pDC->m_bPrinting = TRUE;
//	pDC->SetROP2(R2_COPYPEN);
	CString strTitle;
  strTitle.LoadString(AFX_IDS_APP_TITLE);

  DOCINFO di;                                 // Initialise print doc details
  memset(&di, 0, sizeof (DOCINFO));
  di.cbSize = sizeof (DOCINFO);
  di.lpszDocName = strTitle;

  BOOL bPrintingOK = pDC->StartDoc(&di);        // Begin a new print job

	pInfo->m_rectDraw.SetRect(0,0, pDC->GetDeviceCaps(HORZRES), pDC->GetDeviceCaps(VERTRES));
	OnBeginPrinting(lay,pDC, pInfo); 
	pDC->StartPage();       
	pInfo->m_nCurPage = 1;  // begin new page


	pDC->EndDoc(); 
	OnEndPrinting(pDC, pInfo); 
}

void CDrawLinkArray::OnPrint(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect)
{
	CDPoint ptLL,ptUR;
	CDrawLinkProperty * pGroup;

	CWinApp *pApp = AfxGetApp();


	int yshift = 3;
	int xshift = 3;
	int pos_x;
	CSize pos_company;
	double dHt_Txt,ht;
	CString str = pApp->GetProfileString(_T("PRINT"), _T("HT_TXT"), _T("3.5"));
	int nEntity = pApp->GetProfileInt(_T("PRINT"), _T("ENTITY"), 0);
	int nColor = pApp->GetProfileInt(_T("PRINT"), _T("COLOR_MODE"), 1);
	int nWidth = pApp->GetProfileInt(_T("PRINT"), _T("DRAW_WIDTH"), 1);
	int bRapirNumber = pApp->GetProfileInt(_T("PRINT"), _T("RAPID_NUM"), 1);
	int bRapidDraw = pApp->GetProfileInt(_T("PRINT"), _T("RAPID_DRAW"), 0);
	int nBit,bNextPage;
	nBit = pApp->GetProfileInt(_T("PRINT"), _T("SYMBOL_MODE"), 0);
	bNextPage = nBit  & 1;
	nBit >>= 1;
	bRapirNumber += bRapidDraw << 1;

	CSize sz = pDC->GetTextExtent(_T("��"),1);
	dHt_Txt = _wtof(str);
	ht = dHt_Txt;
	
///////////////////////////////////////////////////////////////
//  draw the border
	CDPoint pt1,ptx,pty;
	pt1 = GetAt(pView->layer)->GetOriginPoint();
	ptx = pt1;
	pty = pt1;
	double scale = ptBase.z;
	CLine linex,liney;
	ptx.x += (20/scale);
	pty.y += (20/scale);

	linex.SetPoint(pt1);
	linex.SetPoint(ptx,FALSE);
	linex.OnPrint(m_hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,3);

	liney.SetPoint(pt1);
	liney.SetPoint(pty,FALSE);
	liney.OnPrint(m_hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,3);

	CDraw * pIns;
	pIns = new CInsert();
	CDrawLinkProperty * pBlock;
	pBlock = FindBlockHandle(NO_BLOCK_ARROW);
	((CInsert*)pIns)->SetBlockHeader(pBlock->GetBlockHeader());
	((CInsert*)pIns)->SetBlockHandle(1);
	((CInsert*)pIns)->SetBlock(pBlock);
	((CInsert*)pIns)->SetMovePoint(ptx.x,ptx.y,0,2.5/scale,2.5/scale,1,0);
	pIns->SetRect();
	pIns->OnPrint(m_hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,3);
	pIns->SetOriginPoint(pty);
	pIns->Rotate(pty,PI/2);
	pIns->SetRect();
	pIns->OnPrint(m_hdc,pDC,pInfo,pView,ptBase,rect,RGB(0,0,0),LINETYPE_CONTINUOS,3);
	delete pIns;

	ptx.x += 1.5;
	pty.y -= 1.5;
	str = "X";
//	g_PrintText(pDC,pInfo,RGB(0,0,0),ptBase,ptx,&rect,&str,3.,3,0);
	pty.x -= 1.5;
	pty.y += 1.5;
	str = "Y";
//	g_PrintText(pDC,pInfo,RGB(0,0,0),ptBase,pty,&rect,&str,3.,3,0);

///////////////////////////////////////////////
//outline
	int boutline = pApp->GetProfileInt(_T("PRINT"), _T("OUTLINE"), 1);
	if(boutline)
	{
		pDC->MoveTo(pInfo->m_rectDraw.left+MARGIN_X-5,pInfo->m_rectDraw.bottom+5);
		pDC->LineTo(pInfo->m_rectDraw.left+MARGIN_X-5,pInfo->m_rectDraw.top-MARGIN_Y+5);
		pDC->LineTo(pInfo->m_rectDraw.right-MARGIN_X+5,pInfo->m_rectDraw.top-MARGIN_Y+5);
		pDC->LineTo(pInfo->m_rectDraw.right-MARGIN_X+5,pInfo->m_rectDraw.bottom+5);
		pDC->LineTo(pInfo->m_rectDraw.left+MARGIN_X-5,pInfo->m_rectDraw.bottom+5);
	}
/////////////////////////////////////////////////////
	pGroup = m_pHead;
	while(pGroup)
	{
		if(pGroup->IsDraw())
		{
			if((nEntity == 0) || (nEntity == 1))
					pGroup->GetHead()->OnPrint(m_hdc,pDC,pInfo,pView,ptBase,rect,nColor);
		}
		if((nEntity == 0) || (nEntity == 2))
		{
			pGroup->GetHeadCL()->OnPrint(m_hdc,pDC,pInfo,pView,ptBase,rect,nColor,ht,nWidth,bRapirNumber);
		}
		pGroup = pGroup->m_pNext;
	}

	pos_x = OnPrintInfor(pDC,pInfo,pView,ptBase.z,sz);
	BOOL brt = pApp->GetProfileInt(_T("PRINT"), _T("COMMENT"), 0);
	if(brt == TRUE)  // comment
	{
		pos_x = OnPrintInfor(pDC,pInfo,pView,ptBase.z,sz);
		pos_company = OnPrintCompanyInfor(pDC, pInfo,pView);
	}

	if((nBit & 0x40) > 0)
	{
		str = ::AfxGetApp()->GetProfileString(_T("DIRECTORY"), _T("DIR_EMT"), _T(""));
		pDC->TextOut(pInfo->m_rectDraw.left + MARGIN_X,pInfo->m_rectDraw.bottom+sz.cy+5,str);
	}

	int yy;
	int nGroupInfo = pApp->GetProfileInt(_T("PRINT"), _T("GROUP_INFO"), 0);
//group info
	yy = OnPrintGroupInfor(nBit,nGroupInfo,pDC,pInfo,pView,pos_x+10);

	brt = pApp->GetProfileInt(_T("PRINT"), _T("START"), 0);
//start point
	if(brt == TRUE)
	{
		BOOL bCutLng = pApp->GetProfileInt(_T("PRINT"), _T("ISLESS"), 1);
		OnPrintGroupStartPt(yy,bCutLng,pDC,pInfo,pView);
	}
}

CString CDrawLinkArray::GetInforCondition(CClLinkList * pList,int row,int nBit)
{
	CString str,stTemp,off;
	int bOff,bEle,bFeed,bTaper;
	bOff = nBit  & 1;
	bEle = nBit  & 2;
	bFeed = nBit  & 4;
	bTaper = nBit  & 8;
	str.Empty();
	if(bOff)
	{
		str.Format(_T(" H%d="),(int)pList->m_offValue[row][0]);
		g_DoubleToStr(3,pList->m_offValue[row][1],&off);
		stTemp.Format(_T("%s"),off);
		str += stTemp;
	}
	if(bEle)
	{
//		g_DoubleToStr(3,pList->m_offValue[row][2],&off);
		stTemp.Format(_T(" E=%d"),(int)pList->m_offValue[row][2]);
		str += stTemp;
	}
	if(bFeed)
	{
		g_DoubleToStr(3,pList->m_offValue[row][3],&off);
		stTemp.Format(_T(" F%s"),off);
		str += stTemp;
	}
	if(bTaper)
	{
		g_DoubleToStr(3,pList->m_offValue[row][4],&off);
		stTemp.Format(_T(" T%s"),off);
		str += stTemp;
	}
	return str;
}
void CDrawLinkArray::OnPrintStartPosition(CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect)
{
	CDPoint ptLL,ptUR;
	CDrawLinkProperty * pGroup;

	CWinApp *pApp = AfxGetApp();


	const int yshift = 3;
	double dHt_Txt,ht;
	CString str = pApp->GetProfileString(_T("PRINT"), _T("HT_TXT"), _T("3.5"));
	int nEntity = pApp->GetProfileInt(_T("PRINT"), _T("ENTITY"), 0);
	int nColor = pApp->GetProfileInt(_T("PRINT"), _T("COLOR_MODE"), 1);
	int nWidth = pApp->GetProfileInt(_T("PRINT"), _T("DRAW_WIDTH"), 1);
	int bRapidDraw = pApp->GetProfileInt(_T("PRINT"), _T("RAPID_DRAW"), 0);
	int bRapirNumber = pApp->GetProfileInt(_T("PRINT"), _T("RAPID_NUM"), 1);
	int bNextPage = pApp->GetProfileInt(_T("PRINT"), _T("SYMBOL_MODE"), 0);
	BOOL brt = pApp->GetProfileInt(_T("PRINT"), _T("START"), 0);
	BOOL bCutLng = pApp->GetProfileInt(_T("PRINT"), _T("ISLESS"), 1);
	bRapirNumber += bRapidDraw << 1;
	bRapirNumber += bNextPage << 2;
	bRapirNumber += brt << 3;
	bRapirNumber += bCutLng << 4;

	dHt_Txt = _wtof(str);
	ht = dHt_Txt;
	dHt_Txt *= 10;
	dHt_Txt = fabs(dHt_Txt);
	
	if((brt == TRUE) || (bCutLng == TRUE))// cut length
	{
		pGroup = m_pHead;
		while(pGroup)
		{
			pGroup->GetHeadCL()->OnPrintStartPosition(m_hdc,pDC,pInfo,pView,ptBase,rect,nColor,ht,nWidth,bRapirNumber);
			pGroup = pGroup->m_pNext;
		}
	}

}

#define TEXT_SIZE_UCS 14
void CDrawLinkArray::DrawOriginUCS(PVIEW pView,HDC hdc)
{
	CPoint pt1,pt2,pt3;
	HFONT		font, oldfont;
	LOGFONT logfont;


	ZeroMemory(&logfont, sizeof(LOGFONT));
 	GetObject(GetStockObject(SYSTEM_FONT), sizeof(logfont), &logfont);
	strcpy((char *)&logfont.lfFaceName, "Times New Roman");
	logfont.lfHeight = -MulDiv(int(TEXT_SIZE_UCS), GetDeviceCaps(hdc, LOGPIXELSY), 72);
	font = CreateFontIndirect(&logfont);
	oldfont = (HFONT)SelectObject(hdc, font);
	SetTextAlign(hdc,0);

	HPEN hpen,hOldPen;
	CPen pen(PS_SOLID, 1,RGB(0,128,0));
	hpen = (HPEN)pen;
	hOldPen = (HPEN)SelectObject(hdc,hpen);
	SetBkMode(hdc,TRANSPARENT);
	SetTextColor(hdc,RGB(0,128,0));
  CSize sz;
	CDPoint pts,pto,pts1,pts2;

	pts = GetAt(pView->layer)->GetOriginPoint();

	pt1 = pts.Real2Screen(pView);
	pt2 = pt1;
	pt2.x += 50;
	pt3 = pt1;
	pt3.y -= 50;

///////// draw the cutting line.
	MoveToEx(hdc,pt2.x,pt2.y,NULL);
	LineTo(hdc,pt1.x,pt1.y);
	LineTo(hdc,pt3.x,pt3.y);
	GetTextExtentPoint32(hdc,_T("X"),1,&sz);
//		pDC->TextOut(pt2.x,pt2.y-sz.cy/2, "X");
	TextOut(hdc,pt2.x+5,pt2.y-sz.cy/2,_T("X"),1);
	TextOut(hdc,pt3.x-sz.cx/2,pt3.y-sz.cy/2-8,_T("Y"),1);
  
	SelectObject(hdc,hOldPen);
  SelectObject(hdc,oldfont);
	DeleteObject(pen);
	DeleteObject(font);
}

void CDrawLinkArray::PrintMessage(HWND hwnd,int mode,int wint,CDPoint * ptOrg)
{
	CDrawLinkProperty * pGroup;
	pGroup = m_pHead->m_pNext;
	CDraw * pDraw;
	CString str;
	int i =1;
	while(pGroup)
	{
		pDraw = pGroup->GetHead()->GetAt(0);
 		while(pDraw)
		{
			str = pDraw->PrintMessage(hwnd,ptOrg);
			::SendMessage(hwnd, mode, wint,(LPARAM)str.GetBuffer());
			pDraw = pDraw->m_pNext;
		}
		pGroup = pGroup->m_pNext;
	}
}

void CDrawLinkArray::ReGenerateElement()
{
	CDrawLinkProperty * pGroup;
  pGroup = m_pHead->m_pNext;
  while(pGroup)
	{
		pGroup->GetHead()->RemoveAll_CallList(m_pView);
		pGroup = pGroup->m_pNext;
	}
}

void CDrawLinkArray::ReGenerate()
{
	CDrawLinkProperty * pGroup;
  pGroup = m_pHead->m_pNext;
  int i =1;
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(g_hdcDrawView, g_gl_hRC);
  glDrawBuffer(GL_BACK);

	int no = 1;
	if(m_pView->ZoomLevel <= 1)
		m_pView->ArrowSize = 0.02 / m_pView->ZoomLevel;
	else
		m_pView->ArrowSize = 0.03 * m_pView->ZoomLevel;
  while(pGroup)
	{
//		DisplayRegen(no,pGroup,m_pView);
		pGroup->GetHeadCL()->ReGenerate(m_pView);
		no++;
		pGroup = pGroup->m_pNext;
	}
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CDrawLinkArray::DisplayRegen(int no,CDrawLinkProperty * pGrp,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDraw * pDraw;
	pDraw = pGrp->GetHead()->GetAt(0);

	if(pGrp->GetHeadCL()->GetSize() > 0)
		pGrp->GetHeadCL()->DisplayOriginPoint(m_pView,RGB(128,0,0),no);

	pGrp = m_pHead->m_pNext;
	no =1;
	while(pGrp)
	{
		if(pGrp->IsDrawCL())
		{
			pGrp->GetHeadCL()->ReGenerate(m_pView);
		}
		pGrp = pGrp->m_pNext;
	}
	return;
}

void CDrawLinkArray::DisplayCL(int cnt,CCl_Group * pCl,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CDPoint pt1,pt2;
	CString stNo;
	CDPoint pt = pCl->GetStartPoint();
	stNo.Format(_T("%d"),cnt);


/*	char g_szMsg[5];
  glPushAttrib(GL_LIST_BIT); //<1>

	glPushMatrix();
	 glLoadIdentity();


	glColor3ub(GetRValue(255), GetGValue(255), GetBValue(255));

	glRasterPos2f(0,0);
  sprintf(g_szMsg,"%0d",cnt);
  glCallLists((GLint) strlen(g_szMsg), GL_BYTE, g_szMsg);
 glPopMatrix();
*/
/*
	glPushMatrix();
	GLuint noList;
	CMyText text;
	text.makeStringFont(stNo.GetBuffer(),12,noList);
	glRasterPos2f(pt.x, pt.y);
	glCallList(noList);
	glPopMatrix();
	glDeleteLists(noList,1);
*/
	pCl->Display(pView,COLOR_NORMAL);
	glColor3ub(128, 128,128);
	glRasterPos2f((float)pt.x, (float)pt.y);
  glPushAttrib(GL_LIST_BIT); //<1>
  glListBase(1 - 32); //<2>
	glCallLists(stNo.GetLength(), GL_UNSIGNED_BYTE, stNo.GetBuffer()); //<3>
  glPopAttrib(); //<4>
}

void CDrawLinkArray::Display(int no,CDrawLinkProperty * pGroup,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	int linetype;
	if(pGroup->IsDraw() == FALSE) return;
	CDraw * pDraw = pGroup->GetHead()->GetAt(0);
	while(pDraw)
	{
#ifdef _DEBUG
		switch(pDraw->GetShapeType())
		{
//				case ENT_ARC:
			case ENT_INSERT:
			case ENT_POLYLINE:
			case ENT_LWPOLYLINE:
			case ENT_ELLIPSE:
			case ENT_SPLINE:
			case ENT_TEXT:
			case ENT_MTEXT:
			case ENT_DIMENSION:
				pDraw->DrawRect(m_pView,RGB(128,50,50));
		}
#endif
//			UINT id = MY_SPLINE;
//			id ^= 0xffff;
//			id = id << 16;
//			id = id ^ 0xffffffff;
//			g_GetDrawItemMask() &= id;
		if(pDraw->IsVisible())
		{
			if(pDraw->IsInRect(m_pView->ViewLeft,m_pView->ViewBottom,m_pView->ViewRight,m_pView->ViewTop))
			{
				if(pDraw->GetNoGenList() != 0)
				{
					switch(pDraw->GetShapeType())
					{
						case ENT_POINT:
							((CLinePoint*)pDraw)->DefineDisplay(m_pView->ZoomLevel);break;
						default:
							pDraw->DefineDisplay();break;
					}
				}
				else
				{
					switch(pDraw->GetShapeType())
					{
						case ENT_INSERT:
						{
							CDPoint ptMove = ((CInsert*)pDraw)->GetMovePoint();
							CDPoint ptScale = ((CInsert*)pDraw)->GetScaleXYZ();
							CDPoint ptBase =  ((CInsert*)pDraw)->GetBasePoint();
							double ang = ((CInsert*)pDraw)->glGetRotateAngle();
							linetype = pDraw->GetLineType();
							pDraw->Display(m_pView,pDraw->GetColorRGB(),linetype,(ptMove.x+x),(ptMove.y+y),(ptScale.x*xScale),(ptScale.y*yScale),(ang+Rotation),(ptBase.x+cx),(ptBase.y+cy));
							}break;
							case ENT_SOLID:
								{
								pDraw->Display(m_pView,pDraw->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
								}break;
							default:
							{
								linetype = pDraw->GetLineType();
								pDraw->Display(m_pView,pDraw->GetColorRGB(),linetype,x,y,xScale,yScale,Rotation,cx,cy);
							}break;
						}
					}
#if 0
				linetype = pDraw->GetLineType();
				if(linetype == 0)
				{
					CDrawLinkProperty * pGrp;
					pGrp = GetAt(pDraw->GetLayer());
					linetype = pGrp->GetNoLineType();
				}				

				pDraw->Display(m_pView,pDraw->GetColorRGB(),linetype,x,y,xScale,yScale,Rotation,cx,cy);
				switch(pDraw->GetShapeType())
				{
					case 0:
		 				TRACE("CDrawLinkArray::drawPlot type Unknowed Element \n");
					break;
		//			case ENT_TEXT:
		//			case ENT_MTEXT:
		//		TRACE("CDrawLinkArray::drawPlot type Unknowed Element %x\n",pDraw);
		//			break;
/*
					case ENT_INSERT:
					{
						if(pDraw->isInViewableArea(m_pView,x,y,xScale,yScale,Rotation,cx,cy))
						{
							CDPoint ptMove = ((CInsert*)pDraw)->GetMovePoint();
							CDPoint ptScale = ((CInsert*)pDraw)->GetScaleXYZ();
							CDPoint ptBase;
							ptBase =  ((CInsert*)pDraw)->GetBasePoint();
							CDraw * pEle;
							pEle = ((CInsert*)pDraw)->m_pBlock->GetHead()->GetAt(0);
							double rot = ((CInsert*)pDraw)->glGetRotateAngle();
							pDraw->Display(m_pView,pDraw->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
						}
					}
					break;
*/
					/*
					case ENT_DIMENSION:
					if(pDraw->isInViewableArea(m_pView,x,y,xScale,yScale,Rotation,cx,cy))
					{
							CDraw * pEle;
							col = pDraw->GetColorRGB();
							pEle = ((CDimension*)pDraw)->GetElement();
							double rot = ((CInsert*)pDraw)->glGetRotateAngle();
							Display(pEle,pView,x,y,xScale,yScale,Rotation,cx,cy);
		//					((CDimension*)pDraw)->Displaytext(pView,col,0,x,y,xScale,yScale,Rotation,cx,cy);
					}break;
		*/
		/*
					case ENT_LWPOLYLINE:
					case ENT_POLYLINE:
					if(pDraw->isInViewableArea(m_pView,x,y,xScale,yScale,Rotation,cx,cy))
					{
							CDraw * pEle;
							pEle = ((CPolyLine*)pDraw)->GetVertex();
							double rot = ((CInsert*)pDraw)->glGetRotateAngle();
							Display(pEle,pView,x,y,xScale,yScale,Rotation,cx,cy);
					}break;
					case 	ENT_POINT:
						if(pDraw->isInViewableArea(m_pView,x,y,xScale,yScale,Rotation,cx,cy))
							pDraw->Display(m_pView,pDraw->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
					break;
		*/

					default:
							pDraw->Display(m_pView,pDraw->GetColorRGB(),0,x,y,xScale,yScale,Rotation,cx,cy);
						break;
				}
#endif
			}
		}
		pDraw = pDraw->m_pNext;
	}  // while
	return;
}


void CDrawLinkArray::SaveDisplayList(CDraw * pDraw,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	int col,linetype;
	COLORREF rgb;
	switch(pDraw->GetShapeType())
	{
		case 0:
				TRACE("CDrawLinkArray::drawPlot type Unknowed Element \n");
			break;
		case ENT_INSERT:
		break;
		default:
		{
			col = pDraw->GetColorNo();
			if(col == COLOR_BYLAYER)
			{
				CDrawLinkProperty * pGrp;
				pGrp = GetAt(pDraw->GetLayer());
				rgb = pGrp->GetColorRGB();
			}
			else
				rgb = pDraw->GetColorRGB();

			linetype = pDraw->GetLineType();
			if(linetype == 0)
			{
				CDrawLinkProperty * pGrp;
				pGrp = GetAt(pDraw->GetLayer());
				linetype = pGrp->GetNoLineType();
			}
			pDraw->Display(pView,rgb,linetype,x,y,xScale,yScale,Rotation,cx,cy);
		}
		break;
	}
	return;
}

void CDrawLinkArray::DisplayList(CDraw * pDraw,VIEW * pView, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	while(pDraw)
	{
		switch(pDraw->GetShapeType())
		{
			case 0:
					TRACE("CDrawLinkArray::drawPlot type Unknowed Element \n");
				break;
			case ENT_INSERT:
			{
				if(pDraw->isInViewableArea(m_pView,x,y,xScale,yScale,Rotation,cx,cy))
				{
					CDPoint ptMove = ((CInsert*)pDraw)->GetMovePoint();
					CDPoint ptScale = ((CInsert*)pDraw)->GetScaleXYZ();
					CDPoint ptBase;
					ptBase =  ((CInsert*)pDraw)->GetBasePoint();
					double rot = ((CInsert*)pDraw)->glGetRotateAngle();
					/*  pGroup = FindBlockHandle(66);
						if(pGroup)
						{
							glPushMatrix();
							glTranslated(8400,-150,0);
							glRotated(45,0,0,1);		//haven,t yet found out any other method
							glScaled(0.5,0.5,1.0f);
							pGroup->GetHead()->DefineDisplay();
							glPopMatrix();
						}
					*/
					glPushMatrix();
						glTranslated(ptMove.x,ptMove.y,ptMove.z);
						glRotated(rot,0,0,1);		//haven,t yet found out any other method
						glScaled(ptScale.x,ptScale.y,1);
						((CInsert*)pDraw)->GetBlock()->GetHead()->DefineDisplay();
					glPopMatrix();
				}
			}
			break;
			default:
			if(pDraw->isInViewableArea(m_pView,x,y,xScale,yScale,Rotation,cx,cy))
			{
			  glCallList(pDraw->GetNoGenList());
			}
			break;
		}
		pDraw = pDraw->m_pNext;
	}
	return;
}

void CDrawLinkArray::Render(const GLDisplayMode& mode)
{
	CDraw::s_bInListCompile = false;  // frame start: not inside any glNewList compile; clear stuck flag so entities never vanish
	CDrawLinkProperty * pGroup;
	pGroup = m_pHead;
	UINT size,tsize,cnt;
	tsize = 0;
 	int no =1;
	cnt = GetSize();
/*
	if(IsWorkArea() == TRUE)
	{
		size = pGroup->GetHead()->Display(NULL,m_pView);
	}
	else
	{
		pGroup = m_pHead->m_pNext;
		int no = 1;
		while(pGroup)
		{
			if(pGroup->IsDraw())
			{
				tsize += size = pGroup->GetHead()->Display(NULL,m_pView);
				TRACE(_T("Drawing Entitie size No %d = %d Total = %d\n"),no,size,tsize);
			}
			pGroup = pGroup->m_pNext;
			no++;
		}
	}
	if(IsWorkArea() == TRUE)
	{
		pGroup = m_pHead;
		pGroup->GetHeadCL()->Display(no,m_pView);
	}
	else
	{
		pGroup = m_pHead->m_pNext;
		while(pGroup)
		{
			if(pGroup->IsDrawCL())
				pGroup->GetHeadCL()->Display(no,m_pView);
			pGroup = pGroup->m_pNext;
		}
	}
	*/
	if(IsWorkArea() == TRUE)
		{
//			pGroup = m_pHead;
//			tsize += size = pGroup->GetHead()->Display(NULL,m_pView);
//			TRACE(_T("Drawing Entitie size No %d = %d Total = %d\n"),no,size,tsize);
//			pGroup->GetHeadCL()->Display(no,m_pView);
		}
		else 
		{
			pGroup = m_pHead->m_pNext;
			while(pGroup)
			{
				if(pGroup->IsDraw())
				{
						tsize += size = pGroup->GetHead()->Display(NULL,m_pView);
/*						TRACE(_T("Rect lb(%0.3f,%0.3f)->rt(%0.3f,%0.3f)\n"),
							pGroup->GetHead()->m_Rect.left,
							pGroup->GetHead()->m_Rect.bottom,
							pGroup->GetHead()->m_Rect.right,
							pGroup->GetHead()->m_Rect.top); */
				}
				no++;
				pGroup = pGroup->m_pNext;
			}
//draw only for the groups
			pGroup = m_pHead->m_pNext;
			while(pGroup)
			{
				if(pGroup->IsDrawCL())
				{
					pGroup->GetHeadCL()->Display(no,m_pView);
					if(IsCl_Visible() == TRUE)
						pGroup->GetHeadCL()->DisplayNo(0,m_pView);
				}
				pGroup = pGroup->m_pNext;
			}
		}
////////////   cl
}
void CDrawLinkArray::InitBlockDisplayLists(HDC hdc, HGLRC hRC,VIEW * pView)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glDisable(GL_LIGHTING);
	glDisable(GL_COLOR_MATERIAL);
	glDisable(GL_DEPTH_TEST);

	CDrawLinkProperty * pGroup;
	VIEW view;
	memcpy(&view,m_pView,sizeof(VIEW));
	view.ZoomLevel = 100;
//	m_ngenList
#if 0
  pGroup = m_pHead->m_pNext;
	CDraw * pDraw;
  while(pGroup)
	{
		pDraw = pGroup->GetHead()->GetAt(0);
		while(pDraw)
		{
			pDraw->m_ngenList = glGenLists(1);
			BeginList(pDraw->m_ngenList, GL_COMPILE);

			SaveDisplayList(pDraw,&view);

		  EndList();
			pDraw = pDraw->m_pNext;
		}
		pGroup = pGroup->m_pNext;
	}
#endif
// block
  pGroup = m_pHeadBlock;
  while(pGroup)
	{
			pGroup->GetHead()->m_ngenList = glGenLists(1);
			glNewList(pGroup->GetHead()->m_ngenList, GL_COMPILE);
				Display(0,pGroup,m_pView);
		  glEndList();
		pGroup = pGroup->m_pNext;
	}
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CDrawLinkArray::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
	CDrawLinkProperty * pGroup = m_pHead;
	CDraw * pDraw;
	while(pGroup)
	{
		if(pGroup->IsDraw())
		{
			pDraw = pGroup->GetHead()->GetAt(0);
			while(pDraw)
			{
				if(pDraw->GetColorNo() == COLOR_BYLAYER)
					color = pGroup->GetColor();
				else
					color = pDraw->GetColorNo();

				pDraw->plotEntityScreen(pView,pDC,color);
			  pDraw = pDraw->m_pNext;
//			pGroup->GetHead()->plotEntityScreen(pView,pDC,color);
		  }
		}
		pGroup = pGroup->m_pNext;
	}
}

CString ConvertMBCSToUnicode(const char* mbcsString) {
    int mbcsLength = strlen(mbcsString);
    int unicodeLength = MultiByteToWideChar(CP_ACP, 0, mbcsString, mbcsLength, NULL, 0);

    // allocate a buffer for the wide string.
    wchar_t* unicodeString = new wchar_t[unicodeLength + 1];
    if (!unicodeString) {
        _tprintf(_T("�޸� �Ҵ� ����\n"));
        return L"";
    }

    // do the conversion.
    MultiByteToWideChar(CP_ACP, 0, mbcsString, mbcsLength, unicodeString, unicodeLength);
    unicodeString[unicodeLength] = L'\0';  // add null terminator

    // CString convert the wide string to a CString object
    CString result(unicodeString);

    // free memory
    delete[] unicodeString;

    return result;
}

static CString ReadOldString(CArchive& ar)
{
	BYTE bLen;
	ar >> bLen;
	UINT nLen = bLen;
	if(nLen == 0)
		return CString();
	char * pBuf = new char[nLen + 1];
	ar.Read(pBuf,nLen);
	pBuf[nLen] = '\0';
	CString str = ConvertMBCSToUnicode(pBuf);
	delete[] pBuf;
	return str;
}

void CDrawLinkArray::Serialize_Old(CArchive& ar)
{
#define D_HOR 410
#define D_DIA 411
#define D_VER 412
#define D_TXT 413
#define D_RAD 414
#define D_HOR2 415
#define D_VER2 416
#define D_HOR_INC 417
#define D_VER_INC 418
#define D_ANG_INC 419
#define D_ANG 420
#define D_RAD2 421
#define D_TXT_VCT 422
#define D_DIM 499


	CFile * file = ar.GetFile();
	int j,itmp,cnt,noGrp,noEnt;
	j = 1;
	double dtmp;
	double ht, wd, ang, px, py;

	CString str;

	// skip the CObject schema header ("CDrawLinkArray") that precedes the array data
	WORD wClassTag,wSchema,wNameLen;
	ar >> wClassTag;
	if(wClassTag == 0xFFFF)
	{
		ar >> wSchema >> wNameLen;
		char * pClassName = new char[wNameLen];
		ar.Read(pClassName,wNameLen);
		delete[] pClassName;
	}
	CString G_initialStr[20];
	for( j = 0; j < 20; j++)
	{
		str = ReadOldString(ar);
		G_initialStr[j] = str;
	}
		
	for(j = 0; j < 50; j++)
	{
		ar >> dtmp;
	}
	ar >> noGrp;
	if(noGrp < 1)return;
	double x,y,z,sa,ea,r,x2,y2,z2;
	int style,type,color,layer;
	CDrawLinkProperty * pGrp;
	for(int cntGrp = 0; cntGrp < noGrp; cntGrp++)
	{
		// skip the CObject schema header for this group (full header for the
		// first group, a back-reference for subsequent groups of the same class)
		ar >> wClassTag;
		if(wClassTag == 0xFFFF)
		{
			ar >> wSchema >> wNameLen;
			char * pClassName = new char[wNameLen];
			ar.Read(pClassName,wNameLen);
			delete[] pClassName;
		}
		ar >> noEnt;

		str = ReadOldString(ar);  //ar >> m_sName;
		pGrp = AddName(str);

		str = ReadOldString(ar);  // ar >> m_sRemark;
		ar >> dtmp;   // 	ar >> m_dPcbCircle;
		ar >> dtmp;   // 	ar >> m_dPcbPinSize;
		ar >> itmp;   // ar >> m_iDrillCutNo;
		ar >> itmp;  // ar >> m_bIsDraw;
		pGrp->SetDraw((BOOL)itmp);
		ar >> x >> y >> z;  // ar >> m_ptOrigin.x >> m_ptOrigin.y  >> m_ptOrigin.z;
		ar >> cnt; //m_nGearType;
		ar >> cnt; //m_nGearToothNo;
		ar >> cnt; //m_nModifyType;
		ar >> cnt; //m_nTanToothNo;
		ar >> cnt; //m_nGearStep;

		ar >> dtmp;   //m_dMoudle;
		ar >> dtmp;		//m_dAddendum;
		ar >> dtmp;		//m_dDedendum;
		ar >> dtmp;		//m_dModi;
		ar >> dtmp;		//m_dTanDist;

		ar >> dtmp;   //m_dOverpinDia;
		ar >> dtmp;		//m_dOverpinDist;
		ar >> dtmp;		//m_dFilletRad;
		ar >> dtmp;		//m_dPressureAngle;
		ar >> dtmp;		//m_dCk;

		for(int cntEnt = 0; cntEnt < noEnt; cntEnt++)
		{
			ar >> style;
			ar >> type;
			ar >> color;
			ar >> layer;
			ar >> wClassTag;
			if(wClassTag == 0xFFFF)
			{
				ar >> wSchema >> wNameLen;
				char * pClassName = new char[wNameLen];
				ar.Read(pClassName,wNameLen);
				delete[] pClassName;
			}
			if((style >= 100) && (style < 200)) /* Line */
			{
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				CLine * pLi;
				ar >> x >> y >> z;
				ar >> x2 >> y2 >> z2;
				ar >> r;
				cnt = g_RGB2ColorNo((COLORREF)color);
				pLi = new CLine(cnt,cntGrp,CDPoint(x,y,z),CDPoint(x2,y2,z2));
				pGrp->GetHead()->Add(pLi);
			}
			else if((style >= 200) && (style < 300)) /* Circle */
			{
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				CCircle * pCir;
				ar >> x >> y >> z;
				ar >> r;
				cnt = g_RGB2ColorNo((COLORREF)color);
//				cnt = g_CadColorRGB2No((COLORREF)color);
				pCir = new CCircle(cnt,cntGrp,CDPoint(x,y,z),r);
				pGrp->GetHead()->Add(pCir);
			}
			else if((style >= 300) && (style < 400)) /* Arc */
			{
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				CArc * pArc;
				ar >> x >> y >> z;
				ar >> r;
				ar >> sa >> ea;
				cnt = g_RGB2ColorNo((COLORREF)color);
				pArc = new CArc(cnt,cntGrp,CDPoint(x,y,z),r,sa,ea);
				pGrp->GetHead()->Add(pArc);
			}
			else if(style == 400) /* Point */
			{
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				CLinePoint * pLi;
				ar >> x >> y >> z;
				ar >> x2 >> y2 >> z2;
				ar >> r;
				cnt = g_RGB2ColorNo((COLORREF)color);
				pLi = new CLinePoint(cnt,cntGrp,CDPoint(x,y,z));
				pGrp->GetHead()->Add(pLi);
			}
			else if((style > 400) && (style < 500)) /* Point */
			{
//				CDimension * pDim;
//				pDim = new CDimension();
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
				ar >> cnt;
//  CDim
				str = ReadOldString(ar);
//				pDim->SetText(str);
				ar >> ht;
				ar >> wd;
				ar >> ang;
				ar >> x >> y;
				ar >> x2 >> y2;
				ar >> px >> py;
				switch(style)
				{
/*					case D_HOR:
					{
					}break;
					case D_DIA:
					{
					}break;
					case D_VER:
					{
					}break;
					case D_TXT:
					{
					}break;
					case D_RAD:
					{
					}break;
					case D_TXT_VCT:
					{
					}break;
					case D_DIM:
					{
					}break;
*/
					case D_VER2:
					case D_HOR2:
					{
						ar >> x >> y;
						ar >> x >> y;
					}break;
					case D_VER_INC:
					case D_HOR_INC:
					{
						ar >> x >> y;
						ar >> x >> y;
						ar >> x >> y;
						ar >> x >> y;
					}break;
					case D_ANG_INC:
					{
						ar >> x >> y;
						ar >> x >> y;
						ar >> x >> y;
						ar >> x >> y;
						ar >> dtmp;
						ar >> dtmp;
					}break;
					case D_ANG:
					{
						ar >> dtmp;
						ar >> dtmp;
						ar >> dtmp;
					}break;
					case D_RAD2:
					{
						ar >> x >> y;
					}break;
				}
			}
		}
	}
}
void CDrawLinkArray::Serialize(CArchive& ar)
{
	unsigned int i,cnt;
	CString str;
	if (ar.IsStoring())
	{	// storing code
		// table
		ReStoreWorkArea();  // restore the work area
//		SetVisible();  // show it again
/////////  LTYPE
		LTYPE ltype;
		ar << m_Table.NumLTypes;

		for(i = 0; i < m_Table.NumLTypes; i++)
		{
			ltype = m_Table.LType[i];
			ar.Write(&ltype,sizeof(LTYPE));
		}
/////////  LAYER
		LAYER layer;
		ar << m_Table.NumLayers;
		for(i = 0; i < m_Table.NumLayers; i++)
		{
			layer = m_Table.Layer[i];
			ar.Write(&layer,sizeof(LAYER));
		}

/////////  STYLE
		STYLE style;
		ar << m_Table.NumStyles;
		for(i = 0; i < m_Table.NumStyles; i++)
		{
			style = m_Table.Style[i];
			ar.Write(&style,sizeof(STYLE));

//			str = CharToString(dimstyle.dimblk1);
//			ar << str;
		}

/////////  DIMSTYLE
		DIMSTYLE dimstyle;
		ar << m_Table.NumDimStyles;
		for(i = 0; i < m_Table.NumDimStyles; i++)
		{
			dimstyle = m_Table.DimStyle[i];
			ar.Write(&dimstyle,sizeof(DIMSTYLE));
		}

		for(int i =0; i < NO_MAX_OFFSET; i++)
		{
			ar <<m_pOffset_arr[i];
		}

///////////////////////// block
		UINT size;
		size = GetSizeBlock(); 
TRACE(_T("<<<<<<<CDrawLinkArray::Serialize saveing block Size =%u\n"),size);
		ar << size;
		CDrawLinkProperty * ptempBlock = m_pHeadBlock;		
		while(ptempBlock)
		{
			ptempBlock->Serialize(ar);
			ptempBlock = ptempBlock->m_pNext;
		}

// entities
		size = GetSize(); 
		ar << size;
		CDrawLinkProperty * ptemp = m_pHead;		
#ifdef _DEBUG
		clock_t start_time, end_time; 
		start_time = clock();
#endif
		while(ptemp)
		{
			ptemp->Serialize(ar);
//			ptemp->SetLayerAndLineType(&m_Table);
			ptemp = ptemp->m_pNext;
		}
/////////////////////////
//version 612
// waterjet waterjet part output
/////////////////////////
		size = GetSize_CL_Group();
		ar << size;
		CClLinkList * pLinkList = m_pHeadClList;
		while(pLinkList)
		{
			pLinkList->Serialize(ar);
//			ptemp->SetLayerAndLineType(&m_Table);
			pLinkList = pLinkList->m_pNext;
		}

		size = GetSize_CL_Arrange();
		ar << size;
		CDrawLinkProperty * pPro;
		for(int i=0; i < size; i++)
		{
			pPro = (CDrawLinkProperty*)m_ArrArrange.GetAt(i);
			pPro->Serialize(ar);

//			ptemp->SetLayerAndLineType(&m_Table);
		}
/////////////////////////
// version 612
/////////////////////////
#ifdef _DEBUG
		end_time = clock();
		 TRACE(_T("Serialize Time : %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif

	}
	else
	{	// loading code
		// table
/////////  LTYPE

		LTYPE ltype;
		ar >> cnt;
		for(i = 0; i < cnt; i++)
		{
			ar.Read(&ltype,sizeof(LTYPE));
			AddLineType(&ltype);
		}
/////////  LAYER
		LAYER layer;
		ar >> cnt;
		for(i = 0; i < cnt; i++)
		{
			ar.Read(&layer,sizeof(LAYER));
			AddLayer(layer);
		}
/////////  STYLE
		STYLE style;
		ar >> cnt;
		for(i = 0; i < cnt; i++)
		{
			ar.Read(&style,sizeof(STYLE));
			AddStyle(style);
		}
/////////////// DIMSTYLE
		DIMSTYLE dimstyle;
		ar >> cnt;
		for(i = 0; i < cnt; i++)
		{
			ar.Read(&dimstyle,sizeof(DIMSTYLE));
			AddDimStyle(dimstyle);
		}
		for(int i =0; i < NO_MAX_OFFSET; i++)
		{
			ar >> m_pOffset_arr[i];
		}

	CString str1;
	str1.Format(_T("Loading.... block"));
	g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str1);

// Block
		ar >> cnt;
		CDrawLinkProperty * ptempBlock;
		for(UINT i = 0 ; i < cnt ; i++)	
		{
			ptempBlock = new CDrawLinkProperty();
			ptempBlock->Serialize(ar);
			LAYER * pLa;
			LTYPE  * pLt;
			pLa = GetLayerHandle(ptempBlock->m_noLayerType);
			pLt = GetLineTypeHandle(ptempBlock->m_noLineType);
			ptempBlock->SetProperty(pLt,pLa,NULL);

			AddBlock(ptempBlock);
			TRACE(_T("CDrawLinkArray::Block Serialize Load Group No = %d\n"),i);
#ifdef _DEBUG
			if(i == 432)
			{
			TRACE(_T("CDrawLinkArray::Block Serialize Load Group No = %d\n"),i);
			}
#endif
		}

// Entities
	str1.Format(_T("Loading.... Entities"));
	g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str1);
#ifdef _DEBUG
		clock_t start_time, end_time; 
		start_time = clock();
#endif
		int ver = GetVersion();
		ar >> cnt;
		CDrawLinkProperty * ptemp;
		for(unsigned int i = 0 ; i < cnt ; i++)	
		{
			ptemp = new CDrawLinkProperty();
//			ptemp->SetTable(&m_Table);
			ptemp->Serialize(ar);
			if(ver < 612)
				ptemp->GetHeadCL()->RedefineOldVer();
			LAYER * pLayer;
			LTYPE * pLType;
			pLayer = GetLayerHandle(ptemp->m_noLayerType);
			pLType = GetLineTypeHandle(ptemp->m_noLineType);

			ptemp->SetPropertyLayer(pLayer);
			ptemp->SetPropertyLType(pLType);
			Add(ptemp);
		}
/////////////////////////
//version 612
/////////////////////////
		if(ver >= 612)
		{
			ar >> cnt;
			CClLinkList * pLinkList = m_pHeadClList;
			for(unsigned int i = 0 ; i < cnt ; i++)	
			{
				pLinkList = new CClLinkList();
				pLinkList->Serialize(ar);
				AddProductCL(pLinkList);
			}

			ar >> cnt;
			for(unsigned int i = 0 ; i < cnt ; i++)	
			{
				ptemp = new CDrawLinkProperty();
	//			ptemp->SetTable(&m_Table);
				ptemp->Serialize(ar);
				LAYER * pLayer;
				LTYPE * pLType;
				pLayer = GetLayerHandle(ptemp->m_noLayerType);
				pLType = GetLineTypeHandle(ptemp->m_noLineType);

				ptemp->SetPropertyLayer(pLayer);
				ptemp->SetPropertyLType(pLType);
				AddArrangeLinkPropertyHead(ptemp);
			}
		}
#ifdef _DEBUG
		end_time = clock();
		 TRACE(_T("Serialize Time : %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif
	 TRACE(_T("Done to Serialize Load Entities\n"));  
		str1.Format(_T("Loading.... Drawing"));
		g_SendMessageLog(MSG_COMMAND_STR,1,(PVOID)&str1);
	}	// loading code
}

#if 0
void CDrawLinkArray::SetInsertParam(CDraw * pDraw)
{
	int type;
	type = pDraw->GetShapeType();
	switch(type)
	{
		case ENT_INSERT:
		{
			CDrawLinkProperty * pBlock;
			OBJHANDLE obhandle;
			obhandle = ((CInsert*)pDraw)->GetBlockHandle();
			pBlock = FindBlockHandle(obhandle);
			((CInsert*)pDraw)->SetBlock(pBlock);
		}break;
		case ENT_DIMENSION:
		{
			if(((CDimension*)pDraw)->m_DimBase.BlockheaderObjhandle > 0)
			{
				CDrawLinkProperty * pTemp;
				pTemp = FindBlockHandle(((CDimension*)pDraw)->m_DimBase.BlockheaderObjhandle);
				((CDimension*)pDraw)->SetBlockHeader(pTemp->GetBlockHeader());
				memcpy(((CDimension*)pDraw)->m_pRect,pTemp->GetRect(),sizeof(REALRECT));
				((CDimension*)pDraw)->m_pEnt = pTemp;
					CDraw * pInner;
					pInner = ((CDimension*)pDraw)->m_pEnt->GetHead()->GetAt(0);
					while(pInner)
					{
						SetInsertParam(pInner);
						pInner = pInner->m_pNext;
					}
			}
			else
			{
				((CDimension*)pDraw)->m_pEnt = NULL;
			}
		}break;
		case ENT_POLYLINE:
		{
			CDraw * pInner;
			pInner = ((CPolyLine*)pDraw)->GetVertex();
			while(pInner)
			{
				SetInsertParam(pInner);
				pInner = pInner->m_pNext;
			}
		}break;
	}
}
#endif

void CDrawLinkArray::Reset()
{
	CDrawLinkProperty * ptemp = m_pHead;		
	while(ptemp)
	{
		ptemp->GetHead()->Reset();
		ptemp = ptemp->m_pNext;
	}
}

ULONG CDrawLinkArray::FindItemRect(VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr,int nCol)
{
	ULONG cnt = 0;
	CDrawLinkProperty* pGroupAll;
#ifdef _DEBUG
		clock_t start_time, end_time; 
		start_time = clock();
#endif

		if(IsWorkArea() == TRUE)
		{
			pGroupAll = GetAt(0);
				cnt += pGroupAll->GetHead()->FindItemRect(pView->itemmask,pView,ptMin,ptMax,item,nFlags,pArr,nCol);
		}
		else
		{
			pGroupAll = GetAt(1);
			while(pGroupAll)
			{
				if(pGroupAll->IsDraw())
					cnt += pGroupAll->GetHead()->FindItemRect(pView->itemmask,pView,ptMin,ptMax,item,nFlags,pArr,nCol);
				pGroupAll = pGroupAll->m_pNext;
			}
		}
#ifdef _DEBUG
		end_time = clock();
		 TRACE(_T(" Time to FindItemRect : %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif
	return cnt;
}


ULONG CDrawLinkArray::FindItemRectAll(VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr)
{
	ULONG cnt = 0;
	CDrawLinkProperty* pGroupAll;
#ifdef _DEBUG
		clock_t start_time, end_time; 
		start_time = clock();
#endif

		pGroupAll = GetAt(1);
		while(pGroupAll)
		{
			if(pGroupAll->IsDraw())
				cnt += pGroupAll->GetHead()->FindItemRectAll(g_GetDrawItemMask(),pView,ptMin,ptMax,item,nFlags,pArr);
			pGroupAll = pGroupAll->m_pNext;
		}
#ifdef _DEBUG
		end_time = clock();
		 TRACE(_T(" Time to FindItemRect : %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif
	return cnt;
}

int CDrawLinkArray::FindItemRectCL(VIEW * pView,CDPoint ptMin,CDPoint ptMax,UINT item,UINT nFlags,CPtrList	 * pArr)
{
	int cnt = 0;
	CDrawLinkProperty* pGroupAll;
	if(IsWorkArea() == TRUE)
	{
		pGroupAll = GetAt(0);
		cnt += pGroupAll->GetHeadCL()->FindGroupRect(pView->itemmask,pView,ptMin,ptMax,item,nFlags,pArr);
	}
	else
	{
		pGroupAll = GetAt(1);
		while(pGroupAll)
		{
			if(pGroupAll->IsDrawCL())
				cnt += pGroupAll->GetHeadCL()->FindGroupRect(pView->itemmask,pView,ptMin,ptMax,item,nFlags,pArr);
			pGroupAll = pGroupAll->m_pNext;
		}
		CClLinkList * pList = m_pHeadClList;
		while(pList)
		{
			cnt += pList->FindGroupRect(pView->itemmask,pView,ptMin,ptMax,item,nFlags,pArr);
			pList = pList->m_pNext;
		}
/*		pList = m_pHeadClArrange;
		while(pList)
		{
			cnt += pList->FindGroupRect(pView->itemmask,pView,ptMin,ptMax,item,nFlags,pArr);
			pList = pList->m_pNext;
		}
*/	}
	return cnt;


/*	int cnt = 0;
	CDrawLinkProperty* pGroupAll;
	pGroupAll = GetAt(1);
	while(pGroupAll)
	{
		if(pGroupAll->IsDrawCL())
			cnt += pGroupAll->GetHeadCL()->FindGroupRect(g_GetDrawItemMask(),pView,ptMin,ptMax,item,nFlags,pArr);
		pGroupAll = pGroupAll->m_pNext;
	}
	return cnt;
*/
}

void CDrawLinkArray::ReverseSelected(CPtrList * pList)
{
	CDrawLinkProperty* pGroupAll;

	if(IsWorkArea() == TRUE)
	{
		pGroupAll = m_pHead;
		if(pGroupAll->IsDraw())
			pGroupAll->GetHead()->ReverseSelected(pList);
	}
	else
	{
		pGroupAll = m_pHead->m_pNext;
		while(pGroupAll)
		{
			if(pGroupAll->IsDraw())
				pGroupAll->GetHead()->ReverseSelected(pList);
			pGroupAll = pGroupAll->m_pNext;
		}
	}
}


CClLinkList * CDrawLinkArray::FindItemCLRapid(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp)
{
	CDrawLinkProperty * pProperty;
	CClLinkList * pLink,* pLinkSel;
	CCl_Group * pCl;
	pProperty = GetAt(1);
	CDPoint ptTemp;
	double oldtol = 9999.;
	double tol = 1e7;
	TRACE("Array Size = %d\n",GetSize());
	noGrp = 0;
	pLinkSel = NULL;
	noGrp = -1;
	while(pProperty)
	{
		pLink = pProperty->GetHeadCL();
		if(pLink->IsDraw())
		{
			pCl = pLink->FindRapidPoint(SnapM,ItemM,pView,point,ptPick,noGrp);
			if(noGrp >= 0)
			{
				pGroup[0] = pCl;
				return pLink;
			}
		}
		pProperty = pProperty->m_pNext;
	}
	return NULL;
}
void CDrawLinkArray::CalculateData_Transaction(HEADER_UNIT * unit,HEADER_UNIT * data)
{
	CDrawLinkProperty * pProperty;
	CClLinkList * pLink,* pLinkSel;
	CCl_Group * pCl;
	pProperty = GetAt(1);
	pLinkSel = NULL;

	double arrunti[11];
	double valadd=0;
	memset(&arrunti,0,sizeof(double)*11);
	for(int j=1; j < 11; j++)
	{
		valadd += unit->addRate[j] / 100.f;
		arrunti[j] = valadd;
	}
	arrunti[UNIT_TAPER] = unit->addRate[UNIT_TAPER] / 100.f;

	int no;
	double lng[10];
	memset(lng,0,sizeof(double)*10);
	while(pProperty)
	{
		pLink = pProperty->GetHeadCL();
		if(pLink->IsDraw())
		{
			pCl = pLink->GetAt(0);
			while(pCl)
			{
				data->addRate[UNIT_SUPER] += 1;
				data->addRate[UNIT_THREAD] += 1;
				no = pCl->GetCondition()->GetCutNoGrid();
				if(pCl->GetCondition()->GetPathType() == PATH_PUNCH_JOIN)
					no = 1;

/*				int cnt;
				if(pCl->GetCondition()->GetGridCutModeDir(0) != PATH_MODE_CORELESS)
					cnt = 0;
				else
					cnt = 1;
*/
				lng[0] = pCl->GetLengthIndi(1,0);
				for(int i =1; i< no; i++)
				{
//					++cnt;
					if(pCl->GetCondition()->GetGridCutModeDir(0) == PATH_MODE_CORELESS)
					{ //coreless first-pass handling
						if(i == 1)
							lng[i] = pCl->GetLengthIndi(1,i);
						else
							lng[i] = pCl->GetLengthIndi(2,i);
					}
					else
						lng[i] = pCl->GetLengthIndi(2,i);
				}

				if(pCl->GetLength() < unit->lngsmall)
				{
					data->addRate[UNIT_SHORT] += 1;
					if(no > 1)
						data->addRate[UNIT_SHORT] += arrunti[no-1];
					for(int i =0; i < no; i++)
					{
						if((pCl->GetCondition()->IsTaperCut(i) == TRUE) && 
							(pCl->GetCondition()->GetTaperAngle(i,TRUE) != 0))
							data->addRate[UNIT_SHORT] += arrunti[UNIT_TAPER];
					}
				}
				else
				{
					if(pCl->GetCondition()->GetGridCutModeDir(0) != PATH_MODE_CORELESS)
						data->addRate[0] += lng[0];
					else
						data->addRate[0] += lng[1];

					if(no > 1)
					{
						data->addRate[no-1] += lng[no-1];
					}
					for(int i =0; i < no; i++)
					{
						if((pCl->GetCondition()->IsTaperCut(i) == TRUE) && 
							(pCl->GetCondition()->GetTaperAngle(i,TRUE) != 0))
							data->addRate[UNIT_TAPER] += lng[i];
					}
				}
				pCl = pCl->m_pNext;
			}
		}
		pProperty = pProperty->m_pNext;
	}
}

CClLinkList * CDrawLinkArray::FindItemCL(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp)
{
	CDrawLinkProperty * pProperty;
	CClLinkList * pLink,* pLinkSel;
	CCl_Group * pCl;
	CCl_Ele * pEle;
	if(IsWorkArea() == TRUE)
		pProperty = m_pWaterkCurrent;
	else
		pProperty = GetAt(1);
	CDPoint ptTemp;
	double oldtol = 1e7;
	double tol = 1e7;
	TRACE("Array Size = %d\n",GetSize());
	noGrp = 0;
	pLinkSel = NULL;
	while(pProperty)
	{
		pLink = pProperty->GetHeadCL();
		while(pLink)
		{
			if(pLink->IsDraw())
			{
				pCl = pLink->GetAt(0);
				while(pCl)
				{
					pEle = pCl->FindItem(SnapM,ItemM,pView,point,ptTemp,tol,pEleFind);
					if(pEle)
					{
						if(tol == 1)
						{
							pLinkSel = pLink;
							pGroup[noGrp] = pCl;
							ptPick = ptTemp;
							noGrp++;
							if(noGrp == NO_SEL_MAX)
								return pLinkSel;
						}
					}
					pCl = pCl->m_pNext;
				}
			}
			pLink = pLink->m_pNext;
		}
		pProperty = pProperty->m_pNext;
	}
	if(IsWorkArea() == FALSE)
	{
		CClLinkList * pList = m_pHeadClList;
		while(pList)
		{
			pCl = pList->GetAt(0);
			while(pCl)
			{
				pEle = pCl->FindItem(SnapM,ItemM,pView,point,ptTemp,tol,pEleFind);
				if(pEle)
				{
					if(tol == 1)
					{
						pLinkSel = pList;
						pGroup[noGrp] = pCl;
						ptPick = ptTemp;
						return pLinkSel;
					}
				}
				pCl = pCl->m_pNext;
			}
			pList = pList->m_pNext;
		}
	}
/*	CDrawLinkProperty * pProperty;
	CClLinkList * pLink,* pLinkSel;
	CCl_Group * pCl;
	CCl_Ele * pEle;
	pProperty = GetAt(1);
	CDPoint ptTemp;
	double oldtol = 1e7;
	double tol = 1e7;
	TRACE("Array Size = %d\n",GetSize());
	noGrp = 0;
	pLinkSel = NULL;
	while(pProperty)
	{
		pLink = pProperty->GetHeadCL();
		if(pLink->IsDraw())
		{
			pCl = pLink->GetAt(0);
			while(pCl)
			{
 				pEle = pCl->FindItem(SnapM,ItemM,pView,point,ptTemp,tol,pEleFind);
				if(pEle)
				{
					if(tol == 1)
					{
						pLinkSel = pLink;
						pGroup[noGrp] = pCl;
						ptPick = ptTemp;
						noGrp++;
						if(noGrp == NO_SEL_MAX)
							return pLinkSel;
					}
				}
				pCl = pCl->m_pNext;
			}
		}
		pProperty = pProperty->m_pNext;
	}
	return pLinkSel;
*/
	return pLinkSel;
}

CClLinkList * CDrawLinkArray::FindItemCL_Origin(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp)
{
	CDrawLinkProperty * pProperty;
	CClLinkList * pLink,* pLinkSel;
	CCl_Group * pCl;
	CCl_Ele * pEle;
	pProperty = GetAt(1);

	CDPoint ptTemp;
	double oldtol = 1e7;
	double tol = 1e7;
	TRACE("Array Size = %d\n",GetSize());
	noGrp = 0;
	pLinkSel = NULL;
	while(pProperty)
	{
		pLink = pProperty->GetHeadCL();
		while(pLink)
		{
			if(pLink->IsDraw())
			{
				pCl = pLink->GetAt(0);
				while(pCl)
				{
					noGrp = pCl->FindItemOrigin(SnapM,ItemM,pView,point,ptTemp,tol,pEleFind);
					if(noGrp > 0)
					{
						pLinkSel = pLink;
						pGroup[0] = pCl;
						ptPick = ptTemp;
						return pLinkSel;
					}
					pCl = pCl->m_pNext;
				}
			}
			pLink = pLink->m_pNext;
		}
		pProperty = pProperty->m_pNext;
	}
	return NULL;
}


int CDrawLinkArray::FindPunchBridgeCL(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CCl_Group ** pGroup,CCl_Ele ** pEleFind,int & noGrp)
{
	int noSel = 0;
	CDrawLinkProperty * pProperty;
	CClLinkList * pLink,* pLinkSel;
	CCl_Group * pCl;
	pProperty = GetAt(1);
	CDPoint ptTemp;
	double oldtol = 1e7;
	double tol = 1e7;
	TRACE("Array Size = %d\n",GetSize());
	noGrp = 0;
	pLinkSel = NULL;
	while(pProperty)
	{
		pLink = pProperty->GetHeadCL();
		if(pLink->IsDraw())
		{
			pCl = pLink->GetAt(0);
			while(pCl)
			{
				if(pCl->GetPathType() == PATH_PUNCH)
				{
					noSel = pCl->FindPunchBridge(SnapM,ItemM,pView,point,ptTemp,tol,pEleFind);
					if(noSel > 0)
					{
						if(tol == 1)
						{
							pLinkSel = pLink;
							pGroup[noGrp] = pCl;
							ptPick = ptTemp;
							noGrp++;
//							if(noGrp == NO_SEL_MAX)
								return noSel;
						}
	/*					else if(tol < oldtol)
						{
							pLinkSel = pLink;
							pGroup[noGrp] = pCl;
							pEleFind[noGrp] = pEle;
							noGrp++;
							if(noGrp == NO_SEL_MAX)
								return pLinkSel;
						}  */
					}
				}
				pCl = pCl->m_pNext;
			}
		}
		pProperty = pProperty->m_pNext;
	}
	return noSel;
}

CDraw * CDrawLinkArray::FindNear(CDPoint ptNear,CDPoint & ptInt,double & tol)
{
	CDrawLinkProperty * pGroup;
	CDraw * pEle = NULL;
	CDraw * pSel = NULL;
	CDPoint ptGrpInt;
	tol = 1e7;
	double lng = tol;
	pGroup = m_pHead;
	while(pGroup)
	{
		if(pGroup->IsDraw())
		{
			pEle = pGroup->GetHead()->FindNear(ptNear,ptGrpInt,lng);
			if(lng < tol)
			{
				tol = lng;
				pSel = pEle;
				ptInt = ptGrpInt;
			}
		}
		pGroup = pGroup->m_pNext;
	}
	return pSel;
}

CDraw * CDrawLinkArray::FindNearAbs(UINT itemmask,CDPoint ptNear,CDPoint & ptInt,double & tol)
{
	CDrawLinkProperty * pGroup;
	CDraw * pEle,*pSel,* pTemp;
	pSel = pTemp = NULL;
	CDPoint ptGrpInt,ptfar;
	tol = 1e7;
	double lng,farlng;
	lng = farlng = tol;
	pGroup = m_pHead;
	BOOL rt;
	while(pGroup)
	{
		if(pGroup->IsDraw())
		{
			pEle = pGroup->GetHead()->FindNearAbs(itemmask,ptNear,ptGrpInt,lng,rt);
			if(rt == TRUE)
			{
				if(lng < tol)
				{
					tol = lng;
					pSel = pEle;
					ptInt = ptGrpInt;
				}
			}
			else
			{
				pTemp = pEle;
				ptfar = ptGrpInt;
				farlng = lng;
			}
		}
		pGroup = pGroup->m_pNext;
	}
/*	if(pSel == NULL)
	{
		pSel = pTemp;
		ptInt = ptfar;
		tol = farlng;
	}
*/	return pSel;
}

void CDrawLinkArray::ReStoreWorkArea()
{
	CDrawLinkProperty * pGrp;
	CDrawLinkGroup * pGrpAdd;
	CDraw * pDraw;
	if(IsWorkArea() == FALSE) return;
	SetWorkArea(FALSE);
	m_pView->Viewable = FALSE;
	pGrpAdd = GetAt(0)->GetHead();
	while (pGrpAdd->m_pHead)
	{
		pDraw = pGrpAdd->m_pHead;
		pGrpAdd->Extract(pDraw);
		pGrp = GetAt(pDraw->GetLayer());
		pGrp->GetHead()->Add(pDraw);
	}  //while
}

void  CDrawLinkArray::SetVisible()
{
	CDrawLinkProperty * pGroup;
	pGroup = m_pHead;
	if(IsWorkArea() == TRUE)
	{
			pGroup->GetHead()->SetVisible();
	}
	else
	{
		pGroup = pGroup->m_pNext;
		while(pGroup)
		{
			if(pGroup->IsDraw())
			{
				pGroup->GetHead()->SetVisible();
			}
			pGroup = pGroup->m_pNext;
		}
	}
}

CDraw * CDrawLinkArray::FindItem(int SnapM, UINT ItemM,VIEW * pView, CDPoint point,CDPoint & ptPick,CPtrArray * pList,int nMaxGap,CDPoint * ptBase)
{
	unsigned int count = 0;
	CString temp;
	CDrawLinkProperty * pGroup;
	CDPoint ptTemp;
	CDraw * pEleFind = NULL;
	CDraw  * pEle;
	double oldtol = 9999.;
	double tol = 1e7;
	if(ItemM == 0)
		ItemM = MY_MASK_ALL;
	if((SnapM != FIND_NEAREST) && (SnapM != FIND_NEAR))
	{
		ItemM ^= MY_DIM;
	}
	
	TRACE("Array Size = %d\n",GetSize());

	pGroup = m_pHead->m_pNext;
	while(pGroup)
	{
		if(pGroup->IsDraw() && pGroup->IsSelected())
		{
			TRACE("Group Name = %s color = %d size = %d\n",pGroup->GetName(),pGroup->GetColor(),pGroup->GetSize());
 			pEle = pGroup->GetHead()->FindItem(SnapM,ItemM,pView,point,ptPick,tol,pList,nMaxGap,ptBase);
			if(pEle)
			{
				if(tol < oldtol)
				{
					pEleFind = pEle;
					oldtol = tol;
					ptTemp = ptPick;
				}
			}
		}
		if(IsWorkArea() == TRUE) 
			break;
		pGroup = pGroup->m_pNext;
	}
if(pEleFind)
{
	tol = oldtol;
	ptPick = ptTemp;
}
return pEleFind;
}

double CDrawLinkArray::GetCenterPt(VIEW * pView,CDPoint pt1, CDPoint pt2,CDPoint & ptCen)
{
	double s;
	double x1 = pt1.x;
	double y1 = pt1.y;
	double x2 = pt2.x;
	double y2 = pt2.y;
	x1 = __min(x1,x2);
	y1 = __min(y1,y2);
	x2 = __max(x1,x2);
	y2 = __max(y1,y2);

	double s1 = pView->WindowRight / (x2 - x1);
	double s2 = pView->WindowBottom / (y2 - y1);
	ptCen.x = (x2 + x1) / 2.;
	ptCen.y = (y2 + y1) / 2.;
	s = __min(s1,s2);
	return s;
}

int CDrawLinkArray::GetLineType()
{ 
	return m_pView->linetype;
}

void CDrawLinkArray::DefCenterPt(VIEW * pView,CDPoint pt1, CDPoint pt2)
{
	double x1 = pt1.x;
	double y1 = pt1.y;
	double x2 = pt2.x;
	double y2 = pt2.y;
	x1 = __min(pt1.x,pt2.x);
	y1 = __min(pt1.y,pt2.y);
	x2 = __max(pt1.x,pt2.x);
	y2 = __max(pt1.y,pt2.y);

	pView->CenterX = (x2 + x1) / 2.;
	pView->CenterY = (y2 + y1) / 2.;

	pView->ViewLeft = ((x1 - pView->CenterX) * 1.05) + pView->CenterX;
	pView->ViewBottom = ((y1 - pView->CenterY) * 1.05) + pView->CenterY;
	pView->ViewRight = ((x2 - pView->CenterX) * 1.05) + pView->CenterX;
	pView->ViewTop = ((y2 - pView->CenterY) * 1.05) + pView->CenterY;

//	pView->ViewBottom = y1 - VIEW_MARGIN;
//	pView->ViewLeft = x1 - VIEW_MARGIN;
//	pView->ViewTop = y2 + VIEW_MARGIN;
//	pView->ViewRight = x2 + VIEW_MARGIN;

	double s1 = pView->WindowRight / (pView->ViewRight - pView->ViewLeft);
	double s2 = pView->WindowBottom / (pView->ViewTop - pView->ViewBottom);
//	pView->CenterX = (x2 + x1) / 2.;
//	pView->CenterY = (y2 + y1) / 2.;
	pView->ZoomLevel = __min(s1,s2);
	return;
}

void CDrawLinkArray::DefCenterPt(VIEW * pView,CPoint * pt11, CPoint * pt12)
{
	if(pView == NULL)
	{
		pView = m_pView;
	}
	CDPoint pt1,pt2;
	pt1 = CDPoint(CPoint(pt11->x,pt11->y)).Screen2Real(pView);
	pt2 = CDPoint(CPoint(pt12->x,pt12->y)).Screen2Real(pView);
	double x1 = pt1.x;
	double y1 = pt1.y;
	double x2 = pt2.x;
	double y2 = pt2.y;
	double x11,x21,y11,y21;
	x11 = __min(x1,x2);
	y11 = __min(y1,y2);
	x21 = __max(x1,x2);
	y21 = __max(y1,y2);

	pView->ViewBottom = y11 - VIEW_MARGIN;
	pView->ViewLeft = x11 - VIEW_MARGIN;
	pView->ViewTop = y21 + VIEW_MARGIN;
	pView->ViewRight = x21 + VIEW_MARGIN;

	double s1 = pView->WindowRight / (x21 - x11);
	double s2 = pView->WindowBottom / (y21 - y11);
	pView->CenterX = (x21 + x11) / 2.;
	pView->CenterY = (y21 + y11) / 2.;
	pView->ZoomLevel = __min(s1,s2);
	return;
}


void CDrawLinkArray::CreateEletoBMP(CDC* pDC)
{
	double oldcx = m_pView->CenterX;
	double oldcy = m_pView->CenterX;
/*
	pDoc->GetEntityArray()->GetElementCenter(TRUE,cx,cy,ratioReal);
	CDrawLinkProperty * pGroup = pDoc->GetEntityArray()->GetAt(1);
//	CDrawLinkGroup * pGroup = pDoc->GetEntityArray()->GetAt(1);
	CDraw * pEle;
	while(pGroup)
	{
		pEle = pGroup->GetHead()->GetHead();
		while(pEle)
		{
			if(pEle)
			{
				if(pEle->GetShapeType() != MY_DIM)
					 pEle->DrawBitMap(1/(ratio+0.1), rect.right/(int)ratio/2,
																					rect.bottom/(int)ratio/2,cx,cy,ratioReal,&memDC);
			}
			pEle = pEle->m_pNext;
		}
		pGroup = pGroup->m_pNext;
	}

//	pDC->BitBlt(0, 0, rect.right, rect.bottom, &memDC, 0, 0, SRCCOPY); blit bitmap to screen
	HANDLE hDib = DibFromBitmap((HBITMAP)bitmap, BI_RGB, 8, NULL);
	WriteDIB(file, hDib);
	GlobalFree(hDib);

	memDC.SelectObject(old);
	bitmap.DeleteObject();
	ReleaseDC(pDC);	
	G_WinCx = oldcx;
	G_WinCy = oldcy;
*/
}

void CDrawLinkArray::ZoomExtend(BOOL bReset)
{
	CDPoint pt1,pt2;
	pt1 = CDPoint(DBL_MAX,DBL_MAX);
	pt2 = CDPoint(-DBL_MAX,-DBL_MAX);
	CDrawLinkProperty * pGroup;
	BOOL bExe = FALSE;
	REALRECT * pRect = NULL;
	if(IsWorkArea() == TRUE)
	{
		pGroup = m_pHead;
		pGroup->SetRect();
		if(pGroup->ZoomExtend(GetViewProperty(),pt1,pt2))
		{
			DefCenterPt(GetViewProperty(),pt1,pt2);
			return;
		}
	}
	else
	{
		if(bReset == TRUE)
		{
			pGroup = m_pHead->m_pNext;
			while(pGroup)
			{
				if(pGroup->IsDraw())
				{
					if(pGroup->ZoomExtend(GetViewProperty(),pt1,pt2))
						bExe = TRUE;
				}
				pGroup = pGroup->m_pNext;
			}
//			DefCenterPt(GetViewProperty(),pt1,pt2);
			return;
		}
		else
		{
			SetRect();
			pRect = GetRect();
		}
/*
		pGroup = m_pHead->m_pNext;
		while(pGroup)
		{
			if(pGroup->IsDraw())
			{
				if(pGroup->ZoomExtend(GetViewProperty(),pt1,pt2))
					bExe = TRUE;
			}
			pGroup = pGroup->m_pNext;
		}
*/
	}
	if(pRect != NULL)
	{
		pt1 = CDPoint(m_Rect.left,m_Rect.top);
		pt2 = CDPoint(m_Rect.right,m_Rect.bottom);
	}
	else
	{
		pt1 = CDPoint(-250.,-200.);
		pt2 = CDPoint(250.,200.);
	}
	DefCenterPt(GetViewProperty(),pt1,pt2);
TRACE(_T("Extend Area (x1=%0.3f,y=%0.3f)==>(x1=%0.3f,y=%0.3f)\n"),pt1,pt2);
/*	double midx,midy;
	midx = (eleExtend.Strp.x + eleExtend.Endp.x) / 2;
	midy = (eleExtend.Strp.y + eleExtend.Endp.y) / 2;
	eleExtend.Strp.x = ((eleExtend.Strp.x - midx) * 1.05) + midx;
	eleExtend.Endp.x = ((eleExtend.Endp.x - midx) * 1.05) + midx;
	eleExtend.Strp.y = ((eleExtend.Strp.y - midy) * 1.05) + midy;
	eleExtend.Endp.y = ((eleExtend.Endp.y - midy) * 1.05) + midy;

	pele = eleExtend;
*/	return;
}

void CDrawLinkArray::DeleteBufferGroup(int n)
{
/*  if(n == 2)
	{
		delete m_pGroupBuf2;
		m_pGroupBuf2 = new CDrawLinkGroup();
	}
  else if(n == 3)
	{
		delete m_pGroupBuf3;
		m_pGroupBuf3 = new CDrawLinkGroup();
	}
*/
}


void CDrawLinkArray::ClearAllFlag()
{
	int cnt = m_arr_flag.GetSize();
	CDraw * pDraw;
	for(int i =0; i < cnt; i++)
	{
		pDraw = (CDraw*)m_arr_flag.GetAt(i);
		pDraw->ClearSelect(TRUE);
		pDraw->glPlotEntity(m_hdc,m_hrc,m_pView,pDraw->GetColorRGB());
	}
	m_arr_flag.RemoveAll();
	cnt = m_ArrSelected.GetSize();
	for(int i =0; i < cnt; i++)
	{
		pDraw = (CDraw*)m_ArrSelected.GetAt(i);
		pDraw->ClearSelect(TRUE);
		pDraw->glPlotEntity(m_hdc,m_hrc,m_pView,pDraw->GetColorRGB());
	}
	m_ArrSelected.RemoveAll();
}


int CDrawLinkArray::ChainSelectAll(int no,CDPoint * ptStart, CDPoint * ptEnd, CDraw* pDrawStart, CDraw* pDrawEnd,CPtrList * pArr,BOOL & bSum)
{
	if(no == 0) return no;
	CDraw * pEle;
	int mask = MY_LINE | MY_ARC; //| MY_LWPOLYLINE | MY_POLYLINE | MY_SPLINE | MY_ELLIPSE;
	
//	CDraw * pDrawTmp;
	CDrawLinkProperty * pGroup;
//	CDrawLinkGroup * pGp;
	CDPoint pt,ptOld;
	BOOL bIsChain,bReverse;
	int type;
	const double lngJoin = g_GetLengthWireChain();
	double lng;
	int cnt = pArr->GetCount();
	if(no == 2)
	{
		ptOld = pDrawStart->GetPoint(FALSE);
		pDrawStart->SetSelected();
		pDrawStart->DefineDisplay();
		pArr->AddTail(pDrawStart);
		bReverse = FALSE;
	}
	else
	{
		ptOld = pDrawStart->GetPoint();
		bReverse = TRUE;
	}

AGAIN:
	pGroup = GetAt(0);
	bIsChain = FALSE;
	while(pGroup)
	{
		if(pGroup->IsDraw() && pGroup->IsSelected())
		{
			pEle = pGroup->GetHead()->GetAt(0);
			while(pEle)
			{
				if((pEle->GetSelected() == FALSE) && ((pEle->GetShapeTypeBits() & mask) > 0))
				{
					pt = pEle->NearPoint(&ptOld,type);
					lng = ptOld.Length(pt);
					if(lng < lngJoin)
					{
						pEle->SetSelected();
//						pEle->DefineDisplay();
						bSum = TRUE;
						if(bReverse == FALSE)
							pArr->AddTail(pEle);
						else
							pArr->AddHead(pEle);

						if(pEle == pDrawEnd)
						{
							break;
						}
						else
						{
							bIsChain = TRUE;
							if(type == 1)
							{
								switch(pEle->GetShapeTypeBits())
								{
									case MY_ELLIPSE:
									case MY_SPLINE:
									case MY_POLYLINE:
									case MY_LWPOLYLINE:
									{
										ptOld = pEle->FarPoint(&ptOld,type);
									}break;
								}
							}
							ptOld = pEle->FarPoint(&ptOld,type);
							break;
						}
					}
				}
				pEle = pEle->m_pNext;
			} //  while
		}  // if(pGroup)
		pGroup = pGroup->m_pNext;
	}
	if(bIsChain) goto AGAIN;
	return ChainSelectAll(no-1,ptStart, ptEnd, pDrawStart, pDrawEnd,pArr,bSum);
}

void CDrawLinkArray::ChainSelect(CDPoint * ptStart, CDPoint * ptEnd, CDraw* pDrawStart, CDraw* pDrawEnd,CPtrList * pArr)
{
	CDraw * pEle;
//	CDraw * pDrawTmp;
	CDrawLinkProperty * pGroup;
//	CDrawLinkGroup * pGp;
	CDPoint pt,ptOld;
	BOOL bIsChain;
	int type;
	const double lngJoin = g_GetLengthWireChain();

	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(g_hdcDrawView, g_gl_hRC);

	glDrawBuffer(GL_FRONT);

	ptOld = pDrawStart->FarPoint(ptStart,type);
	pDrawStart->SetSelected();
	pDrawStart->DefineDisplay();
	pArr->AddTail(pDrawStart);
AGAIN:
	pGroup = GetAt(1);
	bIsChain = FALSE;
	while(pGroup && (pGroup->IsDraw() && pGroup->IsSelected()))
	{
		pEle = pGroup->GetHead()->GetAt(0);
		while(pEle)
		{
			pt = pEle->NearPoint(&ptOld,type);
			if(ptOld.Length(pt) < lngJoin)
			{
				if(pEle->GetSelected() == FALSE)
				{
					pEle->SetSelected();
					pArr->AddTail(pEle);
					pEle->DefineDisplay();
					bIsChain = TRUE;
					ptOld = pEle->FarPoint(&ptOld,type);
				}
				if(pEle == pDrawEnd)
				{
					glFlush();
					glDrawBuffer(GL_BACK);
					wglMakeCurrent(oldhDC, oldhglRC);
					return;
				}
			}
			pEle = pEle->m_pNext;
		}  ///  while
		pGroup = pGroup->m_pNext;
	}
	if(bIsChain) goto AGAIN;
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}
CDrawLinkProperty * CDrawLinkArray::ChainElement(int color,CDPoint ptStart, CDPoint ptFar, CDPoint ptEnd, ELEMENT eleStart, ELEMENT eleEnd,BOOL bStart,CPtrArray * pArrSel)
{
	ASSERT(pArrSel);
	static CDPoint ptOld;
	static CPtrArray pArr;
	if(bStart)
	{
		ptOld = ptStart;
	}
	CDraw * pEle;
	CDrawLinkProperty * pGroup,* pCl;
	pCl = NULL;
	pCl = new CDrawLinkProperty();
	CDPoint pt;
	CDraw* pDrawAdd;
	BOOL bIsChain = FALSE;  // true if added to an existing group.
	int Gtype;
	

  pGroup = m_pHead;
	TRACE("CDrawLinkArray::ChainElement Size %d\n",pGroup->GetHead()->GetSize());
	pDrawAdd = pGroup->GetHead()->DuplicateElement(eleStart); 
	pDrawAdd->SetColor(color);
  ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
	pCl->GetHead()->Add(pDrawAdd);

AGAIN:
	while(pGroup)
	{
		pEle = pGroup->GetHead()->m_pHead;
		while((pGroup->IsDraw()) && (pEle != NULL) && (pGroup->IsSelected()))
		{
			if(!pEle->GetSelected() || pEle->GetSecond())
			{
				if((pEle->GetShapeType() == ENT_LINE) || (pEle->GetShapeType() == ENT_ARC))
				{
					pt = pEle->NearPoint(&ptOld,Gtype);
					if(ptOld.Length(pt) < ZERO_TOL)
					{
						bIsChain = TRUE;
						pEle->SetSelected();
						pArr.Add(pEle);
					}
				}
			}
			pEle = pEle->m_pNext;
		}  ////  while
		pGroup = pGroup->m_pNext;
	}   //// while

	if(bIsChain)
	{
		if(pArr.GetSize() == 1)
		{  // single element 
			pEle = (CDraw*)pArr.GetAt(0);
			pDrawAdd = pEle->CreateEle();
			pDrawAdd->SetColor(color);
			ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
			pArrSel->Add(pEle);
			pCl->GetHead()->Add(pDrawAdd);

			if(pEle->GetSecond())
			{  // coincides with the end point
				pArr.RemoveAll();
				return pCl;
			}
			else
			{  // append node
			  pGroup = GetAt(0);
        bIsChain = FALSE;
				pArr.RemoveAll();
				goto AGAIN;
			}
		}
		else
		{ // multiple elements to add
			MessageBeep((WORD)1);
//			Beep();
			return pCl;
		}
	}
	else
	{  // no element to add
		pArr.RemoveAll();
		if(pGroup)
		{
			pDrawAdd = pGroup->GetHead()->DuplicateElement(eleEnd); 
			pt = pDrawAdd->NearPoint(&ptOld,Gtype);
			if(pt.Length(ptOld) < ZERO_TOL)
			{
				pDrawAdd->SetColor(color);
				pCl->GetHead()->Add(pDrawAdd);
			}
		}
		else
		{
			delete pCl;
			pCl = NULL;
		}
		return pCl;
	}
	pArr.RemoveAll();
	return pCl;
}

BOOL CDrawLinkArray::ChainElement(int color,CDrawLinkProperty * pCl,CDPoint ptStart, CDPoint ptEnd, CDraw * pStart,CDraw * pEnd,CPtrArray * pArrSel)
{
	BOOL rt;
	rt = ChainElement(color,pCl->GetHead(),ptStart,ptEnd,pStart,pEnd,pArrSel);
	return rt;
}

//////////////////////////////////////////////
////////
///////////////////////////////////////
BOOL CDrawLinkArray::ChainElement(int color,CDrawLinkGroup * pCl,CDPoint ptStart, CDPoint ptEnd, CDraw * pStart,CDraw * pEnd,CPtrArray * pArrSel)
{
	ASSERT(pArrSel);
	static CDPoint ptOld;
	static CPtrArray pArr;
	BOOL rt = FALSE;
	CDraw * pEle;
	CDrawLinkProperty * pGroup;
	CDPoint pt;
	CDraw* pDrawAdd;
	BOOL bIsChain = FALSE;  // true if added to an existing group.
	int Gtype;
	
	pArrSel->RemoveAll();
	ptOld = ptStart;
  pGroup = GetAt(1);
	TRACE("CDrawLinkArray::ChainElement Size %d\n",pGroup->GetHead()->GetSize());
	pDrawAdd = pStart->Create_ClEle();
	ASSERT(pDrawAdd);
	pDrawAdd->SetColor(color);
  ptOld = pDrawAdd->NearPoint(&ptOld,Gtype);
//	pArr.Add(pDrawAdd);
	pCl->Add(pDrawAdd);

AGAIN:
	while(pGroup)
	{
		if(pGroup->IsDraw() && pGroup->IsSelected())
		{
			pEle = pGroup->GetHead()->m_pHead;
			while(pEle)
			{
				if(!pEle->GetSelected())
				{
					switch(pEle->GetShapeType())
					{
						case ENT_LINE:
						case ENT_ARC:
						case ENT_POLYLINE:
						case ENT_LWPOLYLINE:
						case ENT_SPLINE:
						{
							pt = pEle->NearPoint(&ptOld,Gtype);
							if(ptOld.Length(pt) < ZERO_TOL)
							{
								bIsChain = TRUE;
								pEle->SetSelected();
								pArr.Add(pEle);
							}
						}break;
					}
				}
				pEle = pEle->m_pNext;
			}  ///  while
		}
		pGroup = pGroup->m_pNext;
	}   //// while

	if(bIsChain)
	{
		if(pArr.GetSize() == 1)
		{  // single element 
			pEle = (CDraw*)pArr.GetAt(0);
			pDrawAdd = pEle->Create_ClEle();
			ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
			pDrawAdd->SetColor(color);
			pArrSel->Add(pEle);
			pCl->Add(pDrawAdd);

			if(ptOld.Length(ptEnd) <= ZERO_TOL)
			{  // coincides with the end point
				pDrawAdd = pEnd->Create_ClEle();
				pDrawAdd->SetColor(color);
				ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
				pArrSel->Add(pEle);
				pCl->Add(pDrawAdd);
				pArr.RemoveAll();
				return TRUE;
			}
			else
			{  // append node
			  pGroup = GetAt(1);
        bIsChain = FALSE;
				pArr.RemoveAll();
				goto AGAIN;
			}
		}
		else
		{ // multiple elements to add
			MessageBeep((WORD)1);
			return CL_JOIN_TWO_MORE;
		}
	}
	else
	{  // no element to add
		pArr.RemoveAll();
		if(pGroup)
		{
			pEnd->Duplicate(pDrawAdd);
			pt = pDrawAdd->NearPoint(&ptOld,Gtype);
			if(pt.Length(ptOld) < ZERO_TOL)
			{
				pDrawAdd->SetColor(color);
				pCl->Add(pDrawAdd);
			}
		}
		return FALSE;
	}
	pArr.RemoveAll();
	return TRUE;
}

CDPoint CDrawLinkArray::JoinNextElement(int color,CCl_Group * pCl,CDPoint ptStart,CDPoint & ptEnd,CDPoint & ptFar,CDraw * pStart,CDraw * pEnd,bool & bReversePline,bool bStart)
{
	CDPoint ptOld;
	CCl_Ele* pDrawAdd;
	int Gtype;
	if(pStart == NULL)
	{
		ptOld = ptStart;
		return ptOld;
	}
	if(bStart)
	{ // start element
		switch(pStart->GetShapeType())
		{
			case ENT_LWPOLYLINE:
			case ENT_LINE:
			case ENT_ARC:
			{
				pDrawAdd = new CCl_Ele(pStart);
				pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_APPROACH);
				pDrawAdd->SetColor(color);
				pDrawAdd->SetColorOrigin(pStart->GetColorNo());
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptStart,Gtype);
				pCl->Add(pDrawAdd);
			}break;
			case ENT_POLYLINE:
			{
				double lngs,lnge;
				lngs = ptFar.Length(pEnd->GetPoint(TRUE));
				lnge = ptFar.Length(pEnd->GetPoint(FALSE));
				if(lngs < lnge)
				{
					pDrawAdd = new CCl_Ele(pEnd,ptStart,false);
					pDrawAdd->GetElement()->SwapData();
				}
				else
					pDrawAdd = new CCl_Ele(pEnd,ptStart);
				if(pCl->GetSize() == 0)
					pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_APPROACH);
				pDrawAdd->SetColor(color);
				pDrawAdd->SetColorOrigin(pEnd->GetColorNo());
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptStart,Gtype);
				pCl->Add(pDrawAdd);
				if(lngs < lnge)
				{  // forward direction
					CDraw * pEll;
					pEll = pEnd->m_pPre;
					while(pEll)
					{
						pDrawAdd = new CCl_Ele(pEll);
						pDrawAdd->GetElement()->SwapData();
						pDrawAdd->SetMoveType();
						ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
						pDrawAdd->SetColor(color);
						pDrawAdd->SetColorOrigin(pEll->GetColorNo());
						pCl->Add(pDrawAdd);
						pEll = pEll->m_pPre;
					}
					ptEnd = pStart->GetPoint(FALSE);
					pEnd = ((CPolyLine*)pStart)->GetTail();
					bReversePline = true;
				}
				else
				{  // reverse direction
					CDraw * pEll;
					pEll = pEnd->m_pNext;
					while(pEll)
					{
						pDrawAdd = new CCl_Ele(pEll);
						pDrawAdd->SetMoveType();
						ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
						pDrawAdd->SetColor(color);
						pDrawAdd->SetColorOrigin(pEll->GetColorNo());
						pCl->Add(pDrawAdd);
						pEll = pEll->m_pNext;
					}
					ptEnd = pStart->GetPoint();
					pEnd = ((CPolyLine*)pStart)->GetHead();
					bReversePline = false;
				}
			}break;
		}
	}
	else
	{ // added element
		switch(pStart->GetShapeType())
		{
			case ENT_LINE:
			case ENT_ARC:
			{
				pStart->SetSelected();
				m_ArrSelected.Add(pStart);
				pDrawAdd = new CCl_Ele(pStart,ptStart);
				pDrawAdd->SetColor(color);
				pDrawAdd->SetColorOrigin(pStart->GetColorNo());
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptStart,Gtype);
				pCl->Add(pDrawAdd);
			}break;
			case ENT_SPLINE:
			{
				double lngs,lnge;
				lngs = ptStart.Length(pStart->GetPoint(TRUE));
				lnge = ptStart.Length(pStart->GetPoint(FALSE));
				if(lngs < lnge)
				{
					CDraw * pForward;
					pForward = ((CSpline_NURBS*)pStart)->GetPolyLine()->GetAtDraw(0);
					ptOld = ptStart;
					while(pForward)
					{
						pDrawAdd = new CCl_Ele(pForward,ptOld);
						pDrawAdd->SetColor(color);
						pDrawAdd->SetColorOrigin(pStart->GetColorNo());
						pDrawAdd->SetMoveType();
						ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
						pCl->Add(pDrawAdd);
						pForward = pForward->m_pNext;
					}
				}
				else
				{
					CDraw * pBackward;
					pBackward = ((CSpline_NURBS*)pStart)->GetPolyLine()->GetAtDraw(0);
					ptOld = ptStart;
					while(pBackward)
					{
						pDrawAdd = new CCl_Ele(pBackward,ptOld);
						pDrawAdd->SetColor(color);
						pDrawAdd->SetColorOrigin(pStart->GetColorNo());
						pDrawAdd->SetMoveType();
						ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
						pCl->Add(pDrawAdd);
						pBackward = pBackward->m_pPre;
					}
				}
			}break;
		}
	}
	return ptOld;
}

int CDrawLinkArray::RemoveDuplicateCode(CPtrArray ** pArr,CPtrArray & pArrSkip)
{
	CDraw * p1st,*p2nd;
	int size = pArr[0]->GetCount();
	for(int i=0; i < size; i++)
	{  //�ߺ���� ����
		p1st = (CDraw*)pArr[0]->GetAt(i);
    for (int j = pArr[0]->GetSize() - 1; j > i; --j) 
		{
			p2nd = (CDraw*)pArr[0]->GetAt(j);
			if(p1st->IsSamePosition(p2nd) == TRUE)
			{
//				p2nd->ClearSelect();
				pArrSkip.Add(p2nd);
				pArr[0]->RemoveAt(j);
			}
		}
		if(pArr[0]->GetCount() == 1)
			return 1;
	}
	return pArr[0]->GetCount();
}
int RemoveSkipColor(int no_col,CPtrArray & pArr,CPtrArray &arrSkip)
{
	CDraw * pEle;	int size = pArr.GetCount();
	for(int i=0; i < size; i++)
	{
		pEle = (CDraw*)pArr.GetAt(i);
		if(pEle->GetColorNo() == no_col)
		{
//			pEle->ClearSelect();
			arrSkip.Add(pEle);
			pArr.RemoveAt(i);
			size--;
		}
	}
	return pArr.GetCount();
}

void ClearAllSelected(CPtrArray *arrSkip)
{
	CDraw * pEle;
	int size = arrSkip->GetCount();
	for(int i=0; i < size; i++)
	{
		pEle = (CDraw*)arrSkip->GetAt(i);
		pEle->ClearSelect();
	}
}

////////////////////////////////////////////////////////////////////////////
// pEle_St �� ���ۿ��  ����� NULL, �ߺ�or�翬��� NULL
// pEle_St�� NULL�� �ƴϸ� ������ ���
// ����� ����,���� ���簡�� m_ArrSelected�� �߰�
//
////////////////////////////////////////////////////////////////////////
int CDrawLinkArray::ChainElement_Wire(bool bzoomin, int no_col,CDPoint ptStart, CDPoint ptEnd, 
														CDraw * pEle_St,CDraw * pEle_End,CPtrArray * pArrSel,CPtrArray * pArrChain)
{
	int rt = 0;
	int dir;
	double minlng;
	CDrawLinkProperty * pGroup;
	CDraw * pEle;
	double lngJoin = g_GetLengthWireChain();
	CDPoint pt,ptOld;
	ptOld = ptStart;
	CPtrArray arrSkip;
	bool bIsChain = false;
	if(pEle_St)
	{
		pArrChain->Add(pEle_St);
		pEle_St->SetSelected();
		ptOld = pEle_St->FarPoint(&ptStart,dir);
	}
AGAIN:
  pGroup = GetAt(NO_SAVE_GROUP);
	minlng = DBL_MAX;
	while(pGroup)
	{
		if(pGroup->IsDraw() && pGroup->IsSelected())
		{
			pEle = pGroup->GetHead()->m_pHead;
			while(pEle)
			{
				if(!pEle->GetSelected())
				{
					switch(pEle->GetShapeType())
					{
						case ENT_SPLINE:
						{
								if(((CSpline_NURBS*)pEle)->IsClosed() == FALSE)
								{
									pt = pEle->NearPoint(&ptOld,dir);
									double lng = ptOld.Length(pt);
									if(lng < lngJoin)
									{
										pEle->SetSelected(true);
										bIsChain = true;
										pArrSel->Add(pEle);
										minlng = lng;
										if(dir == NEAR_END)
											pt = pEle->FarPoint(&ptOld,dir);
									}
								}
						}break;
						case ENT_ELLIPSE:
						{
							if(((CEllipse*)pEle)->IsClosed() == FALSE)
							{
								pt = pEle->NearPoint(&ptOld,dir);
								double lng = ptOld.Length(pt);
								if(lng < lngJoin)
								{
									pEle->SetSelected(true);
									bIsChain = TRUE;
									pArrSel->Add(pEle);
									minlng = lng;
								}
							}
						}break;
						case ENT_POLYLINE:
						{
							if(((CPolyLine*)pEle)->IsClosed() == FALSE)
							{
								pt = pEle->NearPoint(&ptOld,dir);
								double lng = ptOld.Length(pt);
								if(lng < lngJoin)
								{
									pEle->SetSelected(true);
									bIsChain = TRUE;
									pArrSel->Add(pEle);
									minlng = lng;
									if(dir == NEAR_END)
										ptOld = pEle->FarPoint(&pt,dir);
								}
							}
						}break;
						case ENT_LWPOLYLINE:
						{
							if(((CLWPolyLine*)pEle)->IsClosed() == FALSE)
							{
								pt = pEle->NearPoint(&ptOld,dir);
								double lng = ptOld.Length(pt);
								if(lng < lngJoin)
								{
									pEle->SetSelected(true);
									bIsChain = TRUE;
									pArrSel->Add(pEle);
									minlng = lng;
									if(dir == NEAR_END)
										ptOld = pEle->FarPoint(&pt,dir);
								}
							}
						}break;
						case ENT_LINE:
						case ENT_ARC:
						{
							pt = pEle->NearPoint(&ptOld,dir);
							double lng = ptOld.Length(pt);
							if(lng < lngJoin)
							{
								pEle->SetSelected(true);
								if(dir == NEAR_END)
									pEle->SwapData();
								bIsChain = TRUE;
								pArrSel->Add(pEle);
								minlng = lng;
							}
						}break;
					}
				}
				pEle = pEle->m_pNext;
			}  //  while
		}
		if(IsWorkArea() == TRUE) break;
		pGroup = pGroup->m_pNext;
	}   //// while
//FINISH:
	if(bIsChain)
	{
		int size = pArrSel->GetSize();
		if(size == 1)
		{  // single element 
			pEle = (CDraw*)pArrSel->GetAt(0);
			pArrChain->Add(pEle);
			ptOld = pEle->GetPoint(FALSE);

			if(ptOld.Length(ptEnd) <= lngJoin)
			{
				ClearAllSelected(&arrSkip);
				return CL_JOIN_DONE;
			}
/*			else if (pEle_End)
			{
				if(pEle_End == pEle)
				{
					if(ptOld.Length(ptEnd) <= lngJoin)
					{
						ClearAllSelected(&arrSkip);
						return CL_JOIN_DONE;
					}
				}
			}*/
			else
			{  // append node
        bIsChain = FALSE;
				pArrSel->RemoveAll();
				goto AGAIN;
			}
		}
		else if(size > 1)
		{ // multiple elements to add
			if(no_col > 0)
			{
				if(RemoveSkipColor(no_col,*pArrSel,arrSkip) ==1)
				{
					pEle = (CDraw*)pArrSel->GetAt(0);
					pArrChain->Add(pEle);
					ptOld = pEle->GetPoint(FALSE);
					pArrSel->RemoveAll();
					goto AGAIN;
				}
			}
			if(RemoveDuplicateCode(&pArrSel,arrSkip) == 1)
			{
				pEle = (CDraw*)pArrSel->GetAt(0);
				pArrChain->Add(pEle);
				ptOld = pEle->GetPoint(FALSE);
				pArrSel->RemoveAll();
				goto AGAIN;
			}

			ClearAllSelected(&arrSkip);
			return CL_JOIN_TWO_MORE;
		}
	}
	else
	{
		if(ptOld.Length(ptEnd) <= lngJoin)
		{  // coincides with the end point
			rt = CL_JOIN_DONE;
		}
		else
			rt = CL_JOIN_BREAK;
	}
	ClearAllSelected(&arrSkip);
	return rt;
}

BOOL CDrawLinkArray::ChainElement(int colskip,CCl_Group * pCl,CDPoint ptStart,CDPoint ptFar, CDPoint ptEnd,
									CDraw * pStart,CDraw * pEnd,CDraw * pSel,CPtrArray * pArrSel,bool bStart)
{
	ASSERT(pArrSel);
	static CDPoint ptOld;
	double minlng;
	double lngJoin = g_GetLengthWireChain();
	BOOL rt = FALSE;
	CDraw * pEle,* pTail,* pJoin;
	pJoin = pTail = NULL;
	CDrawLinkProperty * pGroup;
	CDPoint pt;
	CCl_Ele* pDrawAdd;
	BOOL bIsChain = FALSE;  // true if added to an existing group.
	int Gtype,dir;
	bool bReversePline = true;	
	pGroup = NULL;
	int color = pCl->GetColor();
 	ptOld = JoinNextElement(color,pCl,ptStart,ptEnd,ptFar,pStart,pEnd,bReversePline,bStart);
//	ptOld = pStart->GetPoint(FALSE);
	if(ptOld.Length(ptEnd) <= lngJoin)
	{
		bIsChain = TRUE;
		pDrawAdd = new CCl_Ele(pEnd,ptOld);
		pDrawAdd->SetColor(color);
		pDrawAdd->SetColorOrigin(pEnd->GetColorNo());
		pDrawAdd->SetMoveType();
		pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
		pCl->Add(pDrawAdd);
		return TRUE;
	}
	pTail = pEnd;
AGAIN:
  pGroup = GetAt(NO_SAVE_GROUP);
	minlng = DBL_MAX;
	pJoin = NULL;
	while(pGroup)
	{
		if(pGroup->IsDraw() && pGroup->IsSelected())
		{
			pEle = pGroup->GetHead()->m_pHead;
			while(pEle)
			{
				if(!pEle->GetSelected() && (pEle->GetColorNo() != colskip))
				{
					switch(pEle->GetShapeType())
					{
						case ENT_SPLINE:
						{
							if(((CSpline_NURBS*)pEle)->GetPolyLine() != (CLWPolyLine*)pStart)
							{
								if(((CSpline_NURBS*)pEle)->IsClosed() == FALSE)
								{
									pt = pEle->NearPoint(&ptOld,dir);
									double lng = ptOld.Length(pt);
									if(lng < lngJoin)
									{
										pEle->SetSelected(true);
										bIsChain = TRUE;
										pArrSel->Add(pEle);
										minlng = lng;
										if(dir == 1)
											pt = pEle->FarPoint(&ptOld,dir);
									}
									else if(lng < minlng)
									{
										minlng = lng;
										pJoin = pEle;
									}
								}
							}
						}break;
						case ENT_ELLIPSE:
						{
							if(((CEllipse*)pEle)->GetPolyLine() != (CPolyLine*)pStart)
							{
								if(((CEllipse*)pEle)->IsClosed() == FALSE)
								{
									pt = pEle->NearPoint(&ptOld,dir);
									double lng = ptOld.Length(pt);
									if(lng < lngJoin)
									{
										pEle->SetSelected(true);
										bIsChain = TRUE;
										pArrSel->Add(pEle);
										minlng = lng;
									}
									else if(lng < minlng)
									{
										minlng = lng;
										pJoin = pEle;
									}
								}
							}
						}break;
						case ENT_POLYLINE:
						{
							if(((CPolyLine*)pEle)->IsClosed() == FALSE)
							{
								pt = pEle->NearPoint(&ptOld,dir);
								double lng = ptOld.Length(pt);
								if(lng < lngJoin)
								{
									pEle->SetSelected(true);
									bIsChain = TRUE;
									pArrSel->Add(pEle);
									minlng = lng;
									if(dir == 1)
										ptOld = pEle->FarPoint(&pt,dir);
								}
								else if(lng < minlng)
								{
									minlng = lng;
									pJoin = pEle;
								}
							}
						}break;
						case ENT_LWPOLYLINE:
						{
							if(((CLWPolyLine*)pEle)->IsClosed() == FALSE)
							{
								pt = pEle->NearPoint(&ptOld,dir);
								double lng = ptOld.Length(pt);
								if(lng < lngJoin)
								{
									pEle->SetSelected(true);
									bIsChain = TRUE;
									pArrSel->Add(pEle);
									minlng = lng;
									if(dir == 1)
										ptOld = pEle->FarPoint(&pt,dir);
								}
								else if(lng < minlng)
								{
									minlng = lng;
									pJoin = pEle;
								}
							}
						}break;
						case ENT_LINE:
						case ENT_ARC:
						{
							pt = pEle->NearPoint(&ptOld,dir);
							double lng = ptOld.Length(pt);
							if(lng < lngJoin)
							{
								pEle->SetSelected(true);
								bIsChain = TRUE;
								pArrSel->Add(pEle);
								minlng = lng;
							}
							else if(lng < minlng)
							{
								minlng = lng;
								pJoin = pEle;
							}
						}break;
					}
				}
				pEle = pEle->m_pNext;
			}  //  while
		}
		if(IsWorkArea() == TRUE) break;
		pGroup = pGroup->m_pNext;
	}   //// while
//FINISH:
	if(bIsChain)
	{
		int size = pArrSel->GetSize();
		if(size == 1)
		{  // single element 
			pEle = (CDraw*)pArrSel->GetAt(0);
			m_ArrSelected.Add(pEle);
			switch(pEle->GetShapeType())
			{
				case ENT_POLYLINE:
				{
					((CPolyLine*)pEle)->CL_Add(color,pCl,ptOld);
					pArrSel->Add(pEle);
				}break;
				case ENT_LWPOLYLINE:
				{
					((CLWPolyLine*)pEle)->CL_Add(color,pCl,ptOld);
					pArrSel->Add(pEle);
				}break;
				case ENT_ELLIPSE:
				{
					CPolyLine * pPloy = ((CEllipse*)pEle)->GetPolyLine();
					CDPoint ptst = pPloy->GetPoint();
					CDPoint ptend = pPloy->GetPoint(FALSE);
					if(ptOld.Length(ptend) < ptOld.Length(ptst))
					{
						pPloy->Reverse();
					}
#ifdef _DEBUG
					ptst = pPloy->GetPoint();
					ptend = pPloy->GetPoint(FALSE);
#endif
					pPloy->CL_Add(color,pCl,ptOld);
//					ptOld = pPloy->FarPoint(&ptOld,Gtype);
					pArrSel->Add(pEle);
				}break;
/*				case ENT_SPLINE:
				{
					CLWPolyLine * pPloy = ((CSpline_NURBS*)pEle)->GetPolyLine();
					pPloy->CL_Add(color,pCl,ptOld);
					pArrSel->Add(pEle);
				}break;
*/
				case ENT_SPLINE:
				{
					pDrawAdd = new CCl_Ele(((CSpline_NURBS*)pEle)->GetPolyLine());
					pDrawAdd->SetColor(((CSpline_NURBS*)pEle)->GetColorNo());
					CDPoint ptst = pDrawAdd->GetXYPoint(FALSE);
					CDPoint ptend = pDrawAdd->GetXYPoint();
					if(ptOld.Length(ptend) < ptOld.Length(ptst))
					{
						pDrawAdd->GetElement()->Reverse();
					}
					pDrawAdd->SetMoveType();
					ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
					pDrawAdd->SetColor(color);
					pDrawAdd->SetColorOrigin(pEle->GetColorNo());
					pCl->Add(pDrawAdd);
				}break;
				case ENT_LINE:
				case ENT_ARC:
				{
					if(pEle->IsNear_Point_StorEnd(ptOld) == NEAR_END)
						pEle->SwapData();
					pDrawAdd = new CCl_Ele(pEle);
					pDrawAdd->SetMoveType();
					ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
					pDrawAdd->SetColor(color);
					pDrawAdd->SetColorOrigin(pEle->GetColorNo());
					pCl->Add(pDrawAdd);
				}break;
			}

			if(ptOld.Length(ptEnd) <= lngJoin)
			{  // coincides with the end point
				if(pEnd)
				{
					pDrawAdd = new CCl_Ele(pEnd,ptOld);
					pDrawAdd->SetColor(color);
					pDrawAdd->SetColorOrigin(pEnd->GetColorNo());
					pDrawAdd->SetMoveType();
					ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
					pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
					pCl->Add(pDrawAdd);
				}
				return TRUE;
			}
			else
			{  // append node
			  pGroup = GetAt(0);
        bIsChain = FALSE;
				pArrSel->RemoveAll();
				goto AGAIN;
			}
		}
		else if(size > 1)
		{ // multiple elements to add
/*			CDraw * p1st,*p2nd;
			for(int i=0; i < size; i++)
			{
				p1st = (CDraw*)pArrSel->GetAt(i);
				for(int j=0; j < size; j++)
				{
					if(i == j) continue;
					p2nd = (CDraw*)pArrSel->GetAt(j);
					if(p1st->IsSamePosition(p2nd) == TRUE)
					{
						m_arr_flag.Add(p2nd);
						pArrSel->RemoveAt(j);
						goto FINISH;
					}
				}
			}
*/
			return CL_JOIN_TWO_MORE;
		}
		else
		{
			if(ptOld.Length(ptEnd) <= lngJoin)
			{  // coincides with the end point
				pDrawAdd = new CCl_Ele(pEnd,ptOld);
				pDrawAdd->SetColor(color);
				pDrawAdd->SetColorOrigin(pEnd->GetColorNo());
				pDrawAdd->SetMoveType();
				ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
				pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
				pCl->Add(pDrawAdd);
				return TRUE;
			}
		}
	}
	else
	{  // no element to add
		TRACE(_T("short Length %0.3f\n"),minlng);
		if(minlng < GetLengthWireJoin())
		{
			bool rt;
			rt = IsJoinElement(color,pCl,pCl->GetTail()->GetElement(),pJoin,ptOld,GetLengthWireJoin());
			if(rt == true)
			{
        bIsChain = FALSE;
				pArrSel->RemoveAll();
				goto AGAIN;
			}
			else 
				return FALSE;
		}
		else
		{
			if(pEnd)
			{
				if(pEnd->GetPoint().Length(ptOld) < lngJoin)
				{
					pDrawAdd = new CCl_Ele(pEnd,ptOld);
					pDrawAdd->SetColor(color);
					pDrawAdd->SetColorOrigin(pEnd->GetColorNo());
					pDrawAdd->SetMoveType();
					ptOld = pDrawAdd->FarPoint(&ptOld,Gtype);
					pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_RETRACT);
					pCl->Add(pDrawAdd);
					return TRUE;
				}
				else
					return -1;
			}
			else
				return TRUE;
		}
		return -1;
	}
	return TRUE;
}
bool CDrawLinkArray::IsJoinElement(int color,CCl_Group * pCl,CDraw * pLast,CDraw * pNext,CDPoint & pt,double lng)
{
	bool rt=true;
	int noInt;
	double slng;
	CDPoint ptExt;
	if((pLast == NULL) || (pNext == NULL))
		return false;
	if(pNext->IsNear_Point_StorEnd(pt) == NEAR_END)
		pNext->SwapData();
	if(pt.Length(pNext->GetPoint(FALSE)) < ZERO)
	{
		ptExt = pNext->GetPoint(FALSE);
		slng = 0.;
	}
	else
	{
		ELEMENT ele;
		noInt = pLast->Intersection(pNext,pt,ptExt,ele);
		slng = pt.Length(ptExt);
		if(noInt == 0) return false;
	}
	if(slng < lng)
	{
		int Gtype;
		CCl_Ele * pDrawAdd;
		switch(pNext->GetShapeType())
		{
				case ENT_POLYLINE:
				case ENT_LWPOLYLINE:
				{
					((CPolyLine*)pNext)->CL_Add(color,pCl,pt);
				}break;
				case ENT_ELLIPSE:
				{
					CPolyLine * pPloy = ((CEllipse*)pNext)->GetPolyLine();
					pPloy->CL_Add(color,pCl,pt);
				}break;
				case ENT_SPLINE:
				{
					CLWPolyLine * pPloy = ((CSpline_NURBS*)pNext)->GetPolyLine();
					pPloy->CL_Add(color,pCl,pt);
				}break;
				case ENT_LINE:
				case ENT_ARC:
				{
					pDrawAdd = new CCl_Ele(pNext);
					CDPoint ptst = pDrawAdd->GetXYPoint(FALSE);
					CDPoint ptend = pDrawAdd->GetXYPoint();
					if(pt.Length(ptend) < pt.Length(ptst))
						pDrawAdd->GetElement()->SwapData();
					pDrawAdd->SetMoveType();
					pt = pDrawAdd->FarPoint(&pt,Gtype);
					pDrawAdd->SetColor(color);
					pCl->Add(pDrawAdd);
				}break;
		}
/*		pDrawAdd = new CCl_Ele(pNext);
		if(pDrawAdd->GetXYPoint().Length(ptExt) < pDrawAdd->GetXYPoint(FALSE).Length(ptExt))
		{
			pDrawAdd->SetXYPoint(ptExt);
			pDrawAdd->GetElement()->SwapData();
		}
		else
			pDrawAdd->SetXYPoint(ptExt,FALSE);
		pLast->SetPoint(ptExt,FALSE);
		pDrawAdd->SetColor(color);
		pDrawAdd->SetMoveType();
		pt = pDrawAdd->FarPoint(&pt,Gtype);
		pCl->Add(pDrawAdd);
*/
		pNext->SetSelected(true);
		m_ArrSelected.Add(pNext);
	}
	else
		rt = false;
	return rt;
}


void CDrawLinkArray::Add_DXF(CDrawLinkProperty * pGroup,PENTITYHEADER pEntityHeader, LPVOID pEntityData,bool bEntityGrp)
{
	BOOL result = TRUE;
#ifdef _DEBUG
	static int ii = 0;
	static int jj = 0;
#endif
	CDraw * pNew;
	pNew = NULL;
	switch( pEntityHeader->EntityType )
	{
		case ENT_LINE:
		{
			pNew = new CLine((ENTLINE	*)pEntityData);
		}break;
		case ENT_CIRCLE:
		{
			ENTCIRCLE	* 	pAdd;
			pAdd = (ENTCIRCLE	*)pEntityData;
			pNew = new CCircle(pAdd);
		}break;
		case ENT_ARC:
		{
			ENTARC	* 	pAdd;
			pAdd = (ENTARC*)pEntityData;
			pNew = new CArc(pAdd);
		}break;
		case ENT_POINT:
		{
			ENTPOINT	* 	pAdd;
			pAdd = (ENTPOINT*)pEntityData;
			pNew = new CLinePoint(pAdd);
			pNew->SetRect();
		}break;
		case ENT_SOLID:
		{
			pNew = new CSolid;
			((CSolid*)pNew)->SetData(pEntityData);
		}break;
		case ENT_LWPOLYLINE:
		{
//			pNew = new CLWPolyLine(((PENTLWPOLYLINE)pEntityData)->nVertex);

			pNew = new CLWPolyLine((ENTLWPOLYLINE*)pEntityData);
			pNew->SetEntityHeader(pEntityHeader);
//			((CLWPolyLine*)pNew)->SetVertex(pEntityData);
		}break;
		case ENT_POLYLINE:
		{
			pNew = new CPolyLine(((PENTPOLYLINE)pEntityData)->nVertex);
			pNew->SetEntityHeader(pEntityHeader);
			((CPolyLine*)pNew)->SetVertex(pEntityData);
		}break;
			case ENT_TEXT:
			{
#ifdef _DEBUG
				jj++;
#endif				
				pNew = new CMyText();
				((CMyText*)pNew)->SetDXFData(pEntityData);
				// Looking for text style name
				if(((CMyText*)pNew)->m_TextStyle.Objhandle>0)
				{
					STYLE Style;
					memcpy(&Style,&((CMyText*)pNew)->m_TextStyle,sizeof(STYLE));
					if(FindTableType(TAB_STYLE, FIND_BYHANDLE, &((CMyText*)pNew)->m_TextStyle))
					{
						do
						{
							if(((CMyText*)pNew)->m_TextStyle.Objhandle == Style.Objhandle)
								break;
						}while(FindTableType(TAB_STYLE, FIND_NEXT, &Style));
					}
					memcpy(&((CMyText*)pNew)->m_TextStyle,&Style,sizeof(STYLE));
				}
				((CMyText*)pNew)->SetText(g_hdcDrawView,GetViewProperty());
			}break;
			case ENT_MTEXT:
			{
				pNew = new CMyMText();
				((CMyMText*)pNew)->SetMTextData(pEntityData);
				// Looking for text style name
				if(((CMyMText*)pNew)->m_TextStyle.Objhandle>0)
				{
					STYLE Style;
					memset(&Style,0,sizeof(STYLE));
					Style = ((CMyMText*)pNew)->m_TextStyle;
					if(FindTableType(TAB_STYLE, FIND_BYHANDLE, &Style))
					{
						do
						{
							if(((CMyMText*)pNew)->m_TextStyle.Objhandle == Style.Objhandle)
								break;
						}while(FindTableType(TAB_STYLE, FIND_NEXT, &Style));
					}
					((CMyMText*)pNew)->m_TextStyle = Style;
				}
				((CMyMText*)pNew)->SetText(g_hdcDrawView,GetViewProperty());
//				((CMyMText*)pNew)->SetSubAdjust(((CMyMText*)pNew)->GetText());
//				((CMyMText*)pNew)->ConvertSpecialText(((CMyMText*)pNew)->GetText());
//				((CMyMText*)pNew)->SetText(g_hdcDrawView,GetViewProperty());
//				pDraw->glPlotEntity(g_hdcDrawView,g_gl_hRC,GetViewProperty(),pDraw->GetColorRGB());

			}break;
			case ENT_LEADER:
			{
				pNew = new CLeader((PENTLEADER)pEntityData);
//				((CLeader*)pNew)->SetVertex(((PENTLEADER)pEntityData));
			}break;
			case ENT_INSERT:
			{
				pNew = new CInsert();
				((CInsert*)pNew)->SetData(((PENTINSERT)pEntityData));
				CDrawLinkProperty * pBlock;
				pBlock = FindBlockHandle(((PENTINSERT)pEntityData)->BlockHeaderObjhandle);
				if(pBlock)
					((CInsert*)pNew)->SetBlock(pBlock);
				else
				{ // 2017/02/15
//					FindBlockName();
					_tcscpy(((CInsert*)pNew)->m_blockHeader.Name,_T("_NULL_"));
//					_tcscpy(((CInsert*)pNew)->m_blockHeader.Name,((CInsert*)pNew)->m_blockData.BlockName);
				}
				pNew->SetRect();

			}break;
			case ENT_SPLINE:
			{
				pNew = new CSpline_NURBS();
				pNew->SetEntityHeader(pEntityHeader);
				((CSpline_NURBS*)pNew)->SetContorlPoint(pEntityData);
//				((CSpline_NURBS*)pNew)->ConvertToLineArc();
			}break;
			case ENT_ELLIPSE:
			{
				pNew = new CEllipse();
				pNew->SetEntityHeader(pEntityHeader);
#if _DEBUG
				if(ii == 962)
				{
					TRACE(_T("Spline No = %d\n"),ii);
//					CDraw * pline;
//					pline = ((CEllipse*)pNew)->GetPolyLine()->GetHead();
//					ASSERT(pline);
				}
#endif
				((CEllipse*)pNew)->ConvertDXF((PENTELLIPSE)pEntityData);
			}break;
		case ENT_DIMENSION:
		{
//			DIMSTYLE DimStyle;
//			CDraw * pDim = NULL;
			pNew = new CDimension();
			ZeroMemory(&((CDimension*)pNew)->m_DimBase, sizeof(ENTDIMENSION));

			memcpy(&((CDimension*)pNew)->m_DimBase,((PENTDIMENSION)pEntityData),sizeof(ENTDIMENSION));
			((CDimension*)pNew)->m_DimBase.BlockheaderObjhandle = ((PENTDIMENSION)pEntityData)->BlockheaderObjhandle;
			// Looking for dim style name
/*
			if(((CDimension*)pNew)->m_DimStyle.Objhandle>0)
			{
				DimStyle = ((CDimension*)pNew)->m_DimStyle;
				if(FindTableType(TAB_DIMSTYLE, FIND_BYHANDLE, &DimStyle)>0)
					((CDimension*)pNew)->	m_DimStyle = DimStyle;
				else
				{
					// DimStyle is unavailable
					// Set to default dim style
				}
			}
			else
			{
				// Set to default dim style
			}
*/

	// DimLine start
			if(((CDimension*)pNew)->m_DimBase.BlockheaderObjhandle > 0)
			{
				CDrawLinkProperty * pTemp;
				pTemp = FindBlockHandle(((CDimension*)pNew)->m_DimBase.BlockheaderObjhandle);
				((CDimension*)pNew)->SetBlockHeader(pTemp->GetBlockHeader());
				((CDimension*)pNew)->SetBlockData(pTemp);
				// BYBLOCK entities in the dimension block take the DIMENSION's color.
				// A dimension block (*D...) belongs to one dimension only, so it is
				// safe to resolve it here.
				{
					int nDimCol = pEntityHeader->Color;
					if((nDimCol == COLOR_BYLAYER) || (nDimCol == COLOR_BYBLOCK))
					{
						int nDimLayer = GetLayerHandleNo(pEntityHeader->LayerObjhandle);
						if((nDimLayer >= 0) && (nDimLayer < (int)m_Table.NumLayers))
							nDimCol = GetColorTable(nDimLayer);
					}
					if((nDimCol > 0) && (nDimCol < 256))
					{
						CDraw * pSub = pTemp->GetHead()->GetAt(0);
						while(pSub)
						{
							if(pSub->GetColorNo() == COLOR_BYBLOCK)
								pSub->SetColor((short)nDimCol);
							pSub = pSub->m_pNext;
						}
					}
				}
				pNew->SetRect();
			}
			else
			{
				((CDimension*)pNew)->m_pEnt = NULL;
				delete pNew;
				return;
			}
			if((((CDimension*)pNew)->m_DimBase.DimInsertDefPoint.x != 0) || ((((CDimension*)pNew)->m_DimBase.DimInsertDefPoint.x != 0)))
					((CDimension*)pNew)->Move(((CDimension*)pNew)->m_DimBase.DimInsertDefPoint.x,((CDimension*)pNew)->m_DimBase.DimInsertDefPoint.y);

		}break;
	} 
	if(pNew)
	{
		pNew->SetEntityHeader(pEntityHeader);
		if(pNew->Extrusion(pNew->GetExtrusion()) == FALSE)
		{
			delete pNew;
			pNew = NULL;
			return;
		}
		else
		{
//			pNew->SetRect();
			int nLayerNo = GetLayerHandleNo(pEntityHeader->LayerObjhandle);
			pNew->SetLayer(nLayerNo,true);
			switch(pNew->GetColorNo())
			{
				case COLOR_BYLAYER:
				{
					// BYLAYER : use the color of the entity's OWN layer.
					// pGroup->GetColor() is the color of the group the entity is
					// added to (block / dimension block), which is wrong for
					// entities inside a block that live on another layer.
					int col;
					if((nLayerNo >= 0) && (nLayerNo < (int)m_Table.NumLayers))
						col = GetColorTable(nLayerNo);
					else
						col = pGroup->GetColor();
					pNew->SetColor(col);
				}break;
				case COLOR_BYBLOCK:
				{
					// BYBLOCK must take the color of the INSERT / DIMENSION that
					// references this block, which is not known here.
					// Keep the BYBLOCK flag; it is resolved by the parent:
					//   - DIMENSION : ENT_DIMENSION case below (block is 1:1)
					//   - INSERT    : CInsert::Display() at draw time
					// (pGroup->GetColor() was the block record's layer color,
					//  which is layer 0 / white for dimension blocks)
				}break;
			}
			pGroup->GetHead()->Add(pNew);
		}
	}
}


void CDrawLinkArray::AddArrowBlock()
{
	CDrawLinkProperty * pGroup;
	BLOCKHEADER	BlockHeader;
	LAYER * pLa;
	LTYPE  * pLt;
	pGroup = NULL;
	ZeroMemory(&BlockHeader,sizeof(BLOCKHEADER));
	BlockHeader.LayerObjhandle = 1;
	BlockHeader.Objhandle = NO_BLOCK_ARROW;
	memcpy(BlockHeader.Name,_T("My-Arrow"),sizeof(BlockHeader.Name));
	pGroup = new CDrawLinkProperty(&BlockHeader);
	pLa = GetLayerHandle(1);
	pLt = GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);
	pGroup->SetOriginPoint(0,0,0);
	CLine * pLine;
	pLine = new CLine(COLOR_WHITE,0,1,1,CDPoint(-1,0.16),CDPoint(0,0));
	pGroup->GetHead()->Add(pLine);
	pLine = new CLine(COLOR_WHITE,0,1,1,CDPoint(0,0),CDPoint(-1,-0.16));
	pGroup->GetHead()->Add(pLine);
	pLine = new CLine(COLOR_WHITE,0,1,1,CDPoint(-1,0.16),CDPoint(-1,-0.16));
	pGroup->GetHead()->Add(pLine);
	pGroup->GetHead()->SetRect();

	VIEW view;
	view.ViewTop = 1;
	view.ViewBottom = -1;
	view.ViewLeft = -2;
	view.ViewRight = 1;
	pGroup->GetHead()->glGenPlotEntity(m_hdc,m_hrc,&view,0);
	AddBlock(pGroup);

	pGroup = NULL;
	ZeroMemory(&BlockHeader,sizeof(BLOCKHEADER));
	BlockHeader.LayerObjhandle = 1;
	BlockHeader.Objhandle = NO_EJECTOR_PIN;
	memcpy(BlockHeader.Name,_T("My-EjectPinArrow"),sizeof(BlockHeader.Name));
	pGroup = new CDrawLinkProperty(&BlockHeader);
	pLa = GetLayerHandle(1);
	pLt = GetLineTypeHandle(1);
	pGroup->SetProperty(pLt,pLa,NULL);
	pGroup->SetOriginPoint(0,0,0);
	pLine = new CLine(COLOR_RED,0,1,1,CDPoint(-1,0.16),CDPoint(0,0));
	pGroup->GetHead()->Add(pLine);
	pLine = new CLine(COLOR_RED,0,1,1,CDPoint(0,0),CDPoint(-1,-0.16));
	pGroup->GetHead()->Add(pLine);
	pLine = new CLine(COLOR_RED,0,1,1,CDPoint(-1,0.16),CDPoint(-1,-0.16));
	pGroup->GetHead()->Add(pLine);
	pLine = new CLine(COLOR_RED,0,1,1,CDPoint(-3,0),CDPoint(0,0));
	pGroup->GetHead()->Add(pLine);
	pGroup->GetHead()->SetRect();

	view.ViewTop = 1;
	view.ViewBottom = -1;
	view.ViewLeft = -4;
	view.ViewRight = 1;
	pGroup->GetHead()->glGenPlotEntity(m_hdc,m_hrc,&view,0);
	AddBlock(pGroup);
}


void CDrawLinkArray::GetLayerNameArray(CStringArray* pLayerName)
{
	CDrawLinkProperty * pLink = m_pHead->m_pNext;
	CString str;
	while(pLink)
	{
		str = pLink->GetName();
		pLayerName->Add(str);
		pLink = pLink->m_pNext;
	}
}


void CDrawLinkArray::WritePreviewBitmap(CView * pView,CFile *file,int cx,int cy)
{
	double ratio = 4;
	CDC *pDC = pView->GetDC();
	CRect rect;
	rect.top = rect.left = 1;
	rect.right = cx;
	rect.bottom = cy;

	VIEW view;
	view = *m_pView;
	m_pView->WindowRight = cx;
	m_pView->WindowBottom = cy;
	m_pView->WindowCen_X = (int)(m_pView->WindowRight / 2);
	m_pView->WindowCen_Y = (int)(m_pView->WindowBottom / 2);
	ZoomExtend();

	CBitmap bitmap, *old;
	bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	old = memDC.SelectObject(&bitmap);
//	pDC->PatBlt(0, 0, rect.Width(), rect.Height(), BLACKNESS); //clear screen
	memDC.PatBlt(0, 0, rect.Width(), rect.Height(), BLACKNESS);

	CDrawLinkProperty * pGroup = GetAt(1);
	CDraw * pEle;
	COLORREF rgbcolor;
	int ltype;
	while(pGroup)
	{
		if(pGroup->IsDraw() == TRUE)
		{
			pEle = pGroup->GetHead()->GetAt(0);
			while(pEle)
			{
				switch(pEle->GetShapeType())
				{
					case ENT_POINT:	break;
/*					case ENT_LINE:
						rgbcolor = pEle->GetColor();
						ltype = pEle->GetLineType();
						pEle->PlotEntity(m_pView,memDC.GetSafeHdc(),rgbcolor,ltype);
						break;
					case ENT_SPLINE:
						rgbcolor = pEle->GetColor();
						ltype = pEle->GetLineType();
						pEle->PlotEntity(m_pView,memDC.GetSafeHdc(),rgbcolor,ltype);
						break;
					case ENT_INSERT:
						rgbcolor = pEle->GetColor();
						ltype = pEle->GetLineType();
						pEle->PlotEntity(m_pView,memDC.GetSafeHdc(),rgbcolor,ltype);
						break;
*/
					default:
					{
						rgbcolor = pEle->GetColor();
						ltype = pEle->GetLineType();
						pEle->PlotEntity(m_pView,memDC.GetSafeHdc(),rgbcolor,ltype);
					}break;
				}
				pEle = pEle->m_pNext;
			}
		}
		pGroup = pGroup->m_pNext;
	}

//	pDC->BitBlt(0, 0, rect.right, rect.bottom, &memDC, 0, 0, SRCCOPY); //blit bitmap to screen
	HANDLE hDib = DibFromBitmap((HBITMAP)bitmap, BI_RGB, 8, NULL);
	WriteDIB(file, hDib);
	GlobalFree(hDib);

	memDC.SelectObject(old);
	bitmap.DeleteObject();
	pView->ReleaseDC(pDC);	

	memcpy(m_pView,&view,sizeof(VIEW));
}

BOOL CDrawLinkArray::WriteDIB (CFile *file, HANDLE hdib)
{
  BITMAPFILEHEADER    hdr;
  LPBITMAPINFOHEADER  lpbi;

  if (!hdib)
		return FALSE;

  lpbi = (LPBITMAPINFOHEADER)GlobalLock (hdib);

  /* Fill in the fields of the file header */
  hdr.bfType          = 0x4d42;
  hdr.bfSize          = GlobalSize (hdib) + SIZEOF_BITMAPFILEHEADER_PACKED;
  hdr.bfReserved1     = 0;
  hdr.bfReserved2     = 0;
  hdr.bfOffBits       = (DWORD) (SIZEOF_BITMAPFILEHEADER_PACKED + lpbi->biSize +
                        PaletteSize(lpbi));

#if defined(_MAC)
 // swap the struct members around so they're the right order
 // when on disk.
 //
 hdr.bfType              = SWAPWORD(hdr.bfType);
 hdr.bfSize              = SWAPLONG(hdr.bfSize);
 hdr.bfReserved1         = SWAPWORD(hdr.bfReserved1);
 hdr.bfReserved2         = SWAPWORD(hdr.bfReserved2);
 hdr.bfOffBits           = SWAPLONG(hdr.bfOffBits);
 lpbi->biSize            = SWAPLONG(lpbi->biSize);
 lpbi->biWidth           = SWAPLONG(lpbi->biWidth);
 lpbi->biHeight          = SWAPLONG(lpbi->biHeight);
 lpbi->biPlanes          = SWAPWORD(lpbi->biPlanes);
 lpbi->biBitCount        = SWAPWORD(lpbi->biBitCount);
 lpbi->biCompression     = SWAPLONG(lpbi->biCompression);
 lpbi->biSizeImage       = SWAPLONG(lpbi->biSizeImage);
 lpbi->biXPelsPerMeter   = SWAPLONG(lpbi->biXPelsPerMeter);
 lpbi->biYPelsPerMeter   = SWAPLONG(lpbi->biYPelsPerMeter);
 lpbi->biClrUsed         = SWAPLONG(lpbi->biClrUsed);
 lpbi->biClrImportant    = SWAPLONG(lpbi->biClrImportant);
#endif

  /* Write the file header */
#ifdef  FIXDWORDALIGNMENT
	file->Write((LPSTR)&hdr, (UINT)(SIZEOF_BITMAPFILEHEADER_PACKED));
#else
  WriteMapFileHeaderandConvertFromDwordAlignToPacked(file, &hdr);
#endif

  /* this struct already DWORD aligned!*/
  /* Write the DIB header and the bits */
	file->Write((LPSTR)lpbi, GlobalSize (hdib));
  GlobalUnlock (hdib);

  return TRUE;
}

HANDLE CDrawLinkArray::DibFromBitmap (HBITMAP hbm, DWORD biStyle, WORD biBits, HPALETTE hpal)
{
	BITMAP               bm;
	BITMAPINFOHEADER     bi;
	BITMAPINFOHEADER FAR *lpbi;
	DWORD                dwLen;
	HANDLE               hdib;
	HANDLE               h;
	HDC                  hdc;

	if (!hbm)
		return NULL;

	if (hpal == NULL)
		hpal = (HPALETTE)::GetStockObject(DEFAULT_PALETTE);

	::GetObject(hbm,sizeof(bm),(LPSTR)&bm);

	if (biBits == 0)
		biBits =  bm.bmPlanes * bm.bmBitsPixel;

	bi.biSize               = sizeof(BITMAPINFOHEADER);
	bi.biWidth              = bm.bmWidth;
	bi.biHeight             = bm.bmHeight;
	bi.biPlanes             = 1;
	bi.biBitCount           = biBits;
	bi.biCompression        = biStyle;
	bi.biSizeImage          = 0;
	bi.biXPelsPerMeter      = 0;
	bi.biYPelsPerMeter      = 0;
	bi.biClrUsed            = (biBits <= 8) ? 1<<biBits : 0;
	bi.biClrImportant       = 0;

	dwLen  = bi.biSize + PaletteSize(&bi);

	hdc = ::GetDC(NULL);
	hpal = ::SelectPalette(hdc,hpal,FALSE);
	::RealizePalette(hdc);

	hdib = ::GlobalAlloc(GHND,dwLen);

	if (!hdib)
	{
		::SelectPalette(hdc,hpal,FALSE);
		::ReleaseDC(NULL,hdc);
		return NULL;
	}

	lpbi = (BITMAPINFOHEADER FAR *)GlobalLock(hdib);

	*lpbi = bi;

	/*  call GetDIBits with a NULL lpBits param, so it will calculate the
	 *  biSizeImage field for us
	 */
	::GetDIBits(hdc, hbm, 0L, (DWORD)bi.biHeight,
			(LPBYTE)NULL, (LPBITMAPINFO)lpbi, (DWORD)DIB_RGB_COLORS);

	bi = *lpbi;
	::GlobalUnlock(hdib);

	/* If the driver did not fill in the biSizeImage field, make one up */
	if (bi.biSizeImage == 0)
	{
		bi.biSizeImage = WIDTHBYTES((DWORD)bm.bmWidth * biBits) * bm.bmHeight;
		if (biStyle != BI_RGB)
			bi.biSizeImage = (bi.biSizeImage * 3) / 2;
	}

	/*  realloc the buffer big enough to hold all the bits */
	dwLen = bi.biSize + PaletteSize(&bi) + bi.biSizeImage;
	if (h = GlobalReAlloc(hdib,dwLen,0))
		hdib = h;
	else
	{
		GlobalFree(hdib);
		hdib = NULL;

		::SelectPalette(hdc,hpal,FALSE);
		::ReleaseDC(NULL,hdc);
		return hdib;
	}

	/*  call GetDIBits with a NON-NULL lpBits param, and actualy get the
	 *  bits this time
	 */
	lpbi = (BITMAPINFOHEADER FAR *)GlobalLock(hdib);

	if (GetDIBits( hdc,
								 hbm,
								 0L,
								 (DWORD)bi.biHeight,
								 (LPBYTE)lpbi + (WORD)lpbi->biSize + PaletteSize(lpbi),
								 (LPBITMAPINFO)lpbi, (DWORD)DIB_RGB_COLORS) == 0)
	{
		::GlobalUnlock(hdib);
		hdib = NULL;
		::SelectPalette(hdc,hpal,FALSE);
		::ReleaseDC(NULL,hdc);
		return NULL;
	}

	bi = *lpbi;
	::GlobalUnlock(hdib);

	::SelectPalette(hdc,hpal,FALSE);
	::ReleaseDC(NULL,hdc);
	return hdib;
}

WORD CDrawLinkArray::PaletteSize (VOID FAR * pv)
{
  LPBITMAPINFOHEADER lpbi;
  WORD               NumColors;

  lpbi      = (LPBITMAPINFOHEADER)pv;
  NumColors = DibNumColors(lpbi);

  if (lpbi->biSize == sizeof(BITMAPCOREHEADER))
    return (WORD)(NumColors * sizeof(RGBTRIPLE));
  else
    return (WORD)(NumColors * sizeof(RGBQUAD));
}

WORD CDrawLinkArray::DibNumColors (VOID FAR * pv)
{
	INT                 bits;
	LPBITMAPINFOHEADER  lpbi;
	LPBITMAPCOREHEADER  lpbc;

	lpbi = ((LPBITMAPINFOHEADER)pv);
	lpbc = ((LPBITMAPCOREHEADER)pv);

	if (lpbi->biSize != sizeof(BITMAPCOREHEADER))
	{
		if (lpbi->biClrUsed != 0)
			return (WORD)lpbi->biClrUsed;
		bits = lpbi->biBitCount;
	}
	else
			bits = lpbc->bcBitCount;

	switch (bits)
	{
		case 1:
						return 2;
		case 4:
						return 16;
		case 8:
						return 256;
		default:
						/* A 24 bitcount DIB has no color table */
						return 0;
	}
}

void CDrawLinkArray::WriteMapFileHeaderandConvertFromDwordAlignToPacked(CFile *file, LPBITMAPFILEHEADER pbf)
{

	/* write bfType*/
	file->Write((LPSTR)&pbf->bfType, (UINT)sizeof (WORD));

	/* now pass over extra word, and only write next 3 DWORDS!*/
	file->Write((LPSTR)&pbf->bfSize, sizeof(DWORD) * 3);
}

void CDrawLinkArray::FindPolygonIn(CPtrArray * pArr,int ItemM)
{
/*	CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	CDrawLinkGroup * pGroup = m_pDrawLinkGroup;
	CDraw * pDraw;
	int kk;
	int n = pArr->GetSize();
	CDPoint ptS, ptE;
	CDPoint ptPoly1, ptPoly2;
	int bStart, bEnd;
	div_t div_s, div_e;
	while(pGroup)
	{
		pDraw = pGroup->m_pEle;
		while(pDraw && (pGroup->m_bIsDraw) && (pGroup->m_bIsSelect))
		{
			kk = pDraw->m_type;
			bStart = 0;
			bEnd = 0;
			if((kk & ItemM) > 0)
			{ 
				switch(kk)
				{
					case MY_LINE:
					case MY_ARC:
					{  // arc
						if(kk == 2)
						{
							ptS = pDraw->GetOriginPoint();
							ptE = pDraw->GetLinePoint();
						}
						else
						{
							ptS = ((CArc*)pDraw)->GetStartPoint();
							ptE = ((CArc*)pDraw)->GetEndPoint();
						}
						ptPoly1 = *(CDPoint *)pArr->GetAt(0);
						for(int j =1; j < n; j++)
						{
							ptPoly2 = *(CDPoint *)pArr->GetAt(j);
							bStart += pFrame->m_pMath->ExistLeft(ptS,ptPoly1,ptPoly2);
							bEnd += pFrame->m_pMath->ExistLeft(ptE,ptPoly1,ptPoly2);
							ptPoly1 = ptPoly2;
						}
					}break;
					case MY_CIRCLE:
					{  // circle
						ptS = pDraw->GetOriginPoint();
						CDPoint pt1 = pFrame->m_pMath->PolarRad(ptS,0,pDraw->GetRadius());
						CDPoint pt2 = pFrame->m_pMath->PolarRad(ptS,(PI/2.),pDraw->GetRadius());
						CDPoint pt3 = pFrame->m_pMath->PolarRad(ptS,PI,pDraw->GetRadius());
						CDPoint pt4 = pFrame->m_pMath->PolarRad(ptS,(PI/2.+PI),pDraw->GetRadius());
						int ii,jj;
						ii = jj = 0;
						ptPoly1 = *(CDPoint *)pArr->GetAt(0);
						for(int j =1; j < n; j++)
						{
							ptPoly2 = *(CDPoint *)pArr->GetAt(j);
							bStart += pFrame->m_pMath->ExistLeft(pt1,ptPoly1,ptPoly2);
							bEnd += pFrame->m_pMath->ExistLeft(pt2,ptPoly1,ptPoly2);
							ii += pFrame->m_pMath->ExistLeft(pt3,ptPoly1,ptPoly2);
							jj += pFrame->m_pMath->ExistLeft(pt4,ptPoly1,ptPoly2);
							ptPoly1 = ptPoly2;
						}
						if(!((ii & 1) && (jj & 1)))
							bStart = 0;
														 
					}break;
					case MY_POINT:
					{  // point
						ptS = pDraw->GetOriginPoint();
						ptPoly1 = *(CDPoint *)pArr->GetAt(0);
						for(int j =1; j < n; j++)
						{
							ptPoly2 = *(CDPoint *)pArr->GetAt(j);
							bStart += pFrame->m_pMath->ExistLeft(ptS,ptPoly1,ptPoly2);
							ptPoly1 = ptPoly2;
						}
						bEnd = 1;
					}break;
					case MY_DIM:
					{
					  ptS = ((CDim*)pDraw)->GetDimEndPoint();
					  ptE = ((CDim*)pDraw)->GetDimTextPoint();
						ptPoly1 = *(CDPoint *)pArr->GetAt(0);
						for(int j =1; j < n; j++)
						{
							ptPoly2 = *(CDPoint *)pArr->GetAt(j);
							bStart += pFrame->m_pMath->ExistLeft(ptS,ptPoly1,ptPoly2);
							bEnd += pFrame->m_pMath->ExistLeft(ptE,ptPoly1,ptPoly2);
							ptPoly1 = ptPoly2;
						}
					}break;
				}
				div_s = div( bStart, 2);
				div_e = div( bEnd, 2);
				if((div_s.rem == 1) && (div_e.rem == 1))
				{
				 pDraw->m_bIsCheck = TRUE;
				 pDraw->Draw();
				}
			}  //  m_delNo
			pDraw = pDraw->m_pNext;
		}  // while
		pGroup = pGroup->m_pNext;
	}  // while
*/
}

OBJHANDLE CDrawLinkArray::FindTableType(DWORD dwTableType, DWORD dwFindType, LPVOID pTableType)
{
	OBJHANDLE	result=0;

/*
	if(dwFindType & FIND_FIRST)
	{
		switch(dwTableType)
		{
		case TAB_DIMSTYLE:
			if(m_Table.NumDimStyles<=0)
				break;
			m_Table.CurrentDimStyle = 0;
			CopyMemory(pTableType, &m_Table.DimStyle[m_Table.CurrentDimStyle], sizeof(DIMSTYLE));
			result = m_Table.DimStyle[m_Table.CurrentDimStyle].Objhandle;
			break;
		case TAB_LAYER:
			if(m_Table.NumLayers<=0)
				break;
			m_Table.CurrentLayer = 0;
			CopyMemory(pTableType, &m_Table.Layer[m_Table.CurrentLayer], sizeof(LAYER));
			result = m_Table.Layer[m_Table.CurrentLayer].Objhandle;
			break;
		case TAB_LTYPE:
			if(m_Table.NumLTypes<=0)
				break;
			m_Table.CurrentLType = 0;
			CopyMemory(pTableType, &m_Table.LType[m_Table.CurrentLType], sizeof(LTYPE));
			result = m_Table.LType[m_Table.CurrentLType].Objhandle;
			break;
		case TAB_STYLE:
			if(m_Table.NumStyles<=0)
				break;
			m_Table.CurrentStyle = 0;
			CopyMemory(pTableType, &m_Table.Style[m_Table.CurrentStyle], sizeof(STYLE));
			result = m_Table.Style[m_Table.CurrentStyle].Objhandle;
			break;
		}
	}
	else if(dwFindType & FIND_LAST)
	{
		switch(dwTableType)
		{
		case TAB_DIMSTYLE:
			if(m_Table.NumDimStyles<=0)
				break;
			m_Table.CurrentDimStyle = m_Table.NumDimStyles - 1;
			CopyMemory(pTableType, &m_Table.DimStyle[m_Table.CurrentDimStyle], sizeof(DIMSTYLE));
			result = m_Table.DimStyle[m_Table.CurrentDimStyle].Objhandle;
			break;
		case TAB_LAYER:
			if(m_Table.NumLayers<=0)
				break;
			m_Table.CurrentLayer = m_Table.NumLayers - 1;
			CopyMemory(pTableType, &m_Table.Layer[m_Table.CurrentLayer], sizeof(LAYER));
			result = m_Table.Layer[m_Table.CurrentLayer].Objhandle;
			break;
		case TAB_LTYPE:
			if(m_Table.NumLTypes<=0)
				break;
			m_Table.CurrentLType = m_Table.NumLTypes - 1;
			CopyMemory(pTableType, &m_Table.LType[m_Table.CurrentLType], sizeof(LTYPE));
			result = m_Table.LType[m_Table.CurrentLType].Objhandle;
			break;
		case TAB_STYLE:
			if(m_Table.NumStyles<=0)
				break;
			m_Table.CurrentStyle = m_Table.NumStyles - 1;
			CopyMemory(pTableType, &m_Table.Style[m_Table.CurrentStyle], sizeof(STYLE));
			result = m_Table.Style[m_Table.CurrentStyle].Objhandle;
			break;
		}
	}
	else if(dwFindType & FIND_PREVIOUS)
	{
		switch(dwTableType)
		{
		case TAB_DIMSTYLE:
			if(m_Table.CurrentDimStyle<=0)
				break;
			m_Table.CurrentDimStyle--;
			CopyMemory(pTableType, &m_Table.DimStyle[m_Table.CurrentDimStyle], sizeof(DIMSTYLE));
			result = m_Table.DimStyle[m_Table.CurrentDimStyle].Objhandle;
			break;
		case TAB_LAYER:
			if(m_Table.CurrentLayer<=0)
				break;
			m_Table.CurrentLayer--;
			CopyMemory(pTableType, &m_Table.Layer[m_Table.CurrentLayer], sizeof(LAYER));
			result = m_Table.Layer[m_Table.CurrentLayer].Objhandle;
			break;
		case TAB_LTYPE:
			if(m_Table.CurrentLType<=0)
				break;
			m_Table.CurrentLType--;
			CopyMemory(pTableType, &m_Table.LType[m_Table.CurrentLType], sizeof(LTYPE));
			result = m_Table.LType[m_Table.CurrentLType].Objhandle;
			break;
		case TAB_STYLE:
			if(m_Table.CurrentStyle<=0)
				break;
			m_Table.CurrentStyle--;
			CopyMemory(pTableType, &m_Table.Style[m_Table.CurrentStyle], sizeof(STYLE));
			result = m_Table.Style[m_Table.CurrentStyle].Objhandle;
			break;
		}
	}
	else if(dwFindType & FIND_NEXT)
	{
		switch(dwTableType)
		{
		case TAB_DIMSTYLE:
			if(m_Table.CurrentDimStyle>=m_Table.NumDimStyles-1)
				break;
			m_Table.CurrentDimStyle++;
			CopyMemory(pTableType, &m_Table.DimStyle[m_Table.CurrentDimStyle], sizeof(DIMSTYLE));
			result = m_Table.DimStyle[m_Table.CurrentDimStyle].Objhandle;
			break;
		case TAB_LAYER:
			if(m_Table.CurrentLayer>=m_Table.NumLayers-1)
				break;
			m_Table.CurrentLayer++;
			CopyMemory(pTableType, &m_Table.Layer[m_Table.CurrentLayer], sizeof(LAYER));
			result = m_Table.Layer[m_Table.CurrentLayer].Objhandle;
			break;
		case TAB_LTYPE:
			if(m_Table.CurrentLType>=m_Table.NumLTypes-1)
				break;
			m_Table.CurrentLType++;
			CopyMemory(pTableType, &m_Table.LType[m_Table.CurrentLType], sizeof(LTYPE));
			result = m_Table.LType[m_Table.CurrentLType].Objhandle;
			break;
		case TAB_STYLE:
			if(m_Table.CurrentStyle>=m_Table.NumStyles-1)
				break;
			m_Table.CurrentStyle++;
			CopyMemory(pTableType, &m_Table.Style[m_Table.CurrentStyle], sizeof(STYLE));
			result = m_Table.Style[m_Table.CurrentStyle].Objhandle;
			break;
		}
	}
	else */if(dwFindType & (FIND_BYHANDLE | FIND_BYNAME))
	{
		if((dwTableType==TAB_NOTSET) || (dwTableType==TAB_DIMSTYLE))
			for(UINT i=0; i<m_Table.NumDimStyles; i++)
				if( ((m_Table.DimStyle[i].Objhandle==((PDIMSTYLE)pTableType)->Objhandle) && (dwFindType & FIND_BYHANDLE))
				  ||((_tcscmp(m_Table.DimStyle[i].Name,((PDIMSTYLE)pTableType)->Name)==0) && (dwFindType & FIND_BYNAME)) )
				{
					dwTableType = TAB_DIMSTYLE;
					CopyMemory(pTableType, &m_Table.DimStyle[i], sizeof(DIMSTYLE));
					result = m_Table.DimStyle[i].Objhandle;
				}

		if((dwTableType==TAB_NOTSET) || (dwTableType==TAB_LAYER))
			for(UINT i=0; i<m_Table.NumLayers; i++)
				if( ((m_Table.Layer[i].Objhandle==((PLAYER)pTableType)->Objhandle) && (dwFindType & FIND_BYHANDLE))
				  ||((_tcsicmp(m_Table.Layer[i].Name,((PLAYER)pTableType)->Name)==0) && (dwFindType & FIND_BYNAME)) )
				{
					dwTableType = TAB_LAYER;
					CopyMemory(pTableType, &m_Table.Layer[i], sizeof(LAYER));
					result = m_Table.Layer[i].Objhandle;
				}

		if((dwTableType==TAB_NOTSET) || (dwTableType==TAB_LTYPE))
		{
			for(UINT i=0; i<m_Table.NumLTypes; i++)
				if( ((m_Table.LType[i].Objhandle==((PLTYPE)pTableType)->Objhandle) && (dwFindType & FIND_BYHANDLE))
				  ||((_tcsicmp(m_Table.LType[i].Name,((PLTYPE)pTableType)->Name)==0) && (dwFindType & FIND_BYNAME)) )
				{
					dwTableType = TAB_LTYPE;
					CopyMemory(pTableType, &m_Table.LType[i], sizeof(LTYPE));
					result = m_Table.LType[i].Objhandle;
				}
				if(result == 0)
				{
					dwTableType = TAB_LTYPE;
					CopyMemory(pTableType, &m_Table.LType[1], sizeof(LTYPE));
					result = m_Table.LType[1].Objhandle;
				}
		}
		if((dwTableType==TAB_NOTSET) || (dwTableType==TAB_STYLE))
			for(UINT i=0; i<m_Table.NumStyles; i++)
				if( ((m_Table.Style[i].Objhandle==((PSTYLE)pTableType)->Objhandle) && (dwFindType & FIND_BYHANDLE))
				  ||((_tcsicmp(m_Table.Style[i].Name,((PSTYLE)pTableType)->Name)==0) && (dwFindType & FIND_BYNAME)))
				{
					dwTableType = TAB_STYLE;
					CopyMemory(pTableType, &m_Table.Style[i], sizeof(STYLE));
					result = m_Table.Style[i].Objhandle;
				}
	}

	return result;
}

int CDrawLinkArray::FindBlockPosByName(LPCTSTR strBlockName )
{
	CDrawLinkProperty * pProperty = GetAtBlock(0);
	int i =0;
	while(pProperty)
	{
		if(_tcscmp(pProperty->GetBlockName(),strBlockName) == 0)
			return i;
		i++;
		pProperty = pProperty->m_pNext;
	}
	return -1;
}

OBJHANDLE CDrawLinkArray::CreateBlock_Header(PBLOCKHEADER pBlockHeader )
{
//	DWORD		BlockNumber;
	OBJHANDLE	NewBlockObjhandle;

	// Check for current blocks number
	if(BlocksNumber>=256)
	{
		// No more blocks can be added
		return 0;
	}

	if( FindBlockPosByName(pBlockHeader->Name)>=0 )
	{
		// The block already exists
		return 0;
	}

	// Initilize new block
	NewBlockObjhandle = LastObjhandle + 1;
	pBlockHeader->Objhandle = NewBlockObjhandle;
	LastObjhandle++;
	BlocksNumber++;

	return NewBlockObjhandle;
}


UINT CDrawLinkArray::FindDuplicateItem(CPtrList * pList,HDC hdc, HGLRC hRC)
{
	CDraw * pDrawOrg , * pDrawDpt;
	CDrawLinkProperty * pProperty,* pSubGrp;
	pProperty = GetAt(1);
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);
  glDrawBuffer(GL_FRONT);

	CProgressDlg ProgDlg;
	ProgDlg.Create(GetMainView());
	ProgDlg.SetWindowText(_T("Finding..."));
	ProgDlg.SetRange(0, 100);
	int m_ProgPercent = 0;
	SendMessage(ProgDlg.m_hWnd, WM_PROGRESS, m_ProgPercent, 0);

//  CProgressBar bar(_T("Finding...  wait"), 40, 25, FALSE);
	UINT cnt = 0;
	double lngignore = 0.;
//	lngignore = g_GetIngore_EntLength();
	int size = GetSize();
	int noGrp = 0;
	while(pProperty)
	{
		if((pProperty->IsDraw()) && (pProperty->IsSelected()))
		{
  		pDrawOrg = pProperty->GetHead()->GetHead();
			while(pDrawOrg)
			{
				if(!pDrawOrg->GetSelected())
				{ 
					if((pDrawOrg->GetLength() < lngignore) && 
						((pDrawOrg->GetShapeType() != ENT_TEXT) && 
						(pDrawOrg->GetShapeType() != ENT_DIMENSION) && 
						(pDrawOrg->GetShapeType() != ENT_MTEXT)))
					{
						pDrawOrg->SetSelected(TRUE);
						m_arr_flag.Add(pDrawOrg);
						pList->AddTail(pDrawOrg);
						if(pDrawOrg->GetShapeType() == ENT_POINT)
							pDrawOrg->Display(m_pView,pDrawOrg->GetColorRGB());
						else
							pDrawOrg->DefineDisplay();
						cnt++;
						if(pDrawOrg->m_pNext == NULL)
							goto SHIFT;
						pDrawOrg = pDrawOrg->m_pNext;
					}
					pSubGrp = GetAt(1);
					while(pSubGrp)
					{
						if((pSubGrp->IsDraw()) && (pSubGrp->IsSelected()))
						{
							pDrawDpt = pSubGrp->GetHead()->GetHead();
							while(pDrawDpt)
							{
								if((pDrawOrg != pDrawDpt) && (!pDrawDpt->GetSelected()))
								{
									if(pDrawOrg->IsSamePosition(pDrawDpt))
									{
										pDrawDpt->SetSelected(TRUE);
										m_arr_flag.Add(pDrawDpt);
										pList->AddTail(pDrawOrg);
										if(pDrawDpt->GetShapeType() == ENT_POINT)
											pDrawDpt->Display(m_pView,pDrawDpt->GetColorRGB());
										else
											pDrawDpt->DefineDisplay();
										cnt++;
									}
								}
								pDrawDpt = pDrawDpt->m_pNext;
							}
						}
						pSubGrp = pSubGrp->m_pNext;
					} // while sub
				}
SHIFT:
				pDrawOrg = pDrawOrg->m_pNext;
			} // while
		}  // if
		pProperty = pProperty->m_pNext;
		noGrp++;
		double zzz = (double)noGrp / (double)size;
		m_ProgPercent = (int)(zzz*100);
		SendMessage(ProgDlg.m_hWnd, WM_PROGRESS,m_ProgPercent, 0);
	}  // while

	ProgDlg.DestroyWindow();
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
	return cnt;
}

void CDrawLinkArray::AddSelect_Elemet(CPtrList * pArr)
{
	CDraw * pDraw;
	for(int i=0 ; i < m_arr_flag.GetSize(); i++)
	{
		pDraw = (CDraw*)m_arr_flag[i];
		pArr->AddTail(pDraw);
	}
}


void CDrawLinkArray::FindJoinElement(HDC hdc, HGLRC hRC)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);
  glDrawBuffer(GL_FRONT);

/*	CDraw * pDrawOrg , * pDrawDpt;
	CDrawLinkGroup * pGroup = GetAt(0);
  long eleno = GetElementSize(0,TRUE);
  long incno = 0;
  int mod = eleno / 25; if(mod == 0) mod = 1;
  CProgressBar bar(_T("joining..."), 40, 25, FALSE);
  int pos;
//  double lng1,lng2,lng3,lng4;
	while(pGroup)
	{
		if((pGroup->m_bIsDraw) && (pGroup->m_bIsSelect))
		{
  		pDrawOrg = pGroup->m_pEle;
      while(pDrawOrg)
      {
			  if(!pDrawOrg->m_bIsCheck)
			  { 
				  pDrawDpt = pGroup->m_pEle;
				  while(pDrawDpt)
				  {
					  if((pDrawOrg != pDrawDpt) && (!pDrawOrg->m_bIsCheck))
					  {
						  if(pDrawOrg->CheckJoin(pDrawDpt))
						  {
                
							  pDrawDpt->m_bIsCheck = TRUE;
							  pDrawDpt->Draw();
						  }
					  }
					  pDrawDpt = pDrawDpt->m_pNext;
				  }
			  } 
        incno++;
        if(incno%mod == 0)
        {
		      pos = incno * 100 / eleno;
		      bar.SetPos(pos/4);
        }
			  pDrawOrg = pDrawOrg->m_pNext;
      }  // while
		} // if
		pGroup = pGroup->m_pNext;
	}  // while
*/
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}