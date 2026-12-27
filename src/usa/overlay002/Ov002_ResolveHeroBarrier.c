#include "../game/ov002_battle.h"

typedef struct { unsigned short f0; unsigned short bit:1; unsigned short pad:5; unsigned short kind:6; unsigned short rest:4; } Card021c1e44;
extern int Card_IsElementalHero(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

int Ov002_ResolveHeroBarrier(Card021c1e44 *self) {
    if ((unsigned short)(self->kind + 0xffee) <= 1 && Ov002_CountFaceUpMonstersWhere(self->bit, Card_IsElementalHero)) {
        unsigned flags = data_ov002_022cf08c.flags;
        if ((~flags & (flags >> 1)) & 1) {
            int player = BATTLE.player;
            int index = BATTLE.slot;
            Ov002Slot *slot = &data_ov002_022cf08c.players[player & 1].slots[index];
            if (BATTLE.packed == slot->card.index * 2 + slot->card.player &&
                data_ov002_022cf08c.players[player & 1].slots[index].active != 0 &&
                func_ov002_021c1d64(self, player, index) == 0) {
                Ov002_QueueCommand((BATTLE.player ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_NEGATE_ATTACK, BATTLE.slot, 0, 0);
                return 0;
            }
        }
    }
    Ov002_AddPlayerEffect(self->bit, self->f0, 1, 0);
    return 0;
}
