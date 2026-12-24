#include "../game/ov002_duel.h"

typedef struct { unsigned short f0; unsigned short bit:1; unsigned short pad:5; unsigned short kind:6; unsigned short rest:4; } Card021c1e44;
extern int Card_IsElementalHero(int);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

extern struct { int player; char pad[24]; int index; char pad2[8]; int value; } gOv002_Battle;
int Ov002_ResolveHeroBarrier(Card021c1e44 *self) {
    if ((unsigned short)(self->kind + 0xffee) <= 1 && Ov002_CountFaceUpMonstersWhere(self->bit, Card_IsElementalHero)) {
        unsigned flags = data_ov002_022cf08c.flags;
        if ((~flags & (flags >> 1)) & 1) {
            int player = gOv002_Battle.player;
            int index = gOv002_Battle.index;
            Ov002Slot *slot = &data_ov002_022cf08c.players[player & 1].slots[index];
            if (gOv002_Battle.value == slot->card.index * 2 + slot->card.player &&
                data_ov002_022cf08c.players[player & 1].slots[index].active != 0 &&
                func_ov002_021c1d64(self, player, index) == 0) {
                Ov002_QueueCommand((gOv002_Battle.player ? 0x8000 : 0) | 0x20, gOv002_Battle.index, 0, 0);
                return 0;
            }
        }
    }
    Ov002_AddPlayerEffect(self->bit, self->f0, 1, 0);
    return 0;
}
