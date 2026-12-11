#include "stdafx.h"
#include <process.h>
#include "DxfLoadThread.h"
#include "MyCAM2Doc.h"
#include "GLView.h"
#include "..\MyDraw\DrawLinkArray.h"
#include "..\MyDraw\DrawLinkProperty.h"
#include "..\MyDraw\DrawLink.h"
#include "..\Interface\VC\messagedef.h"

// ---------------------------------------------------------------------------
// Global flag
// ---------------------------------------------------------------------------

volatile LONG g_nDxfCompiling = 0;

// ---------------------------------------------------------------------------
// Thread parameter
// ---------------------------------------------------------------------------

struct DxfGenParam
{
    CMyCAM2Doc* pDoc;
    HWND        hWndView;
    HDC         hDC;
    HGLRC       hRC;
};

// ---------------------------------------------------------------------------
// Worker thread
// ---------------------------------------------------------------------------

static unsigned __stdcall DxfGenListWorker(void* pParam)
{
    DxfGenParam* p  = (DxfGenParam*)pParam;
    CMyCAM2Doc*  pDoc     = p->pDoc;
    HWND         hWndView = p->hWndView;
    HDC          hDC      = p->hDC;
    HGLRC        hRC      = p->hRC;
    delete p;

    if(!IsWindow(hWndView))
        return 1;

    CDrawLinkArray* pArr  = pDoc->GetEntityArray();
    VIEW*           pView = pArr->GetViewProperty();

    // Acquire the main GL context on this thread.
    InterlockedExchange(&g_nDxfCompiling, 1);
    if(!wglMakeCurrent(hDC, hRC))
    {
        InterlockedExchange(&g_nDxfCompiling, 0);
        ::PostMessage(hWndView, WM_USER_DXF_GENLIST_DONE, 0, 0);
        return 1;
    }

    // Compile block-definition display lists (INSERT references).
    {
        CDrawLinkProperty* pBlock = pArr->GetHeadBlock();
        while(pBlock)
        {
            CDrawLinkGroup* pGrp = pBlock->GetHead();
            if(pGrp && pGrp->m_ngenList == 0)
                pGrp->Display(NULL, pView);
            pBlock = pBlock->m_pNext;
        }
    }

    // Compile entity group display lists, one group per loop iteration.
    // Every BATCH_SIZE groups: release the context, send EMT_REDRAW so the
    // main thread can show partial results, then reclaim the context.
    const int BATCH_SIZE = 10;
    int count = 0;

    CDrawLinkProperty* pGroup = pArr->GetHead();
    if(pGroup)
        pGroup = pGroup->m_pNext;   // skip the sentinel head node

    while(pGroup && IsWindow(hWndView))
    {
        if(pGroup->IsDraw())
        {
            CDrawLinkGroup* pGrp = pGroup->GetHead();
            if(pGrp && pGrp->m_ngenList == 0)
                pGrp->Display(NULL, pView);

            ++count;
            if(count % BATCH_SIZE == 0)
            {
                // Release context, let the main thread render partial results.
                wglMakeCurrent(NULL, NULL);
                InterlockedExchange(&g_nDxfCompiling, 0);

                ::SendMessage(hWndView, WM_USER_RULER, EMT_REDRAW, NULL);

                // Reclaim context for the next batch.
                InterlockedExchange(&g_nDxfCompiling, 1);
                if(!wglMakeCurrent(hDC, hRC))
                {
                    InterlockedExchange(&g_nDxfCompiling, 0);
                    ::PostMessage(hWndView, WM_USER_DXF_GENLIST_DONE, 0, 0);
                    return 1;
                }
            }
        }
        pGroup = pGroup->m_pNext;
    }

    // All groups compiled — release context and notify the main thread.
    wglMakeCurrent(NULL, NULL);
    InterlockedExchange(&g_nDxfCompiling, 0);

    if(IsWindow(hWndView))
        ::PostMessage(hWndView, WM_USER_DXF_GENLIST_DONE, 1, 0);

    return 0;
}

// ---------------------------------------------------------------------------
// Public entry point
// ---------------------------------------------------------------------------

void StartDxfGenListThread(CMyCAM2Doc* pDoc, HWND hWndView, CGLView* pGLView)
{
    if(!pDoc || !IsWindow(hWndView) || !pGLView)
        return;

    DxfGenParam* p = new DxfGenParam();
    p->pDoc     = pDoc;
    p->hWndView = hWndView;
    p->hDC      = pGLView->m_hDC;
    p->hRC      = pGLView->m_hRC;

    // Make sure the main thread is not holding the GL context.
    wglMakeCurrent(NULL, NULL);

    uintptr_t h = _beginthreadex(NULL, 0, DxfGenListWorker, p, 0, NULL);
    if(h == 0)
    {
        // Thread creation failed; fall back to a synchronous render.
        delete p;
        ::SendMessage(hWndView, WM_USER_RULER, EMT_REDRAW, NULL);
        return;
    }
    CloseHandle((HANDLE)h);
}
