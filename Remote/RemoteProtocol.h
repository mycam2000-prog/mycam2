#pragma once
// -----------------------------------------------------------------------------
// MyCAM2 remote support wire protocol (host <-> viewer).
// Header-only, Win32 only (no MFC / no CRT containers here).
// All multi-byte fields are little-endian (both peers are Win32/x86).
// -----------------------------------------------------------------------------
#include <windows.h>

#pragma pack(push, 1)

namespace remote {

// Packet framing.
const DWORD kMagic     = 0x324D4352u; // 'RCM2'
const DWORD kMaxPacket = 32u * 1024u * 1024u; // 32 MB hard cap for a payload

// Local TCP port that the host listens on and ngrok forwards.
const int   kHostPort  = 47100;

enum MsgType {
    MSG_HELLO         = 1,  // handshake, no payload
    MSG_SCREEN_INFO   = 2,  // payload: ScreenInfo
    MSG_FRAME         = 3,  // payload: FrameHdr + JPEG bytes
    MSG_INPUT_MOUSE   = 4,  // payload: MouseEvent (viewer -> host)
    MSG_INPUT_KEY     = 5,  // payload: KeyEvent   (viewer -> host)
    MSG_CONTROL_STATE = 6,  // payload: ControlState (host -> viewer)
    MSG_FILE_BEGIN    = 7,  // payload: FileBegin
    MSG_FILE_DATA     = 8,  // payload: raw bytes (chunk)
    MSG_FILE_END      = 9,  // no payload
    MSG_PING          = 10,
    MSG_PONG          = 11
};

struct PacketHeader {
    DWORD magic;
    DWORD type;
    DWORD length;   // number of payload bytes following this header
};

struct ScreenInfo {
    LONG w;
    LONG h;
};

struct FrameHdr {
    LONG  w;
    LONG  h;
    DWORD jpegBytes; // JPEG data length that follows this struct
};

// Mouse event flags (may be OR-ed together).
enum MouseFlag {
    RMF_MOVE  = 0x0001,
    RMF_LDOWN = 0x0002,
    RMF_LUP   = 0x0004,
    RMF_RDOWN = 0x0008,
    RMF_RUP   = 0x0010,
    RMF_MDOWN = 0x0020,
    RMF_MUP   = 0x0040,
    RMF_WHEEL = 0x0080
};

struct MouseEvent {
    DWORD flags;
    LONG  nx;     // normalized 0..65535 over host primary screen width
    LONG  ny;     // normalized 0..65535 over host primary screen height
    LONG  wheel;  // wheel delta (WHEEL_DELTA units), valid when RMF_WHEEL set
};

// Key event flags.
enum KeyFlag {
    RKF_UP       = 0x0001, // key released (otherwise pressed)
    RKF_EXTENDED = 0x0002  // extended key (arrows, ctrl-right, etc.)
};

struct KeyEvent {
    DWORD vk;
    DWORD scan;
    DWORD flags;
};

struct ControlState {
    DWORD allowed; // 1 = remote control allowed, 0 = view only
};

struct FileBegin {
    WCHAR             name[260]; // base file name only (no path)
    unsigned __int64  size;      // total bytes to follow across MSG_FILE_DATA
};

} // namespace remote

#pragma pack(pop)
