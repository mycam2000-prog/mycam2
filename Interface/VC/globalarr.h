#ifndef GLOABAL_H
#define GLOABAL_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#define NO_SEL_MAX 100
#define g_NO_ARR 100

//global CHECK_ARROW 쉬프트 번호
#define G_DRAW_ARROW 1
#define G_DRAW_TAPER 2
#define G_CHG_MACH 3
#define G_CHG_THREAD 4
#define G_CHK_RBUTTON 5
#define G_AUTO_WIRE_PATH 6 // ~7
#define G_AUTO_WIRE_CND 8  //~9
#define G_AUTO_WIRE_CIRCLE 10 // ~11
#define G_SHOW_MESSAGEBOX 12 // ~11
#define G_CHANGE_AUTO_ORIGIN 13
#define G_RECT_POLYGON 14
#define G_SHOW_INFOR 15
#define G_LAND_GLOABL 16
#define G_USED_ANG_VAL 17
#define G_CYLINDER_4AXIS 18
#define G_CIRCLE_ONEBLOCK 19
#define G_AUTO_WATER_STPOINT 20
#define G_DRAW_CL_OFFSET 21
#define G_OPEN_COM_AUTO 22
#define G_DRAW_EXT 23
#define G_MAST_RVS 24
#define G_MOVE_ORIGIN 25
// char array size 100
#define NO_INW_FILENAME 0
#define NO_INW_POSTNAME 1
#define NO_DEFAULT_CONCAVE_TXT 2
#define NO_DEFAULT_CONCAVE_RAD 3
#define NO_DEFAULT_CONVEX_TXT 4
#define NO_DEFAULT_CONVEX_RAD 5
#define NO_POST_NAME_0 6
#define NO_POST_NAME_1 7
#define NO_POST_NAME_2 8
#define NO_POST_NAME_3 9
#define NO_POST_NAME_4 10
#define NO_POST_NAME_5 11
#define NO_USB_FOLDER  12
#define NO_NC_RAPID_CODE  13
#define NO_NC_RAPID_RCT  14

//global_draw size 0~9 81~99
#define g_ini_CIRCLE_TOL 0
#define g_ini_SPLINE_STEP 1
#define g_ini_POINT_SIZE 2
#define g_ini_HT_TEXT 3
#define g_ini_SEL_PIXEL 4
#define g_ini_INGORE_ENT_LENGTH 5
#define g_ini_HT_TEXT_PRT 6
#define g_ini_HT_DIM 7
#define g_ini_SAVETIME 8
#define g_ini_DIM_ASIZE 9
#define g_ini_DIM_GAP 81

//global_cl 10 ~80까지
#define ANGLE_CIRCLE 10
#define LNG_APP_WIRE_CHAIN 11
#define CHECK_ARROW 12
#define ANG_ACUTE_MAX 13
#define ANG_ACUTE_MIN 14
#define ANG_OBTUSE_MAX 15
#define ANG_OBTUSE_MIN 16
#define RAD_CORNER_ROUND 17
#define RATE_APP_WIRE_APP_HOLE 18
#define RATE_APP_WIRE_ACUTE_HOLE 19
#define RATE_APP_WIRE_OBTUSE_HOLE 20
#define LNG_APP_WIRE_JOIN 21
#define LNG_HT_PRODUCT 21
#define LNG_HT_TAPER_Z1 22
#define LNG_HT_TAPER_Z2 23
#define LNG_HT_TAPER_Z5 24
#define LNG_HT_LAND 25
#define LNG_ANG_TP_MIN 26
#define LNG_AUTO_WIRE_DIST 27
#define LNG_AUTO_WIRE_WIDTH 28
#define LNG_SELECT_ELE 29
#define ANG_JOIN_APP 29
#define LNG_CL_NUM 30
#define LNG_CL_CORNER_FILLET 31
#define LNG_WIRE_DIAMETER 32
#define LNG_WIRE_SHORT 33
#define ANG_WIRE_UNDERCUT 34
#define BIT_SNAP_MODE 35
//////////////////////
//Waterjet
#define LNG_MAGNET 33
#define LNG_MAT_X 34
#define LNG_MAT_Y 35
///////////////
//색조건
#define g_CUT_COLOT_0 40
#define g_CUT_COLOT_1 41
#define g_CUT_COLOT_2 42
#define g_CUT_COLOT_3 43
#define g_CUT_COLOT_4 44
#define g_CUT_COLOT_5 45
#define g_CUT_COLOT_6 46
#define g_CUT_COLOT_7 47
#define g_CUT_COLOT_8 48
#define g_CUT_COLOT_9 49
#define g_CUT_COLOT_10 50
/////////////////////////////////////
// 배열번호
//#define NO_CUT_COLORS 19  //색버튼 수
#define NO_INI_DRAW_COLORS 11  //색버튼 수
/////////////////////////////////////////////////////////
//autocutdlg
#define AUTOCUT_SQC -1
#define AUTOCUT_X 0
#define AUTOCUT_Y 1
#define AUTOCUT_NEAR 2
#define AUTOCUT_LARGE 2
#define AUTOCUT_SHORT 3

#define AUTOCUT_FT_POINT 0
#define AUTOCUT_FT_ALL 1
#define AUTOCUT_FT_CIRCLE 2

#define AUTOCUT_CND_FILE 0
#define AUTOCUT_CND_COLOR 1
#define AUTOCUT_CND_DRILL 2

#define NO_MACHINE_NO 5
#define NO_MAX_CHAR_ARR 256

#endif // COLORS_H
