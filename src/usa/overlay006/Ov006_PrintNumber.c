#include "../game/ov006_core.h"

extern const char gOv006_NumberFormat[];

/* In plain digits. The number is still in r2, where OS_SPrintf looks for it. */
int Ov006_PrintNumber(void *unused, char *out, int number) {
    OS_SPrintf(out, gOv006_NumberFormat);
    return 1;
}
