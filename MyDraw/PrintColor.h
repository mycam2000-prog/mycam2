// PrintColor.h : 인쇄 색상 보정 테이블
//
// [방법 1] mydraw 프로젝트와 mycam2 프로젝트  양쪽에 PrintColor.cpp 를 추가한다.
//          모듈마다 인스턴스가 하나씩 생기므로 ReloadPrintColor() 로 동기화한다.
//
// 배치
//   PrintColor.h   : 공용 (mydraw 폴더에 두고 양쪽에서 참조)
//   PrintColor.cpp : mydraw 프로젝트 + mycam2 프로젝트  양쪽에 추가
//
// 적용
//   1) GetPenStyle 안        : if(bPrint) col = GetPrintColor(col);
//   2) 인쇄 시작 지점        : ReloadPrintColor();
//   3) 설정 다이얼로그       : CPrintColorDlg dlg;  dlg.DoModal();
//
#pragma once

#define PRINT_COLOR_COUNT       16      // 보정 대상 색 개수

// 저장 형식 버전
//   1 : 인쇄 색만 지정 가능
//   2 : 화면 색도 지정 가능 (crScreen 추가)
#define PRINT_COLOR_VERSION     2

// 인쇄 시 허용할 기본 최대 밝기 (0~255). 낮을수록 진하게 인쇄된다.
#define PRINT_LUMA_DEFAULT      130
#define PRINT_LUMA_MIN          40
#define PRINT_LUMA_MAX          255

/////////////////////////////////////////////////////////////////////////////
// 레지스트리에 통째로 저장되는 구조체
//
// 주의 : POD 로 유지할 것. CString, std::vector, 가상 함수 등을 넣으면 안 된다.
//        멤버를 추가하면 PRINT_COLOR_VERSION 을 올린다.
//        (버전이 다르면 읽지 않고 공장 초기값을 쓴다)
struct PRINT_COLOR_SAVE
{
	DWORD    dwVersion;
	BOOL     bMono;                             // 전체 흑백 인쇄
	int      nLumaLimit;                        // 자동 보정 밝기 한계
	COLORREF crScreen[PRINT_COLOR_COUNT];       // 대상 화면 색 (매칭 키)
	COLORREF crPrint[PRINT_COLOR_COUNT];        // 사용자 지정 인쇄 색
	BOOL     bAuto[PRINT_COLOR_COUNT];          // TRUE = 자동 계산 사용
};

/////////////////////////////////////////////////////////////////////////////
class CPrintColorTable
{
public:
	static CPrintColorTable& Get();             // 싱글턴 (모듈마다 하나)

	void     Load();                            // 레지스트리에서 읽기 (최초 1회)
	void     ForceReload();                     // 강제로 다시 읽기
	void     Save();                            // 레지스트리에 쓰기
	void     SetDefault();                      // 공장 초기값

	// 상태 통째로 읽기 / 되돌리기.
	// 다이얼로그에서 열 때 백업해 두었다가 취소 시 복원하는 용도.
	const PRINT_COLOR_SAVE& GetData() const;
	void     SetData(const PRINT_COLOR_SAVE& data);

	// 인쇄용 색 반환. 인쇄 경로에서 이것만 호출하면 된다.
	COLORREF GetPrintColor(COLORREF crScreen);

	// 다이얼로그용 접근자
	int      GetCount() const;
	COLORREF GetScreenColor(int i) const;       // 대상 화면 색
	void     SetScreenColor(int i, COLORREF cr);
	BOOL     IsDefaultScreenColor(int i) const; // 공장 초기 화면 색 그대로인지

	COLORREF GetPrintColorAt(int i) const;      // 현재 적용될 인쇄 색
	void     SetUserColor(int i, COLORREF cr);  // 인쇄 색 지정 (자동 해제)
	void     SetAuto(int i);                    // 자동으로 되돌림
	BOOL     IsAuto(int i) const;

	LPCTSTR  GetName(int i) const;              // 공장 초기 색의 이름

	BOOL     IsMono() const;
	void     SetMono(BOOL b);
	int      GetLumaLimit() const;
	void     SetLumaLimit(int n);

	// 색상은 유지한 채 밝기만 낮춘다 (자동 보정)
	COLORREF DarkenForPrint(COLORREF cr) const;

private:
	CPrintColorTable();

	PRINT_COLOR_SAVE m_data;
	BOOL             m_bLoaded;
};

/////////////////////////////////////////////////////////////////////////////
// 전역 함수

// 화면 색 -> 인쇄 색.  GetPenStyle 등에서 호출.
COLORREF GetPrintColor(COLORREF crScreen);

// 레지스트리에서 다시 읽어들인다.
// 방법 1 에서는 DLL 과 EXE 의 인스턴스가 분리되어 있으므로,
// 인쇄 시작 지점에서 한 번 불러야 다이얼로그의 변경이 반영된다.
void ReloadPrintColor();

// 인쇄 해상도에 맞춰 펜 굵기 보정 (96DPI 기준 -> 프린터 DPI)
int GetPrintPenWidth(CDC* pDC, int nScreenWidth);
