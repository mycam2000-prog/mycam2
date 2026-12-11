#pragma once
// -----------------------------------------------------------------------------
// Blocking length-prefixed packet I/O over a connected TCP socket.
// Header-only. Include <winsock2.h> BEFORE this header (and before <windows.h>).
//
// NOTE on threading: send() from multiple threads on the same socket can
// interleave and corrupt framing. Callers must serialize SendPacket() with
// their own lock. RecvPacket() is expected to be called from a single reader
// thread per socket.
// -----------------------------------------------------------------------------
#include <vector>
#include "RemoteProtocol.h"

namespace remote {

inline bool SendAll(SOCKET s, const char* buf, int len) {
    int sent = 0;
    while (sent < len) {
        int n = send(s, buf + sent, len - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

inline bool RecvAll(SOCKET s, char* buf, int len) {
    int got = 0;
    while (got < len) {
        int n = recv(s, buf + got, len - got, 0);
        if (n <= 0) return false;
        got += n;
    }
    return true;
}

inline bool SendPacket(SOCKET s, DWORD type, const void* payload, DWORD len) {
    PacketHeader h;
    h.magic  = kMagic;
    h.type   = type;
    h.length = len;
    if (!SendAll(s, (const char*)&h, sizeof(h))) return false;
    if (len > 0 && payload) {
        if (!SendAll(s, (const char*)payload, (int)len)) return false;
    }
    return true;
}

// Receives one packet. On success fills *type and payload (resized to length).
inline bool RecvPacket(SOCKET s, DWORD* type, std::vector<char>& payload) {
    PacketHeader h;
    if (!RecvAll(s, (char*)&h, sizeof(h))) return false;
    if (h.magic != kMagic) return false;
    if (h.length > kMaxPacket) return false;
    payload.resize(h.length);
    if (h.length > 0) {
        if (!RecvAll(s, &payload[0], (int)h.length)) return false;
    }
    *type = h.type;
    return true;
}

} // namespace remote
