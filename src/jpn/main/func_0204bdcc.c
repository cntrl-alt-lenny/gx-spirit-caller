/* func_0204bdcc (main): clears three fields on the singleton returned by
 * DwcMatch_GetWork() (called fresh each time, never cached across calls),
 * then dispatches on ->f200 / ->f15. */
#include "../game/match_record.h"

extern void DwcMatch_SetState(int x);
extern int  DwcMatch_CheckBrowserResult(void);
extern int  func_0204f034(int x);
extern int  func_0204d210(int a, int b);
extern int  DwcMatch_CheckCommandResult(void);
extern void func_0204bed0(int x);

int func_0204bdcc(void) {
    int result;

    DwcMatch_GetWork()->unk17 = 0;
    DwcMatch_GetWork()->unk20 = 0;
    DwcMatch_GetWork()->unk1a0 = 0;

    if (DwcMatch_GetWork()->unk200 != 0) {
        if (DwcMatch_GetWork()->mode == 0) {
            DwcMatch_SetState(3);
            result = func_0204f034(0);
            if (DwcMatch_CheckBrowserResult() != 0)
                return result;
        } else if (DwcMatch_GetWork()->mode == 1) {
            DwcMatch_SetState(4);
            result = func_0204d210(DwcMatch_GetWork()->unk200, 0);
            if (DwcMatch_CheckCommandResult() != 0)
                return result;
        }
    } else {
        func_0204bed0(1);
    }
    return 0;
}
