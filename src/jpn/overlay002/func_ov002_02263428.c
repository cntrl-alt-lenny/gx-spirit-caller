#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int player, int kind);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02263428(void) {
    while (data_ov002_022cf08c.scanIndex < 10) {
        u32 player;
        u32 slot = data_ov002_022cf08c.scanIndex % 5;
        player = data_ov002_022cf08c.turnPlayer ^ (data_ov002_022cf08c.scanIndex / 5);
        int id = Ov002_GetSlotCardId(player, slot);
        switch (id) {
        case 0x17d2: case 0x17d3: case 0x17d7: case 0x17d8: case 0x17da:
            if (data_ov002_022cf08c.players[player & 1].slots[slot].active != 0) {
                Ov002Slot *card = &data_ov002_022cf08c.players[player & 1].slots[slot];
                func_ov002_021e2fc4(((player << 31) & 0x80000000) | 0xa200000 | ((slot << 16) & 0x1f0000) | (u16)id,
                    (u16)(card->card.index * 2 + card->card.player), 0);
                data_ov002_022cf08c.scanIndex++;
                return 0;
            }
            break;
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
