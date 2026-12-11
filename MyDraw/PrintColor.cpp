// PrintColor.cpp : 인쇄 색상 보정 테이블
//
// [방법 1] mydraw 프로젝트와 mycam2 프로젝트  양쪽에 이 파일을 추가한다.
//          모듈마다 인스턴스가 하나씩 생기므로 ReloadPrintColor() 로 동기화한다.
//
#include "stdafx.h"
#include "..\interface\vc\colors.h"      // CadColor[] - 색 번호 기준 팔레트
#include "../mydraw/PrintColor.h"

/////////////////////////////////////////////////////////////////////////////
// 레지스트리 경로
//
// AfxGetApp()->GetProfileBinary() 를 쓰지 않는 이유 :
//   mydraw.dll 이 일반 MFC DLL 인 경우 AfxGetApp() 은 EXE 가 아니라
//   DLL 자신의 CWinApp 를 반환한다. 그 객체에는 SetRegistryKey() 로 지정한
//   회사명/앱명이 없어서 저장이 실패하거나 엉뚱한 위치에 기록된다.
//   경로를 직접 지정하면 DLL / EXE 어느 쪽에서 호출해도 같은 곳을 본다.
//
// ※ MyCAM2 의 SetRegistryKey() 값에 맞춰 아래 경로를 조정할 것.
#define REG_PATH     _T("Software\\Worldtek\\MyCAM2\\PrintColor")
#define REG_VALUE    _T("Table")

/////////////////////////////////////////////////////////////////////////////
// 보정 대상 색 정의
//
// 화면 색 / 인쇄 색을 모두 CadColor[] 의 색 번호로 지정한다.
// (DefaultColourPicker 팔레트와 같은 번호 체계이므로,
//  다이얼로그에서 고른 번호와 여기 적은 번호가 정확히 일치한다)
//
// CadColor 의 색 계열 구조 : 각 계열의 시작 번호를 n 이라 할 때
//   n   = 원색      (255 계열)
//   n+2 = 조금 어두움 (204)
//   n+4 = 어두움      (153)   <- 인쇄용으로 적당
//   n+6 = 더 어두움   (127)
//   n+8 = 가장 어두움 (76)
// 계열 시작 번호 : 10 빨강, 30 주황, 50 노랑, 70 연두, 90 초록,
//                  110 연청록, 130 청록, 150 하늘, 170 파랑,
//                  190 보라, 210 자홍, 230 분홍
struct PRINT_COLOR_DEF
{
	int      nScreenIdx;        // 대상 화면 색 번호 (CadColor 인덱스)
	int      nPrintIdx;         // 공장 초기 인쇄 색 번호
	BOOL     bAutoDefault;      // TRUE = 초기 상태에서 자동 보정 사용
	LPCTSTR  pszName;
};

// 화면 색은 "흰 종이에 인쇄하면 흐리게 나오는 색" 만 골랐다.
// 선정 기준 : 밝기(BT.601) 149 이상. 아래 표의 화면 색은 전부 이 조건을 만족한다.
// 파랑(5), 빨강(1), 자홍(6) 같은 원색은 밝기가 29~105 로 이미 충분히 진해서
// 인쇄해도 흐리지 않으므로 대상에서 뺐다. (필요하면 화면 색 피커로 추가 가능)
//
// 인쇄 색은 같은 계열의 n+4 (153 계열) 를 기본으로 잡았다. 밝기 45~135.
static const PRINT_COLOR_DEF s_def[PRINT_COLOR_COUNT] =
{
	//  화면  인쇄   자동                이름              화면(밝기) -> 인쇄(밝기)
	{     7,   250, FALSE, _T("흰색")     },  // 255,255,255(255) -> 51,51,51(51)
	{     9,   251, FALSE, _T("연회색")   },  // 192,192,192(192) -> 91,91,91(91)
	{     2,    54, FALSE, _T("노랑")     },  // 255,255,0  (225) -> 153,153,0(135)
	{    51,    54, FALSE, _T("연노랑")   },  // 255,255,127(240) -> 153,153,0(135)
	{     4,   134, FALSE, _T("청록")     },  // 0,255,255  (178) -> 0,153,153(107)
	{   131,   134, FALSE, _T("연청록")   },  // 127,255,255(216) -> 0,153,153(107)
	{     3,    94, FALSE, _T("초록")     },  // 0,255,0    (149) -> 0,153,0  (89)
	{    91,    94, FALSE, _T("연초록")   },  // 127,255,127(202) -> 0,153,0  (89)
	{    70,    74, FALSE, _T("연두")     },  // 127,255,0  (187) -> 76,153,0 (112)
	{    71,    74, FALSE, _T("밝은연두") },  // 191,255,127(221) -> 76,153,0 (112)
	{    30,    34, FALSE, _T("주황")     },  // 255,127,0  (150) -> 153,76,0 (90)
	{    31,    34, FALSE, _T("살구")     },  // 255,191,127(202) -> 153,76,0 (90)
	{    11,    14, FALSE, _T("연빨강")   },  // 255,127,127(165) -> 153,0,0  (45)
	{   110,   114, FALSE, _T("민트")     },  // 0,255,127  (164) -> 0,153,76 (98)
	{   141,   154, FALSE, _T("하늘")     },  // 127,223,255(197) -> 0,76,153 (62)
	{   211,   214, FALSE, _T("연자홍")   },  // 255,127,255(179) -> 153,0,153(63)
};

/////////////////////////////////////////////////////////////////////////////
// 색 번호 -> COLORREF.  범위를 벗어나면 검정.
static COLORREF IdxToColor(int n)
{
	if(n < 0 || n >= MAX_COLOR) return RGB(0, 0, 0);
	return CadColor[n];
}

/////////////////////////////////////////////////////////////////////////////
CPrintColorTable& CPrintColorTable::Get()
{
	// 함수 지역 static. 이 파일이 컴파일된 모듈(DLL / EXE)마다 하나씩 생긴다.
	static CPrintColorTable s_table;
	return s_table;
}

CPrintColorTable::CPrintColorTable()
{
	m_bLoaded = FALSE;
	SetDefault();
}

/////////////////////////////////////////////////////////////////////////////
void CPrintColorTable::SetDefault()
{
	int i;

	m_data.dwVersion  = PRINT_COLOR_VERSION;
	m_data.bMono      = FALSE;
	m_data.nLumaLimit = PRINT_LUMA_DEFAULT;

	for(i = 0; i < PRINT_COLOR_COUNT; i++)
	{
		m_data.crScreen[i] = IdxToColor(s_def[i].nScreenIdx);
		m_data.crPrint[i]  = IdxToColor(s_def[i].nPrintIdx);
		m_data.bAuto[i]    = s_def[i].bAutoDefault;
	}
}

/////////////////////////////////////////////////////////////////////////////
void CPrintColorTable::Load()
{
	if(m_bLoaded) return;
	m_bLoaded = TRUE;

	HKEY hKey = NULL;
	if(RegOpenKeyEx(HKEY_CURRENT_USER, REG_PATH, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
	{
		PRINT_COLOR_SAVE data;
		DWORD dwType = 0;
		DWORD dwSize = sizeof(PRINT_COLOR_SAVE);

		LONG lRet = RegQueryValueEx(hKey, REG_VALUE, NULL, &dwType,
		                            (LPBYTE)&data, &dwSize);

		// 크기와 버전이 모두 맞을 때만 사용 (형식이 바뀌면 초기값 유지)
		if(lRet == ERROR_SUCCESS && dwType == REG_BINARY &&
		   dwSize == sizeof(PRINT_COLOR_SAVE) &&
		   data.dwVersion == PRINT_COLOR_VERSION)
		{
			m_data = data;
		}

		RegCloseKey(hKey);
	}

	SetLumaLimit(m_data.nLumaLimit);     // 범위 보정
}

void CPrintColorTable::ForceReload()
{
	m_bLoaded = FALSE;
	Load();
}

void CPrintColorTable::Save()
{
	m_data.dwVersion = PRINT_COLOR_VERSION;

	HKEY  hKey = NULL;
	DWORD dwDisp = 0;

	if(RegCreateKeyEx(HKEY_CURRENT_USER, REG_PATH, 0, NULL,
	                  REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL,
	                  &hKey, &dwDisp) != ERROR_SUCCESS)
		return;

	RegSetValueEx(hKey, REG_VALUE, 0, REG_BINARY,
	              (const BYTE*)&m_data, sizeof(PRINT_COLOR_SAVE));

	RegCloseKey(hKey);
}

/////////////////////////////////////////////////////////////////////////////
// 상태 통째로 읽기 / 되돌리기
const PRINT_COLOR_SAVE& CPrintColorTable::GetData() const
{
	return m_data;
}

void CPrintColorTable::SetData(const PRINT_COLOR_SAVE& data)
{
	m_data = data;
	SetLumaLimit(m_data.nLumaLimit);     // 범위 보정
}

/////////////////////////////////////////////////////////////////////////////
COLORREF CPrintColorTable::DarkenForPrint(COLORREF cr) const
{
	int r = GetRValue(cr);
	int g = GetGValue(cr);
	int b = GetBValue(cr);

	// ITU-R BT.601 밝기
	int y = (r * 299 + g * 587 + b * 114) / 1000;

	if(y <= m_data.nLumaLimit) return cr;             // 이미 충분히 진한 색
	if(r == g && g == b)       return RGB(0, 0, 0);   // 무채색은 검정으로

	int scale = m_data.nLumaLimit * 256 / y;

	r = (r * scale) / 256;
	g = (g * scale) / 256;
	b = (b * scale) / 256;

	if(r > 255) r = 255;
	if(g > 255) g = 255;
	if(b > 255) b = 255;

	return RGB(r, g, b);
}

/////////////////////////////////////////////////////////////////////////////
COLORREF CPrintColorTable::GetPrintColor(COLORREF crScreen)
{
	if(!m_bLoaded) Load();

	if(m_data.bMono) return RGB(0, 0, 0);

	int i;
	for(i = 0; i < PRINT_COLOR_COUNT; i++)
	{
		if(m_data.crScreen[i] != crScreen) continue;
		if(m_data.bAuto[i]) break;               // 자동 -> 아래 계산으로
		return m_data.crPrint[i];                // 사용자 지정 색
	}

	return DarkenForPrint(crScreen);
}

/////////////////////////////////////////////////////////////////////////////
int CPrintColorTable::GetCount() const
{
	return PRINT_COLOR_COUNT;
}

COLORREF CPrintColorTable::GetScreenColor(int i) const
{
	if(i < 0 || i >= PRINT_COLOR_COUNT) return RGB(0, 0, 0);
	return m_data.crScreen[i];
}

void CPrintColorTable::SetScreenColor(int i, COLORREF cr)
{
	if(i < 0 || i >= PRINT_COLOR_COUNT) return;
	m_data.crScreen[i] = cr;
}

// 공장 초기 화면 색 그대로면 TRUE. 다이얼로그에서 이름 표시 여부를 정한다.
BOOL CPrintColorTable::IsDefaultScreenColor(int i) const
{
	if(i < 0 || i >= PRINT_COLOR_COUNT) return FALSE;
	return (m_data.crScreen[i] == IdxToColor(s_def[i].nScreenIdx)) ? TRUE : FALSE;
}

COLORREF CPrintColorTable::GetPrintColorAt(int i) const
{
	if(i < 0 || i >= PRINT_COLOR_COUNT) return RGB(0, 0, 0);
	if(m_data.bMono)    return RGB(0, 0, 0);
	if(m_data.bAuto[i]) return DarkenForPrint(m_data.crScreen[i]);
	return m_data.crPrint[i];
}

LPCTSTR CPrintColorTable::GetName(int i) const
{
	if(i < 0 || i >= PRINT_COLOR_COUNT) return _T("");
	return s_def[i].pszName;
}

BOOL CPrintColorTable::IsAuto(int i) const
{
	if(i < 0 || i >= PRINT_COLOR_COUNT) return TRUE;
	return m_data.bAuto[i];
}

void CPrintColorTable::SetUserColor(int i, COLORREF cr)
{
	if(i < 0 || i >= PRINT_COLOR_COUNT) return;
	m_data.crPrint[i] = cr;
	m_data.bAuto[i]   = FALSE;
}

void CPrintColorTable::SetAuto(int i)
{
	if(i < 0 || i >= PRINT_COLOR_COUNT) return;
	m_data.bAuto[i] = TRUE;
}

BOOL CPrintColorTable::IsMono() const
{
	return m_data.bMono;
}

void CPrintColorTable::SetMono(BOOL b)
{
	m_data.bMono = b;
}

int CPrintColorTable::GetLumaLimit() const
{
	return m_data.nLumaLimit;
}

void CPrintColorTable::SetLumaLimit(int n)
{
	if(n < PRINT_LUMA_MIN) n = PRINT_LUMA_MIN;
	if(n > PRINT_LUMA_MAX) n = PRINT_LUMA_MAX;
	m_data.nLumaLimit = n;
}

/////////////////////////////////////////////////////////////////////////////
// 전역 함수
COLORREF GetPrintColor(COLORREF crScreen)
{
	return CPrintColorTable::Get().GetPrintColor(crScreen);
}

// 인쇄 시작 지점에서 한 번 호출할 것.
// EXE 의 다이얼로그가 Save() 한 값을 DLL 쪽 인스턴스가 다시 읽어들인다.
void ReloadPrintColor()
{
	CPrintColorTable::Get().ForceReload();
}

int GetPrintPenWidth(CDC* pDC, int nScreenWidth)
{
	if(pDC == NULL) return nScreenWidth;

	int nDpi = pDC->GetDeviceCaps(LOGPIXELSX);
	if(nDpi <= 0) return nScreenWidth;

	int n = (nScreenWidth * nDpi) / 96;
	if(n < 1) n = 1;

	return n;
}