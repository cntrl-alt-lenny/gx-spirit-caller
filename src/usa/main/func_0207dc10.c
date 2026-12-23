/* push {r4, lr}; mov r4, r0
 *   bl FS_UnloadArchive; cmp r0, #0; moveq r0, #0; popeq
 *   mov r0, r4; bl FS_ReleaseArchiveName; mov r0, #1; pop
 */

extern int FS_UnloadArchive(void *self);
extern void FS_ReleaseArchiveName(void *self);

int func_0207dc10(void *self) {
    if (FS_UnloadArchive(self) == 0) return 0;
    FS_ReleaseArchiveName(self);
    return 1;
}
