/* func_0204ce1c: clears 3 fields on the func_0204987c() singleton
 * (fresh call each time -- see func_0204bdcc.c's documented
 * convention), stashes a OS_GetTick() tick pair, then dispatches
 * on ->f15 across 3 mutually-exclusive guards, each either returning
 * 0 directly or funneling into a shared "return 1" exit.
 */
#include "../game/match_record.h"

extern long long OS_GetTick(void);
extern void func_02049868(int x);
extern int func_0204aa80(void);
extern int func_0204f034(int x);
extern void func_0204cf08(int a, int b, void *c);
extern int func_0204d3c4(void);
extern void func_0204ffe0(int a, int b);

int func_0204ce1c(void *arg0) {
    func_0204987c()->unk200 = 0;
    func_0204987c()->unk1fc = 0;
    func_0204987c()->unk19f = 0;

    {
        MatchRecord *r4 = func_0204987c();
        r4->unk1c4 = OS_GetTick();
    }

    if (func_0204987c()->mode != 0) goto check2;

    func_02049868(3);
    func_0204f034(0);
    if (func_0204aa80() == 0) goto success;
    return 0;

check2:
    if (func_0204987c()->mode != 1) goto check3;

    func_0204cf08(0, 0, arg0);
    if (func_0204d3c4() == 0) goto success;
    return 0;

check3:
    if (func_0204987c()->mode != 3) goto success;

    func_0204ffe0(6, 0xfffec5e6);
    return 0;

success:
    return 1;
}
