/* func_0204c9fc: scan a table via func_0204987c()'s singleton, calling
 * func_0204ea5c per entry; falls through to a 4-field reset + callback.
 *
 * func_0204987c() (void *func_0204987c(void)) is re-invoked at every
 * field access (5 times per loop iteration alone) -- mwcc never caches
 * the pointer, so neither can this source. Classic loop rotation: guard
 * test up front (count>=1), same test re-evaluated as the back edge.
 *
 * Argument evaluation order matters here: the five func_0204987c() calls
 * inside the loop happen in the SAME order as func_0204ea5c's argument
 * list (left to right), with each result stashed in a callee-saved reg
 * only long enough to survive the intervening calls before use.
 */
#include "../game/match_record.h"

extern int func_0204ea5c(int a, int b, int c, int d, int *e, int f);
extern int func_020624bc(int *p);

int func_0204c9fc(void) {
    int i;

    for (i = 1; i <= func_0204987c()->count; i++) {
        int r = func_0204ea5c(10,
                               func_0204987c()->unkf4[i],
                               func_0204987c()->unk24[i],
                               func_0204987c()->unka4[i],
                               &func_0204987c()->unk340,
                               func_0204987c()->unk340 + 1);
        if (r != 0) {
            return r;
        }
    }

    func_0204987c()->unk17 = 0;
    func_0204987c()->unk20 = 0;
    func_0204987c()->unk1a0 = 1;
    func_020624bc(*((int **)func_0204987c()->unk4));
    func_0204987c()->unk1a0 = 0;
    return 0;
}
