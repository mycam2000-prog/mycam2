/* Test stand-in for ngrok.exe used by the local loopback live test.
 * "ngrok config add-authtoken <t>" -> exit immediately (success).
 * "ngrok tcp 47100"                -> stay alive until killed.
 * A companion HTTP stub on 127.0.0.1:4040 supplies the (loopback) address,
 * so the host registers 127.0.0.1:47100 and the viewer connects locally. */
#include <windows.h>
#include <string.h>

int main(int argc, char** argv)
{
    int i;
    for (i = 1; i < argc; i++) {
        if (strstr(argv[i], "config") != NULL) return 0;
    }
    Sleep(INFINITE);
    return 0;
}
