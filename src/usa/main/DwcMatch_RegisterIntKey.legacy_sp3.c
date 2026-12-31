#include "../game/dwc_search.h"
#include "../game/dwc_status.h"
#include "../game/gs_key_names.h"
#include <runtime/string.h>
#include <runtime/string_compare.h>

#include "../game/dwc_match.h"

extern DwcMatchKey gDwcMatchKeys[DWC_KEY_COUNT];
extern int DwcMatch_FindFreeKeyId(void);
extern int Runtime_GetStringLength(const char *text); /* strlen */

/* Adds a number of the game's to the server entry under `name`: `id` is the key's earlier id, or
 * 0. `value` is read when the entry is sent. Returns the key id, or 0. */
int DwcMatch_RegisterIntKey(unsigned int id, const char *name, const int *value) {
    int index;

    if (name == 0 || value == 0) return 0;
    if (id >= DWC_KEY_FIRST && gDwcMatchKeys[id - DWC_KEY_FIRST].id != 0) {
        if (gDwcMatchKeys[id - DWC_KEY_FIRST].name != 0 &&
            strcmp((unsigned char *)gDwcMatchKeys[id - DWC_KEY_FIRST].name,
                   (const unsigned char *)name) != 0) {
            return 0;
        }
    } else {
        id = DwcMatch_FindFreeKeyId();
        if (id == 0) return 0;
    }
    index = id - DWC_KEY_FIRST;
    gDwcMatchKeys[index].id = id;
    gDwcMatchKeys[index].isText = 0;
    gDwcMatchKeys[index].unk2 = 0;
    if (gDwcMatchKeys[index].name != 0) {
        Dwc_FreeMemory(4, gDwcMatchKeys[index].name, 0);
    }
    gDwcMatchKeys[index].name = Dwc_AllocateMemory(4, Runtime_GetStringLength(name) + 1);
    if (gDwcMatchKeys[index].name == 0) {
        DwcMatch_Fail(9, -80001);
        return 0;
    }
    strcpy(gDwcMatchKeys[index].name, name);
    gDwcMatchKeys[index].value = value;
    GsReport_RegisterKeyName(id, gDwcMatchKeys[index].name);
    return id;
}
