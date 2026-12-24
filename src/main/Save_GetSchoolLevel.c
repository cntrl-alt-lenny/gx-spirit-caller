/* Save_GetSchoolLevel: read u16 at data_0210594c+0x52.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char data_0210594c[];

unsigned int Save_GetSchoolLevel(void) {
    return *(unsigned short *)(data_0210594c + 0x52);
}
