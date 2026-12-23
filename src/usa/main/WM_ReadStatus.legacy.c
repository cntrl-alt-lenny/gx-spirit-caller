/* WM_ReadStatus: fetch the singleton node via WMi_GetSystemWork; bail with
 * WMi_CheckInitialized's own result if it's already signalled, or with 6 if
 * the caller passed no buffer. Otherwise notify + block-copy the
 * node's field_4 buffer into the caller's buffer.
 */

#include <nitro/mi.h>
#include <nitro/wm.h>

typedef struct {
    char _pad_0[4];
    int *field_4;
} Node_0209e788;

extern int   DC_InvalidateRange(int p, int k);

int WM_ReadStatus(void *buf) {
    Node_0209e788 *node = (Node_0209e788 *)WMi_GetSystemWork();
    int r = WMi_CheckInitialized();

    if (r != 0) {
        return r;
    }
    if (buf == 0) {
        return 6;
    }
    DC_InvalidateRange((int)node->field_4, 0x7c0);
    MIi_CpuCopyFast(node->field_4, buf, 0x7c0);
    return 0;
}
