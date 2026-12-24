/* CARD_Enable: write u32 at data_021a845c+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char data_021a845c[];

void CARD_Enable(void *p) {
    *(void **)data_021a845c = p;
}
