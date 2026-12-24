/* func_02022290: indexed-read data_021984e8[i].
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

extern struct {
    char pad0[0x10b4];
    void *handles[1];
} gScriptShared;

void *func_02022290(int i) {
    return gScriptShared.handles[i];
}
