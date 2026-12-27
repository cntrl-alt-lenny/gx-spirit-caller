/* Link_SetKind: write u32 at data_0219b2b8+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern int data_0219b2b8;

void Link_SetKind(int p) {
    data_0219b2b8 = p;
}
