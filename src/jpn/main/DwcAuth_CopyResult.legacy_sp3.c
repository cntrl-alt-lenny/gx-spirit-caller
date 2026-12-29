#include <nitro/mi.h>
#include "../game/dwc_http.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, int n);

/* Copies the login's result. A code outside 20000 to 29999 becomes 20998, and codes from
 * DWC_AUTH_CODE_ERROR on are negated. Bug of the original: without a login it clears `out` and then
 * copies over it anyway. */
void DwcAuth_CopyResult(DwcAuthResult *out) {
    if (gDwcAuthWork == 0) {
        MI_CpuFill8(out, 0, sizeof(*out));
    }
    MI_CpuCopyBytes(&gDwcAuthWork->result, out, sizeof(*out));
    if (out->code < 20000 || out->code >= 30000) {
        out->code = 20998;
    }
    if (out->code >= DWC_AUTH_CODE_ERROR) {
        out->code = -out->code;
    }
}
