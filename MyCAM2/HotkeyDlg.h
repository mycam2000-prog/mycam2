#pragma once

#include "../GridCtrl_src/GridCtrl.h"       // 기존 프로젝트의 그리드 헤더 이름에 맞추세요
#include "CmdAlias.h"      // CMD_MAP, CMD_NAME_ENTRY, Load/SaveCommandMap
#include <vector>

// CHotkeyDlg : 초기설정 창의 [단축키] 탭
//
//   부모(CInitSetDlg)가 OnUpdateDialog(bSave) 에서 UpDate(bSave) 를 호출합니다.
//     UpDate(FALSE) : 파일 -> 그리드
//     UpDate(TRUE)  : 그리드 -> 파일 (중복이면 FALSE 반환, 저장 안 함)
//
class CHotkeyDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CHotkeyDlg)

public:
    CHotkeyDlg(CWnd* pParent = NULL);
    virtual ~CHotkeyDlg();

    enum { IDD = IDD_INI_HOTKEY };      // 기존 리소스 ID 로 바꾸세요

    CGridCtrl m_grid;                   // CInitSetDlg::GetHotkeyGridCtrl() 에서 사용
    CMD_MAP   m_mapCommand;             // 편집 중인 단축키 맵
    CString   m_strFile;                // 저장 경로 (비면 GetCmdAliasFilePath())

    // bSave==FALSE : 파일 읽어 그리드 채움
    // bSave==TRUE  : 그리드 내용 검사 후 파일 저장. 문제가 있으면 FALSE
    BOOL UpDate(BOOL bSave);

protected:
    std::vector<int> m_vecRowEntry;     // 그리드 행 -> 이름표 인덱스 (머리행/섹션은 -1)

    void BuildGrid();                   // 행 구성 (이름표 기준, 1회)
    void FillGrid();                    // m_mapCommand -> 그리드
    BOOL CollectGrid(CMD_MAP& mapOut);  // 그리드 -> 맵 (형식/중복 검사)

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    DECLARE_MESSAGE_MAP()
};