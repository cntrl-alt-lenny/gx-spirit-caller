/* Fs_RejectEmptyArchiveRead: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

#include "../game/file_system.h"

int Fs_RejectEmptyArchiveRead(void) { return 1; }
