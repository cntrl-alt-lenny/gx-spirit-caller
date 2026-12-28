#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern int Ov002_GetOwnListableHandAction(int player, int area, int index);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AskForCardPosition(int text, u32 copy, u32 faceUp);
extern int Ov002_FindFreeMonsterZone(int player);
extern void *Ov002_GetCardWordByCopy(int copy);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);
extern int Ov002_GetSlotAttack(int player, int slot);

/* Special Summons a monster from the hand and adds its ATK to the target. targets[2] keeps the
 * copy of that monster, targets[3] its zone. */
int Ov002_ResolveCommonSoul(Ov002Effect *effect, Ov002Effect *context) {
    int target = Ov002_GetTargetSlot(effect, 0);
    int player = target & 0xff;
    int slot = ((int)(u16)target >> 8) & 0xff;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0) != 0 &&
                Ov002_EffectStillFitsSlot(effect, player, slot) != 0 &&
                Ov002_CanActivateEffect(effect, context) != 0) {
            Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_HAND);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002CardWord *hand = DUEL.players[DUEL.selectedPlayer & 1].hand;
            effect->targets[2] = hand[DUEL.selectedIndex].index * 2 +
                    hand[DUEL.selectedIndex].player;
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 0;
            } else {
                Ov002_AskForCardPosition(0xf7, effect->targets[2], 1);
            }
            return 0x7d;
        }
        return 0x80;
    case 0x7d: {
        int flags;
        effect->targets[3] = Ov002_FindFreeMonsterZone(player);
        flags = 0;
        if (player != effect->player) {
            flags = 0x10;
        }
        Ov002_StartSpecialSummon(player, Ov002_GetCardWordByCopy(effect->targets[2]), 1,
                DUEL.dialogResult, (u16)flags | ((u32)effect->id << 16));
        return 0x7c;
    }
    case 0x7c: {
        int attack = Ov002_GetSlotAttack(player, effect->targets[3]);
        if (attack > 0xffff) {
            attack = 0xffff;
        }
        Ov002_QueueAddSlotEffect(player, slot,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 0x17, (u16)attack);
        Ov002_QueueAddSlotEffect(player, effect->targets[3],
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 7, 0);
        Ov002_QueueAddSlotEffect(player, effect->targets[3], effect->id, 3, effect->copy);
        return 0;
    }
    }
    return 0;
}
