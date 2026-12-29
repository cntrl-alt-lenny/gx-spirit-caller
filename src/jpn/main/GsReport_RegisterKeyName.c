#include "../game/gs_key_names.h"

void GsReport_RegisterKeyName(int idx, char *name) {
    if (idx < 0x32 || idx > 0xfe) {
        return;
    }
    gGsKeyNames[idx] = name;
}
