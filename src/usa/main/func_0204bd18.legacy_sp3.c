#include "../game/match_record.h"

extern void Gt2_CloseAllConnections(int *p);

void func_0204bd18(void) {
    DwcMatch_GetWork()->unk1a0 = 2;
    Gt2_CloseAllConnections(*((int **)DwcMatch_GetWork()->unk4));
    DwcMatch_GetWork()->unk1a0 = 0;
}
