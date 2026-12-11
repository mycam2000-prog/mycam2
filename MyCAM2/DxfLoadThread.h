#pragma once

// WM_USER_DXF_GENLIST_DONE: posted to the view HWND when background GL list
// compilation finishes. wParam = 1 on success, 0 on error.
#define WM_USER_DXF_GENLIST_DONE  (WM_USER + 212)

// Non-zero while the background thread owns the OpenGL rendering context.
// CGLView::Draw() checks this and returns early to avoid context conflicts.
extern volatile LONG g_nDxfCompiling;

class CMyCAM2Doc;
class CGLView;

// Start a background thread that pre-compiles OpenGL display lists for every
// entity group in pDoc's DrawLinkArray.  The thread holds the main GL context
// (hDC/hRC from pGLView), periodically releases it and sends EMT_REDRAW to
// hWndView for progressive display, then posts WM_USER_DXF_GENLIST_DONE when
// all groups are compiled.
//
// Call this after a successful LoadDXF() + InitLoadSet(), BEFORE any
// EMT_REDRAW is sent.  The thread will send the first EMT_REDRAW itself.
void StartDxfGenListThread(CMyCAM2Doc* pDoc, HWND hWndView, CGLView* pGLView);
