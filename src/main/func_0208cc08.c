/* func_0208cc08: read u16 at gVramBankState+0xe.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char gVramBankState[];

unsigned int func_0208cc08(void) {
    return *(unsigned short *)(gVramBankState + 0xe);
}
