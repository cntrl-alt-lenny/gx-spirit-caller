/* push {r4, lr}; mov r4, r0
 *   bl FS_UnloadArchive; cmp r0, #0; moveq r0, #0; popeq
 *   mov r0, r4; bl FS_ReleaseArchiveName; mov r0, #1; pop
 */

struct FSArchive;
extern int FS_UnloadArchive(struct FSArchive *archive);
extern void FS_ReleaseArchiveName(struct FSArchive *archive);

int Archive_Unmount(void *self) {
    if (FS_UnloadArchive(self) == 0) return 0;
    FS_ReleaseArchiveName(self);
    return 1;
}
