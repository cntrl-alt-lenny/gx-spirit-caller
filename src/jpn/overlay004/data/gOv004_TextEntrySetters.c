#include "../ov004_setup_tables.h"

extern void Ov004_SetNetworkName(const void *text);
extern void Ov004_SetWepKey(const void *text);

const UiTextSetters gOv004_TextEntrySetters = {
    {
        Ov004_SetNetworkName,
        Ov004_SetWepKey,
    }
};
