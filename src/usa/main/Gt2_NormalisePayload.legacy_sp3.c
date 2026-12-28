#include "../game/network_text.h"

extern int Runtime_GetStringLength(const char *s);

void Gt2_NormalisePayload(char **str, int *len) {
    if (*str == 0) {
        *str = gGt2EmptyString;
        *len = 0;
        return;
    }
    if (*len == -1) {
        *len = Runtime_GetStringLength(*str) + 1;
    }
}
