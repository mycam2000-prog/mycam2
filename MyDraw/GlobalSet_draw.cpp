#include "StdAfx.h"
#include "GlobalSet_draw.h"
#include "..\Interface\VC\globalArr.h"
#include "drawlinkarray.h"
#include "Global_draw.h"

void g_PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
}

CGlobalSet_Draw::CGlobalSet_Draw(void)
{
}


CGlobalSet_Draw::~CGlobalSet_Draw(void)
{
}


CCl_Group * CGlobalSet_Draw::CreateCl_Group()
{
	CCl_Group * pCl;
	pCl = new CCl_Group();
	return pCl;
}

CCl_Ele * CGlobalSet_Draw::CreateCl_Ele(int mode)
{
	CCl_Ele * pEle;
	pEle = new CCl_Ele();
	return pEle;
}

CCl_Ele * CGlobalSet_Draw::CreateCl_Ele(CDPoint pt1,CDPoint pt2)
{
	CCl_Ele * pEle;
	pEle = new CCl_Ele(pt1,pt2);
	return pEle;
}

CCl_Ele * CGlobalSet_Draw::CreateCl_Ele(CDPoint pt)
{
	CCl_Ele * pEle;
	pEle = new CCl_Ele(pt);
	return pEle;
}

CCl_Ele * CGlobalSet_Draw::CreateCl_Ele(CCl_Ele * pSrc)
{
	CCl_Ele * pEle;
	pEle = new CCl_Ele(pSrc);
	return pEle;
}

int  CGlobalSet_Draw::GetSizeLineType()
{
	return g_pDArray->GetLineTypeMaxNo();
}

void CGlobalSet_Draw::SetDrawLinkArray(CDrawLinkArray * pArr)
{
	g_pDArray = pArr;
}

void CGlobalSet_Draw::SetVersion(int ver)
{
	g_EMT_VERSION = ver;
}

CDrawLinkArray * CGlobalSet_Draw::CreateDrawLinkArray(CDocument* pDoc)
{
	g_pDArray = new CDrawLinkArray(pDoc);
	return g_pDArray;
//	return new CDrawLinkArray(pDoc);
}
void CGlobalSet_Draw::RemoveDrawLinkArray()
{
	delete g_pDArray;
	g_pDArray = NULL;
}

void CGlobalSet_Draw::SetHandleCommandWindow(HWND hwnd)
{
	g_hwndCommand = hwnd;
}

void CGlobalSet_Draw::SetViewProperty(VIEW * pView)
{
	g_pDrawView = pView;
}
void CGlobalSet_Draw::SetHDCView(HDC hdc,HGLRC hrc)
{
	g_hdcDrawView = hdc;
	g_gl_hRC = hrc;
}

void CGlobalSet_Draw::SetOffsetData(double * pArr)
{
//	g_pOffset_arr = pArr;
}

void CGlobalSet_Draw::InitSet()
{
	CString strFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("font\\simple.fnt");

	CString strbuf,strtmp;
	try
	{
		CFile file(strFile, CFile::modeRead);
		ULONGLONG len = file.GetLength();
		char *buf = new char[(ULONG)len+1];
		file.Read(buf, (ULONG)len);
		strbuf = CString(buf, (int)len);
		strtmp = strbuf;
		file.Close();
		delete [] buf;
	}
	catch (CFileException* e)
	{
		e->Delete();
		AfxMessageBox(strFile);
		return;
	}

	int idx;
	idx = strbuf.Find('\r');
	strtmp = strbuf.Left(idx);
	g_nFont = _ttoi(strtmp);
	strbuf = strbuf.Mid(idx+2);
	
	// font array memory allocation
	g_pFont = new COneFont[g_nFont];
	char code;
	int nLine;
	CUIntArray arrX, arrY;


	for (int n=0; n<g_nFont; n++)
	{
		strtmp = strbuf.Left(1);
		code = (char)strtmp[0];
		strbuf = strbuf.Mid(2);

		strtmp = strbuf.Left(2);
		nLine = _ttoi(strtmp);
		strbuf = strbuf.Mid(3);

		for (int nPoint=0; nPoint<nLine*2-1; nPoint++)
		{
			idx = strbuf.Find(',');
			strtmp = strbuf.Left(idx);
			arrX.Add(_ttoi(strtmp));
			strbuf = strbuf.Mid(idx+1);
			idx = strbuf.Find(',');
			strtmp = strbuf.Left(idx);
			arrY.Add(_ttoi(strtmp));
			strbuf = strbuf.Mid(idx+1);
		}
		idx = strbuf.Find(',');
		strtmp = strbuf.Left(idx);
		arrX.Add(_ttoi(strtmp));
		strbuf = strbuf.Mid(idx+1);
		idx = strbuf.Find('\r');
		strtmp = strbuf.Left(idx);
		arrY.Add(_ttoi(strtmp));
		strbuf = strbuf.Mid(idx+2);

		g_pFont[n].m_cCode = code;
		g_pFont[n].m_nLine = nLine;
		g_pFont[n].m_arrX.Copy(arrX);
		g_pFont[n].m_arrY.Copy(arrY);
		arrX.RemoveAll();
		arrY.RemoveAll();
	}	
/*
	if (FT_Init_FreeType(&g_freetypelib)) 
	{
      MessageBox(NULL,TEXT("FreeType 라이브러리 초기화 실패"),
          TEXT("에러"),MB_OK);
      return ;
  }
*/
	strFile = strPath + _T("post\\offset.dat");
	FILE * in = NULL;
	in = _tfopen(strFile.GetBuffer(),_T("rb"));
	if(in  == NULL)
	{
		ZeroMemory(g_pOffset_arr,sizeof(double)*NO_OFFSET_ARR);
	}
	else
	{
		fread(g_pOffset_arr, sizeof(double), NO_OFFSET_ARR, in);
	  fclose(in);
	}

	strFile = strPath + _T("post\\color.cnd");
	in = NULL;
	in = _tfopen(strFile.GetBuffer(),_T("rb"));
	if(in  == NULL)
	{
		ZeroMemory(g_pWireColorData,sizeof(WIRE_COLOR_DATA)*MAX_COLOR);
	}
	else
	{
		ZeroMemory(g_pWireColorData,sizeof(WIRE_COLOR_DATA)*MAX_COLOR);
		UINT ver;
		fread(&ver, sizeof(UINT),1, in);
		if(ver <= 0xff)
		{
			fseek(in, 0, SEEK_SET);
			double temp[MAX_WIRE_COLOR_DATA_ROW];
			for(int i = 0; i < MAX_COLOR; i++)
			{
				fread(&g_pWireColorData[i].nFlag, sizeof(UINT),1, in);
				for(int nCol = 0; nCol < MAX_WIRE_COLOR_DATA_COL; nCol++)
				{
					fread(temp, sizeof(double),MAX_WIRE_COLOR_DATA_ROW, in);
					for(int nRow=0; nRow < MAX_WIRE_COLOR_DATA_ROW; nRow++)
					{
						memcpy(g_pWireColorData[i].data[nCol][nRow], &temp[nRow],sizeof(double));
					}
				}
			}
		}
		else
		{
			for(int i = 0; i < MAX_COLOR; i++)
			{
				fread(&g_pWireColorData[i].nFlag, sizeof(UINT),1, in);
				for(int nCol = 0; nCol < MAX_WIRE_COLOR_DATA_COL; nCol++)
				{
					for(int mach=0; mach < MAX_WIRE_COLOR_DATA_ROW; mach++)
					{
						fread(g_pWireColorData[i].data[nCol][mach], sizeof(double),MAX_MACHINE_NO, in);
					}
				}
			}
		}
	  fclose(in);
	}


	strFile = strPath + _T("mycam.pct");
	in = NULL;
	in = _tfopen(strFile.GetBuffer(),_T("rb"));
	if(in  == NULL)
	{
		ZeroMemory(g_pPrintColor,sizeof(UINT)*MAX_COLOR);
	}
	else
	{
		fread(g_pPrintColor, sizeof(UINT), MAX_COLOR, in);
	  fclose(in);
	}


	strFile = strPath + _T("post\\mycamini.cnd");
	in = NULL;
	in = _tfopen(strFile.GetBuffer(),_T("rb"));
	if(in  == NULL)
	{
		ZeroMemory(g_Arr_Ini,sizeof(double)*g_NO_ARR);
		ZeroMemory(g_Arr_ch,sizeof(g_Arr_ch));
	}
	else
	{
		int len;
		fread(g_Arr_Ini, sizeof(double), g_NO_ARR, in);
		for (int i =0; i < g_NO_ARR; i++)
		{
			len = _msize(g_Arr_ch[i]);
			fread(g_Arr_ch[i], len, 1, in);
		}
	  fclose(in);
	}

	CString str;
	str = AfxGetApp()->GetProfileString(_T("INITIAL"), _T("DEF_FNAME"),_T("mycam2"));
	_tcscpy_s(g_Arr_ch[NO_INW_FILENAME], str.GetLength()+1, str);
	str = AfxGetApp()->GetProfileString(_T("POST"), _T("MachName"),_T("mycam2"));
	_tcscpy_s(g_Arr_ch[NO_INW_POSTNAME], str.GetLength()+1, str);

	g_pWireSetInfor = new CWireSetInfor();
	g_pWireSetInfor->LoadWireConditionData();
	g_pCompanyList = new CCompanyList();
}



