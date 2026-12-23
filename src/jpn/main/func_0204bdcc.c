/* func_0204bdcc (main): clears three fields on the singleton returned by
 * func_0204987c() (called fresh each time, never cached across calls),
 * then dispatches on ->f200 / ->f15. */
#include "../game/match_record.h"

extern void func_02049868(int x);
extern int  func_0204aa80(void);
extern int  func_0204f034(int x);
extern int  func_0204d210(int a, int b);
extern int  func_0204d3c4(void);
extern void func_0204bed0(int x);

int func_0204bdcc(void) {
    int result;

    func_0204987c()->unk17 = 0;
    func_0204987c()->unk20 = 0;
    func_0204987c()->unk1a0 = 0;

    if (func_0204987c()->unk200 != 0) {
        if (func_0204987c()->mode == 0) {
            func_02049868(3);
            result = func_0204f034(0);
            if (func_0204aa80() != 0)
                return result;
        } else if (func_0204987c()->mode == 1) {
            func_02049868(4);
            result = func_0204d210(func_0204987c()->unk200, 0);
            if (func_0204d3c4() != 0)
                return result;
        }
    } else {
        func_0204bed0(1);
    }
    return 0;
}
