#include <runtime/string_compare.h>

typedef struct {
    char          _0[0xc];
    unsigned char name[0x20];
} entry_0203e204_t;

typedef struct {
    char          _0[0xd0c];
    unsigned char mode : 4;
    unsigned char _hi : 4;
} game_0203e204_t;

extern unsigned char gDwcApFreeSpotName[];
extern void *DwcAp_GetWorkBlock(int sel);

int DwcAp_ClassifyFreeSpot(entry_0203e204_t *rec) {
    game_0203e204_t *g = DwcAp_GetWorkBlock(0x10);

    if (g->mode == 0 || g->mode == 6) {
        if (strncmp(rec->name, gDwcApFreeSpotName, 8) == 0) {
            return 8;
        }
    }
    return 0;
}
