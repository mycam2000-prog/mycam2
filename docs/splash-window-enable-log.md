# 스플래시 윈도우 활성화 작업 기록

- **날짜**: 2026-07-04
- **작업자**: Claude Code (Opus 4.8)
- **프로젝트**: MyCAM2 (VS2010 MFC C++, Wire EDM CAM)

---

## 요청

> mycam2 폴더 splashwindow 뜨게 해줘.

앱 실행 시 스플래시 윈도우가 표시되도록 만들 것.

---

## 조사 내용

1. `Splash` 문자열 검색 → `MyCAM2\SplashWindow.cpp/.h` 와 구형 `splash.cpp/.h` 발견.
2. `CSplashWindow` (SplashWindow.cpp) 는 산업용 Wire EDM 스타일 스플래시로 **완전히 구현**되어 있었음:
   - `ShowSplashScreen` / `HideSplashScreen` / `SetStatusMessage` / `ShowUpdateBox`
   - GDI 더블버퍼 페인팅, 머신 일러스트, 진행바 애니메이션, 버전/업데이트 알림 박스
   - 듀얼 모니터 지원(메인 윈도우가 있는 모니터 중앙 배치, `WS_EX_TOPMOST`)
3. 표시/갱신/닫기 인프라도 이미 연결돼 있었음:
   - `MyCAM2.cpp` `DllCheckThread` → `CSplashWindow::SetStatusMessage(...)` 로 로딩 상태 갱신
   - `MyCAM2.cpp` `UpdateCheckThread` → 버전 확인 후 `WM_APP+101` 을 메인 윈도우로 post
   - `MainFrm.cpp` `OnCloseSplash(WM_APP+101)` → `CSplashWindow::HideSplashScreen()`
   - `ExitInstance()` 에서도 안전하게 `HideSplashScreen()` 호출
4. **문제 원인**: 정작 `CSplashWindow::ShowSplashScreen()` 호출만 전부 주석 처리되어 있어 스플래시가 생성되지 않았음 (`MyCAM2.cpp:398` 등).

---

## 변경 사항

**파일**: `MyCAM2\MyCAM2.cpp` (`CMyCAM2App::InitInstance`, 라인 398)

```cpp
// 변경 전
//	CSplashWindow::ShowSplashScreen(NULL, _T("Initializing..."), 0);

// 변경 후
	CSplashWindow::ShowSplashScreen(NULL, _T("Initializing..."), 0);
```

- 메인 프레임 `ShowWindow` 직후, `DllCheckThread` 시작 전에 위치.
- `#ifndef _DEBUG` 밖에 있어 **Debug/Release 모두** 표시됨.

### 편집 방법 관련 메모
- CLAUDE.md/메모리 규칙에 따라 CP949 손상 방지를 위해 PowerShell 라운드트립(`Get-Content`/`Set-Content -Encoding Default`)으로 해당 ASCII 한 줄만 인덱스로 교체.
- 확인 결과 `MyCAM2.cpp` 는 현재 **한글 바이트(>127)가 0개인 순수 ASCII 파일**이었음 (한글 주석이 이전 시점에 이미 제거된 상태). BOM 없음, CRLF 유지. 손상 없음.

---

## 실행 흐름 (변경 후)

1. 메인 프레임 표시 직후 스플래시가 메인 윈도우 중앙(TOPMOST)에 표시됨.
2. `DllCheckThread` 가 "Checking emtiod.dll ..." 등 로딩 상태를 스플래시 하단에 갱신.
3. 모든 모듈 로드 완료 후 `UpdateCheckThread` 가 버전 확인을 마치면 `WM_APP+101` 을 보내 스플래시를 닫음.

---

## 검증

```
MSBuild: C:\Windows\Microsoft.NET\Framework\v4.0.30319\MSBuild.exe
명령: MyCAM2\MyCAM2.vcxproj /t:Build /p:Configuration=Debug /p:Platform=Win32
결과: MyCAM2.cpp 컴파일 성공 → F:\khchoi\mycam2\MyCAM2\Debug\MyCAM2d.exe 링크 성공
```

- 빌드 성공. 실행 확인은 `Debug\MyCAM2d.exe` 실행으로 수행 가능.
