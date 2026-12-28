/* SOCL_Cleanup: lazily default-init a global pointer, spin-wait while
 * SOCL_CalmDown() reports -26 (busy), then on SOCLi_CleanupCommandPacketQueue() success
 * run two setup calls and conditionally fire a registered callback
 * before clearing the registration.
 */

struct S0219ecd8 {
    unsigned char pad_00[0x1c];
    void (*cb)(int); /* 0x1c */
    unsigned char pad_20[0x28 - 0x20];
    int flag28;        /* 0x28 */
};

struct S0219ecec {
    unsigned char pad_00[0x1c];
    int val1c; /* 0x1c */
};

extern void *gSoclSavedIpAddress;
extern void *gOwnIpAddress;
extern struct S0219ecd8 *gSoclConfig;
extern struct S0219ecec gSOCLi_CpsSettings;

extern int SOCL_CalmDown(void);
extern void OS_Sleep(unsigned int delay);
extern int SOCLi_CleanupCommandPacketQueue(void);
extern void CPS_Cleanup(void);
extern void CPS_SetScavengerCallback(void *p);

int SOCL_Cleanup(void) {
    int result;

    if (gSoclSavedIpAddress == 0) {
        gSoclSavedIpAddress = gOwnIpAddress;
    }

    while (SOCL_CalmDown() == -26) {
        OS_Sleep(100);
    }

    result = SOCLi_CleanupCommandPacketQueue();
    if (result >= 0) {
        CPS_Cleanup();
        CPS_SetScavengerCallback(0);
        if (gSoclConfig->flag28 == 0) {
            gSoclConfig->cb(gSOCLi_CpsSettings.val1c);
        }
        gSoclConfig = 0;
    }
    return result;
}
