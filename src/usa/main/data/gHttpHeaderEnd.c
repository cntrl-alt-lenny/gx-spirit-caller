#include "../../game/network_text.h"

/* gHttpHeaderEnd (8 bytes, 4-aligned): "\r\n\r\n" (CRLF-CRLF, the
 * HTTP header/body boundary), followed by 4 trailing NUL bytes -- kept
 * as a raw byte array, not a quoted literal, for exact byte fidelity.
 * Has 4 independent readers (matches the census's readers=4 for this
 * symbol), all confirmed via relocs.txt:
 *
 * Not const: inside main's .data span (delinks.txt line 4); the landed
 * consumer (DwcHttp_FinishHeaders.c) already declares it non-const (`extern char
 * gHttpHeaderEnd[];`), consistent with this. 4-aligned.
 */
char gHttpHeaderEnd[8] = {
    0x0d, 0x0a, 0x0d, 0x0a, 0x00, 0x00, 0x00, 0x00,
};
