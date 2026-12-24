#include "../game/match_record.h"

extern int Dwc_HasError(void);
extern int func_02046948(void);

int func_02051dc4(void) {
    if (Dwc_HasError() != 0) {
        return 0;
    }
    if (DwcMatch_GetWork() == 0) {
        goto ret0;
    }
    if (func_02046948() != 5) {
        goto ret0;
    }
    if (DwcMatch_GetWork()->unk1a1 == 0) {
        goto ret1;
    }
ret0:
    return 0;
ret1:
    return 1;
}
