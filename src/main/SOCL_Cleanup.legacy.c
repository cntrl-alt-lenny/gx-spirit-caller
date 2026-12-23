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

extern void *data_0219ece0;
extern void *data_0219ef1c;
extern struct S0219ecd8 *data_0219ecd8;
extern struct S0219ecec data_0219ecec;

extern int SOCL_CalmDown(void);
extern void func_02091768(int count);
extern int SOCLi_CleanupCommandPacketQueue(void);
extern void CPS_Cleanup(void);
extern void CPS_SetScavengerCallback(void *p);

int SOCL_Cleanup(void) {
    int result;

    if (data_0219ece0 == 0) {
        data_0219ece0 = data_0219ef1c;
    }

    while (SOCL_CalmDown() == -26) {
        func_02091768(100);
    }

    result = SOCLi_CleanupCommandPacketQueue();
    if (result >= 0) {
        CPS_Cleanup();
        CPS_SetScavengerCallback(0);
        if (data_0219ecd8->flag28 == 0) {
            data_0219ecd8->cb(data_0219ecec.val1c);
        }
        data_0219ecd8 = 0;
    }
    return result;
}
