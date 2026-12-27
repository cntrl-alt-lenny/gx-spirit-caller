#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    char pad[4];
    unsigned char *inner;
} Obj;

typedef struct {
    char pad[4];
    unsigned short count;
    unsigned short stride;
    unsigned short other;
    unsigned char data[1];
} Table;

void *WM_ReadMPData(unsigned char *table, int id) {
    Obj *obj = WMi_GetSystemWork();
    unsigned char *entries[16];
    int i;

    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    if ((unsigned int)id < 1 || (unsigned int)id > 15) {
        return 0;
    }
    DC_InvalidateRange(obj->inner + 0x182, 2);
    if ((*(unsigned short *)(obj->inner + 0x182) & (1 << id)) == 0) {
        return 0;
    }
    if (*(volatile unsigned short *)(table + 4) == 0) {
        return 0;
    }
    entries[0] = table + 0xa;
    i = 0;
    do {
        if (id == *(unsigned short *)(entries[i] + 4)) {
            return entries[i];
        }
        i++;
        entries[i] = (unsigned char *)((unsigned int)entries[i - 1] + *(unsigned short *)(table +
            6));
    } while (i < *(volatile unsigned short *)(table + 4));
    return 0;
}
