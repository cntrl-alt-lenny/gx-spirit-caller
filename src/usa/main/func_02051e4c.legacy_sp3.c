#include "../game/match_record.h"

extern int Dwc_HasError(void);
extern int func_020515a4(int a);

int func_02051e4c(void) {
    if (DwcMatch_GetWork() == 0) {
        goto ret0;
    }
    if (DwcMatch_GetWork()->unk1f8 == 0) {
        goto ret0;
    }
    if (Dwc_HasError() == 0) {
        goto work;
    }
ret0:
    return 0;
work:
    {
        int r = func_020515a4(DwcMatch_GetWork()->unk1f8);
        return r == 0;
    }
}
