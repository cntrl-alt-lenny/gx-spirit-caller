/* TP_GetLatestIndexInAuto: read u16 at gTpWork+0xc.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char gTpWork[];

unsigned int TP_GetLatestIndexInAuto(void) {
    return *(unsigned short *)(gTpWork + 0xc);
}
