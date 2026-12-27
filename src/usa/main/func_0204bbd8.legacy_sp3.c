#include "../game/match_record.h"

extern int func_0204b0c0(int in, int flag);
extern int func_02046ad0(int a);
extern int func_0204ea5c(int a, int b, int c, int d, int *e, int f);
/* The existing dispatcher is typed void, but both its targets return int
 * and this caller consumes that return while forwarding the previous r0. */
extern int DwcMatch_CheckCommandResult();

int func_0204bbd8(int mask) {
    int other[32];
    int selected[32];
    int n_other = 0;
    int n_selected = 0;
    int i;
    for (i = 1; i <= DwcMatch_GetWork()->count; i++) {
        if (mask & (1 << *(unsigned char *)((char *)DwcMatch_GetWork() + i + 0x2c8))) {
            selected[n_selected] = DwcMatch_GetWork()->unkf4[i]; n_selected++;
        } else {
            other[n_other] = DwcMatch_GetWork()->unkf4[i]; n_other++;
        }
    }
    for (i = 0; i < n_selected; i++) {
        func_0204ea5c(16, selected[i], 0, 0, other, n_other);
        if (DwcMatch_CheckCommandResult() != 0) return 0;
    }
    DwcMatch_GetWork()->unk1a0 = 2;
    for (i = 0; i < n_other; i++) {
        int slot = func_0204b0c0(other[i], 0);
        if (slot != 255) func_02046ad0(slot);
    }
    DwcMatch_GetWork()->unk1a0 = 0;
    return 1;
}
