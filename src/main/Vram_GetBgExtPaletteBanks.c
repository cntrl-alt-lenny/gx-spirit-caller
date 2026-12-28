/* Vram_GetBgExtPaletteBanks: read u16 at gVramBankState+0xe.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char gVramBankState[];

unsigned int Vram_GetBgExtPaletteBanks(void) {
    return *(unsigned short *)(gVramBankState + 0xe);
}
