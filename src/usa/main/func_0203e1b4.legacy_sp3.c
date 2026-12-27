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

extern unsigned char data_020beb50[];
extern void *DwcAp_GetWorkBlock(int sel);

int func_0203e1b4(entry_0203e204_t *rec) {
    game_0203e204_t *g = DwcAp_GetWorkBlock(0x10);

    if (g->mode == 0 || g->mode == 6) {
        if (strncmp(rec->name, data_020beb50, 8) == 0) {
            return 8;
        }
    }
    return 0;
}
