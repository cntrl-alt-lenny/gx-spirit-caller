/* G3d_InstallCommandBuffer: claim the gG3dGeBuffer slot if currently null —
 * zero out the arg's first int and then save the arg pointer.
 *
 * If the global slot is null on entry, *arg = 0 then global = arg.
 * If non-null, fall through with no side effect.
 */

extern int *gG3dGeBuffer;

void G3d_InstallCommandBuffer(int *p) {
    if (gG3dGeBuffer == 0) {
        *p = 0;
        gG3dGeBuffer = p;
    }
}
