#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct Ce288 {
    char pad[0x48c];
    Ov002Effect *st;
};

extern struct Ce288 gOv002_Chain;

extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

/* targets[2] of the effect keeps the ATK of the hand card under test. */
int Ov002_FilterHandMonsterByTargetAttack(int player, int kind, int idx) {
    if (player != gOv002_Chain.st->player) {
        return 0;
    }
    if (kind == 11) {
        u32 id = gOv002_Duel.players[player & 1].hand[idx].id;
        gOv002_Chain.st->targets[2] = Card_GetAttackOrUnknown(id);
        if (Card_IsMonster(id) != 0) {
            if (gOv002_Chain.st->targets[2] != 0xffff) {
                if (Ov002_CountFittingSlotsOf(gOv002_Chain.st, 1 - player) != 0) {
                    return 0x800;
                }
            }
        }
    }
    return 0;
}
