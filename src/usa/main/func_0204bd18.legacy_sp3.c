#include "../game/match_record.h"

extern void func_020624bc(int *p);

void func_0204bd18(void) {
    DwcMatch_GetWork()->unk1a0 = 2;
    func_020624bc(*((int **)DwcMatch_GetWork()->unk4));
    DwcMatch_GetWork()->unk1a0 = 0;
}
