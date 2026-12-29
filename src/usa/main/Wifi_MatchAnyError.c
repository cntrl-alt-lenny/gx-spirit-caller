#include "../game/wifi_error.h"

/* Wifi_MatchAnyError: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

int Wifi_MatchAnyError(int unused, int unusedCode) { return 1; }
