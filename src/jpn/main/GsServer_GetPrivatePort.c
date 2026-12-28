/* GsServer_GetPrivatePort @ 0x020688f8  (cls D, main) — load u16 field at +0xC, byteswap the two
   bytes, return zero-extended u16. The asr#8 means the loaded value is shifted as signed int. */
#include "../game/server_browser.h"

unsigned short GsServer_GetPrivatePort(GsServer *server)
{
    int x = server->privatePort; /* unsigned u16 widened into signed int */
    int hi = (x >> 8) & 0xFF;   /* signed >> => asr#8 */
    int lo = (x << 8) & 0xFF00;
    return (unsigned short)(hi | lo);
}
