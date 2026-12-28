#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_selection.h"

extern u32 Card_GetIcon(int id);
extern u32 Ov002_FindCard(u32 copy);
extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummonFromRemoved(int player, int cardPlayer, int index);
extern void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

/* Summons the target from the graveyard, for MIRACULOUS_DESCENT from the removed cards, then ties
 * it to this card with a link. */
int Ov002_ResolveSummonAndLinkTarget(Ov002Effect *effect, Ov002Effect *context) {
    int player = effect->player;
    int slot = effect->slot;
    Ov002CardWord *card = &SLOT(player, slot).card;
    int copy, position, canSummon;
    u32 location;
    int index, targetPlayer;

    if (effect->copy != COPY_AT(card)) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!effect->effectNegated &&
                Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) &&
                        effect->choiceCount == 1) {
            copy = Ov002_GetTargetCopy(effect, 0);
            location = Ov002_FindCard(copy);
            targetPlayer = (u8)location;
            index = (u16)(location >> 16);
            if (effect->id != MIRACULOUS_DESCENT) {
                canSummon = (u8)((u16)location >> 8) == GRAVE &&
                        Ov002_CanSpecialSummonFromGrave(effect->player, targetPlayer, index);
            } else {
                canSummon = (u8)((u16)location >> 8) == REMOVED &&
                        Ov002_CanSpecialSummonFromRemoved(effect->player, targetPlayer, index);
            }
            if (canSummon) {
                position = ASK_POSITION;
                Ov002_BeginEventGroup();
                switch (effect->id) {
                case PREMATURE_BURIAL:
                case CALL_OF_THE_HAUNTED:
                case AUTONOMOUS_ACTION_UNIT:
                case 0x1b65:
                    position = SUMMON_ATTACK;
                    break;
                case SOUL_RESURRECTION:
                    position = SUMMON_DEFENCE;
                    break;
                }
                Ov002_StartSpecialSummon(effect->player, Ov002_GetCardWordByCopy(copy),
                        1, position, 0);
                return 0x7f;
            }
        }
        if (Card_GetIcon(effect->id) == 3) {
            effect->sendToGrave = 1;
        }
        return 0;
    case 0x7f:
        switch (effect->id) {
        case CALL_OF_THE_HAUNTED:
        case SOUL_RESURRECTION:
        case MIRACULOUS_DESCENT:
        case FOSSIL_EXCAVATION:
        case 0x1b65:
            Ov002_QueueAddSlotEffect(effect->player, gOv002_Selection.slot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 0x17, 0);
            break;
        case PREMATURE_BURIAL:
        case AUTONOMOUS_ACTION_UNIT:
        case FULFILLMENT_OF_THE_CONTRACT:
        case RE_FUSION:
        case SYMBOL_OF_HERITAGE:
            Ov002_QueueEquipLink(effect->player,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)),
                    (u16)((u8)effect->player | ((u8)gOv002_Selection.slot << 8)));
            break;
        }
        return 0x64;
    case 0x64:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
