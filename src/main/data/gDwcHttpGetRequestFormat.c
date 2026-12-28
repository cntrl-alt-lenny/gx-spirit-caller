#include "game/network_text.h"

/* gDwcHttpGetRequestFormat (32 bytes, 4-aligned): HTTP GET request-line + headers
 * format string: "GET /%s HTTP/1.0\r\nHost: %s\r\n\r\n", followed by 2
 * trailing NUL bytes (past the 1 a plain string literal would supply --
 * kept as a raw byte array, not a quoted literal, for exact byte fidelity).
 * Sibling of gDwcHttpPostRequestFormat.c (POST variant); the two are byte-adjacent in
 * ROM (0x020fe904 + 84 == 0x020fe958) but remain separate linker symbols.
 * Consumer: DwcHttp_FormatRequest (main, 196B; `_LIT2` in its literal pool is
 * gDwcHttpGetRequestFormat).
 * Selected as the `else` branch of the same sign-string select as
 * gDwcHttpPostRequestFormat: `sign = gDwcHttpGetRequestFormat;` when `*(int*)(self+0x1008) != 0`.
 * relocs.txt: `from:0x020418a8 kind:load to:0x020fe958 module:main`
 * (config/eur/arm9/relocs.txt:6629).
 * Not const: inside main's .data span (delinks.txt line 4). 4-aligned.
 */
char gDwcHttpGetRequestFormat[32] = {
    0x47, 0x45, 0x54, 0x20, 0x2f, 0x25, 0x73, 0x20, 0x48, 0x54, 0x54, 0x50,
    0x2f, 0x31, 0x2e, 0x30, 0x0d, 0x0a, 0x48, 0x6f, 0x73, 0x74, 0x3a, 0x20,
    0x25, 0x73, 0x0d, 0x0a, 0x0d, 0x0a, 0x00, 0x00,
};
