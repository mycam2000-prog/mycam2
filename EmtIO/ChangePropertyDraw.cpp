// ChangePropertyDraw.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ChangePropertyDraw.h"
#include "afxdialogex.h"


// CChangePropertyDraw 대화 상자입니다.

IMPLEMENT_DYNAMIC(CChangePropertyDraw, CDialogEx)

CChangePropertyDraw::CChangePropertyDraw(CWnd* pParent /*=NULL*/)
	: CDialogEx(CChangePropertyDraw::IDD, pParent)
{

}

CChangePropertyDraw::~CChangePropertyDraw()
{
}

void CChangePropertyDraw::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CChangePropertyDraw, CDialogEx)
END_MESSAGE_MAP()


// CChangePropertyDraw 메시지 처리기입니다.
