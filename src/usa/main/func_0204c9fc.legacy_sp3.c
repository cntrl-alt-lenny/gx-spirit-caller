/* func_0204c9fc: scan a table via DwcMatch_GetWork()'s singleton, calling
 * func_0204ea5c per entry; falls through to a 4-field reset + callback.
 *
 * DwcMatch_GetWork() (void *DwcMatch_GetWork(void)) is re-invoked at every
 * field access (5 times per loop iteration alone) -- mwcc never caches
 * the pointer, so neither can this source. Classic loop rotation: guard
 * test up front (count>=1), same test re-evaluated as the back edge.
 *
 * Argument evaluation order matters here: the five DwcMatch_GetWork() calls
 * inside the loop happen in the SAME order as func_0204ea5c's argument
 * list (left to right), with each result stashed in a callee-saved reg
 * only long enough to survive the intervening calls before use.
 */
#include "../game/match_record.h"

extern int func_0204ea5c(int a, int b, int c, int d, int *e, int f);
extern int Gt2_CloseAllConnections(int *p);

int func_0204c9fc(void) {
    int i;

    for (i = 1; i <= DwcMatch_GetWork()->count; i++) {
        int r = func_0204ea5c(10,
                               DwcMatch_GetWork()->unkf4[i],
                               DwcMatch_GetWork()->unk24[i],
                               DwcMatch_GetWork()->unka4[i],
                               &DwcMatch_GetWork()->unk340,
                               DwcMatch_GetWork()->unk340 + 1);
        if (r != 0) {
            return r;
        }
    }

    DwcMatch_GetWork()->unk17 = 0;
    DwcMatch_GetWork()->unk20 = 0;
    DwcMatch_GetWork()->unk1a0 = 1;
    Gt2_CloseAllConnections(*((int **)DwcMatch_GetWork()->unk4));
    DwcMatch_GetWork()->unk1a0 = 0;
    return 0;
}
