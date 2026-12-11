#pragma once
#include <map>

typedef std::map<CString, UINT> CMD_MAP;

// 명령 이름표 한 항목
//   nID == 0 이면 섹션 구분 항목 (pszName/pszDesc 는 섹션 제목)
struct CMD_NAME_ENTRY
{
    LPCTSTR pszName;    // "ID_DRAW_POINT" (파일에 저장되는 이름)
    UINT    nID;        // 명령 ID
    LPCTSTR pszDesc;    // 화면 표시용 이름
};

// 이름표 조회 (HotkeyDlg 등 UI에서 사용)
int                     GetCmdNameCount();
const CMD_NAME_ENTRY&   GetCmdNameEntry(int nIndex);
const TCHAR*            GetCmdDisplayDesc(int nIndex);  // language-aware desc
CString                 CmdIdToName(UINT nID);
BOOL                    CmdNameToId(const CString& strName, UINT& nID);
// 프로그램 전체가 공유하는 단축키 맵
CMD_MAP& GetCmdAliasMap();
// m_mapCommand -> 파일
BOOL SaveCommandMap(LPCTSTR lpszPath, const CMD_MAP& mapCmd);

// 파일 -> m_mapCommand
//   bClear = TRUE  : 기존 내용을 지우고 파일 내용만 사용
//   bClear = FALSE : 기본값 위에 파일 내용을 덮어씀 (파일에 없는 키는 기본값 유지)
BOOL LoadCommandMap(LPCTSTR lpszPath, CMD_MAP& mapCmd, BOOL bClear = TRUE);

// 파일을 <경로>.bak 으로 백업 (기존 .bak 은 덮어씀). 원본이 없으면 FALSE
BOOL BackupCommandMapFile(LPCTSTR lpszPath);

// 기본 단축키를 mapCmd 에 채움 (기존 내용은 지움)
void InitDefaultCommandMap(CMD_MAP& mapCmd);

// 단축키 파일 기본 경로  %APPDATA%\Worldtek\MyCAM2\CmdAlias.txt
CString GetCmdAliasFilePath();

// 기동 시 호출용
//   파일이 정상이면 파일 내용만 사용 (사용자가 지운 단축키는 되살아나지 않음)
//   파일이 없거나 깨졌으면 원본을 .bak 으로 옮기고 기본값으로 새로 저장
BOOL InitCommandMapFile(LPCTSTR lpszPath, CMD_MAP& mapCmd);