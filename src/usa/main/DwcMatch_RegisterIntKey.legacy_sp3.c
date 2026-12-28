/* The DwcMatchKey array of DWC_KEY_COUNT entries: each member has its own symbol, indexed by the
 * same byte offset. (An array of structs compiles the same but refers to the first symbol only.) */
#include <runtime/string.h>
#include <runtime/string_compare.h>

#include "../game/dwc_match.h"

extern unsigned char gDwcMatchKeys[]; /* id */
extern unsigned char gDwcMatchKeys_IsText[]; /* isText */
extern unsigned char data_0219dbd6[]; /* unk2 */
extern unsigned char gDwcMatchKeys_Name[]; /* name */
extern unsigned char gDwcMatchKeys_Value[]; /* value */
extern void Dwc_FreeMemory(int allocationKind, void *memory, int size);
extern void *Dwc_AllocateMemory(int allocationKind, int size);
extern int DwcMatch_FindFreeKeyId(void);
extern void GsReport_RegisterKeyName(int id, int name);
extern int Runtime_GetStringLength(const char *text); /* strlen */

/* Adds a number of the game's to the server entry under `name`: `id` is the key's earlier id, or
 * 0. `value` is read when the entry is sent. Returns the key id, or 0. */
int DwcMatch_RegisterIntKey(unsigned int id, const char *name, const int *value) {
    int off;

    if (name == 0 || value == 0) return 0;
    if (id >= DWC_KEY_FIRST &&
        gDwcMatchKeys[(id - DWC_KEY_FIRST) * sizeof(DwcMatchKey)] != 0) {
        if (*(char **)(gDwcMatchKeys_Name + (id - DWC_KEY_FIRST) * sizeof(DwcMatchKey)) != 0 &&
            strcmp(*(unsigned char **)(gDwcMatchKeys_Name +
                                       (id - DWC_KEY_FIRST) * sizeof(DwcMatchKey)),
                   (const unsigned char *)name) != 0) {
            return 0;
        }
    } else {
        id = DwcMatch_FindFreeKeyId();
        if (id == 0) return 0;
    }
    off = (id - DWC_KEY_FIRST) * sizeof(DwcMatchKey);
    *(unsigned char *)((int)gDwcMatchKeys + off) = id;
    gDwcMatchKeys_IsText[off] = 0;
    *(unsigned short *)((int)data_0219dbd6 + off) = 0;
    if (*(void **)(gDwcMatchKeys_Name + off) != 0) {
        Dwc_FreeMemory(4, *(void **)(gDwcMatchKeys_Name + off), 0);
    }
    *(void **)(gDwcMatchKeys_Name + off) = Dwc_AllocateMemory(4, Runtime_GetStringLength(name) + 1);
    if (*(char **)(gDwcMatchKeys_Name + off) == 0) {
        DwcMatch_Fail(9, -80001);
        return 0;
    }
    strcpy(*(char **)(gDwcMatchKeys_Name + off), name);
    *(const int **)(gDwcMatchKeys_Value + off) = value;
    GsReport_RegisterKeyName(id, *(int *)((int)gDwcMatchKeys_Name + off));
    return id;
}
