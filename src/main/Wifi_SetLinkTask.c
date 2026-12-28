/* Wifi_SetLinkTask: write u32 at gWifiLinkTask+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern char gWifiLinkTask[];

void Wifi_SetLinkTask(void *p) {
    *(void **)gWifiLinkTask = p;
}
