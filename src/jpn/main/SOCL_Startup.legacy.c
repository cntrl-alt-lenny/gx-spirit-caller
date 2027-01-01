#include "../game/socket_service.h"
#include "../game/socket_config.h"
/* Keeps param0 as gSoclConfig, if there is none yet, and starts both parts of the library. */

extern void BuildInfo_IgnoreLibraryTag(void *addr);
extern void SOCLi_StartupCPS(void);
extern int SOCLi_StartupSOCL(void);

int SOCL_Startup(void *param0) {
    BuildInfo_IgnoreLibraryTag((void *)0x02000bc4);
    if (gSoclConfig != 0) {
        return 0;
    }
    gSoclConfig = param0;
    SOCLi_StartupCPS();
    return SOCLi_StartupSOCL();
}
