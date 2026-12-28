/* Archive_Unmount: C-42 — E5 chain (orig has redundant moveq r0, #0).
 *
 *   push {r4, lr}; mov r4, r0
 *   bl FS_UnloadArchive; cmp r0, #0; moveq r0, #0; popeq
 *   mov r0, r4; bl FS_ReleaseArchiveName; mov r0, #1; pop
 *
 * Orig emits the moveq r0, #0 (redundant); recipe form `if (h() == 0)
 * return 0;` produces it. The brief 237 gotcha's `int r = h(); if (r ==
 * 0) return r;` form would SKIP the moveq, mismatching this pick.
 */

struct FSArchive;
extern int FS_UnloadArchive(struct FSArchive *archive);
extern void FS_ReleaseArchiveName(struct FSArchive *archive);

int Archive_Unmount(void *self) {
    if (FS_UnloadArchive(self) == 0) return 0;
    FS_ReleaseArchiveName(self);
    return 1;
}
