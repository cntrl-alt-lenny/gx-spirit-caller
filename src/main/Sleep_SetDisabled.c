/* Sleep_SetDisabled: write u32 at gSaveState+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char gSaveState[];

void Sleep_SetDisabled(void *p) {
    *(void **)gSaveState = p;
}
