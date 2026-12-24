/* FSi_EmptyArchiveProc: const-return — `return 4`.
 *
 *     mov r0, #0x4
 *     bx  lr
 */

int FSi_EmptyArchiveProc(void *unused0, int unused1) { return 4; }
