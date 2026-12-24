/* CPS_SetScavengerCallback: write u32 at data_0219ef08+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char data_0219ef08[];

void CPS_SetScavengerCallback(void *p) {
    *(void **)data_0219ef08 = p;
}
