/* func_02005ee0: init a struct, run two calls, then branch on a probe.
 *   MIi_CpuClearFast(0, data_02103d74, 0x2c)
 *   TP_Init()
 *   if (TP_GetUserInfo(&buf)) TP_SetCalibrateParam(&buf); else func_02093bfc();
 * stack is sub sp,#8 -> one 8-byte scratch buffer passed by address.
 */

#include <nitro/mi.h>

extern char data_02103d74[];
extern void TP_Init(void);
extern int  TP_GetUserInfo(void *p);
extern void TP_SetCalibrateParam(void *p);
extern void func_02093bfc(void);

void func_02005ee0(void) {
    char buf[8];
    MIi_CpuClearFast(0, data_02103d74, 0x2c);
    TP_Init();
    if (TP_GetUserInfo(buf) != 0) {
        TP_SetCalibrateParam(buf);
    } else {
        func_02093bfc();
    }
}
