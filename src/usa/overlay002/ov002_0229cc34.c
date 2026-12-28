/* Ov002_GetStoredCommandStub: const-return — `return 0`.
 *
 *     mov r0, #0x0
 *     bx  lr
 */

#include "../game/ov002_command.h"

Ov002Command *Ov002_GetStoredCommandStub(void) { return 0; }
