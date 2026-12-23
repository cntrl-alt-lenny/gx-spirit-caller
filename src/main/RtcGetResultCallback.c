/* RtcGetResultCallback: write u32 at data_021a8438+0x20.
 *
 * 3-insn 0x10 sibling of the `func_020085d4` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char data_021a8438[];

void RtcGetResultCallback(void *p) {
    *(void **)(data_021a8438 + 0x20) = p;
}
