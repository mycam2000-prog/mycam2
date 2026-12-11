;
; MyCAM2 Setup Script
; Worldtek, Inc.
;
;--------------------------------
!include "MUI.nsh"
!include "LogicLib.nsh"

;--------------------------------
; Require admin rights so HKLM registry writes succeed
RequestExecutionLevel admin

;--------------------------------
; Installer language selection dialog settings
; Store installer language selection in a separate key
; to avoid interfering with MyCAM2 application registry data
!define MUI_LANGDLL_REGISTRY_ROOT "HKCU"
!define MUI_LANGDLL_REGISTRY_KEY "Software\Worldtek\MyCAM2\Installer"
!define MUI_LANGDLL_REGISTRY_VALUENAME "Language"

;--------------------------------
; 기본 설정
Name "mycam2"
OutFile "mycam2_setup.exe"
InstallDir $PROGRAMFILES\Worldtek\MyCAM2
InstallDirRegKey HKCU "Software\Worldtek\MyCAM2" ""

;--------------------------------
;  제품 정보
!define PRODUCT_NAME "MyCAM2"
!define PRODUCT_VERSION "3.1"
!define PRODUCT_PUBLISHER "Worldtek, Inc."
!define PRODUCT_WEB_SITE "http://www.worldtek.co.kr"
!define PRODUCT_DIR_REGKEY "Software\Microsoft\Windows\CurrentVersion\App Paths\mycam2.exe"
!define PRODUCT_UNINST_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}"
!define PRODUCT_UNINST_ROOT_KEY "HKLM"

!define MUI_ABORTWARNING

; VS2010 런타임 레지스트리 키
!define VC2010_REDIST_X86 "{196BB40D-1578-3D01-B289-BEFC77A11A1E}"
!define VC2010_REDIST_X64 "{DA5E371C-6333-3D8A-93A4-6FD5B20BCC6E}"

;--------------------------------
; Pages
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "$(MyCAM2_License)"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES

; Finish page - run program option
!define MUI_FINISHPAGE_RUN "$INSTDIR\MyCAM2.exe"
!define MUI_FINISHPAGE_RUN_TEXT "$(LaunchProgram)"
!insertmacro MUI_PAGE_FINISH

; Uninstall Pages
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

; Language (installer language selection dialog will appear since 2+ languages are defined)
!insertmacro MUI_LANGUAGE "Korean"
!insertmacro MUI_LANGUAGE "English"

; License file per selected language: Korean -> license-kr.txt, English -> license.txt
LicenseLangString MyCAM2_License ${LANG_KOREAN} "redist\license-kr.txt"
LicenseLangString MyCAM2_License ${LANG_ENGLISH} "redist\license.txt"

; Finish page - launch program checkbox text per language
LangString LaunchProgram ${LANG_KOREAN} "MyCAM2를 지금 실행합니다."
LangString LaunchProgram ${LANG_ENGLISH} "Launch MyCAM2 now."

;-------------------------------------------
; Show the installer language selection dialog at startup
Function .onInit
  !insertmacro MUI_LANGDLL_DISPLAY
FunctionEnd

;-------------------------------------------
; VS2010 (반드시 PAGE 매크로 다음에 위치)
;-------------------------------------------
; ODA DWG to DXF Converter (MSI) 설치
Function CheckAndInstallODA

  ; 이미 설치되어 있는지 확인
  ReadRegStr $R0 HKLM "SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\ODAFileConverter" "DisplayName"
  ${If} $R0 != ""
    Goto ODA_Done
  ${EndIf}

  ReadRegStr $R0 HKLM "SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\ODAFileConverter" "DisplayName"
  ${If} $R0 != ""
    Goto ODA_Done
  ${EndIf}

  ; 설치 여부 물어병기
  MessageBox MB_YESNO|MB_ICONQUESTION "DWG 파일 변환기(ODA File Converter)를 설치할까요 $\nMyCAM2에서 DWG 파일을 읽을  수 있습니다." IDYES ODA_Install IDNO ODA_Done
  ODA_Install:
    SetOutPath $TEMP
    File "redist\ODAFileConverter_QT6_vc16_amd64dll_27.1.msi"
    ExecWait 'msiexec /i "$TEMP\ODAFileConverter_QT6_vc16_amd64dll_27.1.msi" /qb' $R1
    Delete "$TEMP\ODAFileConverter_QT6_vc16_amd64dll_27.1.msi"

    ${If} $R1 != 0
      MessageBox MB_OK|MB_ICONEXCLAMATION "ODA File Converter 설치에 실페하였습니다.$\n수동으로 설치해 주세요."
    ${Else}
      MessageBox MB_OK|MB_ICONINFORMATION "ODA File Converter 설치이 완려되었습니다."
    ${EndIf}

  ODA_Done:

FunctionEnd


Function CheckAndInstallVC2010

  ; x86 占쏙옙타占쏙옙 확占쏙옙
  ReadRegDWORD $R0 HKLM "SOFTWARE\Microsoft\VisualStudio\10.0\VC\Runtimes\x86" "Installed"
  ${If} $R0 == 1
    Goto VC2010_Done
  ${EndIf}

  ; x64 占쏙옙타占쏙옙 확占쏙옙
  ReadRegDWORD $R1 HKLM "SOFTWARE\Microsoft\VisualStudio\10.0\VC\Runtimes\x64" "Installed"
  ${If} $R1 == 1
    Goto VC2010_Done
  ${EndIf}

  ; 설치 안 됨 → 설치 진행
  MessageBox MB_OK|MB_ICONINFORMATION "런타임이 설치되어 있지 않습니다.$\n지금 설치합니다."

  SetOutPath $TEMP
  File "redist\vcredist_x86.exe"
  ExecWait '"$TEMP\vcredist_x86.exe" /q /norestart' $R2

  ${If} $R2 != 0
    MessageBox MB_OK|MB_ICONEXCLAMATION "Visual C++ 2010 런타임 설치에 실패했습니다.$\n수동으로 설치해 주세요."
  ${Else}
    MessageBox MB_OK|MB_ICONINFORMATION "Visual C++ 2010 런타임 설치가 완료되었습니다."
  ${EndIf}

  Delete "$TEMP\vcredist_x86.exe"

  VC2010_Done:

FunctionEnd

;-------------------------------------------
; Main install section
Section "MyCAM2(required)"

  SectionIn RO

  ; VS2010 런타임 확인 및 자동 설치
  Call CheckAndInstallODA
  Call CheckAndInstallVC2010

  ; ── 설치 파일 (release 폴더) ───
  SetOutPath "$INSTDIR"
  File "..\Release\EmtIO.dll"
  File "..\Release\MyCAM2.exe"
  File "..\Release\MyDraw.dll"
  File "..\Release\MyMath.dll"
  File "..\Release\MyPoint.dll"
  File "..\Release\MyCL.dll"
  File "bin\gat03.dll"
  File "bin\lc1.dll"
  File "bin\mycam.pct"
  File "bin\hotkey.dat"
  
  SetOutPath "$INSTDIR\lang"
  File "..\debug\lang\ko.lng"
  File "..\debug\lang\en.lng"
  
  SetOutPath "$INSTDIR\bmp"
  File "bmp\kmt_share.bmp"
  File "bmp\eject-1.bmp"
  File "bmp\eject-2.bmp"
  File "bmp\eject-3.bmp"
  File "bmp\TOOL505.RLE"
  File "bmp\4axis.RLE"

  SetOutPath "$INSTDIR\font"
  File "font\CIRCLE.SMB"
  File "font\SIMPLE.FNT"
  File "font\simplex.shx"
  File "font\whgtxt.shx"

  SetOutPath "$INSTDIR\post"
  File "post\agie.CTR"
  File "post\CHARMILL.CTR"
  File "post\color.cnd"
  File "post\mycam2.wi1"
  File "post\mycam2.wi2"
  File "post\mycam2.wi3"
  File "post\mycamini.cnd"
  File "post\offset.dat"
  File "post\charmill.hed"
  File "post\preset.hed"
  File "post\SODICK.HED"
  File "post\서울정기.pst"
  File "post\대우.pst"
  File "post\미쓰비씨-변수.pst"
  File "post\미쓰비씨.pst"
  File "post\소딕.pst"
  File "post\샤밀.PST"
  File "post\화낙.PST"
  File "post\두산.PST"

  SetOutPath "$INSTDIR\manual"
  File "manual\제1장파일.pdf"
  File "manual\제2장도형정의.pdf"
  File "manual\제3장도형편집.pdf"
  File "manual\제4장치수기입.pdf"
  File "manual\제5장와이어경로생성.pdf"
  File "manual\제6장경로편집.pdf"
  SetOutPath "$INSTDIR\sample"
  File "sample\부분파기.emt"
  File "sample\색부분테이퍼.emt"
  File "sample\이동점삽입.emt"
  File "sample\펀치-브릿지추가.emt"
  File "sample\펀치연결.emt"
  File "sample\펀치혹달기.emt"


  ; 레지스트리 복사
  SetOutPath "$INSTDIR"
  File "redist\mycam2_default.reg"
  ExecWait '"$WINDIR\System32\reg.exe" import "$INSTDIR\mycam2_default.reg"'
  Delete "$INSTDIR\mycam2_default.reg"

  ; Set Language value based on installer language selection
  ; Korean (1042) -> Language=0, English (1033) -> Language=1
  ${If} $LANGUAGE == 1042
    WriteRegDWORD HKCU "Software\Worldtek\MyCAM2\Settings" "Language" 0
  ${Else}
    WriteRegDWORD HKCU "Software\Worldtek\MyCAM2\Settings" "Language" 1
  ${EndIf}

  ; 설치 경로 등록
  WriteRegStr HKLM "SOFTWARE\Worldtek\MyCAM2" "Install_Dir" "$INSTDIR"
  WriteRegStr HKCU "Software\Worldtek\MyCAM2" "Install_Dir" "$INSTDIR"

  ; .emt 연결 프로그램 등록
  WriteRegStr HKCR ".emt" "" "MyCAM2.emtfile"
  WriteRegStr HKCR "MyCAM2.emtfile" "" "MyCAM2 File"
  WriteRegStr HKCR "MyCAM2.emtfile\DefaultIcon" "" "$INSTDIR\MyCAM2.exe,0"
  WriteRegStr HKCR "MyCAM2.emtfile\shell\open\command" "" '"$INSTDIR\MyCAM2.exe" "%1"'

  ; ── 제어판 추가/제거 프로그램 등록 ────────
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MyCAM2" "DisplayName" "MyCAM2"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MyCAM2" "UninstallString" '"$INSTDIR\uninstall.exe"'
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MyCAM2" "Publisher" "Worldtek, Inc."
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MyCAM2" "DisplayVersion" "26.06.12.0"
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MyCAM2" "NoModify" 1
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MyCAM2" "NoRepair" 1
  WriteUninstaller "uninstall.exe"

SectionEnd

;-------------------------------------------
; Start Menu Shortcuts
Section "Start Menu Shortcuts"

  CreateDirectory "$SMPROGRAMS\MyCAM2"
  CreateShortCut "$SMPROGRAMS\MyCAM2\MyCAM2.lnk" "$INSTDIR\MyCAM2.exe" "" "$INSTDIR\MyCAM2.exe" 0
  CreateShortCut "$SMPROGRAMS\MyCAM2\Uninstall.lnk" "$INSTDIR\uninstall.exe" "" "$INSTDIR\uninstall.exe" 0
  CreateShortCut "$DESKTOP\MyCAM2.lnk" "$INSTDIR\MyCAM2.exe" "" "$INSTDIR\MyCAM2.exe" 0

SectionEnd

;-------------------------------------------
; Uninstaller
Section "Uninstall"

  ; Remove registry keys
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MyCAM2"
  DeleteRegKey HKLM "SOFTWARE\Worldtek\MyCAM2"
  DeleteRegKey HKCU "Software\Worldtek\MyCAM2"
  DeleteRegKey HKCR ".emt"
  DeleteRegKey HKCR "MyCAM2.emtfile"

  ; Remove files
  Delete "$INSTDIR\${PRODUCT_NAME}.url"
  Delete "$INSTDIR\post\화낙.PST"
  Delete "$INSTDIR\post\두산.PST"
  Delete "$INSTDIR\post\샤밀.PST"
  Delete "$INSTDIR\post\소딕.pst"
  Delete "$INSTDIR\post\미쓰비씨.pst"
  Delete "$INSTDIR\post\미쓰비씨-변수.pst"
  Delete "$INSTDIR\post\대우.pst"
  Delete "$INSTDIR\post\자팍스.pst"
  Delete "$INSTDIR\post\서울정기.pst"
  Delete "$INSTDIR\post\SODICK.HED"
  Delete "$INSTDIR\post\preset.hed"
  Delete "$INSTDIR\post\offset.dat"
  Delete "$INSTDIR\post\mycamini.cnd"
  Delete "$INSTDIR\post\mycam2.wi3"
  Delete "$INSTDIR\post\mycam2.wi2"
  Delete "$INSTDIR\post\mycam2.wi1"
  Delete "$INSTDIR\post\color.cnd"
  Delete "$INSTDIR\post\CHARMILL.CTR"
  Delete "$INSTDIR\post\agie.CTR"
  
  Delete "$INSTDIR\EmtIO.dll"
  Delete "$INSTDIR\MyPoint.dll"
  Delete "$INSTDIR\MyMath.dll"
  Delete "$INSTDIR\MyDraw.dll"
  Delete "$INSTDIR\Mycl.dll"
  Delete "$INSTDIR\MyCAM2.exe"
  Delete "$INSTDIR\mycam.pct"
  Delete "$INSTDIR\gat03.dll"
  Delete "$INSTDIR\lc1.dll"
  Delete "$INSTDIR\mycam2.ico"
  Delete "$INSTDIR\hotkey.dat"
  
  Delete "$INSTDIR\font\SIMPLE.FNT"
  Delete "$INSTDIR\font\CIRCLE.SMB"
  Delete "$INSTDIR\font\simplex.shx"
  Delete "$INSTDIR\font\whgtxt.shx"

  Delete "$INSTDIR\lang\ko.lng"
  Delete "$INSTDIR\lang\en.lng"

  Delete "$INSTDIR\bmp\TOOL505.RLE"
  Delete "$INSTDIR\bmp\Log.bmp"
  Delete "$INSTDIR\bmp\kmt_share.bmp"
  Delete "$INSTDIR\bmp\FONTDLG.RLE"
  Delete "$INSTDIR\bmp\FONT.BMP"
  Delete "$INSTDIR\bmp\die2strip.bmp"
  Delete "$INSTDIR\bmp\4axis.RLE"
  Delete "$INSTDIR\bmp\eject-1.bmp"
  Delete "$INSTDIR\bmp\eject-2.bmp"
  Delete "$INSTDIR\bmp\eject-3.bmp"
  
  Delete "$INSTDIR\manual\제1장파일.pdf"
  Delete "$INSTDIR\manual\제2장도형정의.pdf"
  Delete "$INSTDIR\manual\제3장도형편집.pdf"
  Delete "$INSTDIR\manual\제4장치수기입.pdf"
  Delete "$INSTDIR\manual\제5장와이어경로생성.pdf"
  Delete "$INSTDIR\manual\제6장경로편집.pdf"

  Delete "$INSTDIR\sample\부분파기.emt"
  Delete "$INSTDIR\sample\색부분테이퍼.emt"
  Delete "$INSTDIR\sample\이동점삽입.emt"
  Delete "$INSTDIR\sample\펀치-브릿지추가.emt"
  Delete "$INSTDIR\sample\펀치연결.emt"
  Delete "$INSTDIR\sample\펀치혹달기.emt"

  Delete "$SMPROGRAMS\MyCAM\Uninstall.lnk"
  Delete "$SMPROGRAMS\MyCAM\Website.lnk"
  Delete "$DESKTOP\MyCAM.lnk"
  Delete "$SMPROGRAMS\MyCAM\MyCAM.lnk"

  Delete "$INSTDIR\mycam2.exe"
  Delete "$INSTDIR\emtio.dll"
  Delete "$INSTDIR\mycl.dll"
  Delete "$INSTDIR\mydraw.dll"
  Delete "$INSTDIR\mymath.dll"
  Delete "$INSTDIR\uninstall.exe"

  ; Remove directories
  RMDir "$INSTDIR\post"
  RMDir "$INSTDIR\font"
  RMDir "$INSTDIR\bmp"
  RMDir "$INSTDIR\lang"
  RMDir "$INSTDIR\sample"
  RMDir "$INSTDIR\manual"
  RMDir "$SMPROGRAMS\MyCAM2"

  ; Remove shortcuts
  Delete "$SMPROGRAMS\MyCAM2\*.*"
  Delete "$DESKTOP\mycam2.lnk"


SectionEnd
