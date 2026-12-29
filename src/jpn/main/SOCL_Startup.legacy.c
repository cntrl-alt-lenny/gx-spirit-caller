#include "../game/socket_service.h"
#include "../game/socket_config.h"
/* SOCL_Startup: probe a fixed hardware/system address, then claim
 * gSoclConfig (if unclaimed) as param0 and run the follow-up init pair. */

extern void func_02000b60(void *addr);
extern void SOCLi_StartupCPS(void);
extern int SOCLi_StartupSOCL(void);

int SOCL_Startup(void *param0) {
    func_02000b60((void *)0x02000bc4);
    if (gSoclConfig != 0) {
        return 0;
    }
    gSoclConfig = param0;
    SOCLi_StartupCPS();
    return SOCLi_StartupSOCL();
}
