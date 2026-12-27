/* func_0204ce1c: clears 3 fields on the DwcMatch_GetWork() singleton
 * (fresh call each time -- see func_0204bdcc.c's documented
 * convention), stashes a OS_GetTick() tick pair, then dispatches
 * on ->f15 across 3 mutually-exclusive guards, each either returning
 * 0 directly or funneling into a shared "return 1" exit.
 */
#include "../game/match_record.h"

extern long long OS_GetTick(void);
extern void DwcMatch_SetState(int x);
extern int DwcMatch_CheckBrowserResult(void);
extern int func_0204f034(int x);
extern void func_0204cf08(int a, int b, void *c);
extern int DwcMatch_CheckCommandResult(void);
extern void DwcMatch_Fail(int a, int b);

int func_0204ce1c(void *arg0) {
    DwcMatch_GetWork()->unk200 = 0;
    DwcMatch_GetWork()->unk1fc = 0;
    DwcMatch_GetWork()->unk19f = 0;

    {
        MatchRecord *r4 = DwcMatch_GetWork();
        r4->unk1c4 = OS_GetTick();
    }

    if (DwcMatch_GetWork()->mode != 0) goto check2;

    DwcMatch_SetState(3);
    func_0204f034(0);
    if (DwcMatch_CheckBrowserResult() == 0) goto success;
    return 0;

check2:
    if (DwcMatch_GetWork()->mode != 1) goto check3;

    func_0204cf08(0, 0, arg0);
    if (DwcMatch_CheckCommandResult() == 0) goto success;
    return 0;

check3:
    if (DwcMatch_GetWork()->mode != 3) goto success;

    DwcMatch_Fail(6, 0xfffec5e6);
    return 0;

success:
    return 1;
}
