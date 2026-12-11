// =====================================================================
//  CmdAliasIO.cpp
// =====================================================================
#include "stdafx.h"
#include "resource.h"
#include "CmdAlias.h"
#include "LangManager.h"
#include <shlobj.h>       // SHGetFolderPath

// ---------------------------------------------------------------------
//  ID <-> 이름 변환표
//  - 새 명령을 m_mapCommand에 추가하면 여기에도 한 줄 추가하세요.
//  - CmdAlias.txt는 이 표의 순서대로 저장되므로
//    InitDefaultCommandMap()과 같은 순서로 유지하세요.
// ---------------------------------------------------------------------
// 파일 첫 줄 서명 - 이 줄로 시작하지 않으면 읽지 않음
static const TCHAR* const CMD_ALIAS_SIGNATURE = _T("; MyCAM2 Command Alias");

#define CMD_ENTRY(id, desc)  { _T(#id), id, _T(desc) }
#define CMD_SECTION(title)   { _T(title), 0, _T(title) }   // nID==0 : 섹션 구분

static const CMD_NAME_ENTRY g_CmdNameTable[] =
{
    CMD_SECTION("그리기"),
    CMD_ENTRY(ID_DRAW_POINT, "점"),
    CMD_ENTRY(ID_DRAW_POINT_INC, "교점"),
    CMD_ENTRY(ID_DRAW_POINT_MID, "중간점"),
    CMD_ENTRY(ID_DRAW_POINT_PER, "수직점"),
    CMD_ENTRY(ID_DRAW_POINT_CEN, "중심점"),
    CMD_ENTRY(ID_DRAW_LINE, "선"),
    CMD_ENTRY(ID_DRAW_LINE_HORI, "수평선"),
    CMD_ENTRY(ID_DRAW_LINE_VERT, "수직선"),
    CMD_ENTRY(ID_DRAW_LINE_ANGLE, "각도선"),
    CMD_ENTRY(ID_DRAW_LINE_PERPEN, "직교선"),
    CMD_ENTRY(ID_DRAW_LINE_MIDDLE, "이등분선"),
    CMD_ENTRY(ID_DRAW_LINE_ROTATE, "회전선"),
    CMD_ENTRY(ID_DRAW_LINE_EXT, "연장선"),
    CMD_ENTRY(ID_DRAW_LINE_ANGLE_TAN, "각도접선"),
    CMD_ENTRY(ID_DRAW_LINE_TAN2TAN, "2접선"),
    CMD_ENTRY(ID_DRAW_LINE_ANGLE_TAN_ST, "접선(시작점)"),
    CMD_ENTRY(ID_DRAW_LINE_PERPEN_FULL, "직교선(전체)"),
    CMD_ENTRY(ID_DRAW_CIR_CEN, "중심원"),
    CMD_ENTRY(ID_DRAW_CIR_3P, "3점원"),
    CMD_ENTRY(ID_DRAW_CIR_3TAN, "3접원"),
    CMD_ENTRY(ID_DRAW_1P_TAN, "1점접원"),
    CMD_ENTRY(ID_DRAW_TAN_ON, "접점On"),
    CMD_ENTRY(ID_DRAW_ARC_CEN, "중심원호"),
    CMD_ENTRY(ID_DRAW_ARC_3P, "3점원호"),
    CMD_ENTRY(ID_DRAW_ARC_2PR, "2점R원호"),
    CMD_ENTRY(ID_DRAW_ARC_PR_TAN, "접선R원호"),
    CMD_ENTRY(ID_EDIT_QUADRANT, "사분점"),
    CMD_ENTRY(ID_DRAW_ARC_2PR_TAN, "2점R접원호"),
    CMD_ENTRY(ID_DRAW_RECT, "중심사각"),
    CMD_ENTRY(ID_DRAW_RECT2, "대각사각"),
    CMD_ENTRY(ID_DRAW_TEXT, "문자"),
    CMD_ENTRY(ID_DRAW_ELLIPSE, "타원"),
    CMD_ENTRY(ID_SUPER_GEAR, "기어"),

    CMD_SECTION("편집"),
    CMD_ENTRY(ID_EDIT_FILLET, "필렛"),
    CMD_ENTRY(ID_EDIT_FIL_ADJUST, "필렛조정"),
    CMD_ENTRY(ID_EDIT_ROUND, "라운딩"),
    CMD_ENTRY(ID_TRIM_BOTH, "양쪽재단"),
    CMD_ENTRY(ID_EDIT_OFFSET, "옵셑"),
    CMD_ENTRY(ID_OFFSET_POLY, "폴리라인 옵셑"),
    CMD_ENTRY(ID_OFFSET_POLY_REMOVE, "옵셑 간섭제거"),
    CMD_ENTRY(ID_TRIM_ONE, "재단1"),
    CMD_ENTRY(ID_TRIM_TWO, "재단2"),
    CMD_ENTRY(ID_TRIM_OUT, "바깥재단"),
    CMD_ENTRY(ID_TRIM_IN, "안쪽재단"),
    CMD_ENTRY(ID_EDIT_BREAK, "끊기"),
    CMD_ENTRY(ID_EDIT_BREAK_2, "두점끊기"),
    CMD_ENTRY(ID_EDIT_CHAMFER, "모따기"),
    CMD_ENTRY(ID_EDIT_EXTEND, "연장"),
    CMD_ENTRY(ID_EDIT_EXTEND2, "연장(요소까지)"),
    CMD_ENTRY(ID_EDIT_DUPLICATE, "복사"),
    CMD_ENTRY(ID_EDIT_MIRROR, "대칭"),
    CMD_ENTRY(ID_EDIT_ROTATE, "회전"),
    CMD_ENTRY(ID_EDIT_MOVE, "이동"),
    CMD_ENTRY(ID_DIVIDE_N, "n등분"),

    CMD_SECTION("기타"),
    CMD_ENTRY(ID_MISC_ORG, "좌표계"),
    CMD_ENTRY(ID_MISC_INFO, "정보"),
    CMD_ENTRY(ID_MISC_DEL, "삭제"),
    CMD_ENTRY(ID_LENGTH, "길이계산"),
    CMD_ENTRY(ID_DIVIDE, "나누기"),
    CMD_ENTRY(ID_CHANGE_COLOR, "색바꾸기"),
    CMD_ENTRY(ID_CHANGE_ELE_PRO, "요소속성 변경"),

    CMD_SECTION("가공경로"),
    CMD_ENTRY(ID_W_LINK_START, "처음출발점"),
    CMD_ENTRY(ID_W_LINK_START_UCS, "출발점(UCS)"),
    CMD_ENTRY(ID_CUT_CLOSE, "폐곡선"),
    CMD_ENTRY(ID_CUT_CLOSE_COPY, "폐곡선(복사)"),
    CMD_ENTRY(ID_CUT_CLOSE_COLOR, "폐곡선(색깔)"),
    CMD_ENTRY(ID_CUT_OPEN_PER, "개곡선-수직"),
    CMD_ENTRY(ID_WIRE_OPEN, "개곡선"),
    CMD_ENTRY(ID_CUT_4AXIS, "4축가공"),
    CMD_ENTRY(ID_W_MODI_PROPERTY, "가공속성"),
    CMD_ENTRY(ID_COLOR_SET, "색깔조건"),
    CMD_ENTRY(ID_SUPER_NC, "슈퍼데이타"),
    CMD_ENTRY(ID_WIRE_SAVE, "경로저장"),
    CMD_ENTRY(ID_CUT_4AXIS_C, "4축 폐곡선"),
    CMD_ENTRY(ID_CUT_4AXIS_O, "4축 개곡선"),
    CMD_ENTRY(ID_W_AUTOZOOM, "자동확대"),

    CMD_SECTION("경로편집"),
    CMD_ENTRY(ID_WIRE_CLEARALL, "경로모두삭제"),
    CMD_ENTRY(ID_DELETE_CL, "경로삭제"),
    CMD_ENTRY(ID_DELETE_CL_ZOOM, "경로창틀삭제"),
    CMD_ENTRY(ID_OFFSET_ON_OFF, "옵셋On/Off"),
};

CMD_MAP& GetCmdAliasMap()
{
    static CMD_MAP s_mapCommand;    // 최초 호출 때 한 번만 생성
    return s_mapCommand;
}
static const int g_nCmdNameCount = sizeof(g_CmdNameTable) / sizeof(g_CmdNameTable[0]);

int GetCmdNameCount()
{
    return g_nCmdNameCount;
}

const CMD_NAME_ENTRY& GetCmdNameEntry(int nIndex)
{
    ASSERT(nIndex >= 0 && nIndex < g_nCmdNameCount);
    return g_CmdNameTable[nIndex];
}

// English descriptions parallel to g_CmdNameTable (must stay in sync)
static const TCHAR* const g_CmdDescEng[] =
{
    _T("Draw"),                 // 0
    _T("Point"),                // 1
    _T("Intersection Pt"),      // 2
    _T("Midpoint"),             // 3
    _T("Perpendicular Pt"),     // 4
    _T("Center Point"),         // 5
    _T("Line"),                 // 6
    _T("Horizontal Line"),      // 7
    _T("Vertical Line"),        // 8
    _T("Angle Line"),           // 9
    _T("Perpendicular Line"),   // 10
    _T("Bisector Line"),        // 11
    _T("Rotated Line"),         // 12
    _T("Extension Line"),       // 13
    _T("Angle Tan Line"),       // 14
    _T("Tan-Tan Line"),         // 15
    _T("Tangent (Start)"),      // 16
    _T("Perpendicular (Full)"), // 17
    _T("Center Circle"),        // 18
    _T("3-Point Circle"),       // 19
    _T("3-Tan Circle"),         // 20
    _T("1-Pt Tan Circle"),      // 21
    _T("Tangent On"),           // 22
    _T("Center Arc"),           // 23
    _T("3-Point Arc"),          // 24
    _T("2-Point R Arc"),        // 25
    _T("Tangent R Arc"),        // 26
    _T("Quadrant Point"),       // 27
    _T("2-Pt R Tan Arc"),       // 28
    _T("Center Rectangle"),     // 29
    _T("Diag Rectangle"),       // 30
    _T("Text"),                 // 31
    _T("Ellipse"),              // 32
    _T("Gear"),                 // 33
    _T("Edit"),                 // 34
    _T("Fillet"),               // 35
    _T("Fillet Adjust"),        // 36
    _T("Rounding"),             // 37
    _T("Trim Both"),            // 38
    _T("Offset"),               // 39
    _T("Polyline Offset"),      // 40
    _T("Offset Interference"),  // 41
    _T("Trim 1"),               // 42
    _T("Trim 2"),               // 43
    _T("Trim Outside"),         // 44
    _T("Trim Inside"),          // 45
    _T("Break"),                // 46
    _T("Break 2 Points"),       // 47
    _T("Chamfer"),              // 48
    _T("Extend"),               // 49
    _T("Extend to Element"),    // 50
    _T("Copy"),                 // 51
    _T("Mirror"),               // 52
    _T("Rotate"),               // 53
    _T("Move"),                 // 54
    _T("Divide N"),             // 55
    _T("Misc"),                 // 56
    _T("Origin"),               // 57
    _T("Info"),                 // 58
    _T("Delete"),               // 59
    _T("Length Calc"),          // 60
    _T("Divide"),               // 61
    _T("Change Color"),         // 62
    _T("Change Properties"),    // 63
    _T("Machining Path"),       // 64
    _T("Start Point"),          // 65
    _T("Start Point (UCS)"),    // 66
    _T("Closed Contour"),       // 67
    _T("Closed Contour (Copy)"), // 68
    _T("Closed Contour (Color)"), // 69
    _T("Open Contour-Perp"),    // 70
    _T("Open Contour"),         // 71
    _T("4-Axis Machining"),     // 72
    _T("Machining Props"),      // 73
    _T("Color Condition"),      // 74
    _T("Super NC Data"),        // 75
    _T("Save Path"),            // 76
    _T("4-Axis Closed"),        // 77
    _T("4-Axis Open"),          // 78
    _T("Auto Zoom"),            // 79
    _T("Path Edit"),            // 80
    _T("Clear All Paths"),      // 81
    _T("Delete Path"),          // 82
    _T("Delete Path (Window)"), // 83
    _T("Offset On/Off"),        // 84
};
static const int g_nCmdDescEngCount = sizeof(g_CmdDescEng) / sizeof(g_CmdDescEng[0]);

const TCHAR* GetCmdDisplayDesc(int nIndex)
{
    CLangManager* pLM = CLangManager::GetInstance();
    if (pLM && pLM->GetLanguage() != LANG_KOREAN
        && nIndex >= 0 && nIndex < g_nCmdDescEngCount)
        return g_CmdDescEng[nIndex];
    ASSERT(nIndex >= 0 && nIndex < g_nCmdNameCount);
    return g_CmdNameTable[nIndex].pszDesc;
}


// ID -> 이름 (없으면 숫자 문자열)
CString CmdIdToName(UINT nID)
{
    for (int i = 0; i < g_nCmdNameCount; i++)
    {
        if (g_CmdNameTable[i].nID == 0) continue;     // 섹션 제목
        if (g_CmdNameTable[i].nID == nID)
            return CString(g_CmdNameTable[i].pszName);
    }
    CString str;
    str.Format(_T("%u"), nID);
    return str;
}

// 이름 -> ID (숫자 문자열도 허용). 실패 시 FALSE
BOOL CmdNameToId(const CString& strName, UINT& nID)
{
    for (int i = 0; i < g_nCmdNameCount; i++)
    {
        if (g_CmdNameTable[i].nID == 0) continue;     // 섹션 제목
        if (strName.CompareNoCase(g_CmdNameTable[i].pszName) == 0)
        {
            nID = g_CmdNameTable[i].nID;
            return TRUE;
        }
    }

    // 숫자로 저장된 경우
    if (!strName.IsEmpty() && strName.SpanIncluding(_T("0123456789")) == strName)
    {
        nID = (UINT)_tcstoul(strName, NULL, 10);
        return (nID != 0);
    }
    return FALSE;
}

// ---------------------------------------------------------------------
//  1. m_mapCommand -> 파일 저장
//     형식:  KEY = ID_NAME   (';' 또는 '#' 으로 시작하면 주석)
// ---------------------------------------------------------------------
BOOL SaveCommandMap(LPCTSTR lpszPath, const CMD_MAP& mapCmd)
{
    CStdioFile file;
    CFileException ex;

    if (!file.Open(lpszPath, CFile::modeCreate | CFile::modeWrite | CFile::typeText, &ex))
    {
        TRACE(_T("SaveCommandMap: 파일 열기 실패 (%s), 오류 %d\n"), lpszPath, ex.m_cause);
        return FALSE;
    }

    try
    {
        file.WriteString(CMD_ALIAS_SIGNATURE);
        file.WriteString(_T("\n"));
        file.WriteString(_T("; 형식: 단축키 = 명령ID\n"));

        CString  strLine;
        CMD_MAP  mapRest(mapCmd);       // 아직 쓰지 않은 항목

        // 이름표 순서(= InitDefaultCommandMap 순서)대로 출력
        for (int i = 0; i < g_nCmdNameCount; i++)
        {
            const CMD_NAME_ENTRY& e = g_CmdNameTable[i];

            if (e.nID == 0)             // 섹션 제목
            {
                strLine.Format(_T("\n; %s\n"), e.pszName);
                file.WriteString(strLine);
                continue;
            }

            // 같은 ID에 연결된 키를 모두 출력 (예: 여러 단축키 -> 한 명령)
            for (CMD_MAP::iterator it = mapRest.begin(); it != mapRest.end(); )
            {
                if (it->second == e.nID)
                {
                    strLine.Format(_T("%-6s= %s\n"), (LPCTSTR)it->first, e.pszName);
                    file.WriteString(strLine);
                    mapRest.erase(it++);
                }
                else
                    ++it;
            }
        }

        // 이름표에 없는 ID (숫자로 저장)
        if (!mapRest.empty())
        {
            file.WriteString(_T("\n; 기타\n"));
            for (CMD_MAP::const_iterator it = mapRest.begin(); it != mapRest.end(); ++it)
            {
                strLine.Format(_T("%-6s= %s\n"), (LPCTSTR)it->first, (LPCTSTR)CmdIdToName(it->second));
                file.WriteString(strLine);
            }
        }
        file.Close();
    }
    catch (CFileException* e)
    {
        e->Delete();
        file.Abort();
        return FALSE;
    }
    return TRUE;
}

// ---------------------------------------------------------------------
//  2. 파일 -> m_mapCommand 읽기
// ---------------------------------------------------------------------
BOOL LoadCommandMap(LPCTSTR lpszPath, CMD_MAP& mapCmd, BOOL bClear /*= TRUE*/)
{
    CStdioFile file;
    CFileException ex;

    if (!file.Open(lpszPath, CFile::modeRead | CFile::typeText | CFile::shareDenyWrite, &ex))
    {
        TRACE(_T("LoadCommandMap: 파일 열기 실패 (%s), 오류 %d\n"), lpszPath, ex.m_cause);
        return FALSE;
    }

    CMD_MAP mapTemp;            // 다 읽은 뒤에 반영 (읽다 실패해도 원본 보존)
    CString strLine, strKey, strVal;
    int     nLineNo = 0;
    UINT    nID;

    try
    {
        // 첫 줄 서명 확인 - 다른 파일이면 읽지 않고 실패 처리
        if (!file.ReadString(strLine))
        {
            file.Close();
            TRACE(_T("LoadCommandMap: 빈 파일 (%s)\n"), lpszPath);
            return FALSE;
        }
        strLine.Trim();
        if (strLine.CompareNoCase(CMD_ALIAS_SIGNATURE) != 0)
        {
            file.Close();
            TRACE(_T("LoadCommandMap: 서명 불일치 (%s)\n"), lpszPath);
            return FALSE;
        }
        nLineNo = 1;

        while (file.ReadString(strLine))
        {
            nLineNo++;
            strLine.Trim();

            if (strLine.IsEmpty())                               continue;
            if (strLine[0] == _T(';') || strLine[0] == _T('#'))  continue;

            int nPos = strLine.Find(_T('='));
            if (nPos <= 0)
            {
                TRACE(_T("LoadCommandMap: %d행 형식 오류: %s\n"), nLineNo, (LPCTSTR)strLine);
                continue;
            }

            strKey = strLine.Left(nPos);
            strVal = strLine.Mid(nPos + 1);
            strKey.Trim();
            strVal.Trim();
            strKey.MakeUpper();           // 단축키는 대문자로 통일

            if (strKey.IsEmpty())
                continue;

            if (!CmdNameToId(strVal, nID))
            {
                TRACE(_T("LoadCommandMap: %d행 알 수 없는 명령: %s\n"), nLineNo, (LPCTSTR)strVal);
                continue;
            }

            mapTemp[strKey] = nID;        // 같은 키가 여러 번 나오면 마지막 값 사용
        }
        file.Close();
    }
    catch (CFileException* e)
    {
        e->Delete();
        file.Abort();
        return FALSE;
    }

    if (bClear)
        mapCmd.clear();

    for (CMD_MAP::const_iterator it = mapTemp.begin(); it != mapTemp.end(); ++it)
        mapCmd[it->first] = it->second;

    return TRUE;
}


// ---------------------------------------------------------------------
//  3. 백업 / 기동 시 초기화
// ---------------------------------------------------------------------
BOOL BackupCommandMapFile(LPCTSTR lpszPath)
{
    if (::GetFileAttributes(lpszPath) == INVALID_FILE_ATTRIBUTES)
        return FALSE;                       // 원본 없음

    CString strBak(lpszPath);
    strBak += _T(".bak");                   // CmdAlias.txt.bak

    ::SetFileAttributes(strBak, FILE_ATTRIBUTE_NORMAL);
    ::DeleteFile(strBak);                   // 기존 백업 제거 (없으면 무시)

    if (!::MoveFile(lpszPath, strBak))
    {
        // 이동이 막히면 복사라도 시도
        if (!::CopyFile(lpszPath, strBak, FALSE))
        {
            TRACE(_T("BackupCommandMapFile: 백업 실패 (%s), 오류 %u\n"),
                  lpszPath, ::GetLastError());
            return FALSE;
        }
    }
    TRACE(_T("BackupCommandMapFile: %s\n"), (LPCTSTR)strBak);
    return TRUE;
}

BOOL InitCommandMapFile(LPCTSTR lpszPath, CMD_MAP& mapCmd)
{
    // 파일이 있으면 그 내용이 전부 (기본값과 섞지 않음)
    if (LoadCommandMap(lpszPath, mapCmd, TRUE))
        return TRUE;

    // 파일이 없거나 / 비었거나 / 첫 줄 서명이 다름 -> 백업 후 기본값 저장
    InitDefaultCommandMap(mapCmd);
    BackupCommandMapFile(lpszPath);
    return SaveCommandMap(lpszPath, mapCmd);
}


// ---------------------------------------------------------------------
//  4. 기본 단축키 / 파일 경로
//     (예전 CMyCAM2View 의 m_mapCommand[...] = ... 코드를 여기로 옮김)
// ---------------------------------------------------------------------
void InitDefaultCommandMap(CMD_MAP& mapCmd)
{
    mapCmd.clear();

    // Draw
    mapCmd[_T("P")]   = ID_DRAW_POINT;
    mapCmd[_T("PI")]  = ID_DRAW_POINT_INC;
    mapCmd[_T("PM")]  = ID_DRAW_POINT_MID;
    mapCmd[_T("PN")]  = ID_DRAW_POINT_PER;
    mapCmd[_T("PC")]  = ID_DRAW_POINT_CEN;
    mapCmd[_T("L")]   = ID_DRAW_LINE;
    mapCmd[_T("LH")]  = ID_DRAW_LINE_HORI;
    mapCmd[_T("LV")]  = ID_DRAW_LINE_VERT;
    mapCmd[_T("LA")]  = ID_DRAW_LINE_ANGLE;
    mapCmd[_T("LP")]  = ID_DRAW_LINE_PERPEN;
    mapCmd[_T("LM")]  = ID_DRAW_LINE_MIDDLE;
    mapCmd[_T("LR")]  = ID_DRAW_LINE_ROTATE;
    mapCmd[_T("LE")]  = ID_DRAW_LINE_EXT;
    mapCmd[_T("LT")]  = ID_DRAW_LINE_ANGLE_TAN;
    mapCmd[_T("LTT")] = ID_DRAW_LINE_TAN2TAN;
    mapCmd[_T("LN")]  = ID_DRAW_LINE_ANGLE_TAN_ST;
    mapCmd[_T("LNF")] = ID_DRAW_LINE_PERPEN_FULL;

    mapCmd[_T("C")]   = ID_DRAW_CIR_CEN;
    mapCmd[_T("C3")]  = ID_DRAW_CIR_3P;
    mapCmd[_T("C3T")] = ID_DRAW_CIR_3TAN;
    mapCmd[_T("C1T")] = ID_DRAW_1P_TAN;
    mapCmd[_T("CO")]  = ID_DRAW_TAN_ON;

    mapCmd[_T("AC")]  = ID_DRAW_ARC_CEN;
    mapCmd[_T("A")]   = ID_DRAW_ARC_3P;
    mapCmd[_T("AP")]  = ID_DRAW_ARC_2PR;
    mapCmd[_T("AT")]  = ID_DRAW_ARC_PR_TAN;
    mapCmd[_T("AE")]  = ID_EDIT_QUADRANT;
    mapCmd[_T("ATT")] = ID_DRAW_ARC_2PR_TAN;

    mapCmd[_T("RC")]  = ID_DRAW_RECT;
    mapCmd[_T("RP")]  = ID_DRAW_RECT2;
    mapCmd[_T("TX")]  = ID_DRAW_TEXT;
    mapCmd[_T("ES")]  = ID_DRAW_ELLIPSE;
    mapCmd[_T("GE")]  = ID_SUPER_GEAR;

    // Edit
    mapCmd[_T("F")]   = ID_EDIT_FILLET;
    mapCmd[_T("FA")]  = ID_EDIT_FIL_ADJUST;
    mapCmd[_T("FO")]  = ID_EDIT_ROUND;
    mapCmd[_T("T")]   = ID_TRIM_BOTH;
    mapCmd[_T("O")]   = ID_EDIT_OFFSET;
    mapCmd[_T("OI")]  = ID_OFFSET_POLY;
    mapCmd[_T("OR")]  = ID_OFFSET_POLY_REMOVE;
    mapCmd[_T("T1")]  = ID_TRIM_ONE;
    mapCmd[_T("T2")]  = ID_TRIM_TWO;
    mapCmd[_T("TI")]  = ID_TRIM_OUT;
    mapCmd[_T("TO")]  = ID_TRIM_IN;
    mapCmd[_T("BK")]  = ID_EDIT_BREAK;
    mapCmd[_T("BI")]  = ID_EDIT_BREAK_2;
    mapCmd[_T("CF")]  = ID_EDIT_CHAMFER;
    mapCmd[_T("EX")]  = ID_EDIT_EXTEND;
    mapCmd[_T("ET")]  = ID_EDIT_EXTEND2;
    mapCmd[_T("CP")]  = ID_EDIT_DUPLICATE;
    mapCmd[_T("MR")]  = ID_EDIT_MIRROR;
    mapCmd[_T("RT")]  = ID_EDIT_ROTATE;
    mapCmd[_T("M")]   = ID_EDIT_MOVE;
    mapCmd[_T("DI")]  = ID_DIVIDE_N;

    // Misc
    mapCmd[_T("OG")]  = ID_MISC_ORG;
    mapCmd[_T("I")]   = ID_MISC_INFO;
    mapCmd[_T("E")]   = ID_MISC_DEL;
    mapCmd[_T("LG")]  = ID_LENGTH;
    mapCmd[_T("ME")]  = ID_DIVIDE;
    mapCmd[_T("CC")]  = ID_CHANGE_COLOR;
    mapCmd[_T("XC")]  = ID_CHANGE_ELE_PRO;

    // Wire
    mapCmd[_T("WS")]  = ID_W_LINK_START;
    mapCmd[_T("WQ")]  = ID_W_LINK_START_UCS;
    mapCmd[_T("W")]   = ID_CUT_CLOSE;
    mapCmd[_T("WC")]  = ID_CUT_CLOSE_COPY;
    mapCmd[_T("WW")]  = ID_CUT_CLOSE_COLOR;
    mapCmd[_T("WO")]  = ID_CUT_OPEN_PER;
    mapCmd[_T("NL")]  = ID_WIRE_OPEN;
    mapCmd[_T("W4")]  = ID_CUT_4AXIS;
    mapCmd[_T("WP")]  = ID_W_MODI_PROPERTY;
    mapCmd[_T("CS")]  = ID_COLOR_SET;
    mapCmd[_T("SU")]  = ID_SUPER_NC;
    mapCmd[_T("PP")]  = ID_WIRE_SAVE;
    mapCmd[_T("4C")]  = ID_CUT_4AXIS_C;
    mapCmd[_T("4O")]  = ID_CUT_4AXIS_O;
    mapCmd[_T("CW")]  = ID_W_AUTOZOOM;

    // WireEdit
    mapCmd[_T("WA")]  = ID_WIRE_CLEARALL;
    mapCmd[_T("WE")]  = ID_DELETE_CL;
    mapCmd[_T("WZ")]  = ID_DELETE_CL_ZOOM;
    mapCmd[_T("OO")]  = ID_OFFSET_ON_OFF;
}

CString GetCmdAliasFilePath()
{
    TCHAR szPath[MAX_PATH] = { 0 };
    CString strDir;

    if (SUCCEEDED(::SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, 0, szPath)))
    {
        strDir  = szPath;
        strDir += _T("\\Worldtek");
        ::CreateDirectory(strDir, NULL);        // 이미 있으면 무시됨
        strDir += _T("\\MyCAM2");
        ::CreateDirectory(strDir, NULL);
    }
    else
    {
        // 실패하면 실행 파일 폴더
        ::GetModuleFileName(NULL, szPath, MAX_PATH);
        strDir = szPath;
        strDir = strDir.Left(strDir.ReverseFind(_T('\\')));
    }
    return strDir + _T("\\CmdAlias.txt");
}


// =====================================================================
//  사용 예
// =====================================================================
/*
    // [1] CMyCAM2View 기동 시  (파일이 없으면 기본값으로 만들어 줌)
    InitCommandMapFile(GetCmdAliasFilePath(), m_mapCommand);

    // [2] 초기설정 대화상자에서 단축키를 고친 뒤 다시 읽기
    InitCommandMapFile(GetCmdAliasFilePath(), m_mapCommand);
*/
