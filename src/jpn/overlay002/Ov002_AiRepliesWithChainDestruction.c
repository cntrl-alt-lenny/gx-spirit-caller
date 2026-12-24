#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 bit0:1; u16 rest:15; };
struct Entry { u32 lo:9; u32 player:1; u32 slot:4; u32 hi:18; };
extern unsigned char data_ov002_022ce1a8[];
extern struct Entry data_ov002_022ce7a4[];

extern int func_ov002_021c1e10(struct Self *self, int player, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_CountInDeck(int self, int arg1);
int Ov002_AiRepliesWithChainDestruction(struct Self *self) {
    unsigned int i;
    for (i = 0; i < *(u32 *)(data_ov002_022ce1a8 + 0x5d4); i++) {
        switch (data_ov002_022ce1a8[0x5dc+i]) { case 6: case 7: case 8:
            if (self->bit0 != data_ov002_022ce7a4[i].player &&
                data_ov002_022cf08c.players[data_ov002_022ce7a4[i].player & 1].slots[data_ov002_022ce7a4[i].slot].active != 0 &&
                func_ov002_021c1e10(self, data_ov002_022ce7a4[i].player, data_ov002_022ce7a4[i].slot) != 0 &&
                Ov002_GetSlotAttack(data_ov002_022ce7a4[i].player, data_ov002_022ce7a4[i].slot) <= 2000 &&
                Ov002_CountInDeck(data_ov002_022ce7a4[i].player, (u16)data_ov002_022cf08c.players[data_ov002_022ce7a4[i].player & 1].slots[data_ov002_022ce7a4[i].slot].card.id) != 0)
                return 1;
            break;
        }
    }
    return 0;
}
