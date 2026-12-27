/* func_0204ce90: clears 3 fields on the DwcMatch_GetWork() singleton
 * (fresh call each time -- see func_0204be40.c's documented
 * convention), stashes a OS_GetTick() tick pair, then dispatches
 * on ->f15 across 3 mutually-exclusive guards, each either returning
 * 0 directly or funneling into a shared "return 1" exit.
 */

#include <nitro/os_time.h>

typedef struct {
    char _pad_00[0x15];
    unsigned char f15;
    char _pad_16[0x1a7 - 0x16];
    unsigned char f1a7;
    char _pad_1a8[0x1cc - 0x1a8];
    int f1cc;
    int f1d0;
    char _pad_1d4[0x204 - 0x1d4];
    int f204;
    int f208;
} Singleton0204ce90;

extern Singleton0204ce90 *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern int DwcMatch_CheckBrowserResult(int code);
extern int DwcMatch_QueryServers(int x);
extern int func_0204cf7c(int a, int b, void *c);
extern int DwcMatch_CheckCommandResult(int);
extern void DwcMatch_Fail(int kind, int detail);

int func_0204ce90(void *arg0) {
    long long t;

    DwcMatch_GetWork()->f208 = 0;
    DwcMatch_GetWork()->f204 = 0;
    DwcMatch_GetWork()->f1a7 = 0;

    {
        Singleton0204ce90 *r4 = DwcMatch_GetWork();
        t = OS_GetTick();
        r4->f1cc = (int)t;
        r4->f1d0 = (int)(t >> 32);
    }

    if (DwcMatch_GetWork()->f15 != 0) goto check2;

    DwcMatch_SetState(3);
    if (DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(0)) == 0) goto success;
    return 0;

check2:
    if (DwcMatch_GetWork()->f15 != 1) goto check3;

    if (DwcMatch_CheckCommandResult(func_0204cf7c(0, 0, arg0)) == 0) goto success;
    return 0;

check3:
    if (DwcMatch_GetWork()->f15 != 3) goto success;

    DwcMatch_Fail(6, 0xfffec5e6);
    return 0;

success:
    return 1;
}
