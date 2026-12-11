#pragma once
// -----------------------------------------------------------------------------
// GDI+ screen capture / JPEG encode / decode helpers. Header-only.
// Include this only from .cpp files that link gdiplus.lib and do NOT use the
// MFC precompiled header (to keep gdiplus/winsock ordering isolated).
// Call EnsureGdiplus() (or GdiplusStartup) from the main thread before use.
// -----------------------------------------------------------------------------
#include <windows.h>
#include <gdiplus.h>
#include <vector>

namespace remote {

inline void EnsureGdiplus() {
    static ULONG_PTR s_token = 0;
    if (s_token == 0) {
        Gdiplus::GdiplusStartupInput input;
        Gdiplus::GdiplusStartup(&s_token, &input, NULL);
    }
}

// Captures the primary screen (plus the mouse cursor) into a top-down 32bpp DIB.
// Returns the HBITMAP (caller DeleteObject). outBits points into the DIB memory.
inline HBITMAP CaptureDesktopDIB(int* outW, int* outH, void** outBits) {
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    HDC hScreen = GetDC(NULL);
    HDC hMem    = CreateCompatibleDC(hScreen);

    BITMAPINFO bi;
    ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth       = w;
    bi.bmiHeader.biHeight      = -h; // top-down
    bi.bmiHeader.biPlanes      = 1;
    bi.bmiHeader.biBitCount    = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = NULL;
    HBITMAP hBmp = CreateDIBSection(hScreen, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    HGDIOBJ old  = SelectObject(hMem, hBmp);

    BitBlt(hMem, 0, 0, w, h, hScreen, 0, 0, SRCCOPY | CAPTUREBLT);

    // Overlay the mouse cursor (BitBlt does not include it).
    CURSORINFO ci;
    ci.cbSize = sizeof(ci);
    if (GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING)) {
        ICONINFO ii;
        if (GetIconInfo(ci.hCursor, &ii)) {
            DrawIconEx(hMem,
                       ci.ptScreenPos.x - ii.xHotspot,
                       ci.ptScreenPos.y - ii.yHotspot,
                       ci.hCursor, 0, 0, 0, NULL, DI_NORMAL);
            if (ii.hbmColor) DeleteObject(ii.hbmColor);
            if (ii.hbmMask)  DeleteObject(ii.hbmMask);
        }
    }

    SelectObject(hMem, old);
    DeleteDC(hMem);
    ReleaseDC(NULL, hScreen);

    if (outW)    *outW = w;
    if (outH)    *outH = h;
    if (outBits) *outBits = bits;
    return hBmp;
}

inline int GetEncoderClsid(const WCHAR* mime, CLSID* pClsid) {
    UINT num = 0, size = 0;
    Gdiplus::GetImageEncodersSize(&num, &size);
    if (size == 0) return -1;
    Gdiplus::ImageCodecInfo* p = (Gdiplus::ImageCodecInfo*)malloc(size);
    if (!p) return -1;
    Gdiplus::GetImageEncoders(num, size, p);
    int ret = -1;
    for (UINT i = 0; i < num; ++i) {
        if (wcscmp(p[i].MimeType, mime) == 0) { *pClsid = p[i].Clsid; ret = (int)i; break; }
    }
    free(p);
    return ret;
}

// Encodes an HBITMAP to JPEG bytes. quality is 0..100.
inline bool EncodeHBitmapToJpeg(HBITMAP hBmp, LONG quality, std::vector<BYTE>& out) {
    out.clear();
    Gdiplus::Bitmap bmp(hBmp, (HPALETTE)NULL);
    if (bmp.GetLastStatus() != Gdiplus::Ok) return false;

    CLSID clsid;
    if (GetEncoderClsid(L"image/jpeg", &clsid) < 0) return false;

    Gdiplus::EncoderParameters ep;
    ep.Count = 1;
    ep.Parameter[0].Guid           = Gdiplus::EncoderQuality;
    ep.Parameter[0].Type           = Gdiplus::EncoderParameterValueTypeLong;
    ep.Parameter[0].NumberOfValues = 1;
    ep.Parameter[0].Value          = &quality;

    IStream* stream = NULL;
    if (CreateStreamOnHGlobal(NULL, TRUE, &stream) != S_OK) return false;

    bool ok = (bmp.Save(stream, &clsid, &ep) == Gdiplus::Ok);
    if (ok) {
        LARGE_INTEGER zero;  zero.QuadPart = 0;
        ULARGE_INTEGER endPos;
        stream->Seek(zero, STREAM_SEEK_END, &endPos);
        DWORD n = (DWORD)endPos.QuadPart;

        HGLOBAL hg = NULL;
        GetHGlobalFromStream(stream, &hg);
        void* src = GlobalLock(hg);
        out.resize(n);
        if (n && src) memcpy(&out[0], src, n);
        GlobalUnlock(hg);
        ok = (n > 0);
    }
    stream->Release();
    return ok && !out.empty();
}

// Decodes JPEG bytes into a Gdiplus::Bitmap (caller deletes). NULL on failure.
inline Gdiplus::Bitmap* DecodeJpegToBitmap(const BYTE* data, DWORD len) {
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, len);
    if (!hg) return NULL;
    void* p = GlobalLock(hg);
    if (!p) { GlobalFree(hg); return NULL; }
    memcpy(p, data, len);
    GlobalUnlock(hg);

    IStream* stream = NULL;
    if (CreateStreamOnHGlobal(hg, TRUE, &stream) != S_OK) { GlobalFree(hg); return NULL; }

    Gdiplus::Bitmap* bmp = Gdiplus::Bitmap::FromStream(stream);
    stream->Release(); // fDeleteOnRelease == TRUE frees hg
    if (bmp && bmp->GetLastStatus() != Gdiplus::Ok) { delete bmp; bmp = NULL; }
    return bmp;
}

// Cheap sampled hash of a 32bpp top-down DIB, used to skip unchanged frames.
inline DWORD FrameHash(const void* bits, int w, int h) {
    if (!bits || w <= 0 || h <= 0) return 0;
    const DWORD* px = (const DWORD*)bits;
    int count = w * h;
    int step  = (count > 65536) ? (count / 65536) : 1;
    DWORD hash = 2166136261u;
    for (int i = 0; i < count; i += step) {
        hash = (hash ^ px[i]) * 16777619u;
    }
    return hash;
}

} // namespace remote
