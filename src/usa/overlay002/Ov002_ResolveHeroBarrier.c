#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsElementalHero(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* As a reply to an attack, negate it at once if the player has a face-up Elemental Hero and the
 * attacker is still there, face up and not immune. Otherwise the player gets the effect.
 * Ov002_ResolveAttackDeclaration removes it when it stops an attack. */
int Ov002_ResolveHeroBarrier(Ov002Effect *effect) {
    if ((effect->event == EVENT_ATTACK || effect->event == EVENT_REPLY) &&
            Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsElementalHero)) {
        u32 flags = DUEL.flags;

        /* Bit 1: an attack is under way. Bit 0: its battle is being worked out. */
        if ((~flags & (flags >> 1)) & 1) {
            int player = BATTLE.player;
            int slot = BATTLE.slot;
            Ov002Slot *attacker = &SLOT(player, slot);

            if (BATTLE.packed == COPY(attacker->card) && SLOT(player, slot).faceUp != 0 &&
                    Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0) {
                Ov002_QueueCommand((BATTLE.player ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_NEGATE_ATTACK, BATTLE.slot, 0, 0);
                return 0;
            }
        }
    }
    Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
