#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 bit0:1; u16 pad:5; u16 tag:6; u16 rest:4; };


extern int Ov002_CountMonsters(int arg0);
extern int Card_GetFlipKind(int id);
int func_ov002_022879e8(struct Self *self, int arg1) {
    u32 i;
    u32 count;
    if (arg1 != 0) return 0;
    switch (self->tag) {
    case 0x12:
    case 0x13:
        if (Ov002_CountMonsters(self->bit0) == 0) return 1;
        if (Ov002_CountMonsters(self->bit0) >= 3) {


            for (i = 0; i < data_ov002_022cf08c.players[self->bit0 & 1].handCount; i++) {
                switch (data_ov002_022cf08c.players[self->bit0 & 1].hand[i].id) {
                case 0x1386: case 0x1387: case 0x1388: case 0x13b5: case 0x154b: case 0x1905:
                    return 1;
                }
            }
        }
        break;
    case 0x17:
        count = data_ov002_022cf08c.players[self->bit0 & 1].handCount;
        for (i = 0; i < count; i++) {
            if (Card_GetFlipKind(data_ov002_022cf08c.players[self->bit0 & 1].hand[i].id) != 0) return 1;
            count = data_ov002_022cf08c.players[self->bit0 & 1].handCount;
        }
        break;
    }
    return 0;
}
