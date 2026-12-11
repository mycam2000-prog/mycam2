// stdafx.cpp : 표준 포함 파일만 들어 있는 소스 파일입니다.
// EmtIO.pch는 미리 컴파일된 헤더가 됩니다.
// stdafx.obj에는 미리 컴파일된 형식 정보가 포함됩니다.

#include "stdafx.h"
#include "global.h"

#define MAX_TOL 50
#define CURSOR_DIA 7
#define NO_POINT_DIG 7

#include "..\mydraw\drawlinkarray.h"
#include "..\Interface\VC\globalArr.h"
#include "CreateEdit_Copy.h"
//#include "lc.h"

#include "resource.h"
#include "LangApply.h"

#define SELECT_MODE_MASK   0xFF    // 하위 8비트: select mode
#define SNAP_MODE_BIT      0x100   // 9번째 비트: snap on/off
#define ORTHO_MODE_BIT      0x200   // 10번째 비트: ortho on/off
#define SELECT_MODE_BIT      0x400   // 11번째 비트: select on/off
#define SNAP_MASK           0x0000FFFF  // 하위 16비트: snap 종류
#define SNAP_PERPENDICULAR  0x20          // 32

UINT AFX_WM_MY_GLOBAL_HANDLE = ::RegisterWindowMessage(_T("AFX_WM_MY_GLOBAL_HANDLE"));

HINSTANCE g_hInstanceEmt = NULL;
//ELE_DEVICE_CONTEXT g_EleDevCtx = NULL;
HWND g_hMsgWnd = NULL;
HMODULE g_hModMath = NULL;
//HMODULE g_hModDraw = NULL;
HWND g_hwndCommand = NULL;
HWND g_hwnd_Gl_View = NULL;
CWnd * g_pCWnd = NULL;
CDC * g_pDCBackGround = NULL;
CBitmap * g_pBitmapBackGround = NULL;
UINT g_backgrpund_scale = 5;;
PVIEW g_pViewProperty = NULL;
CDrawLinkArray * g_pDArray = NULL;
HMODULE g_hMyMod = NULL;
HDC g_hdcView = NULL;
HGLRC g_hglrc = NULL;
CPoint g_ptPrePos = CPoint(-1,-1);
CPoint g_ptCurPos = CPoint(-1,-1);
CCreateDraw * g_pCreateDraw = NULL;
//double g_Arr_Ini[g_NO_ARR];
int m_nRButtonMode = 0;
//GLuint g_ListFont = 0;
int g_PostType = 0;

BOOL g_bLock = FALSE;
wchar_t szLineExt = 'h';
wchar_t szCir_Dia[SIZE_MAX_ARR][SIZE_MAX_CHAR];
//ELE_DEVICE_CONTEXT g_EleDevCtx;
//unsigned short g_OldLocjcnt = 0;
double g_DimScale = 1.;
HWND g_GetMessageHandle(){return g_hMsgWnd;}
//unsigned int g_GetListFontNo(){return g_ListFont;}


lpfnprocdist g_dist;
lpfnprocvector g_vector;
lpfnprocpolar g_polarRad;
lpfnprocDetectLine2In g_DetectLine2In;
lpfnproc2 g_angbt;
lpfnproc4 g_swap;
lpfnproc5 g_d2r;
lpfnproc6 g_GetTolerance;
lpfnproc11 g_PointFn;
lpfnproc15 g_Int_C2C;
lpfnproc16 g_GetNearPoint;
lpfnproc20 g_BetweenAng;
lpfnproc21 g_BetweenAngSmall;
lpfnproc22 g_GetCen_3Point;

void emt_InitSet()
{
	memset(szCir_Dia,0,sizeof(szCir_Dia));
//	BuildFont();
}

void emt_Close()
{
//	 glDeleteLists(g_ListFont, 96);
}
/*
void BuildFont()
{
    HFONT font; // <1>
		g_ListFont = 0;
    g_ListFont = glGenLists(96); // <2>
    font = CreateFont(-20, // <3-1>
                0,
                0,
                0,
                FW_BOLD, // <3-2>
                FALSE, // <3-3>
                FALSE, // <3-4>
                FALSE, // <3-5>
                ANSI_CHARSET, // <3-6>
                OUT_TT_PRECIS,
                CLIP_DEFAULT_PRECIS,
                ANTIALIASED_QUALITY,
                FF_DONTCARE|DEFAULT_PITCH,
                _T("Courier New")); // <3-6>
    
    SelectObject(g_hdcView, font); // <4>
    wglUseFontBitmaps(g_hdcView, 32, 96, g_ListFont); // <5>}
}
*/

void g_SetDefaultChar(int mode,wchar_t * ch)
{
	int size = wcslen(ch);
	if((mode < SIZE_MAX_ARR) && (size+1 < SIZE_MAX_CHAR))
		memcpy(szCir_Dia[mode],ch,sizeof(wchar_t)*size+1);
}

double g_GetDimScale()
{
	return g_DimScale;
}
void g_SetDimScale(double scale)
{
	g_DimScale = scale;
}

void g_SetSnapDefAbs(BOOL rt)
{
	if(rt == TRUE)
		g_pViewProperty->SelectMode |= SELECT_MODE_BIT;
	else
		g_pViewProperty->SelectMode &= ~SELECT_MODE_BIT;
}

BOOL g_IsSnapDefAbs()
{
	BOOL rt;
	if(g_pViewProperty->SelectMode & SELECT_MODE_BIT)
		rt = TRUE;
	else
		rt = FALSE;
	return rt;
}

BOOL g_IsSnapMode()
{
	BOOL rt;
	if(g_pViewProperty->SelectMode & SNAP_MODE_BIT)
		rt = TRUE;
	else
		rt = FALSE;
	return rt;
}

void g_SetSnapMode(BOOL rt)
{
  g_pViewProperty->SelectMode = rt
      ? (g_pViewProperty->SelectMode |  SNAP_MODE_BIT)
      : (g_pViewProperty->SelectMode & ~SNAP_MODE_BIT);

}

BOOL g_IsOrthoMode()
{
	BOOL rt;
	if((g_pViewProperty->SelectMode & ORTHO_MODE_BIT) > 0)
		rt = TRUE;
	else
		rt = FALSE;
	return rt;
}


int g_GetSelectMode()
{
	return g_pViewProperty->SelectMode & SELECT_MODE_MASK;
}

void g_SetSelectMode(int mode)
{
    g_pViewProperty->SelectMode =
        (g_pViewProperty->SelectMode & ~SELECT_MODE_MASK) | (mode & SELECT_MODE_MASK);
}

void g_SetToolSnapPerpendicular()
{
    g_pViewProperty->snap = 
        (g_pViewProperty->snap & ~SNAP_MASK) | SNAP_PERPENDICULAR;
}


void g_SetDefaultValue(int mode,double val,int no)
{
	CString str;
	g_DoubleToStr(no,val,&str);
	int size = str.GetLength();
	if((mode < SIZE_MAX_ARR) && (size+1 < SIZE_MAX_CHAR))
		memcpy(szCir_Dia[mode],str.GetBuffer(),sizeof(wchar_t)*size+1);
}

void g_SetDefaultValue_XY(int mode,double x,double y)
{
	CString strx,stry,str;
	g_DoubleToStr(NO_POINT_DIG,x,&strx);
	g_DoubleToStr(NO_POINT_DIG,y,&stry);
	str.Format(_T("%s,%s"),strx,stry); 
	int size = str.GetLength();
	if((mode < SIZE_MAX_ARR) && (size+1 < SIZE_MAX_CHAR))
		memcpy(szCir_Dia[mode],str.GetBuffer(),sizeof(wchar_t)*size+1);
}

double g_GetDefaultValue(int mode)
{
	double val=0;
	if(mode < SIZE_MAX_ARR)
		val = _wtof(szCir_Dia[mode]);
	return val;
}
wchar_t * g_GetDefaultChar(int mode)
{
/*	wchar_t ch[SIZE_MAX_CHAR];
	memset(&ch,0,sizeof(ch));
	if(mode < SIZE_MAX_ARR)
		wcscpy(ch,szCir_Dia[mode]);
	return ch;
*/
	return szCir_Dia[mode];
}
wchar_t g_GetszDefaultLineExt()
{
	return szLineExt;
}
void g_SetszDefaultLineExt(wchar_t ch)
{
	szLineExt = ch;
}

void g_SetHandleCommandWindow(HWND hwnd)
{
	g_hwndCommand = hwnd;
}

void g_SetDrawView(CView * pView,CDC * pDC,HGLRC hglrc)
{
	g_pCWnd = pView;
	g_hdcView = g_pCWnd->GetDC()->GetSafeHdc();
	g_hglrc = hglrc;
	g_pDCBackGround = pDC;
}

void g_Emt_SetViewProperty(PVIEW  pView,HWND hWnd)
{
	g_pViewProperty = pView;
	g_hwnd_Gl_View = hWnd;
}

void g_SetDrawLinkArrary(CDrawLinkArray * pArr)
{
	 g_pDArray = pArr;
}

// 실수를 지정한 소수점 자리수의 CString 으로 변환.
// 끝자리 0 과 불필요한 소수점을 제거한다.
// 예) 1.500  -> "1.5"
//     3.000  -> "3"
//     0.010  -> "0.01"
CString g_DoubleToStr(double val, int nDecimal)
{
    // 절댓값 기준 반올림 (음수도 동일하게 처리)
    double dScale = pow(10.0, nDecimal);
    if(val >= 0.0)
        val = floor(val * dScale + 0.5) / dScale;
    else
        val = -floor(-val * dScale + 0.5) / dScale;

    CString str;
    str.Format(_T("%.*f"), nDecimal, val);

    // 끝자리 0 제거 (소수점은 남김)
    if(str.Find(_T('.')) >= 0)
    {
        while(str.GetLength() > 0 && str[str.GetLength()-1] == _T('0'))
            str = str.Left(str.GetLength()-1);
    }

    return str;
}

CString g_PositionToStr(CDPoint pt, int nDecimal)
{
	CString str,sx,sy;
	sx = g_DoubleToStr(pt.x,3);
	sy = g_DoubleToStr(pt.y,3);
	str = 'X'+sx+','+'Y'+sy;
	return str;
}


void g_SendMessageGL_VIEW(int mode,PVOID pVoid)
{
	switch(mode)
	{
		case EMT_ZOOM_WINDOW_RECT:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_ZOOM_WINDOW_RECT, (LPARAM)pVoid);	break;
		case EMT_ZOOM_WINDOW_CEN:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_ZOOM_WINDOW_CEN, (LPARAM)pVoid);		break;
		case EMT_REDRAW:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, NULL);		break;
		case BOOL_RULER_ON:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, BOOL_RULER_ON, (LPARAM)pVoid);break;
		case RULER_ON:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, RULER_ON, NULL);	break;
		case EMT_ZOOM_EXT:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_ZOOM_EXT, NULL);	break;
		case RULER_OFF:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, RULER_OFF, NULL);	break;
		case EMT_DONE_BREAK:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_DONE_BREAK, NULL);
			break;
		case EMT_SNAP:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_SNAP, (LPARAM)pVoid);	break;
		case ITEM_MASK:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, ITEM_MASK, (LPARAM)pVoid);	break;
		case RE_COMMAND:
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, RE_COMMAND, NULL);
		break;
	}
}

LPCTSTR g_LoadStringInstance(int no)
{
	CString str;
	str = EmtLoadString(no);
	return str.GetBuffer();
}

void  g_SendMessageCommand(int mode,int n,PVOID pVoid)
{
	CString str;
	str = EmtLoadString(n);
//	::SendMessage((HWND)m_hDrawMod, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&str);
	switch(mode)
	{
		case MSG_COMMAND:
		{
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_DONE:
		{
			if(n == -1)
			{
				str = EmtLoadString(IDS_MESSAGE_61);
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)str);
			}
			else
			{
				CString * temp,sz,szform;
				szform = EmtLoadString(n);
				temp = (CString*)pVoid;
				sz.Format(szform,*temp);
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)sz);
			}
		}break;
		case MSG_COMMAND_DEFAULT:
		{
			double * pdreal;
			pdreal = (double*)pVoid;
			CString strRad;
			g_DoubleToStr(NO_POINT_DIG,*pdreal,&strRad);
			str = str + '<' + strRad + '>';
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_COMMAND_DEFAULT_STR:
		{
			CString * strRad = (CString*)pVoid;;
//			strRad.Format(_T("%s"),&strRad);
			str = str + '<' + *strRad + '>';
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_COMMAND_DEFAULT_PNT:
		{
			CString stMsg;
			CDPoint * pt= (CDPoint*)pVoid;
			stMsg.Format(_T("%0.3f,%0.3f"),pt->x,pt->y);
//			strRad.Format(_T("%s"),&strRad);
			str = str + '<' + stMsg + '>';
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_INFO:
		{
			if(n == MSG_INFO_ADD_PROMPT)
			{
				CString * strTemp = (CString*)pVoid;
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)(LPCTSTR)*strTemp);
			}
			else
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)(LPCTSTR)str);
		}break;
		case MSG_POINT:
		{
			CString stMsg;
			CDPoint * pt= (CDPoint*)pVoid;
			stMsg.Format(_T("%0.3f,%0.3f"),pt->x-g_pViewProperty->Origin_X,pt->y-g_pViewProperty->Origin_Y);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)stMsg);
			else
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)(LPCTSTR)stMsg);
		}break;
		case MSG_DOUBLE:
		{
			CString stMsg;
			double * lng = (double*)pVoid;
			stMsg.Format(_T("%0.3f"),*lng);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)stMsg);
			else
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)(LPCTSTR)stMsg);
		}break;
		case MSG_INT:
		{
			CString stMsg;
			double * lng = (double*)pVoid;
			stMsg.Format(_T("%d"),*lng);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)stMsg);
			else
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)(LPCTSTR)stMsg);
		}break;
		case MSG_COMMAND_STR:
		{
			CString * strTemp = (CString*)pVoid;
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)(LPCTSTR)*strTemp);
			else
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)(LPCTSTR)*strTemp);
		}break;
		case MSG_ERROR:
		{
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)(LPCTSTR)str);
		}break;
		case IDS_MESSAGE_ERR_NOTFOUND:
		{
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)(LPCTSTR)str);
		}break;
		default:
		{
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, -1,(LPARAM)(LPCTSTR)str);
		}break;
	}
}

HWND GetMessageWnd()
{
	return g_hwndCommand;
}

#if 0
#define READ_PASS "rpassoi"
#define WRITE_PASS "wpassch"
#define  WRITE_PASS_2 "wboyoun"
#define READ_PASS_2 "rjungwoo"

BOOL emtio_ReduceCount(char * wp,char * pID,int noMax)
{
	BOOL bRet;
	char * szTemp;
	CString szPd;
  char ProductID[16];   
	szPd = CharToString(pID);
	int cnt = szPd.Find('-');
	if(cnt < 0)
	{
		szPd = szPd + _T("-1\n");
		szTemp = StringToChar(szPd);
		strcpy(ProductID,szTemp);
		bRet = GA_SetProductID(&g_EleDevCtx, ProductID, wp);
		delete szTemp;
	}
	else
	{
		CString szDate,szNo;
		int no;
		szDate = szPd.Left(cnt);
		szNo = szPd.Mid(cnt+1);
		no = _ttoi(szNo);
		if(no == 0)
			return FALSE;
		else
		{
			if(g_OldLocjcnt == no)
				return FALSE;
			if(no < noMax)
			{
				g_OldLocjcnt = no;
				no++;
				szPd.Format(_T("%s-%d\n"),szDate,no);
				szTemp = StringToChar(szPd);
				strcpy(ProductID,szTemp);
				bRet = GA_SetProductID(&g_EleDevCtx, ProductID, wp);
				delete szTemp;
				return TRUE;
			}
			else
				return FALSE;
		}
	}
	return bRet;
}

BOOL emtio_Checklock()
{
//	CString str= _T("**FindLock-start");
//	g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	BOOL bRet = FALSE;
  char ProductID[16];   
//  char inUserData[64]; //사용자 데이터 읽고 쓰기 가능
//	if(g_bLock == FALSE) return FALSE;
//	bRet = GA_FindOpenSenselock(&g_EleDevCtx);
	bRet = emtio_findlock(true);
	if(bRet == TRUE)
	{
		char MaxCount[20];  // 
		memset(MaxCount,0,sizeof(MaxCount));
		memset(ProductID,0,sizeof(ProductID));
//		str= _T("**FindLock-step-1");
//		g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
		bRet = GA_GetMaxCount(&g_EleDevCtx, MaxCount, READ_PASS_2);
		if(bRet == TRUE)
		{
			unsigned short  no;
			no = atoi(MaxCount);
			if(no == 0)
			{
//				str= _T("**FindLock-Done");
//				g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
				return TRUE;
			}
	/*		else if(no < 3)
			{
				char * szTemp;
				no++;
				memset(MaxCount,0,sizeof(MaxCount));
				CString szMax;
				szMax.Format(_T("%d"),no);
				szTemp = StringToChar(szMax);
				strcpy(MaxCount,szTemp);
				str.Format(_T("**FindLock-step-2%c"),szTemp);
				g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
				bRet = GA_SetMaxCount(&g_EleDevCtx, MaxCount, WRITE_PASS_2);
				delete szTemp;
			}
	*/
			else
				bRet = FALSE;
		}
		else
		{
			memset(MaxCount,0,sizeof(MaxCount));
//			str= _T("**FindLock-old-1");
//			g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			bRet = GA_GetProductID(&g_EleDevCtx, ProductID, READ_PASS);
			if(bRet == TRUE)
			{
//				str= _T("**FindLock-old-2");
//				g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
				bRet = emtio_ReduceCount(WRITE_PASS,ProductID,500);
			}
		}
		GA_CloseSenselock(&g_EleDevCtx);
//		str= _T("**FindLock-Done");
//		g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	}
	else
	{
		char * error[] = {
			"LC_SUCCESS",
			"LC_OPEN_DEVICE_FAILED",
			"LC_FIND_DEVICE_FAILED",
			"LC_INVALID_PARAMETER",
			"LC_INVALID_BLOCK_NUMBER",
			"LC_HARDWARE_COMMUNICATE_ERROR",
			"LC_INVALID_PASSWORD",
			"LC_ACCESS_DENIED",
			"LC_ALREADY_OPENED",
			"LC_ALLOCATE_MEMORY_FAILED",
			"LC_INVALID_UPDATE_PACKAGE",
			"LC_OTHER_ERROR"
		};
		int res,handle;
    LC_software_info softInfo;
    res = LC_get_software_info(&softInfo);
    if(res) 
		{
      printf("get_software_info failed\n");
			printf("ERROR CODE: %s\n",error[res]);
       return FALSE;
    }
		CString str = _T("**Lock not found");
    res = LC_open(0x3f3f3f3f, 0, &handle);
    if(res) 
		{
			g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			MessageBeep((WORD)-1);
       return FALSE;
    }
 //   printf("\nopen success!\n");

    // verify normal user password
//    res = LC_passwd(handle, 1, (unsigned char *) "12345678");  
    res = LC_passwd(handle, 1, (unsigned char *) "wt4159hl");  
    if(res) 
		{
			str = _T("**Invalid password");
			g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			MessageBeep((WORD)-1);
		}
		else
		{
			bRet = TRUE;
		}
      LC_close(handle);
	}
	return bRet;
}
BOOL emtio_findlock(bool bIni)
{
	int count = 1;

//  char sTemp[256];  //넉넉허게

  char SerialNum[8]={0};  // 
  char MaxCount[8]={0};  // 

//  char inProductID[16]; //사용자 제품명 읽고 쓰기 가능
//  char ProductID[16];   
//  char ProductIDRead[8];   
  char CompanyID[16];   
//  char inUserData[64]; //사용자 데이터 읽고 쓰기 가능
//  char nCntData[64]; 
  char MaxCount2[8]={0};


BOOL bRet = FALSE;
DWORD dwRet = 0;
//DWORD dwRealLen;
 /*lock open */

//	if(!m_bssdkRet) 
//		return false;
		//시리얼 번호 읽기
/*
			char sTemp[256];
		bRet = GA_GetSerialNum(&m_EleDevCtx, SerialNum);
		if (!bRet) return FALSE;
			int ir = atoi(SerialNum);
			wsprintf(sTemp, "Serial Number (헥사): %x ", ir);
			zzz.Format("Serial Number : %x ", SerialNum);
			m_pMDlg->AddString(zzz);

//		TextOut(hdc, 10, 40, sTemp, wsprintf(sTemp, "Serial Number (헥사): %x ", SerialNum));
//
	char UserData[64];
	CString sUsername;
	sUsername = "PD ID : NULL";
	if(GA_GetProductID(&m_EleDevCtx, UserData, READ_PASS))
	{
		int ir = atoi(UserData);
		wsprintf(sTemp, "Serial Number (헥사): %x ", ir);
	  sUsername.Format("PD ID : %s ", UserData);
	}
	m_pMDlg->AddString(sUsername);

*/
//	 bret = GA_CloseSenselock(&m_EleDevCtx);
	char  DEF_C_ID[] = "WorldTech01";  //16 max
	int cnt;
	if(GA_FindOpenSenselock(&g_EleDevCtx))
	{
		bRet = GA_GetCompanyID(&g_EleDevCtx, CompanyID);
		if(bRet)
		{
			cnt = strcmp(CompanyID,DEF_C_ID);
			if(cnt != 0) return false;
		}
//		bRet = GA_GetProductID(&g_EleDevCtx, ProductID, READ_PASS);
//		bRet = GA_GetUserData(&g_EleDevCtx, inUserData, READ_PASS);
/*		bRet = GA_GetMaxCount(&g_EleDevCtx, MaxCount, READ_PASS);
		if (!bRet) return FALSE;
//		TextOut(hdc, 10, 60, sTemp, wsprintf(sTemp, "Max Count  : %s ", MaxCount));
		int imaxct = atoi(MaxCount);
		if(imaxct == 0)
		{
			return TRUE;
		}
		else if((imaxct == 1) || (imaxct < 0))
		{
//				m_pMDlg->AddString(" S/N miss match ");
				return FALSE;
		}
		else if(imaxct > 1)
		{
			memset(MaxCount,0,8);
			imaxct--;
			memcpy(MaxCount,(LPSTR)"999",3);
			bRet = GA_SetMaxCount(&g_EleDevCtx, MaxCount, WRITE_PASS);
		}
*/
//		GA_CloseSenselock(&g_EleDevCtx);
	}
	else
		bRet = FALSE;
/*lock close */
//  GA_CloseSenselock(&EleDevCtx);
	return bRet;
}
//__declspec(dllexport)	CDrawLinkArray * g_hdcView;  // view handle

#endif