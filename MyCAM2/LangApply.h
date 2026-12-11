// LangApply.h : 메뉴/툴바/다이얼로그 다국어 적용 헬퍼
// 저장형식: UTF-16LE
// .lng 파일의 [MENU_ITEM], [MENU_POPUP] 섹션을 직접 사용
#pragma once
#include "LangManager.h"
#include "resource.h"

// 커맨드 ID -> ID심볼 문자열 역매핑
// (런타임에 GetMenuItemString 호출 시 심볼 이름 전달용)
struct CmdSymEntry { UINT nCmdID; LPCTSTR szSymbol; };
static const CmdSymEntry g_cmdSymMap[] =
{
    { ID_FILE_NEW,          _T("ID_FILE_NEW")          },
    { ID_FILE_OPEN,         _T("ID_FILE_OPEN")         },
    { ID_FILE_OPEN_DXF,     _T("ID_FILE_OPEN_DXF")     },
    { ID_FILE_SAVE,         _T("ID_FILE_SAVE")         },
    { ID_FILE_SAVE_AS,      _T("ID_FILE_SAVE_AS")      },
    { ID_FILE_SAVE_ALL,     _T("ID_FILE_SAVE_ALL")     },
    { ID_FILE_CLOSE,        _T("ID_FILE_CLOSE")        },
    { ID_FILE_PRINT,        _T("ID_FILE_PRINT")        },
    { ID_FILE_PRINT_SETUP,  _T("ID_FILE_PRINT_SETUP")  },
    { ID_APP_EXIT,          _T("ID_APP_EXIT")          },
    { ID_APP_ABOUT,         _T("ID_APP_ABOUT")         },
    { ID_EDIT_UNDO,         _T("ID_EDIT_UNDO")         },
    { ID_EDIT_REDO,         _T("ID_EDIT_REDO")         },
    { ID_EDIT_COPY,         _T("ID_EDIT_COPY")         },
    { ID_EDIT_CUT,          _T("ID_EDIT_CUT")          },
    { ID_EDIT_PASTE,        _T("ID_EDIT_PASTE")        },
    { ID_EDIT_CLEAR,        _T("ID_EDIT_CLEAR")        },
    { ID_MISC_DEL,          _T("ID_MISC_DEL")          },
    { ID_MISC_ORG,          _T("ID_MISC_ORG")          },
    { ID_MISC_INFO,         _T("ID_MISC_INFO")         },
    { ID_DRAW_POINT,        _T("ID_DRAW_POINT")        },
    { ID_DRAW_POINT_INC,    _T("ID_DRAW_POINT_INC")    },
    { ID_DRAW_POINT_MID,    _T("ID_DRAW_POINT_MID")    },
    { ID_DRAW_POINT_PER,    _T("ID_DRAW_POINT_PER")    },
    { ID_DRAW_POINT_CEN,    _T("ID_DRAW_POINT_CEN")    },
    { ID_DRAW_LINE,         _T("ID_DRAW_LINE")         },
    { ID_DRAW_LINE_EXT,     _T("ID_DRAW_LINE_EXT")     },
    { ID_DRAW_LINE_HORI,    _T("ID_DRAW_LINE_HORI")    },
    { ID_DRAW_LINE_VERT,    _T("ID_DRAW_LINE_VERT")    },
    { ID_DRAW_LINE_ANGLE,   _T("ID_DRAW_LINE_ANGLE")   },
    { ID_DRAW_LINE_PERPEN,  _T("ID_DRAW_LINE_PERPEN")  },
    { ID_DRAW_LINE_NOR,     _T("ID_DRAW_LINE_NOR")     },
    { ID_DRAW_LINE_MIDDLE,  _T("ID_DRAW_LINE_MIDDLE")  },
    { ID_DRAW_LINE_ROTATE,  _T("ID_DRAW_LINE_ROTATE")  },
    { ID_DRAW_LINE_ANGLE_TAN,_T("ID_DRAW_LINE_ANGLE_TAN")},
    { ID_DRAW_CIR_CEN,      _T("ID_DRAW_CIR_CEN")      },
    { ID_DRAW_CIR_3P,       _T("ID_DRAW_CIR_3P")       },
    { ID_EDIT_ARC2CIR,      _T("ID_EDIT_ARC2CIR")      },
    { ID_DRAW_CIR_3TAN,     _T("ID_DRAW_CIR_3TAN")     },
    { ID_EDIT_POLY2CIR,     _T("ID_EDIT_POLY2CIR")     },
    { ID_DRAW_TAN_ON,       _T("ID_DRAW_TAN_ON")       },
    { ID_SPLINE2ARC,        _T("ID_SPLINE2ARC")        },
    { ID_DRAW_ARC_CEN,      _T("ID_DRAW_ARC_CEN")      },
    { ID_DRAW_ARC_3P,       _T("ID_DRAW_ARC_3P")       },
    { ID_DRAW_ARC_2PR,      _T("ID_DRAW_ARC_2PR")      },
    { ID_DRAW_ARC_2PR_TAN,  _T("ID_DRAW_ARC_2PR_TAN")  },
    { ID_DRAW_ARC_PR_TAN,   _T("ID_DRAW_ARC_PR_TAN")   },
    { ID_EDIT_ROUND,        _T("ID_EDIT_ROUND")        },
    { ID_EDIT_QUADRANT,     _T("ID_EDIT_QUADRANT")     },
    { ID_DRAW_RECT,         _T("ID_DRAW_RECT")         },
    { ID_DRAW_RECT2,        _T("ID_DRAW_RECT2")        },
    { ID_DRAW_PLOYGON,      _T("ID_DRAW_PLOYGON")      },
    { ID_DRAW_ELLIPSE,      _T("ID_DRAW_ELLIPSE")      },
    { ID_DRAW_JANG_TAN,     _T("ID_DRAW_JANG_TAN")     },
    { ID_DRAW_JANG_INT,     _T("ID_DRAW_JANG_INT")     },
    { ID_DRAW_LIFT,         _T("ID_DRAW_LIFT")         },
    { ID_DRAW_EJECTE,       _T("ID_DRAW_EJECTE")       },
    { ID_DRAW_TEXT,         _T("ID_DRAW_TEXT")         },
    { ID_DRAW_EXPLODE,      _T("ID_DRAW_EXPLODE")      },
    { ID_BLOCKINS,          _T("ID_BLOCKINS")          },
    { ID_SUPER_GEAR,        _T("ID_SUPER_GEAR")        },
    { ID_PLANAR_FG_CONE,    _T("ID_PLANAR_FG_CONE")    },
    { ID_PLANAR_FG_ELLIPSE, _T("ID_PLANAR_FG_ELLIPSE") },
    { ID_PLANAR_FG_POLYGON, _T("ID_PLANAR_FG_POLYGON") },
    { ID_EDIT_ARR_RECT,     _T("ID_EDIT_ARR_RECT")     },
    { ID_EDIT_ARR_POLAR,    _T("ID_EDIT_ARR_POLAR")    },
    { ID_EDIT_ARR_ANGLE,    _T("ID_EDIT_ARR_ANGLE")    },
    { ID_EDIT_DUPLICATE,    _T("ID_EDIT_DUPLICATE")    },
    { ID_EDIT_ROTATE,       _T("ID_EDIT_ROTATE")       },
    { ID_EDIT_MIRROR,       _T("ID_EDIT_MIRROR")       },
    { ID_EDIT_SCALE,        _T("ID_EDIT_SCALE")        },
    { ID_EDIT_MOVE,         _T("ID_EDIT_MOVE")         },
    { ID_EDIT_FILLET,       _T("ID_EDIT_FILLET")       },
    { ID_EDIT_FIL_ADJUST,   _T("ID_EDIT_FIL_ADJUST")   },
    { ID_EDIT_CHAMFER,      _T("ID_EDIT_CHAMFER")      },
    { ID_EDIT_OFFSET,       _T("ID_EDIT_OFFSET")       },
    { ID_OFFSET_POLY,       _T("ID_OFFSET_POLY")       },
    { ID_TRIM_BOTH,         _T("ID_TRIM_BOTH")         },
    { ID_TRIM_ONE,          _T("ID_TRIM_ONE")          },
    { ID_TRIM_TWO,          _T("ID_TRIM_TWO")          },
    { ID_TRIM_OUT,          _T("ID_TRIM_OUT")          },
    { ID_TRIM_IN,           _T("ID_TRIM_IN")           },
    { ID_TRIM_REMAIN,       _T("ID_TRIM_REMAIN")       },
    { ID_TRIM_COPY,         _T("ID_TRIM_COPY")         },
    { ID_EDIT_EXTEND,       _T("ID_EDIT_EXTEND")       },
    { ID_EDIT_EXTEND2,      _T("ID_EDIT_EXTEND2")      },
    { ID_EDIT_BREAK,        _T("ID_EDIT_BREAK")        },
    { ID_EDIT_BREAK_2,      _T("ID_EDIT_BREAK_2")      },
    { ID_DIVIDE_N,          _T("ID_DIVIDE_N")          },
    { ID_EDIT_JOIN,         _T("ID_EDIT_JOIN")         },
    { ID_EDIT_PEDIT,        _T("ID_EDIT_PEDIT")        },
    { ID_EDIT_TEXT,         _T("ID_EDIT_TEXT")         },
    { ID_EDIT_MAGNETIC_COPY,_T("ID_EDIT_MAGNETIC_COPY")},
    { ID_EDIT_MAGNETIC_VERIFY,_T("ID_EDIT_MAGNETIC_VERIFY")},
    { ID_VIEW_STATUS_BAR,   _T("ID_VIEW_STATUS_BAR")   },
    { ID_VIEW_TOOLBAR,      _T("ID_VIEW_TOOLBAR")      },
    { ID_VIEW_APPLOOK_WIN_2000,  _T("ID_VIEW_APPLOOK_WIN_2000")  },
    { ID_VIEW_APPLOOK_OFF_XP,    _T("ID_VIEW_APPLOOK_OFF_XP")    },
    { ID_VIEW_APPLOOK_WIN_XP,    _T("ID_VIEW_APPLOOK_WIN_XP")    },
    { ID_VIEW_APPLOOK_OFF_2003,  _T("ID_VIEW_APPLOOK_OFF_2003")  },
    { ID_VIEW_APPLOOK_VS_2005,   _T("ID_VIEW_APPLOOK_VS_2005")   },
    { ID_VIEW_APPLOOK_VS_2008,   _T("ID_VIEW_APPLOOK_VS_2008")   },
    { ID_VIEW_APPLOOK_OFF_2007_BLUE,   _T("ID_VIEW_APPLOOK_OFF_2007_BLUE")   },
    { ID_VIEW_APPLOOK_OFF_2007_BLACK,  _T("ID_VIEW_APPLOOK_OFF_2007_BLACK")  },
    { ID_VIEW_APPLOOK_OFF_2007_SILVER, _T("ID_VIEW_APPLOOK_OFF_2007_SILVER") },
    { ID_VIEW_APPLOOK_OFF_2007_AQUA,   _T("ID_VIEW_APPLOOK_OFF_2007_AQUA")   },
    { ID_VIEW_APPLOOK_WINDOWS_7,       _T("ID_VIEW_APPLOOK_WINDOWS_7")       },
    { ID_SNAP_END,          _T("ID_SNAP_END")          },
    { ID_SNAP_MID,          _T("ID_SNAP_MID")          },
    { ID_SNAP_CEN,          _T("ID_SNAP_CEN")          },
    { ID_SNAP_TAN,          _T("ID_SNAP_TAN")          },
    { ID_SNAP_INT,          _T("ID_SNAP_INT")          },
    { ID_SNAP_PER,          _T("ID_SNAP_PER")          },
    { ID_SNAP_QRT,          _T("ID_SNAP_QRT")          },
    { ID_SNAP_NEAR,         _T("ID_SNAP_NEAR")         },
    { ID_MODE_SNAP,         _T("ID_MODE_SNAP")         },
    { ID_MODE_ORTHO,        _T("ID_MODE_ORTHO")        },
    { ID_SEL_CLICK,         _T("ID_SEL_CLICK")         },
    { ID_SEL_COLOR,         _T("ID_SEL_COLOR")         },
    { ID_SEL_CHAIN,         _T("ID_SEL_CHAIN")         },
    { ID_SEL_POLY,          _T("ID_SEL_POLY")          },
    { ID_SEL_WINDOW,        _T("ID_SEL_WINDOW")        },
    { ID_SEL_OVERLAP,       _T("ID_SEL_OVERLAP")       },
    { ID_MASK_LINE,         _T("ID_MASK_LINE")         },
    { ID_MASK_CIRCLE,       _T("ID_MASK_CIRCLE")       },
    { ID_MASK_ARC,          _T("ID_MASK_ARC")          },
    { ID_MASK_POINT,        _T("ID_MASK_POINT")        },
    { ID_MASK_PLOYLINE,     _T("ID_MASK_PLOYLINE")     },
    { ID_MASK_DIM,          _T("ID_MASK_DIM")          },
    { ID_MASK_TEXT,         _T("ID_MASK_TEXT")         },
    { ID_MASK_SPLINE,       _T("ID_MASK_SPLINE")       },
    { ID_DIM_LINER,         _T("ID_DIM_LINER")         },
    { ID_DIM_DIA,           _T("ID_DIM_DIA")           },
    { ID_DIM_HORI,          _T("ID_DIM_HORI")          },
    { ID_DIM_RAD,           _T("ID_DIM_RAD")           },
    { ID_DIM_ALIGNED,       _T("ID_DIM_ALIGNED")       },
    { ID_DIM_POINT,         _T("ID_DIM_POINT")         },
    { ID_DIM_ANGLE,         _T("ID_DIM_ANGLE")         },
    { ID_DIM_ARCLENGTH,     _T("ID_DIM_ARCLENGTH")     },
    { ID_DIM_SET,           _T("ID_DIM_SET")           },
    { ID_DIM_UPDATE,        _T("ID_DIM_UPDATE")        },
    { ID_W_LINK_START,      _T("ID_W_LINK_START")      },
    { ID_W_LINK_START_UCS,  _T("ID_W_LINK_START_UCS")  },
    { ID_CUT_CLOSE,         _T("ID_CUT_CLOSE")         },
    { ID_CUT_CLOSE_COLOR,   _T("ID_CUT_CLOSE_COLOR")   },
    { ID_CUT_CLOSE_COPY,    _T("ID_CUT_CLOSE_COPY")    },
    { ID_CUT_OPEN_PER,      _T("ID_CUT_OPEN_PER")      },
    { ID_SUPER_NC,          _T("ID_SUPER_NC")          },
    { ID_CUT_AUTO,          _T("ID_CUT_AUTO")          },
    { ID_CUT_4AXIS,         _T("ID_CUT_4AXIS")         },
    { ID_CUT_START,         _T("ID_CUT_START")         },
    { ID_CUT_TRACE,         _T("ID_CUT_TRACE")         },
    { ID_COLOR_SET,         _T("ID_COLOR_SET")         },
    { ID_OFFSET_ON_OFF,     _T("ID_OFFSET_ON_OFF")     },
    { ID_WIRE_MACH_SET,     _T("ID_WIRE_MACH_SET")     },
    { ID_WIRE_SAVE,         _T("ID_WIRE_SAVE")         },
    { ID_WIRE_OPEN,         _T("ID_WIRE_OPEN")         },
    { ID_HARD2USB,          _T("ID_HARD2USB")          },
    { ID_W_INS_TRY,         _T("ID_W_INS_TRY")         },
    { ID_W_OFFSET,          _T("ID_W_OFFSET")          },
    { ID_W_INS_RAPID,       _T("ID_W_INS_RAPID")       },
    { ID_W_SPLIT_PUNCH,     _T("ID_W_SPLIT_PUNCH")     },
    { ID_W_INSERT_ELE,      _T("ID_W_INSERT_ELE")      },
    { ID_W_INSERT_BLOCK,    _T("ID_W_INSERT_BLOCK")    },
    { ID_W_INSERT_MANUAL,   _T("ID_W_INSERT_MANUAL")   },
    { ID_W_INSERT_BLOCK_CMD,_T("ID_W_INSERT_BLOCK_CMD")},
    { ID_W_INSERT_TRACE,    _T("ID_W_INSERT_TRACE")    },
    { ID_W_INSERT_PART,     _T("ID_W_INSERT_PART")     },
    { ID_W_CHANGE_BREAK,    _T("ID_W_CHANGE_BREAK")    },
    { ID_WIRE_CLEARALL,     _T("ID_WIRE_CLEARALL")     },
    { ID_DELETE_CL,         _T("ID_DELETE_CL")         },
    { ID_W_REMOVEAT,        _T("ID_W_REMOVEAT")        },
    { ID_DELETE_CL_ZOOM,    _T("ID_DELETE_CL_ZOOM")    },
    { ID_ELE_PROPERTY_CHANGE,_T("ID_ELE_PROPERTY_CHANGE")},
    { ID_RESET_ST_POINT,    _T("ID_RESET_ST_POINT")    },
    { ID_W_MODI_LEAD,       _T("ID_W_MODI_LEAD")       },
    { ID_W_MODI_REVERSE,    _T("ID_W_MODI_REVERSE")    },
    { ID_W_MODI_PROPERTY,   _T("ID_W_MODI_PROPERTY")   },
    { ID_W_MODI_COPY,       _T("ID_W_MODI_COPY")       },
    { ID_W_MODI_LINE2RAPID, _T("ID_W_MODI_LINE2RAPID") },
    { ID_W_MODI_RAPID2LINE, _T("ID_W_MODI_RAPID2LINE") },
    { ID_W_MODI_INS,        _T("ID_W_MODI_INS")        },
    { ID_W_MODI_ARRAY,      _T("ID_W_MODI_ARRAY")      },
    { ID_W_MODI_ROTATE,     _T("ID_W_MODI_ROTATE")     },
    { ID_W_MODI_POLAR,      _T("ID_W_MODI_POLAR")      },
    { ID_W_MODI_SEQUENCE,   _T("ID_W_MODI_SEQUENCE")   },
    { ID_W_MODI_CHG,        _T("ID_W_MODI_CHG")        },
    { ID_W_SQC_CHANGE_BRIDGE,_T("ID_W_SQC_CHANGE_BRIDGE")},
    { ID_MACRO_SIMULATE,    _T("ID_MACRO_SIMULATE")    },
    { ID_NC_TRACE,          _T("ID_NC_TRACE")          },
    { ID_WIRE_INFOR_SUMMARY,_T("ID_WIRE_INFOR_SUMMARY")},
    { ID_W_PROPERTY_LIST,   _T("ID_W_PROPERTY_LIST")   },
    { ID_SUM_LENGTH_CL,     _T("ID_SUM_LENGTH_CL")     },
    { ID_INI_SET,           _T("ID_INI_SET")           },
    { ID_HIDE_EMT,          _T("ID_HIDE_EMT")          },
    { ID_DATABASE,          _T("ID_DATABASE")          },
    { ID_REGEN_CL,          _T("ID_REGEN_CL")          },
    { ID_REGEN_DRAW,        _T("ID_REGEN_DRAW")        },
    { ID_OFFSET_DATA,       _T("ID_OFFSET_DATA")       },
    { ID_DIVIDE,            _T("ID_DIVIDE")            },
    { ID_LENGTH,            _T("ID_LENGTH")            },
    { ID_SUM_LENGTH,        _T("ID_SUM_LENGTH")        },
    { ID_ZOOM_EXT,          _T("ID_ZOOM_EXT")          },
    { ID_ZOOM_PRE		,       _T("ID_ZOOM_PRE")          },
    { ID_ZOOM_WINDOW,       _T("ID_ZOOM_WINDOW")       },
    { ID_CHANGE_COLOR,      _T("ID_CHANGE_COLOR")      },
    { ID_CHANGE_LTYPE,      _T("ID_CHANGE_LTYPE")      },
    { ID_CHANGE_LAYER,      _T("ID_CHANGE_LAYER")      },
    { ID_CHANGE_DIA,        _T("ID_CHANGE_DIA")        },
    { ID_CHANGE_CIR_COL,    _T("ID_CHANGE_CIR_COL")    },
    { ID_CHANGE_ELE_PRO,    _T("ID_CHANGE_ELE_PRO")    },
    { ID_CLIP_COPY,         _T("ID_CLIP_COPY")         },
    { ID_CLIP_PASTE,        _T("ID_CLIP_PASTE")        },
    { ID_BLOCK,             _T("ID_BLOCK")             },
    { ID_LAYER_SET,         _T("ID_LAYER_SET")         },
    { ID_DNC,               _T("ID_DNC")               },
    { ID_REMOTE_ONLINE,     _T("ID_REMOTE_ONLINE")     },
    { ID_EXPLODE,           _T("ID_EXPLODE")           },
    { ID_DLL_UPDATE,        _T("ID_DLL_UPDATE")        },
    { ID_TRACE_INFOR,       _T("ID_TRACE_INFOR")       },
    { ID_WINDOW_NEW,        _T("ID_WINDOW_NEW")        },
    { ID_WINDOW_CASCADE,    _T("ID_WINDOW_CASCADE")    },
    { ID_WINDOW_TILE_HORZ,  _T("ID_WINDOW_TILE_HORZ")  },
    { ID_WINDOW_ARRANGE,    _T("ID_WINDOW_ARRANGE")    },
    { ID_WINDOW_MANAGER,    _T("ID_WINDOW_MANAGER")    },
    { ID_OPEN,              _T("ID_OPEN")              },
    { ID_OPEN_WITH,         _T("ID_OPEN_WITH")         },
    { ID_DUMMY_COMPILE,     _T("ID_DUMMY_COMPILE")     },
    { ID_PROPERTIES,        _T("ID_PROPERTIES")        },
    { ID_SORTING_SORTALPHABETIC, _T("ID_SORTING_SORTALPHABETIC") },
    { ID_SORTING_SORTBYTYPE,     _T("ID_SORTING_SORTBYTYPE")     },
    { ID_SORTING_SORTBYACCESS,   _T("ID_SORTING_SORTBYACCESS")   },
    { ID_SORTING_GROUPBYTYPE,    _T("ID_SORTING_GROUPBYTYPE")    },
    { ID_LANG_SELECT,       _T("ID_LANG_SELECT")       },
};

// ID심볼 검색 헬퍼
inline LPCTSTR FindSymbolByCmd(UINT nCmdID)
{
    for (int i = 0; i < _countof(g_cmdSymMap); ++i)
        if (g_cmdSymMap[i].nCmdID == nCmdID)
            return g_cmdSymMap[i].szSymbol;
    return NULL;
}

// 메뉴 전체에 .lng 번역 적용 (재귀)
// HMENU 직접 처리 - CMenu Attach/Detach 없음 -> Assertion 없음
inline void ApplyLangToHMenu(HMENU hMenu);

inline void ApplyLangToMenu(CMenu* pMenu)
{
    if (!pMenu) return;
    ApplyLangToHMenu(pMenu->GetSafeHmenu());
}

inline void ApplyLangToHMenu(HMENU hMenu)
{
    if (!hMenu || !::IsMenu(hMenu)) return;
    CLangManager* pLM = CLangManager::GetInstance();
    int nCount = ::GetMenuItemCount(hMenu);

    for (int i = 0; i < nCount; ++i)
    {
        UINT nState = ::GetMenuState(hMenu, i, MF_BYPOSITION);
        UINT nID    = ::GetMenuItemID(hMenu, i);

        if (nState & MF_POPUP)
        {
            // POPUP 제목 번역
            TCHAR szBuf[256] = {0};
            ::GetMenuString(hMenu, i, szBuf, 255, MF_BYPOSITION);
            CString strOld(szBuf);
            CString strNew = pLM->GetPopupString(strOld);
            if (strNew != strOld && !strNew.IsEmpty())
            {
                MENUITEMINFO mii;
                ZeroMemory(&mii, sizeof(MENUITEMINFO));
                mii.cbSize     = sizeof(MENUITEMINFO);
                mii.fMask      = MIIM_STRING;
                mii.dwTypeData = strNew.GetBuffer(0);
                ::SetMenuItemInfo(hMenu, i, TRUE, &mii);
                strNew.ReleaseBuffer();
            }
            // 서브메뉴 재귀 - HMENU 만 사용, CMenu 생성 없음
            HMENU hSub = ::GetSubMenu(hMenu, i);
            ApplyLangToHMenu(hSub);
        }
        else if (nID != 0 && nID != (UINT)-1)
        {
            // MENUITEM 번역
            LPCTSTR szSym = FindSymbolByCmd(nID);
            if (szSym != NULL)
            {
                CString strNew = pLM->GetMenuItemString(szSym);
                if (!strNew.IsEmpty())
                {
                    MENUITEMINFO mii;
                    ZeroMemory(&mii, sizeof(MENUITEMINFO));
                    mii.cbSize     = sizeof(MENUITEMINFO);
                    mii.fMask      = MIIM_STRING;
                    mii.dwTypeData = strNew.GetBuffer(0);
                    ::SetMenuItemInfo(hMenu, i, TRUE, &mii);
                    strNew.ReleaseBuffer();
                }
            }
        }
    }
}

// Build cmd-ID -> Korean text map from a menu handle (recursive)
inline void BuildKoreanCmdMap(HMENU hMenu, std::map<UINT,std::wstring>& out)
{
    if (!hMenu || !::IsMenu(hMenu)) return;
    int n = ::GetMenuItemCount(hMenu);
    for (int i = 0; i < n; i++)
    {
        UINT nID = ::GetMenuItemID(hMenu, i);
        if (nID != 0 && nID != (UINT)-1)
        {
            TCHAR sz[256] = {0};
            ::GetMenuString(hMenu, i, sz, 255, MF_BYPOSITION);
            if (sz[0]) out[nID] = std::wstring(sz);
        }
        HMENU hSub = ::GetSubMenu(hMenu, i);
        if (hSub) BuildKoreanCmdMap(hSub, out);
    }
}
// Reset live submenu items to Korean text from RC menu (recursive)
inline void ResetMenuFromRC(HMENU hLive, HMENU hRC)
{
    if (!hLive || !hRC || !::IsMenu(hLive) || !::IsMenu(hRC)) return;
    int nLive = ::GetMenuItemCount(hLive);
    int nRC   = ::GetMenuItemCount(hRC);
    for (int i = 0; i < nLive && i < nRC; i++)
    {
        TCHAR szRC[256] = {0};
        ::GetMenuString(hRC, i, szRC, 255, MF_BYPOSITION);
        if (szRC[0] == 0) continue;
        MENUITEMINFO mii;
        ZeroMemory(&mii, sizeof(MENUITEMINFO));
        mii.cbSize     = sizeof(MENUITEMINFO);
        mii.fMask      = MIIM_STRING;
        mii.dwTypeData = szRC;
        ::SetMenuItemInfo(hLive, i, TRUE, &mii);
        HMENU hSubLive = ::GetSubMenu(hLive, i);
        HMENU hSubRC   = ::GetSubMenu(hRC,   i);
        if (hSubLive && hSubRC)
            ResetMenuFromRC(hSubLive, hSubRC);
    }
}

// Restore Korean text to CMFCToolBarButton list (recursive)
inline void RestoreKorToButtonList(const CObList& cmds,
                                   const std::map<UINT,std::wstring>& korMap)
{
    POSITION pos = cmds.GetHeadPosition();
    while (pos != NULL)
    {
        CMFCToolBarButton* pItem =
            DYNAMIC_DOWNCAST(CMFCToolBarButton, cmds.GetNext(pos));
        if (!pItem) continue;
        if (pItem->m_nID != 0 && pItem->m_nID != (UINT)-1)
        {
            std::map<UINT,std::wstring>::const_iterator it = korMap.find(pItem->m_nID);
            if (it != korMap.end())
                pItem->m_strText = CString(it->second.c_str());
        }
        CMFCToolBarMenuButton* pMenuBtn =
            DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, pItem);
        if (pMenuBtn)
            RestoreKorToButtonList(pMenuBtn->GetCommands(), korMap);
    }
}

// Apply English translation to CMFCToolBarButton list (recursive)
inline void ApplyLangToButtonList(const CObList& cmds, CLangManager* pLM)
{
    POSITION pos = cmds.GetHeadPosition();
    while (pos != NULL)
    {
        CMFCToolBarButton* pItem =
            DYNAMIC_DOWNCAST(CMFCToolBarButton, cmds.GetNext(pos));
        if (!pItem) continue;
        if (pItem->m_nID != 0 && pItem->m_nID != (UINT)-1)
        {
            LPCTSTR szSym = FindSymbolByCmd(pItem->m_nID);
            if (szSym)
            {
                CString strNew = pLM->GetMenuItemString(szSym);
                if (!strNew.IsEmpty())
                    pItem->m_strText = strNew;
            }
        }
        CMFCToolBarMenuButton* pMenuBtn =
            DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, pItem);
        if (pMenuBtn)
            ApplyLangToButtonList(pMenuBtn->GetCommands(), pLM);
    }
}


// Capture cmd-id -> text from button list (for pre-caching Korean text at startup)
inline void CaptureButtonListText(const CObList& cmds, std::map<UINT,CString>& out)
{
    POSITION pos = cmds.GetHeadPosition();
    while (pos != NULL)
    {
        CMFCToolBarButton* pItem =
            DYNAMIC_DOWNCAST(CMFCToolBarButton, cmds.GetNext(pos));
        if (!pItem) continue;
        if (pItem->m_nID != 0 && pItem->m_nID != (UINT)-1)
        {
            if (out.find(pItem->m_nID) == out.end() && !pItem->m_strText.IsEmpty())
                out[pItem->m_nID] = pItem->m_strText;
        }
        CMFCToolBarMenuButton* pMenuBtn =
            DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, pItem);
        if (pMenuBtn)
            CaptureButtonListText(pMenuBtn->GetCommands(), out);
    }
}

// Restore Korean text to button list from pre-captured CString map
inline void RestoreKorTextInButtonList(const CObList& cmds, const std::map<UINT,CString>& korMap)
{
    POSITION pos = cmds.GetHeadPosition();
    while (pos != NULL)
    {
        CMFCToolBarButton* pItem =
            DYNAMIC_DOWNCAST(CMFCToolBarButton, cmds.GetNext(pos));
        if (!pItem) continue;
        if (pItem->m_nID != 0 && pItem->m_nID != (UINT)-1)
        {
            std::map<UINT,CString>::const_iterator it = korMap.find(pItem->m_nID);
            if (it != korMap.end())
                pItem->m_strText = it->second;
        }
        CMFCToolBarMenuButton* pMenuBtn =
            DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, pItem);
        if (pMenuBtn)
            RestoreKorTextInButtonList(pMenuBtn->GetCommands(), korMap);
    }
}
inline void ApplyCommonButtons(CDialog* pDlg)
{
    if (!pDlg) return;
    if (pDlg->GetDlgItem(IDOK))
        pDlg->SetDlgItemText(IDOK,     LS(LID_DLG_OK));
    if (pDlg->GetDlgItem(IDCANCEL))
        pDlg->SetDlgItemText(IDCANCEL, LS(LID_DLG_CANCEL));
}


// 다이얼로그 모든 컨트롤 텍스트 번역 (Korean->Current Lang)
// [MENU_ITEM] 섹션의 번역 맵을 사용
inline void ApplyDialogLabels(CWnd* pDlg)
{
    if (!pDlg) return;
    CLangManager* pLM = CLangManager::GetInstance();
    if (!pLM->HasMenuItems()) return;

    // 다이얼로그 캡션 번역
    CString cap;
    pDlg->GetWindowText(cap);
    if (!cap.IsEmpty())
    {
        CString tr = pLM->GetMenuItemString(cap);
        if (!tr.IsEmpty()) pDlg->SetWindowText(tr);
    }

    // 모든 자식 컨트롤 번역
    CWnd* pChild = pDlg->GetWindow(GW_CHILD);
    while (pChild)
    {
        CString text;
        pChild->GetWindowText(text);
        if (!text.IsEmpty())
        {
            CString tr = pLM->GetMenuItemString(text);
            if (!tr.IsEmpty()) pChild->SetWindowText(tr);
        }
        pChild = pChild->GetNextWindow();
    }
}
