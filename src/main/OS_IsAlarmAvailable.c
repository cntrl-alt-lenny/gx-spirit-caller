/* OS_IsAlarmAvailable: read u16 at data_021a66d0+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char data_021a66d0[];

unsigned int OS_IsAlarmAvailable(void) {
    return *(unsigned short *)data_021a66d0;
}
