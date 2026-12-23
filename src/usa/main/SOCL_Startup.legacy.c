/* SOCL_Startup: probe a fixed hardware/system address, then claim
 * data_0219ebf8 (if unclaimed) as param0 and run the follow-up init pair. */

extern void func_02000b60(void *addr);
extern void *data_0219ebf8;
extern void SOCLi_StartupCPS(void);
extern int SOCLi_StartupSOCL(void);

int SOCL_Startup(void *param0) {
    func_02000b60((void *)0x02000bc4);
    if (data_0219ebf8 != 0) {
        return 0;
    }
    data_0219ebf8 = param0;
    SOCLi_StartupCPS();
    return SOCLi_StartupSOCL();
}
