#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags); /* Special Summons the card */

/* Returns the target to its owner's Deck, then Special Summons a listed card on the owner's side.
 * targets[1] keeps the returned card's id and targets[2] its owner. */
int Ov002_ResolveLevelDown(Ov002Effect *effect) {
    int player, slot;
    int pair;
    Ov002CardWord *card;
    int flags;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            pair = Ov002_GetTargetSlot(effect, 0);
            player = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                effect->targets[1] = Ov002_GetSlotCardId(player, slot);
                effect->targets[2] = DUEL.players[player & 1].slots[slot].card.player;
                if (Ov002_ReturnSlotToDeck(effect, player, slot)) {
                    Ov002_QueueDeckShuffle(effect->targets[2]);
                    return 0x7f;
                }
            }
        }
        return 0;
    case 0x7f:
        if (!Ov002_CountFreeMonsterZones(effect->targets[2])) {
            return 0;
        }
        if (!Ov002_CanSpecialSummon(effect->player)) {
            return 0;
        }
        if (!Ov002_ListCards(effect->player, effect->id,
                    effect->targets[1] | (effect->targets[2] << 16))) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, 0xf0);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id,
                effect->targets[1] | (effect->targets[2] << 16));
        return 0x7d;
    case 0x7d:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 0;
        } else {
            card = Ov002_GetChosenListCard();
            Ov002_AskForCardPosition(0xf7, Ov002_GetChosenListCard()->index * 2 + card->player, 1);
        }
        return 0x7c;
    case 0x7c:
        flags = 0;
        if (effect->targets[2] != effect->player) {
            flags = OPPOSING_SIDE;
        }
        Ov002_StartSpecialSummon(effect->targets[2], Ov002_GetChosenListCard(), 1, DUEL.dialogResult,
                (u16)flags | (effect->id << 16));
        break;
    }
    return 0;
}
