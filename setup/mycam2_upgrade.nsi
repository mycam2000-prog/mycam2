;
; MyCAM2 Upgrade Setup Script
; Worldtek, Inc.
;
;--------------------------------
!include "MUI.nsh"
!include "LogicLib.nsh"
!include "FileFunc.nsh"

;--------------------------------
; Version info (increase VER_REV for each new release)
!define VER_MAJOR 26
!define VER_MINOR 8
!define VER_BUILD 31
!define VER_REV   0

; EXE resource version -> readable by C++ GetFileVersionInfo()
VIProductVersion "${VER_MAJOR}.${VER_MINOR}.${VER_BUILD}.${VER_REV}"
VIAddVersionKey "ProductName"     "MyCAM2 Upgrade"
VIAddVersionKey "ProductVersion"  "${VER_MAJOR}.${VER_MINOR}.${VER_BUILD}.${VER_REV}"
VIAddVersionKey "FileVersion"     "${VER_MAJOR}.${VER_MINOR}.${VER_BUILD}.${VER_REV}"
VIAddVersionKey "CompanyName"     "Worldtek"
VIAddVersionKey "LegalCopyright"  "Copyright (C) 2024 Worldtek"
VIAddVersionKey "FileDescription" "MyCAM2 Upgrade Installer"


;--------------------------------
RequestExecutionLevel admin
Name "MyCAM2 업그레이드"
OutFile "mycam2_upgrade.exe"

!define MUI_ABORTWARNING
!define MUI_DIRECTORYPAGE_TEXT_TOP "MyCAM2가 설치된 폴더를 선택하세요."

Var RegFound
Var SearchResult

;--------------------------------
; Pages
!insertmacro MUI_PAGE_WELCOME

!define MUI_PAGE_CUSTOMFUNCTION_PRE DirPagePre
!insertmacro MUI_PAGE_DIRECTORY

!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_LANGUAGE "Korean"

;-------------------------------------------
; 특정 드라이브에서 MyCAM2.exe 검색
; $R0 = 드라이브 루트 (예: C:\)
Function SearchDrive
  StrCpy $SearchResult ""
  ExecWait 'cmd /C "where /r $R0 MyCAM2.exe > "$TEMP\mycam2_found.txt" 2>nul"'

  FileOpen $R9 "$TEMP\mycam2_found.txt" r
  FileRead $R9 $R8
  FileClose $R9
  Delete "$TEMP\mycam2_found.txt"

  ; \r\n 제거
  StrCpy $R8 $R8 -2

  ${If} $R8 != ""
    ${GetParent} $R8 $SearchResult
  ${EndIf}
FunctionEnd

;-------------------------------------------
; 디렉토리 페이지 Pre: 여기서 검색 + 확인 처리
Function DirPagePre

  ; 이미 찾은 경우 페이지 건너뜀
  ${If} $RegFound == "1"
    Abort
  ${EndIf}

  ; 레지스트리에서 먼저 찾기
  ReadRegStr $INSTDIR HKLM "SOFTWARE\Worldtek\MyCAM2" "Install_Dir"
  ${If} $INSTDIR != ""
    MessageBox MB_YESNO|MB_ICONQUESTION \
      "MyCAM2를 찾았습니다:$\n$\n$INSTDIR$\n$\n이 폴더에 업그레이드 하시겠습니까?" \
      IDYES FoundYes IDNO FoundNo
    FoundYes:
      StrCpy $RegFound "1"
      Abort   ; 디렉토리 페이지 건너뜀
    FoundNo:
      StrCpy $INSTDIR "$PROGRAMFILES\Worldtek\MyCAM2"
      Return  ; 디렉토리 페이지 표시
  ${EndIf}

  ReadRegStr $INSTDIR HKCU "Software\Worldtek\MyCAM2" "Install_Dir"
  ${If} $INSTDIR != ""
    MessageBox MB_YESNO|MB_ICONQUESTION \
      "MyCAM2를 찾았습니다:$\n$\n$INSTDIR$\n$\n이 폴더에 업그레이드 하시겠습니까?" \
      IDYES FoundYes2 IDNO FoundNo2
    FoundYes2:
      StrCpy $RegFound "1"
      Abort
    FoundNo2:
      StrCpy $INSTDIR "$PROGRAMFILES\Worldtek\MyCAM2"
      Return
  ${EndIf}

  ; 레지스트리 없으면 드라이브 전체 검색
  MessageBox MB_OK|MB_ICONINFORMATION \
    "레지스트리에서 MyCAM2 설치 위치를 찾지 못했습니다.$\n모든 드라이브를 검색합니다. 잠시 기다려 주세요."

  !macro SearchOneDrive DriveLetter
    ${If} $SearchResult == ""
      IfFileExists "${DriveLetter}:\" 0 +3
        StrCpy $R0 "${DriveLetter}:\"
        Call SearchDrive
    ${EndIf}
  !macroend

  !insertmacro SearchOneDrive "C"
  !insertmacro SearchOneDrive "D"
  !insertmacro SearchOneDrive "E"
  !insertmacro SearchOneDrive "F"
  !insertmacro SearchOneDrive "G"
  !insertmacro SearchOneDrive "H"
  !insertmacro SearchOneDrive "I"
  !insertmacro SearchOneDrive "J"
  !insertmacro SearchOneDrive "K"
  !insertmacro SearchOneDrive "L"
  !insertmacro SearchOneDrive "M"
  !insertmacro SearchOneDrive "N"
  !insertmacro SearchOneDrive "O"
  !insertmacro SearchOneDrive "P"
  !insertmacro SearchOneDrive "Q"
  !insertmacro SearchOneDrive "R"
  !insertmacro SearchOneDrive "S"
  !insertmacro SearchOneDrive "T"
  !insertmacro SearchOneDrive "U"
  !insertmacro SearchOneDrive "V"
  !insertmacro SearchOneDrive "W"
  !insertmacro SearchOneDrive "X"
  !insertmacro SearchOneDrive "Y"
  !insertmacro SearchOneDrive "Z"

  ${If} $SearchResult != ""
    StrCpy $INSTDIR $SearchResult
    MessageBox MB_YESNO|MB_ICONQUESTION \
      "MyCAM2를 찾았습니다:$\n$\n$INSTDIR$\n$\n이 폴더에 업그레이드 하시겠습니까?" \
      IDYES DriveFoundYes IDNO DriveFoundNo
    DriveFoundYes:
      StrCpy $RegFound "1"
      Abort   ; 디렉토리 페이지 건너뜀
    DriveFoundNo:
      StrCpy $INSTDIR "$PROGRAMFILES\Worldtek\MyCAM2"
      Return  ; 디렉토리 페이지 표시
  ${Else}
    ; 끝까지 못 찾음 -- 직접 선택
    StrCpy $INSTDIR "$PROGRAMFILES\Worldtek\MyCAM2"
  ${EndIf}

FunctionEnd

;-------------------------------------------
Function .onInit
  StrCpy $RegFound "0"
  StrCpy $SearchResult ""
FunctionEnd

;-------------------------------------------
Section "MyCAM2 업그레이드" SEC_UPGRADE

  SectionIn RO

  IfFileExists "$INSTDIR\MyCAM2.exe" DoUpgrade NotFound

  NotFound:
    MessageBox MB_OKCANCEL|MB_ICONEXCLAMATION \
      "$INSTDIR\MyCAM2.exe 를 찾을 수 없습니다.$\n이 폴더에 계속 복사하시겠습니까?" \
      IDOK DoUpgrade IDCANCEL AbortUpgrade

  AbortUpgrade:
    Abort "업그레이드를 취소했습니다."

  DoUpgrade:

  ; 종료 커맨드 창이 보이지 않도록 nsExec 사용
  nsExec::ExecToLog '"taskkill" /F /IM MyCAM2.exe'
  Pop $R4

  ; 프로세스가 완전히 종료될 때까지 대기 (최대 약 5초), 창 없이 확인
  StrCpy $R5 0
  WaitProcDie:
    nsExec::ExecToStack '"tasklist" /FI "IMAGENAME eq MyCAM2.exe" /FO CSV /NH'
    Pop $R6
    Pop $R7

    StrCpy $R8 $R7 13
    ${If} $R8 == "INFO: No task"
      Goto ProcGone
    ${EndIf}

    IntOp $R5 $R5 + 1
    ${If} $R5 >= 10
      Goto ProcGone
    ${EndIf}

    Sleep 500
    Goto WaitProcDie
  ProcGone:

  Sleep 300

  SetOutPath "$INSTDIR"
  File "..\Release\EmtIO.dll"
  File "..\Release\MyCAM2.exe"
  File "..\Release\MyDraw.dll"
  File "..\Release\MyMath.dll"
  File "..\Release\MyPoint.dll"
  File "..\Release\MyCL.dll"
  SetOutPath "$INSTDIR\lang"
  File "..\Release\lang\EmtIO_ENU.dll"
  File "..\Release\lang\MyCAM2_ENU.dll"
  File "..\Release\lang\MyCL_ENU.dll"
  File "..\Release\lang\MyDraw_ENU.dll"
  ; 설치 폴더 전체에 Everyone 쓰기 권한 부여
  ExecWait 'icacls "$INSTDIR" /grant Everyone:(OI)(CI)F /T'

  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MyCAM2" \
    "DisplayVersion" "${VER_MAJOR}.${VER_MINOR}.${VER_BUILD}.${VER_REV}"

  MessageBox MB_OK|MB_ICONINFORMATION "MyCAM2 업그레이드가 완료되었습니다."

  ; 업그레이드 완료 후 MyCAM2 자동 재시작
  IfFileExists "$INSTDIR\MyCAM2.exe" 0 SkipRestart
    Exec '"$INSTDIR\MyCAM2.exe"'
  SkipRestart:

SectionEnd
