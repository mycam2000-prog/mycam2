// stdafx.cpp : 표준 포함 파일만 들어 있는 소스 파일입니다.
// MyCL.pch는 미리 컴파일된 헤더가 됩니다.
// stdafx.obj에는 미리 컴파일된 형식 정보가 포함됩니다.

#include "stdafx.h"
#include "../Interface/VC/LangSatellite.h"
#include "..\mydraw\drawlinkarray.h"
#include "..\Interface\VC\globalArr.h"
#include "..\Interface\VC\messagedef.h"

#include "global_wire.h"
#include "createwire.h"
#include "resource.h"
#include "LangManager.h"

UINT AFX_WM_MY_WIRE_GLOBAL_HANDLE = ::RegisterWindowMessage(_T("AFX_WM_MY_WIRE_GLOBAL_HANDLE"));

HINSTANCE g_hInstanceWire = NULL;
HMODULE g_hModMath = NULL;
HMODULE g_hModDraw = NULL;
HWND g_hwnd_View  = NULL;
HWND g_hwndCommand = NULL;
CWnd * g_pCWnd = NULL;
CDrawLinkArray * g_pDArrayWire = NULL;
CCreateWire * g_pCreateWire = NULL;
HGLRC g_hglrc = NULL;
HDC g_hdcView = NULL;
PVIEW g_pViewProperty = NULL;
int g_PostType = 0;


lpfnproc5 g_wired2r;
lpfnproc1 g_wireGetTolerance;


void g_WireSetDrawLinkArrary(CDrawLinkArray * pArr)
 {
	 g_pDArrayWire = pArr;
}

CDrawLinkArray * g_GetArrayWire()
{
	return g_pDArrayWire;
}

HWND  g_GetWireCommandWnd()
{
	return g_hwndCommand;
}

HWND  g_GetWireViewWnd()
{
	return g_hwnd_View;
}

void g_WireSetDrawView(CView * pView,CDC * pDC,HGLRC hglrc)
{
	g_pCWnd = pView;
	g_hdcView = g_pCWnd->GetDC()->GetSafeHdc();
	g_hglrc = hglrc;
}

void g_WireSetViewProperty(PVIEW  pView,HWND hWnd,HWND hWndmsg)
{
	g_pViewProperty = pView;
	g_hwnd_View = hWnd;
	g_hwndCommand = hWndmsg;
}

PVIEW g_GetViewProperty()
{
	return g_pViewProperty;
}

HDC g_GetViewHDC()
{
	return g_hdcView;
}

HGLRC g_GetOpenGLHDC()
{
	return g_hglrc;
}

int g_GetPostType(){return g_PostType;}
void g_SetPostType(int no){g_PostType = no;}

void g_RemoveTail_Str(CString & str)
{
////// 꼬리에 0를 버린다.
	int nFind = str.Find('.');
	if(nFind > 0)
	{
		CString strleft = str.Left(nFind);
		CString strright = str.Mid(nFind+1);
		do
		{
			nFind = strright.GetLength();
			if(nFind == 0)
				break;
			if(strright.GetAt(--nFind) == '0')
				strright = strright.Left(nFind);
			else
				break;
		}while(strright.GetLength() > 0);
		str.Format(_T("%s.%s"),strleft,strright);
	}
}

void g_Double2Str(int no,double val,CString * str)
{
	CString str1;
	switch (no)
	{
		case -1 : str1 = "%d"; break;
		case 0 : 
			str1 = "%0.0f"; 
			val = ROUNDING(val,0);
		break;
		case 1: 
		default :
			str1 = "%0.1f"; 
			val = ROUNDING(val,1);
		break;
		case 2: 
			str1 = "%0.2f"; 
			val = ROUNDING(val,2);
		break;
		case 3: 
			str1 = "%0.3f"; 
			val = ROUNDING(val,3);
		break;
		case 4: 
			str1 = "%0.4f"; 
			val = ROUNDING(val,4);
		break;
		case 5: 
			str1 = "%0.5f"; 
			val = ROUNDING(val,5);
		break;
	}
	if(no == -1)
	{
		str->Format(str1,(int)val);
		return;
	}
	else
		str->Format(str1,val);
	g_RemoveTail_Str(*str);
	return;
}

// Translates a Korean STRINGTABLE string loaded from MyCL's own module to the
// current language via CLangManager ([MYCL_STRINGTABLE]). No-op for Korean or
// untranslated text.
void WireTranslate(CString& s)
{
	CString t = CLangManager::GetInstance()->GetMenuItemString(s);
	if(!t.IsEmpty()) s = t;
}

void  SendMessageCommand(int mode,int n,PVOID pVoid)
{
	CString str;
	str.LoadString(LangSat_ResHandle(g_hInstanceWire),n);
	WireTranslate(str);
//	::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&str);
	switch(mode)
	{
		case MSG_COMMAND:
		{
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_DONE:
		{
			if(n == -1)
			{
				str.LoadStringW(LangSat_ResHandle(g_hInstanceWire),IDS_MESSAGE_CL_61);
				WireTranslate(str);
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)str.GetBuffer());
			}
			else
			{
				CString * temp,sz,szform;
				szform.LoadStringW(LangSat_ResHandle(g_hInstanceWire),n);
				WireTranslate(szform);
				temp = (CString*)pVoid;
				sz.Format(szform,*temp);
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)sz.GetBuffer());
			}
		}break;
		case MSG_COMMAND_DEFAULT:
		{
			double * pdreal;
			pdreal = (double*)pVoid;
			double dVal = ROUNDING(*pdreal,3);
			CString strRad;
			g_Double2Str(3,*pdreal,&strRad);
			str = str + '<' + strRad + '>';
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_COMMAND_DEFAULT_STR:
		{
			CString * strRad = (CString*)pVoid;;
//			strRad.Format(_T("%s"),&strRad);
			str = str + '<' + *strRad + '>';
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_COMMAND_DEFAULT_PNT:
		{
			CString stMsg;
			CDPoint * pt= (CDPoint*)pVoid;
			stMsg.Format(_T("%0.3f,%0.3f"),pt->x,pt->y);
//			strRad.Format(_T("%s"),&strRad);
			str = str + '<' + stMsg + '>';
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)str.GetBuffer());
		}break;
		case MSG_INFO:
		{
			if(n == MSG_INFO_ADD_PROMPT)
			{
				CString * strTemp = (CString*)pVoid;
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strTemp->GetBuffer());
			}
			else
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)str.GetBuffer());
		}break;
		case MSG_POINT:
		{
			CString stMsg;
			CDPoint * pt= (CDPoint*)pVoid;
			stMsg.Format(_T("%0.3f,%0.3f"),pt->x-g_pViewProperty->Origin_X,pt->y-g_pViewProperty->Origin_Y);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)stMsg.GetBuffer());
			else
			{
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)stMsg.GetBuffer());
			}
		}break;
		case MSG_DOUBLE:
		{
			CString stMsg;
			double * lng = (double*)pVoid;
			stMsg.Format(_T("%0.3f"),*lng);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)stMsg.GetBuffer());
			else
			{
				CString zz;
				zz.LoadStringW(LangSat_ResHandle(g_hInstanceWire),n);
				stMsg = zz + stMsg;
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)stMsg.GetBuffer());
			}
		}break;
		case MSG_INT:
		{
			CString stMsg;
			double * lng = (double*)pVoid;
			stMsg.Format(_T("%d"),*lng);
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)stMsg.GetBuffer());
			else
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)stMsg.GetBuffer());

		}break;
		case MSG_COMMAND_STR:
		{
			CString * strTemp = (CString*)pVoid;
			if(n == MSG_INFO_ADD_PROMPT)
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_DONE,(LPARAM)strTemp->GetBuffer());
			else
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_NONE,(LPARAM)strTemp->GetBuffer());
		}break;
		case MSG_ERROR:
		{
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)str.GetBuffer());
		}break;
		case IDS_MESSAGE_CL_ERR_NOTFOUND:
		{
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_ERROR,(LPARAM)(LPCTSTR)str);
		}break;
		default:
		{
			::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, -1,(LPARAM)str.GetBuffer());
		}break;
	}
}

void g_SendMessage_VIEW(int mode,PVOID pVoid)
{
	switch(mode)
	{
		case EMT_ZOOM_WINDOW_PRE:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_ZOOM_WINDOW_PRE, (LPARAM)NULL);	break;
		case EMT_ZOOM_WINDOW_RECT:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_ZOOM_WINDOW_RECT, (LPARAM)pVoid);	break;
		case EMT_ZOOM_WINDOW_CEN:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_ZOOM_WINDOW_CEN, (LPARAM)pVoid);		break;
		case EMT_REDRAW:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_REDRAW, NULL);		break;
		case EMT_AXON_ROTATE:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_AXON_ROTATE, (LPARAM)pVoid);	break;
		case EMT_TRACE_STEP:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_TRACE_STEP, NULL);	break;
		case EMT_TOP_VIEW:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_TOP_VIEW, NULL);	break;
		case EMT_NC_LIST_SELECT:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_NC_LIST_SELECT, (LPARAM)pVoid);	break;
		case EMT_NC_LIST_CLEAR:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_NC_LIST_CLEAR, NULL);	break;
		case BOOL_RULER_ON:
			::SendMessage(g_hwnd_View, WM_USER_RULER, BOOL_RULER_ON, (LPARAM)pVoid);break;
		case RULER_ON:
			::SendMessage(g_hwnd_View, WM_USER_RULER, RULER_ON, NULL);	break;
		case EMT_ZOOM_EXT:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_ZOOM_EXT, NULL);	break;
		case RULER_OFF:
			::SendMessage(g_hwnd_View, WM_USER_RULER, RULER_OFF, (LPARAM)pVoid);	break;
		case EMT_DONE_BREAK:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EMT_DONE_BREAK, NULL);	break;
		case WIRE_DONE_BREAK:
			::SendMessage(g_hwnd_View, WM_USER_RULER, WIRE_DONE_BREAK, NULL);	break;
		case RE_COMMAND:
			::SendMessage(g_hwnd_View, WM_USER_RULER, RE_COMMAND, NULL);break;
		case EXEC_CUT_INFO:
			::SendMessage(g_hwnd_View, WM_USER_RULER, EXEC_CUT_INFO, NULL);break;
	}
}

