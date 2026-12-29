#include "../game/dwc_match.h"
#include "../game/dwc_search.h"

static inline void apply_effect(int kind, int sub) {
    if ((void *)kind != 0) {
        DwcMatch_Fail(kind, sub);
    }
}

int DwcMatch_CheckNatFailureCode(int code) {
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        return 1;
    case 2:
        return 2;
    }
    /* The pointer test preserves the branch on the constant error code. */
    apply_effect(6, 0xfffeb007);
    return code;
}
