#include "../game/ov002_command.h"

/* Ov002_IsAtEndOfStoredCommandsStub: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

int Ov002_IsAtEndOfStoredCommandsStub(void) { return 1; }
