/* func_02049900: write u32 at data_0219dc88+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char data_0219dc88[];

void func_02049900(void *p) {
    *(void **)data_0219dc88 = p;
}
