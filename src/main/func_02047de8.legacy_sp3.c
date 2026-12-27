/* func_02047de8: register two sub-object addresses, stamp a 64-bit
 * timestamp + active flag, then hand the object off to func_02055e60;
 * on failure (DwcLogin_CheckGpResult result == 0) overwrite field_4 with d.
 *
 * func_02055e60's return value chains directly into DwcLogin_CheckGpResult's
 * argument with no intervening reload -- write it as a nested call, not
 * through a temporary, to match.
 */

#include <nitro/os_time.h>

struct S0219dc78 {
    int field_0;                     /* 0x0 */
    int field_4;                     /* 0x4 */
    unsigned char pad_08[0x30 - 0x8];
    int field_30;                    /* 0x30 */
    long long field_34;              /* 0x34 */
};

extern struct S0219dc78 *gDwcLogin;
extern char *strcpy(void *dst, int src);
extern int func_02055e60(int pp, void *b, void *c, int d, int e, int cb, int user);
extern int DwcLogin_CheckGpResult(int param);

void func_02047de8(int a, int b, int c, int d) {
    strcpy((char *)gDwcLogin + 0x48, a);
    strcpy((char *)gDwcLogin + 0x148, b);

    gDwcLogin->field_34 = OS_GetTick();
    gDwcLogin->field_30 = 1;

    if (DwcLogin_CheckGpResult(func_02055e60(gDwcLogin->field_0,
                                     (char *)gDwcLogin + 0x48,
                                     (char *)gDwcLogin + 0x148,
                                     1, 0, c, 0)) == 0) {
        gDwcLogin->field_4 = d;
    }
}
