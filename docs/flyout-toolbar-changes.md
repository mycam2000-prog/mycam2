# Flyout 툴바 개선 정리 (그리드 / 듀얼모니터·창 모드 / 메뉴 아이콘)

최초 작성: 2026-07-21 · 최종 갱신: 2026-07-26
대상 파일: `MyCAM2\MyMainToolBar.h`, `MyCAM2\MyMainToolBar.cpp` (VS2010 MFC C++03, CP949)
관련 클래스: `CMyDropDownFrame`, `CMyFlyoutButton`, `CMyMainToolBar`

## 개요
메인 툴바(draw / wire / edit)의 AutoCAD 스타일 flyout 에 대해 세 가지를 개선했다.
1. flyout 을 세로 1열 대신 **5열 그리드**로 표시
2. **듀얼 모니터 + 창 모드**에서 팝업이 화면/창 밖으로 나가지 않도록 위치 보정
3. flyout 서브툴바에만 있는 명령의 **메뉴 아이콘** 표시

---

## 1. 5열 그리드 표시

기존에 `CMyDropDownFrame` / `CMyFlyoutButton` / `SetGrid()` 인프라는 있었지만
아래 3가지가 겹쳐서 그리드가 전혀 나오지 않았다.

### 1-1. `DropDownToolbar` 가 virtual 이 아님
- `CMFCDropDownToolbarButton::DropDownToolbar` 는 **비가상**(afxdropdowntoolbar.h:149)이고,
  base `OnClick`(afxdropdowntoolbar.cpp:870)에서 **비가상 호출**로 불린다.
- 따라서 파생 클래스의 `DropDownToolbar` 오버라이드는 **절대 실행되지 않고**,
  항상 base 프레임(`CMFCDropDownFrame`, 세로 1열)이 생성된다.
- **해결:** virtual 인 `OnClick` 을 오버라이드하고, 그 안에서 `DropDownToolbar(pWnd)` 를
  비한정 호출 → 이름 조회가 우리 버전(`CMyDropDownFrame` 생성)으로 바인딩된다.
  base 의 hold-to-open 타이머 로직은 자체 static(`g_pMyFlyoutDown`, `MyFlyoutTimerProc`)으로 재현.

### 1-2. 프레임 크기만 키워선 버튼이 감기지 않음
- 플라이아웃 툴바는 세로(`CBRS_ORIENT_VERT`)로 생성 → 단일 열.
- **해결(`CMyDropDownFrame::RecalcLayout`):**
  1. `SetPaneStyle` 로 가로 정렬(`CBRS_ALIGN_TOP` = `CBRS_ORIENT_HORZ`)로 전환.
  2. 비구분자 버튼 N번째(=5)마다 `m_bWrap = TRUE` 설정.
  3. `CalcSize(FALSE)`(가로 계산, wrap 반영) → 그리드 크기 획득.
  4. **프레임**을 그 크기로 `SetWindowPos` → 프레임 `OnSize` → 툴바 `OnSize`
     → `AdjustLocations()` 가 `m_bWrap` 을 읽어 격자로 배치.
  - 핵심: `AdjustLocations()` 는 `m_bWrap` 을 **읽기만** 함(초기화하는 `WrapToolBar` 와 다름).

### 1-3. (진짜 발목) 툴바 상태 복원 시 그리드 플래그 소실
- `MakeFlyoutButton` 이 init 때 `SetGrid(5)` 를 호출하지만, MFC 가 레지스트리
  (HKCU\...\MyCAM2)에서 툴바 상태를 복원하면서 버튼을 `Serialize` 로 **재생성**한다
  (기본 생성자 → `m_nGridCols = 0`). stock `Serialize` 는 이 값을 저장/복원하지 않고,
  로드 후 `ReapplyFlyouts` 는 `m_nAnchors == 0` 이라 skip 된다. → 클릭 시 `gridCols = 0`.
- **해결:** `CMyFlyoutButton::Serialize` 로드 경로에서 `m_nGridCols = 5` 복원.
  - 앵커 버튼의 `m_nID` 는 마지막에 고른 하위 명령으로 바뀌므로
    (예: `ID_DRAW_LINE`→`ID_DRAW_LINE_VERT`, `OnSendCommand`→`SetDefaultCommand`)
    **`m_nID` 로 판별하면 안 된다.**
  - 직렬화 포맷을 바꾸지 않으므로 기존 레지스트리 데이터도 그대로 로드된다.

### 적용 범위 (그리드)
**모든 flyout**(Point/Line/Circle/Arc/Polygon/Dimension + wire/edit)에 적용.
- `MakeFlyoutButton`: 모든 앵커에 `pDrop->SetGrid(5)`.
- `CMyFlyoutButton::Serialize`: 복원되는 모든 flyout 버튼에 `m_nGridCols = 5`.
- `SetGrid(5)` = 행당 최대 5개. 버튼 5개 이하 → 1행(실제 폭만큼, 빈칸 없음),
  5개 초과 → 5개마다 줄바꿈. 열 수는 위 두 곳의 `5` 로 조정.

---

## 2. 듀얼 모니터 + 창 모드 위치 보정

`CMyDropDownFrame::RecalcLayout` 에서 팝업을 화면·창 밖으로 나가지 않게 배치한다.

### 2-1. 오른쪽 오버플로 (절대 좌표)
MFC 원본은 `m_x = rectScreen.Width() - size.cx - 1` 로 계산 → 작업 영역이 x=0 에서
시작하지 않는 보조 모니터에서 오배치. **`m_x = rectScreen.right - size.cx - 1`**(절대 좌표)로 수정.

### 2-2. 기준 모니터 = 앵커 버튼의 스크린 사각형
- `m_pParentBtn->Rect()` + `pParentBar->ClientToScreen` → `MonitorFromRect` 로 고른다.
- `MonitorFromPoint(드롭점)` 은 세로 툴바에서 원점이 `button.right+1` 로 옆 모니터로
  넘어가 오판. `MonitorFromWindow(툴바)` 는 창이 두 모니터에 걸치면 버튼과 다른 모니터를 고를 수 있음.

### 2-3. 경계 = 모니터 작업영역 ∩ 메인 창
- 도킹 상태면(`!IsFloating()`, `GetTopLevelFrame`) 경계를 **모니터 rcWork ∩ 메인 창 사각형**
  으로 잡는다. 창 모드에선 창 오른쪽/아래에 모니터 여유가 있어 모니터만 기준으로 하면
  팝업이 **창 밖으로** 삐져나간다. (최대화 땐 창=모니터라 문제없었음.)
- 플로팅 툴바는 창 교집합에서 제외(모니터 기준만).

### 2-4. 넘치면 반대 방향으로 flip
- 오른쪽: 세로 툴바는 `rectParent.left - size.cx`(툴바 왼쪽), 그 외는 `rectScreen.right - size.cx`.
- 아래쪽: 버튼 위로 flip (`m_y -= size.cy + 버튼높이`). 왼쪽/위쪽은 `rectScreen.left`/`top` 클램프.

### 적용 범위 (위치 보정)
`CMyFlyoutButton::OnClick` 에서 `DYNAMIC_DOWNCAST(CMyMainToolBar, m_pWndParent) != NULL`
일 때만 `CMyDropDownFrame` 로 라우팅(draw/wire/edit 전부). 그리드/일반 모두 이 프레임을
통과하며, 비그리드는 `CalcSize(부모가로여부)` 로 stock 단일 열 크기를 유지.

---

## 3. flyout 서브툴바 전용 명령의 메뉴 아이콘

- **문제:** flyout 서브툴바(IDR_EDIT_TRIM_SUB 등)에만 있는 명령이 메뉴에서 아이콘 없이 표시됨.
- **원인:** MFC 는 메뉴 아이콘을 전역 이미지 컬렉션에서 가져오는데, 숨겨진 flyout 서브툴바
  이미지는 등록되지 않음.
- **해결:** `CMyMainToolBar::BuildFlyout()` 에서 `LoadToolBar(uiToolbarResID)` 직후
  `CMFCToolBar::AddToolBarForImageCollection(uiToolbarResID)` 호출 → 서브툴바 비트맵을
  전역 컬렉션에 등록. 모든 flyout(draw/wire/edit)에서 프레임 `OnCreate`(메뉴 표시 전)에 실행.

---

## 4. "모두 다시 설정"(Reset All) 후 flyout 복원 + Arc 버튼 누락

### 4-1. Reset All 후 flyout 기능 안 됨
- 사용자지정 → 도구모음 → **모두 다시 설정** 시 MFC 가 각 툴바를 리소스 기본값으로
  되돌려(앵커가 일반 버튼으로 복귀) `AFX_WM_RESETTOOLBAR` 를 보낸다.
- `CMainFrame::OnToolbarReset` 의 `IDR_DRAW_256` / `IDR_WIRE_MAIN` / `IDR_EDIT_MAIN`
  케이스가 비어 있어서(`break;`만) 재적용이 안 됐다.
- **해결:** 각 케이스에서 해당 바의 `ReapplyFlyouts()` 호출 복원. 앵커 설정(m_nAnchors)은
  reset 후에도 살아 있으므로 여기서 동기 재적용이 동작한다(레이어 콤보 ReplaceButton 과 같은 패턴).
- 주의: **MainFrm.cpp 는 UTF-8+BOM** → BOM 보존 UTF-8 라운드트립으로 편집(CP949 아님).

### 4-2. 메인 draw 바에 원호(Arc) 버튼 없음
- `MakeFlyoutButton(cmd)` 는 `cmd` 가 **메인 툴바 리소스**(ReplaceButton 대상)와
  **플라이아웃**(SetDefaultCommand) **양쪽에** 있어야 한다. 메인 바에 없으면 조용히 skip 되고,
  keepCmds 에도 없으면 trim 때 원래 버튼까지 제거된다.
- **버그:** Arc 앵커를 `ID_DRAW_ARC_CEN` 으로 잡았지만 `IDR_DRAW_256` 의 원호 버튼은
  `ID_DRAW_ARC_3P` → 불일치로 Arc 앵커 미생성 + 기존 버튼 제거 → 원호 버튼 사라짐.
- **해결:** Arc 의 keep+anchor 명령을 `ID_DRAW_ARC_3P` 로 변경(`IDR_DRAW_256` 와
  `IDR_DRAW_ARC_SUB` 양쪽에 존재). 다른 앵커는 이미 메인 바 버튼과 일치.

---

## 변경 요약 (파일별)

### `MyCAM2\MyMainToolBar.h`
- `CMyDropDownFrame`: `RecalcLayout` 재작성(가로정렬+`m_bWrap`+`CalcSize` / 모니터·창 경계 클램프+flip),
  `SetOwnerBar()` / `m_pOwnerBar` 추가(부모 툴바 전달), `SetGrid`.
- `CMyFlyoutButton`: `virtual BOOL OnClick(...)` 선언, `DropDownToolbar` 오버라이드
  (항상 `CMyDropDownFrame` 생성 + `SetOwnerBar`).

### `MyCAM2\MyMainToolBar.cpp` (CP949)
- `CMyFlyoutButton::OnClick` 구현(+타이머 static), 게이트 = `CMyMainToolBar` 판별.
- `CMyFlyoutButton::Serialize` 로드 경로에 `m_nGridCols = 5` 복구.
- `MakeFlyoutButton`: 모든 앵커에 `SetGrid(5)`.
- `BuildFlyout`: `AddToolBarForImageCollection(uiToolbarResID)` 추가.
- `InitDrawFlyouts`: Arc 의 keep+anchor 명령을 `ID_DRAW_ARC_CEN` → `ID_DRAW_ARC_3P` (메인 바 일치).

### `MyCAM2\MainFrm.cpp` (UTF-8 + BOM)
- `OnToolbarReset`: `IDR_DRAW_256`/`IDR_WIRE_MAIN`/`IDR_EDIT_MAIN` 케이스에서
  각 바의 `ReapplyFlyouts()` 호출 복원.

### 기타 주의
- 프레임은 버튼 파생이 아니라 protected 멤버 접근 불가 → `m_pParentBtn->Rect()`,
  `SetOwnerBar()` 로 우회.
- **인코딩 파일마다 다름:** `MyMainToolBar.h/.cpp` = **CP949**(Edit/Write 도구가 한글 주석
  손상 → PowerShell CP949 라운드트립으로만 편집), `MainFrm.cpp` = **UTF-8+BOM**(BOM 보존
  UTF-8 라운드트립). 인코딩·CRLF·한글 주석 유지, 새 주석은 영어.

---

## 빌드 / 실행

MSBuild 는 PATH 에 없음. .NET Framework MSBuild 사용:

```powershell
& 'C:\Windows\Microsoft.NET\Framework\v4.0.30319\MSBuild.exe' `
  'F:\khchoi\mycam2\MyCAM2\MyCAM2.vcxproj' `
  '/p:Configuration=Debug' '/p:Platform=Win32' `
  '/p:SolutionDir=F:\khchoi\mycam2\' '/t:Build' '/nologo' '/v:minimal'
```

- **`/p:SolutionDir` 을 반드시 지정**(또는 `.sln` 빌드). 안 그러면 산출물이 `MyCAM2\Debug\` 로
  가고 실제 실행하는 루트 `Debug\` 는 갱신 안 됨.
- Debug 산출물: `F:\khchoi\mycam2\Debug\MyCAM2d.exe` (TargetName = `$(ProjectName)d`),
  Release: `...\Release\MyCAM2.exe`.
- 앱 실행 중이면 링크가 `LNK1104 / LNK1168 (…MyCAM2d.ilk/.exe)` 로 실패 → 앱 종료 후 재빌드.
